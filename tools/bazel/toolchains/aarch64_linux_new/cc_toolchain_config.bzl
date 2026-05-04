"""AArch64 Linux GNU toolchain configuration for Bazel."""

load("@aarch64_linux_tc//:defs.bzl", "AARCH64_LINUX_TC_ROOT")
load("@bazel_tools//tools/build_defs/cc:action_names.bzl", "ACTION_NAMES")
load(
    "@bazel_tools//tools/cpp:cc_toolchain_config_lib.bzl",
    "feature",
    "flag_group",
    "flag_set",
    "tool_path",
)
load("@rules_cc//cc:defs.bzl", "CcToolchainConfigInfo")
load(
    "@rules_cc//cc/private/toolchain_config:cc_toolchain_config_info.bzl",
    "create_cc_toolchain_config_info",
)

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

def _impl(ctx):
    tc = AARCH64_LINUX_TC_ROOT

    tool_paths_list = [
        tool_path(name = "gcc", path = "wrappers/gcc_wrapper.sh"),
        tool_path(name = "g++", path = "wrappers/gcc_wrapper.sh"),
        tool_path(name = "ar", path = "wrappers/ar_wrapper.sh"),
        tool_path(name = "ld", path = "wrappers/ld_wrapper.sh"),
        tool_path(name = "nm", path = "wrappers/nm_wrapper.sh"),
        tool_path(name = "cpp", path = "wrappers/cpp_wrapper.sh"),
        tool_path(name = "objcopy", path = "wrappers/objcopy_wrapper.sh"),
        tool_path(name = "objdump", path = "wrappers/objdump_wrapper.sh"),
        tool_path(name = "strip", path = "wrappers/strip_wrapper.sh"),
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

    return create_cc_toolchain_config_info(
        ctx = ctx,
        toolchain_identifier = "aarch64-linux-gnu",
        host_system_name = "x86_64-linux-gnu",
        target_system_name = "aarch64-none-linux-gnu",
        target_cpu = "aarch64",
        target_libc = "glibc",
        compiler = "gcc",
        abi_version = "aarch64",
        abi_libc_version = "glibc",
        cxx_builtin_include_directories = [
            tc + "/lib/gcc/aarch64-none-linux-gnu/12.2.1/include",
            tc + "/lib/gcc/aarch64-none-linux-gnu/12.2.1/include-fixed",
            tc + "/aarch64-none-linux-gnu/include",
            tc + "/aarch64-none-linux-gnu/libc/usr/include",
        ],
        tool_paths = tool_paths_list,
        features = features,
    )

aarch64_linux_cc_toolchain_config = rule(
    implementation = _impl,
    attrs = {},
    provides = [CcToolchainConfigInfo],
)
