# tools/bazel/toolchains/qnx_aarch64/qnx_features.bzl
#
# Compiler feature flags for the QNX 8.0 AArch64 toolchain (ntoaarch64-gcc 12.2.0).

load("@bazel_tools//tools/cpp:cc_toolchain_config_lib.bzl",
     "feature", "flag_group", "flag_set")

_COMPILE_ACTIONS = [
    "preprocess-assemble",
    "assemble",
    "c-compile",
    "cpp-compile",
    "cpp-header-parsing",
    "cpp-module-compile",
    "linkstamp-compile",
]

_LINK_ACTIONS = [
    "c++-link-executable",
    "c++-link-dynamic-library",
    "c++-link-nodeps-dynamic-library",
]


def qnx_compiler_features(sysroot):
    """Return the feature list for the QNX 8.0 AArch64 toolchain.

    Args:
        sysroot: Absolute path to the QNX target sysroot
                 ({QNX_SDP_ROOT}/target/qnx).

    Returns:
        List of feature() objects.
    """
    return [
        # ── Sysroot: explicit --sysroot avoids reliance on QNX_TARGET env var ─
        # The QNX GCC was configured with --with-sysroot=/opt/qnx800_ga/...,
        # which doesn't match the Conan package path. We override it here.
        feature(
            name = "qnx_sysroot",
            enabled = True,
            flag_sets = [
                flag_set(
                    actions = _COMPILE_ACTIONS,
                    flag_groups = [
                        flag_group(flags = ["--sysroot=" + sysroot]),
                    ],
                ),
                flag_set(
                    actions = _LINK_ACTIONS,
                    flag_groups = [
                        flag_group(flags = ["--sysroot=" + sysroot]),
                    ],
                ),
            ],
        ),

        # ── Default safety / hardening flags ──────────────────────────────────
        feature(
            name = "qnx_default_flags",
            enabled = True,
            flag_sets = [
                flag_set(
                    actions = _COMPILE_ACTIONS,
                    flag_groups = [
                        flag_group(flags = [
                            # Carry over the global CCFLAGS from the native build
                            # (chipcode/j6b_sdk/out/.config: CCFLAGS=-DCONFIG_ARCH_HOBOT_SOC_SIGIB=y).
                            # Required by platform-specific code paths in the chipcode tree.
                            "-DCONFIG_ARCH_HOBOT_SOC_SIGIB=y",
                            # Keep frame pointers for readable stack traces on QNX.
                            "-fno-omit-frame-pointer",
                            # Required by Bazel's include-scanning: prevents the compiler
                            # from canonicalising system header paths in dependency files,
                            # which would break Bazel's sandboxed header tracking.
                            "-fno-canonical-system-headers",
                        ]),
                    ],
                ),
                flag_set(
                    actions = _LINK_ACTIONS,
                    flag_groups = [
                        flag_group(flags = [
                            "-Wl,-z,relro",
                            "-Wl,-z,now",
                            "-pass-exit-codes",
                        ]),
                    ],
                ),
            ],
        ),
    ]
