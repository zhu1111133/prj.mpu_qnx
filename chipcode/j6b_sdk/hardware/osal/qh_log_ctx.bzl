"""Macro to generate a QH log context init source for QNX modules."""

def qh_log_ctx_gen(name, context_name):
    """Generates a .c file that provides QH_LOG_DEFAULT_CONTEXT_INIT().

    Each QNX shared library using OSAL debug logging needs this compiled
    in to define the qh_log_user_context_ symbol (hidden visibility).

    Use the generated file in the module's cc_library srcs, e.g.:
        srcs = [..., ":log_ctx_init"]

    Args:
        name: genrule target name (use as label in srcs)
        context_name: the QH_LOG_USER_CONTEXT_NAME string (e.g. "libof")
    """
    native.genrule(
        name = name,
        outs = [name + ".c"],
        cmd = ("printf '#define QH_LOG_USER_CONTEXT_NAME \"%s\"\\n#include \"osal_log_ctx.h\"\\n' > $@" % context_name),
    )
