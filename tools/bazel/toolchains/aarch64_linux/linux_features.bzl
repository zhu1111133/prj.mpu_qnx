# tools/bazel/toolchains/aarch64_linux/linux_features.bzl
#
# Compiler feature flags for the AArch64 Linux GNU toolchain
# (aarch64-none-linux-gnu-gcc 12.2.1 from arm-gnu-toolchain-12.2.rel1).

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

# C++-only actions — used to apply -std=c++17 without affecting C targets.
_CPP_COMPILE_ACTIONS = [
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


def linux_compiler_features():
    """Return the feature list for the AArch64 Linux GNU toolchain.

    Features whose names match legacy Bazel feature names ('dbg', 'opt',
    'unfiltered_compile_flags', 'coverage') override the corresponding
    legacy defaults injected by create_cc_toolchain_config_info.
    All remaining legacy features (dependency_file, include_paths, pic,
    supports_dynamic_linker, archiver_flags, etc.) are injected automatically.

    Returns:
        List of feature() objects.
    """
    return [
        # ── Always-on: base compile / link hardening flags ────────────────────
        # -fstack-protector: explicit because arm-gnu-toolchain was NOT compiled
        # with --enable-default-ssp (unlike ntoaarch64-gcc which fires it by default).
        feature(
            name = "linux_default_flags",
            enabled = True,
            flag_sets = [
                flag_set(
                    actions = _COMPILE_ACTIONS,
                    flag_groups = [
                        flag_group(flags = [
                            "-fstack-protector",
                            "-Wall",
                            "-fno-omit-frame-pointer",
                            # Required by Bazel's include-scanning: prevents path
                            # canonicalisation in .d files which breaks sandboxed
                            # header tracking.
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

        # ── C++ standard: C++17 for all C++ compile actions ───────────────────
        # Matches the standard used by VRTE and the Bosch adapter packages.
        # Applied only to C++ actions to avoid invalid -std= on C targets.
        feature(
            name = "linux_cxx_standard",
            enabled = True,
            flag_sets = [
                flag_set(
                    actions = _CPP_COMPILE_ACTIONS,
                    flag_groups = [flag_group(flags = ["-std=c++17"])],
                ),
            ],
        ),

        # ── Build-mode flags — activated by --compilation_mode=dbg / opt ──────
        feature(
            name = "dbg",
            flag_sets = [
                flag_set(
                    actions = _COMPILE_ACTIONS,
                    flag_groups = [flag_group(flags = ["-g"])],
                ),
            ],
        ),
        feature(
            name = "opt",
            flag_sets = [
                flag_set(
                    actions = _COMPILE_ACTIONS,
                    flag_groups = [
                        flag_group(flags = [
                            "-O2",
                            "-g0",
                            "-DNDEBUG",
                            # Dead-code stripping: requires --gc-sections at link time.
                            "-ffunction-sections",
                            "-fdata-sections",
                        ]),
                    ],
                ),
            ],
        ),

        # ── Unfiltered flags: applied after normal feature expansion ──────────
        # Overrides the legacy 'unfiltered_compile_flags' feature.
        # Redacts build-time macros to produce reproducible output.
        feature(
            name = "unfiltered_compile_flags",
            enabled = True,
            flag_sets = [
                flag_set(
                    actions = _COMPILE_ACTIONS,
                    flag_groups = [
                        flag_group(flags = [
                            "-Wno-builtin-macro-redefined",
                            "-D__DATE__=\"redacted\"",
                            "-D__TIMESTAMP__=\"redacted\"",
                            "-D__TIME__=\"redacted\"",
                        ]),
                    ],
                ),
            ],
        ),

        # ── Coverage: activated by --collect_code_coverage ────────────────────
        feature(
            name = "coverage",
            flag_sets = [
                flag_set(
                    actions = _COMPILE_ACTIONS,
                    flag_groups = [flag_group(flags = ["--coverage"])],
                ),
                flag_set(
                    actions = _LINK_ACTIONS,
                    flag_groups = [flag_group(flags = ["--coverage"])],
                ),
            ],
        ),
    ]
