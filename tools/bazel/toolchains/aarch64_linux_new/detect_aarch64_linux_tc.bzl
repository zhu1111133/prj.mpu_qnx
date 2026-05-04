"""Repository rule that auto-detects the AArch64 Linux GNU toolchain path."""

def _detect_aarch64_linux_tc_impl(repository_ctx):
    ws_root = str(repository_ctx.workspace_root)

    # Look for the arm-gnu-toolchain directory under the workspace.
    result = repository_ctx.execute(
        ["bash", "-c", """
for d in "$WS_ROOT"/chipcode/j6b_sdk/out/host/toolchain/arm-gnu-toolchain-*-x86_64-aarch64-none-linux-gnu; do
    [ -d "$d/bin" ] && echo "$d" && exit 0
done
exit 1
"""],
        environment = {"WS_ROOT": ws_root},
    )

    if result.return_code != 0:
        fail(
            "Cannot locate AArch64 Linux GNU toolchain under " +
            ws_root + "/chipcode/j6b_sdk/out/host/toolchain/. " +
            "Ensure the toolchain is extracted first.",
        )

    tc_root = result.stdout.strip()

    repository_ctx.file("defs.bzl", content = (
        "\"\"\"Auto-detected AArch64 Linux GNU toolchain paths.\"\"\"\n" +
        "AARCH64_LINUX_TC_ROOT = \"" + tc_root + "\"\n" +
        "WORKSPACE_ROOT = \"" + ws_root + "\"\n"
    ))
    print("Detected AArch64 Linux GNU toolchain at: " + tc_root)
    print("Set AARCH64_LINUX_TC_ROOT in defs.bzl for use in toolchain configuration.")

    repository_ctx.file("BUILD.bazel", content = "")

detect_aarch64_linux_tc = repository_rule(
    implementation = _detect_aarch64_linux_tc_impl,
    local = True,
)
