"""
Platform transition rules.

Provides rule wrappers that force a target to build with a specific platform
regardless of what the outer --config sets.  Use this for tools that must be
compiled for a fixed platform inside a mixed-platform build (e.g. a Linux
AArch64 packaging utility compiled alongside QNX AArch64 firmware).
"""

# ---------------------------------------------------------------------------
# linux_aarch64 transition
# ---------------------------------------------------------------------------

def _linux_aarch64_transition_impl(settings, attr):
    """Force the target platform to linux_aarch64, regardless of outer config."""
    return {"//command_line_option:platforms": ["//tools/bazel/platforms:linux_aarch64"]}

_linux_aarch64_transition = transition(
    implementation = _linux_aarch64_transition_impl,
    inputs = [],
    outputs = ["//command_line_option:platforms"],
)

def _linux_aarch64_binary_impl(ctx):
    # attr.binary is a list because there is an outgoing transition on the edge.
    bin_info = ctx.attr.binary[0]
    inner_exe = bin_info[DefaultInfo].files_to_run.executable

    # Executable rules must return a file they own. Create a symlink to the
    # inner binary so this rule satisfies Bazel's ownership requirement.
    out = ctx.actions.declare_file(ctx.label.name)
    ctx.actions.symlink(output = out, target_file = inner_exe, is_executable = True)

    return [
        DefaultInfo(
            executable = out,
            files = depset([out]),
            runfiles = bin_info[DefaultInfo].default_runfiles,
        ),
    ]

linux_aarch64_binary = rule(
    doc = """\
Wraps a cc_binary and forces it to always build with the linux_aarch64 platform.

Use this when a top-level build (e.g. --config=qnx_aarch64) needs one specific
binary compiled for Linux AArch64 instead of the outer platform.

Example:
    cc_binary(name = "_fill_img_bin", srcs = ["fill_img.c"])
    linux_aarch64_binary(name = "fill_img", binary = ":_fill_img_bin")
""",
    implementation = _linux_aarch64_binary_impl,
    attrs = {
        "binary": attr.label(
            doc = "The cc_binary target to build for linux_aarch64.",
            cfg = _linux_aarch64_transition,
            executable = True,
            mandatory = True,
        ),
        # Required boilerplate for rules that use Starlark transitions.
        "_allowlist_function_transition": attr.label(
            default = "@bazel_tools//tools/allowlists/function_transition_allowlist",
        ),
    },
    executable = True,
)
