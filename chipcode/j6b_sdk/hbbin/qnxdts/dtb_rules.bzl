"""
hbbin/qnxdts/dtb_rules.bzl — Shared macro for DTS → DTB compilation.

Invoked from //chipcode/j6b_sdk/hbbin/qnxdts:BUILD.bazel
"""

def dtb(name, dts_file):
    """Compile a single DTS file to DTB using clang/cpp + dtc.

    Args:
        name: Target name (also used as stem for the output .dtb file).
        dts_file: Source .dts file path relative to the package.
    """
    native.genrule(
        name = name,
        srcs = [
            dts_file,
            "//chipcode/j6b_sdk/hbbin/qnxdts:qnxdts_includes",
            "//chipcode/j6b_sdk/hbbin/qnxdts:qnxdts_dtsi",
        ],
        outs = [name + ".dtb"],
        cmd = """
            set -e
            DTS_SRC=$(location {dts})
            INC_DIR=$$(dirname $$DTS_SRC)/include
            DTS_CPP_FLAGS="-nostdinc -I$$INC_DIR -undef -D__DTS__ -x assembler-with-cpp"
            DTS_TMP=$(RULEDIR)/{name}.dts.tmp

            if command -v clang > /dev/null 2>&1; then
                clang -E $$DTS_CPP_FLAGS -o $$DTS_TMP $$DTS_SRC
            elif command -v cpp > /dev/null 2>&1; then
                cpp $$DTS_CPP_FLAGS -o $$DTS_TMP $$DTS_SRC
            else
                echo "ERROR: neither clang nor cpp found – install clang or gcc package"
                exit 1
            fi

            dtc -O dtb -o $(location {name}.dtb) -b 0 $$DTS_TMP
            rm -f $$DTS_TMP
        """.format(dts = dts_file, name = name),
    )
