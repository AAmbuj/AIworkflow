"""Tests for the Safety Sentinel gate."""

import sys

import pytest

from tools.quality import safety_sentinel

_FILES = {
    "BUILD": (
        'cc_library(\n    name = "speed_limiter_lib",\n'
        '    visibility = ["//visibility:public"],\n)\n'
    ),
    "unit/BUILD": 'cc_test(\n    name = "unit_test",\n    copts = TEST_COPTS,\n)\n',
    "unit/unit.h": (
        "/// Behavior is undefined unless:\n/// - called from one thread.\nclass Unit {\n};\n"
    ),
    "unit/unit.cpp": "namespace sl {\nint Unit::Get() const { return 1; }\n}\n",
    "unit/unit_test.cpp": (
        "TEST(UnitTest,\n     GivenA_WhenB_ExpectC) {\n"
        '  RecordProperty("lobster-tracing",\n'
        '                 "SpeedLimiter.COMP_"\n'
        '                 "Unit_001");\n}\n'
    ),
    "unit/docs/unit_design.rst": (
        "Unit\n^^^^\n\nComplexity\n----------\n\n- Runtime: O(1).\n- Space: O(1).\n\n"
        "Memory Allocation\n-----------------\n\nNone.\n\nThread Safety\n-------------\n\nNo.\n"
    ),
    "docs/requirements/component_requirements.trlc": (
        "ScoreReq.CompReq COMP_Unit_001 {\n"
        '    description = "Unit::Get shall return 1."\n'
        "    derived_from = [SpeedLimiter.FEAT_001@1]\n}\n"
    ),
    "docs/aous.trlc": (
        'ScoreReq.AoU AOU_X {\n    description = "Use ``speed_limiter`` from one thread."\n}\n'
    ),
    "safety_analysis/fta_element_wide_causes.puml": (
        '$RootCause("Defect in compiler, library or toolchain", "TechStackDefect", "OG1")\n'
        '$RootCause("b", "PlatformLimitationOrDefect", "OG1")\n'
        '$RootCause("c", "FloatingPointExceptionTrapped", "OG1")\n'
    ),
    "safety_analysis/sl_failure_modes.trlc": (
        "ScoreReq.FailureMode UnitUndefinedBehavior {\n"
        "    guidewords = [ScoreReq.Guideword.LossOfFunction,"
        " ScoreReq.Guideword.ArbitraryExecution, ScoreReq.Guideword.PartialFunction,"
        " ScoreReq.Guideword.Wrong, ScoreReq.Guideword.ExceedingFunction]\n"
        '    description = "UB, so SpeedLimiter.COMP_Unit_001 is not guaranteed."\n}\n'
    ),
    "safety_analysis/sl_assessments.trlc": (
        "ScoreReq.RootCauseAssessment UnitImplementationErrorAssessment {\n"
        "    measures = []\n"
        '    rationale = "Verified by GivenA_WhenB_ExpectC."\n}\n'
    ),
}


def _seooc(tmp_path, **overrides):
    for rel, content in {**_FILES, **overrides}.items():
        path = tmp_path / "speed_limiter" / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8")
    return [v.rule for v in safety_sentinel.Sentinel(tmp_path, "speed_limiter").run()]


def test_compliant_seooc_passes(tmp_path):
    assert _seooc(tmp_path) == []


def test_fourth_element_wide_cause_is_rejected(tmp_path):
    fta = (
        _FILES["safety_analysis/fta_element_wide_causes.puml"]
        + '$RootCause("d", "MisconfiguredScopeUsed", "OG1")\n'
    )
    assert _seooc(tmp_path, **{"safety_analysis/fta_element_wide_causes.puml": fta}) == ["SS-1.5"]


def test_undefined_behavior_failure_mode_needs_all_five_guidewords(tmp_path):
    fm = _FILES["safety_analysis/sl_failure_modes.trlc"].replace(
        ", ScoreReq.Guideword.ExceedingFunction", ""
    )
    assert _seooc(tmp_path, **{"safety_analysis/sl_failure_modes.trlc": fm}) == ["SS-4.1"]


def test_assessment_citing_missing_test_is_rejected(tmp_path):
    assessment = _FILES["safety_analysis/sl_assessments.trlc"].replace(
        "GivenA_WhenB_ExpectC", "GivenX_WhenY_ExpectZ"
    )
    assert _seooc(tmp_path, **{"safety_analysis/sl_assessments.trlc": assessment}) == ["SS-5.1"]


def test_untraced_comp_req_and_extra_design_section_are_rejected(tmp_path):
    rules = _seooc(
        tmp_path,
        **{
            "unit/unit_test.cpp": "TEST(UnitTest, GivenA_WhenB_ExpectC) {}\n",
            "unit/docs/unit_design.rst": _FILES["unit/docs/unit_design.rst"]
            + "\nPreconditions\n-------------\n",
        },
    )
    assert sorted(rules) == ["SS-5.3", "SS-5.4"]


def test_cc_test_without_test_copts_and_param_obligation_are_rejected(tmp_path):
    rules = _seooc(
        tmp_path,
        **{
            "unit/BUILD": 'cc_test(\n    name = "unit_test",\n)\n',
            "unit/unit.h": _FILES["unit/unit.h"] + "/// @param x must be positive.\n",
        },
    )
    assert sorted(rules) == ["SS-1.2", "SS-2.2"]


def test_precondition_check_requires_pre_in_header(tmp_path):
    cpp = "namespace sl {\nint Unit::Get(int x) const { PRECONDITION(x > 0); return x; }\n}\n"
    assert _seooc(tmp_path, **{"unit/unit.cpp": cpp}) == ["SS-2.1"]
    header = _FILES["unit/unit.h"] + "/// @pre x > 0\n"
    assert _seooc(tmp_path, **{"unit/unit.cpp": cpp, "unit/unit.h": header}) == []


if __name__ == "__main__":
    sys.exit(pytest.main([__file__]))
