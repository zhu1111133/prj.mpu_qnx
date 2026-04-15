# tools/bazel/toolchains/qnx_aarch64/qnx_cc_toolchain_config.bzl
#
# CC toolchain configuration for QNX 8.0 AArch64 (ntoaarch64-gcc 12.2.0).
# Toolchain binary source: Conan package qnx_build_tools_arm (QNX SDP 8.0.2).

load("@bazel_tools//tools/cpp:cc_toolchain_config_lib.bzl", "tool_path")
load("@rules_cc//cc:defs.bzl", "CcToolchainConfigInfo")
load(
    "@rules_cc//cc/private/toolchain_config:cc_toolchain_config_info.bzl",
    "create_cc_toolchain_config_info",  # rules_cc 0.2.17
)
load("//tools/bazel/toolchains/qnx_aarch64:qnx_features.bzl",
     "qnx_compiler_features")
load("//tools/bazel:constants_data.bzl",
     "QNX_SDP_ROOT")


def _qnx_cc_toolchain_config_impl(ctx):
    """Configure the QNX AArch64 CC toolchain.
    """
    sdp_root       = QNX_SDP_ROOT
    host_bin       = sdp_root + "/host/linux/x86_64/usr/bin"
    host_lib       = sdp_root + "/host/linux/x86_64/usr/lib"
    target_sysroot = sdp_root + "/target/qnx"

    gcc_path = host_bin + "/ntoaarch64-gcc"
    gpp_path = host_bin + "/ntoaarch64-g++"
    ar_path  = host_bin + "/ntoaarch64-ar"

    tool_paths_list = [
        tool_path(name = "gcc",     path = gcc_path),
        tool_path(name = "g++",     path = gpp_path),
        tool_path(name = "ar",      path = ar_path),
        tool_path(name = "ld",      path = host_bin + "/ntoaarch64-ld"),
        tool_path(name = "nm",      path = host_bin + "/ntoaarch64-nm"),
        tool_path(name = "cpp",     path = host_bin + "/ntoaarch64-cpp"),
        tool_path(name = "gcov",    path = host_bin + "/ntoaarch64-gcov"),
        tool_path(name = "objcopy", path = host_bin + "/ntoaarch64-objcopy"),
        tool_path(name = "objdump", path = host_bin + "/ntoaarch64-objdump"),
        tool_path(name = "strip",   path = host_bin + "/ntoaarch64-strip"),
        tool_path(name = "dwp",     path = "/bin/false"),  # no dwp for QNX
    ]

    return create_cc_toolchain_config_info(
        ctx                   = ctx,
        toolchain_identifier  = "qnx-aarch64",
        host_system_name      = "x86_64-linux-gnu",
        target_system_name    = "aarch64-unknown-nto-qnx8.0.0",
        target_cpu            = "aarch64",
        target_libc           = "qnx",
        compiler              = "ntoaarch64-gcc",
        abi_version           = "aarch64",
        abi_libc_version      = "qnx8.0.0",
        # Discovered from: ntoaarch64-gcc -v -x c /dev/null -fsyntax-only
        cxx_builtin_include_directories = [
            host_lib + "/gcc/aarch64-unknown-nto-qnx8.0.0/12.2.0/include",
            target_sysroot + "/usr/include",
        ],
        tool_paths     = tool_paths_list,
        features       = qnx_compiler_features(sysroot = target_sysroot),
        # action_configs: omitted — create_cc_toolchain_config_info injects
        # legacy GCC-compatible action configs using tool_paths above.
    )


qnx_cc_toolchain_config = rule(
    implementation = _qnx_cc_toolchain_config_impl,
    provides = [CcToolchainConfigInfo],
    attrs = {},
)
