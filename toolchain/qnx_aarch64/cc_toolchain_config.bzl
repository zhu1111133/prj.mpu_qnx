"""QNX SDP 8.0 / aarch64le toolchain configuration for Bazel."""

load("@bazel_tools//tools/cpp:cc_toolchain_config_lib.bzl",
     "feature",
     "flag_group",
     "flag_set",
     "tool_path",
)
load("@bazel_tools//tools/build_defs/cc:action_names.bzl", "ACTION_NAMES")
load("@qnx_sdp//:defs.bzl", "QNX_SDP", "WORKSPACE_ROOT")

_ALL_COMPILE_ACTIONS = [
    ACTION_NAMES.c_compile,
    ACTION_NAMES.cpp_compile,
    ACTION_NAMES.assemble,
    ACTION_NAMES.preprocess_assemble,
]

_ALL_LINK_ACTIONS = [
    ACTION_NAMES.cpp_link_executable,
    ACTION_NAMES.cpp_link_dynamic_library,
    ACTION_NAMES.cpp_link_nodeps_dynamic_library,
]

def _impl(ctx):
    tool_paths = [
        tool_path(name = "gcc",     path = "wrappers/qcc_wrapper.sh"),
        tool_path(name = "g++",     path = "wrappers/qcc_wrapper.sh"),
        tool_path(name = "cpp",     path = "wrappers/qcc_wrapper.sh"),
        tool_path(name = "ar",      path = "wrappers/ar_wrapper.sh"),
        tool_path(name = "ld",      path = "wrappers/ld_wrapper.sh"),
        tool_path(name = "nm",      path = "wrappers/nm_wrapper.sh"),
        tool_path(name = "objcopy", path = "wrappers/objcopy_wrapper.sh"),
        tool_path(name = "objdump", path = "wrappers/objdump_wrapper.sh"),
        tool_path(name = "strip",   path = "wrappers/strip_wrapper.sh"),
    ]

    default_compile_flags = feature(
        name = "default_compile_flags",
        enabled = True,
        flag_sets = [
            flag_set(
                actions = _ALL_COMPILE_ACTIONS,
                flag_groups = [
                    flag_group(flags = [
                        "-fPIC",
                        "-D__unix__",
                        "-D__unix",
                    ]),
                ],
            ),
        ],
    )

    default_link_flags = feature(
        name = "default_link_flags",
        enabled = True,
        flag_sets = [
            flag_set(
                actions = _ALL_LINK_ACTIONS,
                flag_groups = [
                    flag_group(flags = [
                        "-L" + QNX_SDP + "/target/qnx/aarch64le/lib",
                        "-L" + QNX_SDP + "/target/qnx/aarch64le/usr/lib",
                        "-L" + QNX_SDP + "/target/qnx/usr/lib",
                    ]),
                ],
            ),
        ],
    )

    _DYNAMIC_LINK_ACTIONS = [
        ACTION_NAMES.cpp_link_dynamic_library,
        ACTION_NAMES.cpp_link_nodeps_dynamic_library,
    ]

    shared_flag = feature(
        name = "shared_flag",
        flag_sets = [
            flag_set(
                actions = _DYNAMIC_LINK_ACTIONS,
                flag_groups = [flag_group(flags = ["-shared"])],
            ),
        ],
    )

    supports_dynamic_linker = feature(
        name = "supports_dynamic_linker",
        enabled = True,
    )

    features = [
        default_compile_flags,
        default_link_flags,
        shared_flag,
        supports_dynamic_linker,
    ]

    return cc_common.create_cc_toolchain_config_info(
        ctx = ctx,
        features = features,
        toolchain_identifier = "qnx-aarch64-toolchain",
        host_system_name = "x86_64-linux",
        target_system_name = "aarch64-qnx",
        target_cpu = "aarch64",
        target_libc = "qnx",
        compiler = "qcc",
        abi_version = "aarch64",
        abi_libc_version = "qnx",
        tool_paths = tool_paths,
        cxx_builtin_include_directories = [
            QNX_SDP + "/target/qnx/usr/include",
            QNX_SDP + "/target/qnx/usr/include/devs",
            QNX_SDP + "/target/qnx/usr/include/devs/include_aarch64",
            QNX_SDP + "/target/qnx/usr/include/devs/qnx",
            QNX_SDP + "/target/qnx/usr/include/devs/sys-nto",
            QNX_SDP + "/target/qnx/usr/include/devs/qnx-gen",
            QNX_SDP + "/target/qnx/usr/include/devs/contrib/ck/include",
            QNX_SDP + "/host/linux/x86_64/usr/lib/gcc/aarch64-unknown-nto-qnx8.0.0/12.2.0/include",
            WORKSPACE_ROOT,
        ],
    )

qnx_aarch64_cc_toolchain_config = rule(
    implementation = _impl,
    attrs = {},
    provides = [CcToolchainConfigInfo],
)
