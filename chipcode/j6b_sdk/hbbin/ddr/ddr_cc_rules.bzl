"""
Bazel macros for the DDR component tree.

The kbuild Makefile compiles all DDR sources with:
    -include include/generated/autoconf.h
This ensures CONFIG_SIGIB (and other CONFIG_* macros) are defined before
any header that uses them — even headers that don't explicitly include
autoconf.h.

ddr_cc_library and ddr_cc_binary replicate that behaviour by automatically
adding the -include flag and the ddr_common_headers dependency to every
DDR compilation target that contains C/C++ sources.
"""

load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library")

# Force-include flags that mirror the Makefile's -include and -D DEFINE behaviour.
# $(GENDIR) expands to bazel-out/<config>/bin.
_AUTOCONF_COPTS = [
    "-include",
    "$(GENDIR)/chipcode/j6b_sdk/hbbin/ddr/include/generated/autoconf.h",
    "-include",
    "$(GENDIR)/chipcode/j6b_sdk/hbbin/ddr/include/ddr_build_info.h",
]

_DDR_COMMON_HEADERS = "//chipcode/j6b_sdk/hbbin/ddr/include:ddr_common_headers"

def ddr_cc_library(name, copts = [], deps = [], **kwargs):
    """cc_library wrapper that replicates the kbuild -include autoconf.h flag."""
    merged_deps = deps + ([] if _DDR_COMMON_HEADERS in deps else [_DDR_COMMON_HEADERS])
    cc_library(
        name = name,
        copts = _AUTOCONF_COPTS + copts,
        deps = merged_deps,
        **kwargs
    )

def ddr_cc_binary(name, copts = [], deps = [], **kwargs):
    """cc_binary wrapper that replicates the kbuild -include autoconf.h flag."""
    merged_deps = deps + ([] if _DDR_COMMON_HEADERS in deps else [_DDR_COMMON_HEADERS])
    cc_binary(
        name = name,
        copts = _AUTOCONF_COPTS + copts,
        deps = merged_deps,
        **kwargs
    )
