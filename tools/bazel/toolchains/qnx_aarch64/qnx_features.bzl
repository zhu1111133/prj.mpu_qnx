# tools/bazel/toolchains/qnx_aarch64/qnx_features.bzl
#
# Compiler feature flags for the QNX 8.0 AArch64 toolchain (ntoaarch64-gcc 12.2.0).

load("@bazel_tools//tools/cpp:cc_toolchain_config_lib.bzl",
     "feature",
     "flag_group",
     "flag_set",
     "tool_path",
)
load("@bazel_tools//tools/build_defs/cc:action_names.bzl", "ACTION_NAMES")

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

def qnx_compiler_features(sysroot):
    """Return the feature list for the QNX 8.0 AArch64 toolchain.

    Args:
        sysroot: Absolute path to the QNX target sysroot
                 ({QNX_SDP_ROOT}/target/qnx).

    Returns:
        List of feature() objects.
    """
    qnx_sysroot = feature(
        name = "qnx_sysroot",
        enabled = True,
        flag_sets = [
            flag_set(
                actions = _ALL_COMPILE_ACTIONS,
                flag_groups = [
                    flag_group(flags = ["--sysroot=" + sysroot]),
                ],
            ),
            flag_set(
                actions = _ALL_LINK_ACTIONS,
                flag_groups = [
                    flag_group(flags = ["--sysroot=" + sysroot]),
                ],
            ),
        ],
    )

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
                        "-L" + sysroot + "/aarch64le/lib",
                        "-L" + sysroot + "/usr/lib",
                    ]),
                ],
            ),
        ],
    )

    shared_flag = feature(
        name = "shared_flag",
        flag_sets = [
            flag_set(
                actions = _ALL_LINK_ACTIONS,
                flag_groups = [flag_group(flags = ["-shared"])],
            ),
        ],
    )

    supports_dynamic_linker = feature(
        name = "supports_dynamic_linker",
        enabled = True,
    )

    features = [
        qnx_sysroot,
        default_compile_flags,
        default_link_flags,
        shared_flag,
        supports_dynamic_linker,
    ]
    
    return features
