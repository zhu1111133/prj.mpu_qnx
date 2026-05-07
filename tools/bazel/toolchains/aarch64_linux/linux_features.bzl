# tools/bazel/toolchains/aarch64_linux/linux_features.bzl
#
# Compiler feature flags for the AArch64 Linux GNU toolchain
# (aarch64-none-linux-gnu-gcc 12.2.1 from arm-gnu-toolchain-12.2.rel1).

load(
    "@bazel_tools//tools/cpp:cc_toolchain_config_lib.bzl",
    "feature",
    "flag_group",
    "flag_set",
    "tool_path",
)
load("@bazel_tools//tools/build_defs/cc:action_names.bzl", "ACTION_NAMES")

_ALL_COMPILE_ACTIONS = [
    ACTION_NAMES.preprocess_assemble,
    ACTION_NAMES.assemble,
    ACTION_NAMES.c_compile,
    ACTION_NAMES.cpp_compile,
    ACTION_NAMES.cpp_header_parsing,
    ACTION_NAMES.cpp_module_compile,
    ACTION_NAMES.linkstamp_compile,
]

_CPP_COMPILE_ACTIONS = [
    ACTION_NAMES.cpp_compile,
    ACTION_NAMES.cpp_header_parsing,
    ACTION_NAMES.cpp_module_compile,
    ACTION_NAMES.linkstamp_compile,
]

_ALL_LINK_ACTIONS = [
    ACTION_NAMES.cpp_link_executable,
    ACTION_NAMES.cpp_link_dynamic_library,
    ACTION_NAMES.cpp_link_nodeps_dynamic_library,
]

def linux_compiler_features():
    """Return the feature list for the AArch64 Linux GNU toolchain.

    Features whose names match legacy Bazel feature names override the corresponding
    legacy defaults injected by create_cc_toolchain_config_info.
    All remaining legacy features (dependency_file, include_paths, pic,
    supports_dynamic_linker, archiver_flags, etc.) are injected automatically.

    
    Returns:
        List of feature() objects.
    """

    default_compile_flags = feature(
        name = "default_compile_flags",
        enabled = True,
        flag_sets = [
            flag_set(
                actions = _ALL_COMPILE_ACTIONS,
                flag_groups = [
                    flag_group(flags = [
                        "-fPIC",
                        "-fstack-protector",
                        "-Wall",
                        "-fno-omit-frame-pointer",
                        "-fno-canonical-system-headers",
                    ]),
                ],
            ),
        ],
    )

    cxx_standard = feature(
        name = "linux_cxx_standard",
        enabled = True,
        flag_sets = [
            flag_set(
                actions = _CPP_COMPILE_ACTIONS,
                flag_groups = [flag_group(flags = ["-std=c++17"])],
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
                        "-Wl,-z,relro",
                        "-Wl,-z,now",
                        "-pass-exit-codes",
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
        default_compile_flags,
        cxx_standard,
        default_link_flags,
        shared_flag,
        supports_dynamic_linker,
    ]

    return features
