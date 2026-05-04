"""Module extension for auto-detecting AArch64 Linux GNU toolchain."""

load(":detect_aarch64_linux_tc.bzl", "detect_aarch64_linux_tc")

def _aarch64_linux_tc_detect_impl(module_ctx):
    detect_aarch64_linux_tc(name = "aarch64_linux_tc")

aarch64_linux_tc_detect = module_extension(
    implementation = _aarch64_linux_tc_detect_impl,
)
