"""Bazel cc_toolchain_config for QNX SDP 8.0.2 / aarch64le (qcc -Vgcc_ntoaarch64)."""

load("@rules_cc//cc:action_names.bzl", "ACTION_NAMES")
load(
    "@rules_cc//cc:cc_toolchain_config_lib.bzl",
    "action_config",
    "feature",
    "flag_group",
    "flag_set",
    "tool",
    "tool_path",
    "with_feature_set",
)

# ── helpers ──────────────────────────────────────────────────────────────────

_ALL_COMPILE_ACTIONS = [
    ACTION_NAMES.assemble,
    ACTION_NAMES.preprocess_assemble,
    ACTION_NAMES.c_compile,
    ACTION_NAMES.cpp_compile,
    ACTION_NAMES.cpp_header_parsing,
    ACTION_NAMES.cpp_module_compile,
    ACTION_NAMES.cpp_module_codegen,
    ACTION_NAMES.linkstamp_compile,
    ACTION_NAMES.clif_match,
]

_ALL_LINK_ACTIONS = [
    ACTION_NAMES.cpp_link_executable,
    ACTION_NAMES.cpp_link_dynamic_library,
    ACTION_NAMES.cpp_link_nodeps_dynamic_library,
]

# ── rule impl ────────────────────────────────────────────────────────────────

def _impl(ctx):
    qnx_base = ctx.attr.qnx_base
    qnx_host_bin = qnx_base + "/host/linux/x86_64/usr/bin"

    tool_paths = [
        tool_path(name = "gcc", path = qnx_host_bin + "/aarch64-unknown-nto-qnx8.0.0-gcc"),
        tool_path(name = "g++", path = qnx_host_bin + "/aarch64-unknown-nto-qnx8.0.0-g++"),
        tool_path(name = "ar", path = qnx_host_bin + "/aarch64-unknown-nto-qnx8.0.0-ar"),
        tool_path(name = "ld", path = qnx_host_bin + "/aarch64-unknown-nto-qnx8.0.0-ld"),
        tool_path(name = "nm", path = qnx_host_bin + "/aarch64-unknown-nto-qnx8.0.0-nm"),
        tool_path(name = "objcopy", path = qnx_host_bin + "/aarch64-unknown-nto-qnx8.0.0-objcopy"),
        tool_path(name = "objdump", path = qnx_host_bin + "/aarch64-unknown-nto-qnx8.0.0-objdump"),
        tool_path(name = "strip", path = qnx_host_bin + "/aarch64-unknown-nto-qnx8.0.0-strip"),
        tool_path(name = "cpp", path = qnx_host_bin + "/aarch64-unknown-nto-qnx8.0.0-gcc"),
        tool_path(name = "gcov", path = "/usr/bin/gcov"),
    ]

    qnx_target = qnx_base + "/target/qnx"
    sysroot = qnx_target

    # Common compile flags taken from the legacy build logs.
    compile_flags = feature(
        name = "default_compile_flags",
        enabled = True,
        flag_sets = [
            flag_set(
                actions = _ALL_COMPILE_ACTIONS,
                flag_groups = [
                    flag_group(
                        flags = [
                            "--sysroot=" + sysroot,
                            "-DVARIANT_le",
                            "-DBUILDENV_qss",
                            "-DCONFIG_ARCH_HOBOT_SOC_SIGIB=y",
                            "-DIPC_QNX",
                            "-DCONFIG_PREEMPT_RT",
                            "-DENABLE_OSAL_PR_SLOG2",
                            "-Wall",
                            "-g",
                        ],
                    ),
                ],
            ),
            # optimisation for opt mode
            flag_set(
                actions = _ALL_COMPILE_ACTIONS,
                flag_groups = [flag_group(flags = ["-O2"])],
                with_features = [with_feature_set(features = ["opt"])],
            ),
            # debug mode
            flag_set(
                actions = _ALL_COMPILE_ACTIONS,
                flag_groups = [flag_group(flags = ["-O0"])],
                with_features = [with_feature_set(features = ["dbg"])],
            ),
        ],
    )

    # Default include paths.
    default_include_dirs = feature(
        name = "default_include_dirs",
        enabled = True,
        flag_sets = [
            flag_set(
                actions = _ALL_COMPILE_ACTIONS,
                flag_groups = [
                    flag_group(
                        flags = [
                            "-isystem",
                            qnx_target + "/usr/include",
                            "-isystem",
                            qnx_target + "/usr/include/aarch64",
                        ],
                    ),
                ],
            ),
        ],
    )

    # Link flags.
    link_flags = feature(
        name = "default_link_flags",
        enabled = True,
        flag_sets = [
            flag_set(
                actions = _ALL_LINK_ACTIONS,
                flag_groups = [
                    flag_group(
                        flags = [
                            "--sysroot=" + sysroot,
                            "-L" + qnx_target + "/aarch64le/lib",
                            "-L" + qnx_target + "/aarch64le/usr/lib",
                            "-Wl,--rpath-link," + qnx_target + "/aarch64le/lib",
                            "-Wl,--rpath-link," + qnx_target + "/aarch64le/usr/lib",
                            "-Wl,--no-keep-memory",
                        ],
                    ),
                ],
            ),
        ],
    )

    # Shared-library specific link flags.
    shared_flag = feature(
        name = "shared_flag",
        flag_sets = [
            flag_set(
                actions = [
                    ACTION_NAMES.cpp_link_dynamic_library,
                    ACTION_NAMES.cpp_link_nodeps_dynamic_library,
                ],
                flag_groups = [flag_group(flags = ["-shared"])],
            ),
        ],
    )

    # Support for user-specified linkopts.
    user_link_flags = feature(
        name = "user_link_flags",
        enabled = True,
        flag_sets = [
            flag_set(
                actions = _ALL_LINK_ACTIONS,
                flag_groups = [
                    flag_group(
                        flags = ["%{user_link_flags}"],
                        iterate_over = "user_link_flags",
                    ),
                ],
            ),
        ],
    )

    # Sysroot feature (Bazel resolves --sysroot via this).
    sysroot_feature = feature(
        name = "sysroot",
        enabled = True,
        flag_sets = [
            flag_set(
                actions = _ALL_COMPILE_ACTIONS + _ALL_LINK_ACTIONS,
                flag_groups = [
                    flag_group(flags = ["--sysroot=%{sysroot}"]),
                ],
            ),
        ],
    )

    # opt / dbg mode features (referenced by with_feature_set above).
    opt_feature = feature(name = "opt")
    dbg_feature = feature(name = "dbg")

    # supports_dynamic_linker must be present or linkshared = True fails.
    supports_dynamic_linker = feature(name = "supports_dynamic_linker", enabled = True)
    supports_pic = feature(name = "supports_pic", enabled = True)

    features = [
        compile_flags,
        default_include_dirs,
        link_flags,
        shared_flag,
        user_link_flags,
        sysroot_feature,
        opt_feature,
        dbg_feature,
        supports_dynamic_linker,
        supports_pic,
    ]

    return cc_common.create_cc_toolchain_config_info(
        ctx = ctx,
        toolchain_identifier = "qnx-aarch64le",
        host_system_name = "x86_64-linux-gnu",
        target_system_name = "aarch64-unknown-nto-qnx8.0.0",
        target_cpu = "aarch64",
        target_libc = "qnx",
        compiler = "gcc-12.2.0",
        abi_version = "aarch64",
        abi_libc_version = "qnx8",
        tool_paths = tool_paths,
        cxx_builtin_include_directories = [
            qnx_target + "/usr/include",
            qnx_base + "/host/linux/x86_64/usr/lib/gcc/aarch64-unknown-nto-qnx8.0.0/12.2.0/include",
            "/home/bev5kor/mnt/ws/",
        ],
        builtin_sysroot = sysroot,
        features = features,
    )

qnx_cc_toolchain_config = rule(
    implementation = _impl,
    attrs = {
        "qnx_base": attr.string(mandatory = True, doc = "Absolute path to QNX SDP root"),
    },
    provides = [CcToolchainConfigInfo],
)
