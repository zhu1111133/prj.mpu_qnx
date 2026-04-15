# tools/bazel/toolchains/aarch64_linux/aarch64_linux_cc_toolchain_config.bzl
#
# CC toolchain configuration for AArch64 Linux GNU (aarch64-none-linux-gnu-gcc 12.2.1).
# Toolchain binary source: arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu

load("@bazel_tools//tools/cpp:cc_toolchain_config_lib.bzl", "tool_path")
load("@rules_cc//cc:defs.bzl", "CcToolchainConfigInfo")
load(
    "@rules_cc//cc/private/toolchain_config:cc_toolchain_config_info.bzl",
    "create_cc_toolchain_config_info",  # rules_cc 0.2.17
)
load("//tools/bazel/toolchains/aarch64_linux:linux_features.bzl",
     "linux_compiler_features")
load("//tools/bazel:constants_data.bzl",
     "AARCH64_LINUX_TC_ROOT")


def _aarch64_linux_cc_toolchain_config_impl(ctx):
    """Configure the AArch64 Linux GNU CC toolchain.

    Derives all paths from AARCH64_LINUX_TC_ROOT so changes to the toolchain
    installation only require regenerating constants_data.bzl, not this file.
    """
    tc  = AARCH64_LINUX_TC_ROOT
    bin = tc + "/bin"

    gcc_path = bin + "/aarch64-none-linux-gnu-gcc"
    gpp_path = bin + "/aarch64-none-linux-gnu-g++"
    ar_path  = bin + "/aarch64-none-linux-gnu-ar"

    tool_paths_list = [
        tool_path(name = "gcc",     path = gcc_path),
        tool_path(name = "g++",     path = gpp_path),
        tool_path(name = "ar",      path = ar_path),
        tool_path(name = "ld",      path = bin + "/aarch64-none-linux-gnu-ld"),
        tool_path(name = "nm",      path = bin + "/aarch64-none-linux-gnu-nm"),
        tool_path(name = "cpp",     path = bin + "/aarch64-none-linux-gnu-cpp"),
        tool_path(name = "gcov",    path = bin + "/aarch64-none-linux-gnu-gcov"),
        tool_path(name = "objcopy", path = bin + "/aarch64-none-linux-gnu-objcopy"),
        tool_path(name = "objdump", path = bin + "/aarch64-none-linux-gnu-objdump"),
        tool_path(name = "strip",   path = bin + "/aarch64-none-linux-gnu-strip"),
        tool_path(name = "dwp",     path = bin + "/aarch64-none-linux-gnu-dwp"),
    ]

    return create_cc_toolchain_config_info(
        ctx                   = ctx,
        toolchain_identifier  = "aarch64-linux-gnu",
        host_system_name      = "x86_64-linux-gnu",
        target_system_name    = "aarch64-none-linux-gnu",
        target_cpu            = "aarch64",
        target_libc           = "glibc",
        compiler              = "gcc",
        abi_version           = "aarch64",
        abi_libc_version      = "glibc",
        # Discovered from: aarch64-none-linux-gnu-gcc -v -x c /dev/null -fsyntax-only
        cxx_builtin_include_directories = [
            tc + "/lib/gcc/aarch64-none-linux-gnu/12.2.1/include",
            tc + "/lib/gcc/aarch64-none-linux-gnu/12.2.1/include-fixed",
            tc + "/aarch64-none-linux-gnu/include",
            tc + "/aarch64-none-linux-gnu/libc/usr/include",
        ],
        tool_paths = tool_paths_list,
        features   = linux_compiler_features(),
        # action_configs: omitted — create_cc_toolchain_config_info injects
        # legacy GCC-compatible action configs using tool_paths above.
    )


aarch64_linux_cc_toolchain_config = rule(
    implementation = _aarch64_linux_cc_toolchain_config_impl,
    provides = [CcToolchainConfigInfo],
    attrs = {},
)
