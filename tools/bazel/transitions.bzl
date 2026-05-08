"""
Platform transition rules.

Provides rule wrappers that force a target to build with a specific platform
regardless of what the outer --config sets.  Use this for tools that must be
compiled for a fixed platform inside a mixed-platform build (e.g. a Linux
AArch64 packaging utility compiled alongside QNX AArch64 firmware).

Rules:
  exec_binary         — always builds for the exec (host) platform; use for
                        host-side build tools like fill_img / pkgtool.
  linux_aarch64_binary — always builds for linux_aarch64; use when a specific
                        AArch64 Linux binary is needed inside a QNX build.
"""

# ---------------------------------------------------------------------------
# Shared helper — create a symlink with a rule-owned name so the executable
# rule satisfies Bazel's "executable must be created by its own rule" check.
# ---------------------------------------------------------------------------
def _wrap_executable(ctx, inner_default_info):
    inner_exe = inner_default_info.files_to_run.executable
    out = ctx.actions.declare_file(ctx.label.name)
    ctx.actions.symlink(output = out, target_file = inner_exe, is_executable = True)
    return out, inner_default_info.default_runfiles

# ---------------------------------------------------------------------------
# exec_binary — builds for the exec (host) platform.
# ---------------------------------------------------------------------------

def _exec_binary_impl(ctx):
    out, runfiles = _wrap_executable(ctx, ctx.attr.binary[DefaultInfo])
    return [DefaultInfo(
        executable = out,
        files = depset([out]),
        runfiles = runfiles,
    )]

exec_binary = rule(
    doc = """\
Wraps a cc_binary and forces it to always build for the exec (host) platform,
regardless of the outer --config.  Use this for host-side build tools (e.g.
pkgtool / fill_img) that must run on the developer's machine.

Example:
    cc_binary(name = "_fill_img_bin", srcs = ["fill_img.c"])
    exec_binary(name = "pkgtool", binary = ":_fill_img_bin")
""",
    implementation = _exec_binary_impl,
    attrs = {
        "binary": attr.label(
            doc = "The cc_binary to build for the exec platform.",
            cfg = "exec",
            executable = True,
            mandatory = True,
        ),
    },
    executable = True,
)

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
    out, runfiles = _wrap_executable(ctx, ctx.attr.binary[0][DefaultInfo])
    return [DefaultInfo(
        executable = out,
        files = depset([out]),
        runfiles = runfiles,
    )]

linux_aarch64_binary = rule(
    doc = """\
Wraps a cc_binary and forces it to always build with the linux_aarch64 platform.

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
