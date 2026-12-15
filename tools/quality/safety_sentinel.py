"""Safety Sentinel gate: automated part of .github/skills/safety-sentinel/SKILL.md.

Checks the mechanically decidable rules of the checklist on one SEooC folder. Rule IDs
(SS-<section>.<n>) refer to the sections of the skill. Judgement rules (e.g. whether a root cause
is specific enough) remain part of the human safety review.

Usage: bazel run //tools/quality:safety_sentinel -- --seooc speed_limiter
"""

import argparse
import os
import pathlib
import re
import sys
from dataclasses import dataclass

ELEMENT_WIDE_CAUSES = {
    "TechStackDefect",
    "PlatformLimitationOrDefect",
    "FloatingPointExceptionTrapped",
}
UB_GUIDEWORDS = {
    "LossOfFunction",
    "ArbitraryExecution",
    "PartialFunction",
    "Wrong",
    "ExceedingFunction",
}
DESIGN_SECTIONS = {"Complexity", "Memory Allocation", "Thread Safety"}
PUBLIC_TARGET = "speed_limiter_lib"

_RECORD = re.compile(r"^ScoreReq\.(\w+)\s+(\w+)\s*\{(.*?)^\}", re.DOTALL | re.MULTILINE)
_BUILD_CALL = re.compile(r"^(\w+)\((.*?)^\)", re.DOTALL | re.MULTILINE)
_TEST_NAME = re.compile(r"^\s*TEST(?:_F|_P)?\(\s*\w+\s*,\s*(\w+)\s*\)", re.MULTILINE)
_TRACING = re.compile(r'RecordProperty\(\s*"lobster-tracing"\s*,\s*((?:"[^"]*"\s*)+)\)', re.DOTALL)
_CITED_TEST = re.compile(r"\bGiven\w+")
_PARAM_OBLIGATION = re.compile(r"@param\b.*\b(must|shall|should|required?)\b", re.IGNORECASE)
_PRECONDITION_CHECK = re.compile(r"\b(assert|\w*PRECONDITION\w*)\s*\(")


@dataclass(frozen=True)
class Violation:
    path: str
    line: int
    rule: str
    message: str

    def __str__(self) -> str:
        return f"{self.path}:{self.line}: [{self.rule}] {self.message}"


@dataclass(frozen=True)
class Record:
    kind: str
    name: str
    body: str
    path: str
    line: int

    def field(self, name: str) -> str:
        match = re.search(
            rf"^\s*{name}\s*=\s*(\[.*?\]|\".*?\")", self.body, re.DOTALL | re.MULTILINE
        )
        return match.group(1) if match else ""


def _line_of(text: str, offset: int) -> int:
    return text.count("\n", 0, offset) + 1


def _strip_cpp_comments(text: str) -> str:
    return re.sub(r"//[^\n]*|/\*.*?\*/", "", text, flags=re.DOTALL)


class Sentinel:
    def __init__(self, root: pathlib.Path, seooc: str):
        self.root = root
        self.seooc_dir = root / seooc
        self.violations: list[Violation] = []

    def _rel(self, path: pathlib.Path) -> str:
        return path.relative_to(self.root).as_posix()

    def _add(self, path: pathlib.Path, line: int, rule: str, message: str) -> None:
        self.violations.append(Violation(self._rel(path), line, rule, message))

    def _files(self, pattern: str) -> list[pathlib.Path]:
        return sorted(p for p in self.seooc_dir.rglob(pattern) if p.is_file())

    def _records(self, pattern: str) -> list[Record]:
        records = []
        for path in self._files(pattern):
            text = path.read_text(encoding="utf-8")
            for m in _RECORD.finditer(text):
                records.append(
                    Record(m.group(1), m.group(2), m.group(3), str(path), _line_of(text, m.start()))
                )
        return records

    def _add_rec(self, rec: Record, rule: str, message: str) -> None:
        self._add(pathlib.Path(rec.path), rec.line, rule, message)

    # 1. BUILD and scope
    def check_build(self) -> None:
        for path in self._files("BUILD"):
            text = path.read_text(encoding="utf-8")
            for call in _BUILD_CALL.finditer(text):
                rule_kind, args = call.group(1), call.group(2)
                line = _line_of(text, call.start())
                name = re.search(r'name\s*=\s*"([^"]+)"', args)
                target = name.group(1) if name else "?"
                if (
                    rule_kind == "cc_library"
                    and "//visibility:public" in args
                    and target != PUBLIC_TARGET
                ):
                    self._add(
                        path,
                        line,
                        "SS-1.1",
                        f"cc_library '{target}' must not be public; use :{PUBLIC_TARGET}",
                    )
                if rule_kind == "cc_test" and not re.search(r"copts\s*=\s*TEST_COPTS", args):
                    self._add(
                        path, line, "SS-1.2", f"cc_test '{target}' must use copts = TEST_COPTS"
                    )
                if rule_kind == "assumptions_of_use" and re.search(r"\bdeps\s*=", args):
                    self._add(
                        path,
                        line,
                        "SS-1.4",
                        f"assumptions_of_use '{target}' must not depend on fault trees",
                    )

        for path in self._files("*.cpp"):
            if path.name.endswith("_test.cpp"):
                continue
            code = _strip_cpp_comments(path.read_text(encoding="utf-8"))
            code = re.sub(r"^\s*#.*$|namespace\s+[\w:]*\s*\{|[{}\s;]", "", code, flags=re.MULTILINE)
            if not code:
                self._add(path, 1, "SS-1.3", "placeholder .cpp without any definition")

        for path in self._files("fta_element_wide_causes.puml"):
            text = path.read_text(encoding="utf-8")
            causes = {
                m.group(1) for m in re.finditer(r'\$RootCause\(\s*"[^"]*"\s*,\s*"(\w+)"', text)
            }
            if causes != ELEMENT_WIDE_CAUSES:
                extra = sorted(causes - ELEMENT_WIDE_CAUSES)
                missing = sorted(ELEMENT_WIDE_CAUSES - causes)
                self._add(
                    path,
                    1,
                    "SS-1.5",
                    f"element-wide causes must be exactly {sorted(ELEMENT_WIDE_CAUSES)}"
                    f" (extra: {extra}, missing: {missing})",
                )

    # 2. Public header Doxygen contracts
    def check_headers(self) -> None:
        for path in self._files("*.h"):
            text = path.read_text(encoding="utf-8")
            for m in re.finditer(r"^.*@param.*$", text, re.MULTILINE):
                if _PARAM_OBLIGATION.search(m.group(0)):
                    self._add(
                        path,
                        _line_of(text, m.start()),
                        "SS-2.2",
                        "caller obligation in @param; move it to @pre or"
                        " 'Behavior is undefined unless:'",
                    )
        for path in self._files("*.cpp"):
            if path.name.endswith("_test.cpp"):
                continue
            code = _strip_cpp_comments(path.read_text(encoding="utf-8"))
            if not _PRECONDITION_CHECK.search(code):
                continue
            headers = [h.read_text(encoding="utf-8") for h in path.parent.glob("*.h")]
            if not any("@pre" in h for h in headers):
                self._add(
                    path,
                    1,
                    "SS-2.1",
                    "runtime precondition check without matching @pre in the unit header",
                )

    # 3. Requirements and AoUs
    def check_requirements(self, seooc_name: str) -> None:
        for rec in self._records("*.trlc"):
            desc = rec.field("description")
            derived = rec.field("derived_from")
            if rec.kind == "CompReq":
                if re.search(
                    r"undefined behaviou?r|\b(caller|user|integrator)s? shall\b",
                    desc,
                    re.IGNORECASE,
                ):
                    self._add_rec(
                        rec, "SS-3.1", f"CompReq {rec.name} states a caller obligation or UB"
                    )
                if ".FEAT_" not in derived:
                    self._add_rec(
                        rec, "SS-3.2", f"CompReq {rec.name} must be derived_from a FeatReq"
                    )
            elif rec.kind == "FeatReq" and ".ASR_" not in derived:
                self._add_rec(
                    rec, "SS-3.2", f"FeatReq {rec.name} must be derived_from an AssumedSystemReq"
                )
            elif rec.kind == "AoU" and f"``{seooc_name}``" not in desc:
                self._add_rec(
                    rec, "SS-3.3", f"AoU {rec.name} must name the SEooC as ``{seooc_name}``"
                )

    # 4. Failure modes
    def check_failure_modes(self, comp_ids: set[str]) -> None:
        for rec in self._records("*failure_modes.trlc"):
            if rec.kind != "FailureMode":
                continue
            guidewords = set(re.findall(r"Guideword\.(\w+)", rec.field("guidewords")))
            if rec.name.endswith("UndefinedBehavior") and not guidewords >= UB_GUIDEWORDS:
                self._add_rec(
                    rec,
                    "SS-4.1",
                    f"{rec.name} misses guidewords {sorted(UB_GUIDEWORDS - guidewords)}",
                )
            desc = rec.field("description")
            if re.search(r"\.ASR_\d+", desc):
                self._add_rec(
                    rec, "SS-4.2", f"{rec.name} description must reference CompReqs, not ASRs"
                )
            for ref in re.findall(r"\.(COMP_\w+)", desc):
                if ref not in comp_ids:
                    self._add_rec(rec, "SS-4.2", f"{rec.name} references unknown CompReq {ref}")

    # 5. Assessments, unit design and tests
    def check_assessments(self, test_names: set[str]) -> None:
        for rec in self._records("*assessments.trlc"):
            measures = rec.field("measures")
            rationale = rec.field("rationale")
            if rec.name.endswith("ImplementationErrorAssessment"):
                if measures.strip() != "[]":
                    self._add_rec(rec, "SS-5.1", f"{rec.name} must use measures = []")
                if not _CITED_TEST.search(rationale):
                    self._add_rec(rec, "SS-5.1", f"{rec.name} must name the verifying unit tests")
            for cited in _CITED_TEST.findall(rationale):
                if cited not in test_names:
                    self._add_rec(rec, "SS-5.1", f"{rec.name} cites non-existent test {cited}")
            for measure in re.findall(r"\.(\w+)@\d+", measures):
                if not measure.startswith("AOU_"):
                    self._add_rec(rec, "SS-5.2", f"{rec.name} lists non-AoU measure {measure}")
                elif measure not in rationale:
                    self._add_rec(
                        rec,
                        "SS-5.2",
                        f"{rec.name} lists {measure} but does not argue it in the rationale",
                    )

    def check_unit_designs(self) -> None:
        for path in self._files("*_design.rst"):
            lines = path.read_text(encoding="utf-8").splitlines()
            sections = {}
            for i in range(1, len(lines)):
                if re.fullmatch(r"-{3,}", lines[i]) and lines[i - 1].strip():
                    sections[lines[i - 1].strip()] = i
            for extra in sorted(set(sections) - DESIGN_SECTIONS):
                self._add(
                    path, sections[extra], "SS-5.3", f"section '{extra}' not allowed in unit design"
                )
            for missing in sorted(DESIGN_SECTIONS - set(sections)):
                self._add(path, 1, "SS-5.3", f"missing section '{missing}'")
            text = "\n".join(lines)
            if "Complexity" in sections and not ("Runtime" in text and "Space" in text):
                self._add(
                    path,
                    sections["Complexity"],
                    "SS-5.3",
                    "Complexity must state Runtime and Space",
                )

    def check_test_tracing(self, comp_ids: set[str]) -> None:
        traced: set[str] = set()
        for path in self._files("*_test.cpp"):
            text = path.read_text(encoding="utf-8")
            for m in _TRACING.finditer(text):
                value = "".join(re.findall(r'"([^"]*)"', m.group(1)))
                for ref in filter(None, (r.strip() for r in value.split(","))):
                    req = ref.rsplit(".", 1)[-1]
                    traced.add(req)
                    if req not in comp_ids:
                        self._add(
                            path,
                            _line_of(text, m.start()),
                            "SS-5.4",
                            f"lobster-tracing to unknown CompReq {ref}",
                        )
        for rec in self._records("component_requirements.trlc"):
            if rec.kind == "CompReq" and rec.name not in traced:
                self._add_rec(rec, "SS-5.4", f"CompReq {rec.name} is not traced by any test")

    def run(self) -> list[Violation]:
        if not self.seooc_dir.is_dir():
            raise FileNotFoundError(f"SEooC folder not found: {self.seooc_dir}")
        comp_ids = {r.name for r in self._records("*.trlc") if r.kind == "CompReq"}
        test_names = {
            n
            for p in self._files("*_test.cpp")
            for n in _TEST_NAME.findall(p.read_text(encoding="utf-8"))
        }
        self.check_build()
        self.check_headers()
        self.check_requirements(self.seooc_dir.name)
        self.check_failure_modes(comp_ids)
        self.check_assessments(test_names)
        self.check_unit_designs()
        self.check_test_tracing(comp_ids)
        return self.violations


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument(
        "--seooc", action="append", required=True, help="SEooC folder relative to the workspace"
    )
    parser.add_argument(
        "--root", default=os.environ.get("BUILD_WORKSPACE_DIRECTORY", "."), help="workspace root"
    )
    args = parser.parse_args(argv)

    root = pathlib.Path(args.root).resolve()
    violations = [v for seooc in args.seooc for v in Sentinel(root, seooc).run()]
    for violation in violations:
        print(violation)
    if violations:
        print(f"Safety Sentinel: {len(violations)} violation(s)", file=sys.stderr)
        return 1
    print(f"Safety Sentinel: {', '.join(args.seooc)} OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
