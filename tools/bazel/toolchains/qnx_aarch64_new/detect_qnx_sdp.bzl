"""Repository rule that auto-detects the QNX SDP path from the Conan2 cache."""

def _detect_qnx_sdp_impl(repository_ctx):
    home = repository_ctx.os.environ.get("HOME", "")

    result = repository_ctx.execute(
        ["bash", "-c", "for d in \"$HOME\"/.conan2/p/qnx_*/p/qos*; do [ -d \"$d/host/linux/x86_64/usr/bin\" ] && echo \"$d\" && exit 0; done; exit 1"],
        environment = {"HOME": home},
    )

    if result.return_code != 0:
        fail("Cannot locate QNX SDP in Conan2 cache (~/.conan2/p/qnx_*/p). Run conan install first.")

    qnx_sdp = result.stdout.strip()
    ws_root = str(repository_ctx.workspace_root)

    repository_ctx.file("defs.bzl", content = (
        "\"\"\"Auto-detected QNX SDP paths.\"\"\"\n" +
        "QNX_SDP = \"" + qnx_sdp + "\"\n" +
        "WORKSPACE_ROOT = \"" + ws_root + "\"\n"
    ))
    print("Detected QNX SDP at: " + qnx_sdp)
    print("Set QNX_SDP in defs.bzl for use in toolchain configuration.")

    repository_ctx.file("BUILD.bazel", content = "")

detect_qnx_sdp = repository_rule(
    implementation = _detect_qnx_sdp_impl,
    environ = ["HOME"],
    local = True,
)
