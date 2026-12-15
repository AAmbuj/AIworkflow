"""Compiler options shared by all C++ targets (see docs/process/coding_guidelines.md)."""

# Warnings are errors everywhere.
WARNING_COPTS = [
    "-Wall",
    "-Wextra",
    "-Wpedantic",
    "-Werror",
    "-Wconversion",
    "-Wsign-conversion",
    "-Wshadow",
    "-Wold-style-cast",
    "-Wcast-qual",
    "-Wformat=2",
    "-Wimplicit-fallthrough",
    "-Wnon-virtual-dtor",
    "-Wnull-dereference",
    "-Wundef",
    "-Wunused",
    # toolchains_llvm always passes -stdlib=libc++ (also to C-only steps).
    "-Wno-unused-command-line-argument",
]

# ASIL-B production code: deterministic, no exceptions, no RTTI.
SAFETY_COPTS = WARNING_COPTS + [
    "-fno-exceptions",
    "-fno-rtti",
]

# Test and tool code (GoogleTest needs RTTI/exceptions for some matchers).
TEST_COPTS = WARNING_COPTS
