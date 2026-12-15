load(
    "@score_tooling//cpp/libclang:libclang_toolchain.bzl",
    "libclang_toolchain",
)

# libclang toolchain used by rules_score to parse C++ headers for API/design
# consistency checks. Reuses the hermetic LLVM toolchain from MODULE.bazel.
libclang_toolchain(
    name = "aiworkflow_libclang",
    cc_toolchain = "@llvm_toolchain//:cc-clang-x86_64-linux",
    libclang = "@llvm_toolchain_llvm//:lib/libclang.so",
)

toolchain(
    name = "aiworkflow_libclang_toolchain",
    toolchain = ":aiworkflow_libclang",
    toolchain_type = "@score_tooling//cpp/libclang:libclang_toolchain_type",
    visibility = ["//:__subpackages__"],
)
