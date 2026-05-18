"""Module extension for auto-detecting QNX SDP."""

load(":detect_qnx_sdp.bzl", "detect_qnx_sdp")

def _qnx_sdp_detect_impl(module_ctx):
    detect_qnx_sdp(name = "qnx_sdp")

qnx_sdp_detect = module_extension(
    implementation = _qnx_sdp_detect_impl,
)
