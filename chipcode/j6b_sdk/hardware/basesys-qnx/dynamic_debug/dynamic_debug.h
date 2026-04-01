#ifndef DYNAMIC_DEBUG_H
#define DYNAMIC_DEBUG_H


#include <dlfcn.h>
#include <stdint.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <errno.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <stdlib.h>

#define _DPRINTK_FLAGS_NONE	0
#define _DPRINTK_FLAGS_PRINT	(1<<0) /* printk() a message using the format */
#define _DPRINTK_FLAGS_INCL_MODNAME	(1<<1)
#define _DPRINTK_FLAGS_INCL_FUNCNAME	(1<<2)
#define _DPRINTK_FLAGS_INCL_LINENO	(1<<3)
#define _DPRINTK_FLAGS_INCL_TID		(1<<4)
#define _DPRINTK_FLAGS_PRINT_CONSOLE	(1<<5)

#define UNESCAPE_SPACE		BIT(0)
#define UNESCAPE_OCTAL		BIT(1)
#define UNESCAPE_HEX		BIT(2)
#define UNESCAPE_SPECIAL	BIT(3)
#define UNESCAPE_ANY		\
	(UNESCAPE_SPACE | UNESCAPE_OCTAL | UNESCAPE_HEX | UNESCAPE_SPECIAL)

#define PREFIX_SIZE 64
#define QUERY_BUF_MAX 4096

typedef struct _ddebug {
	const char *function;
	const char *filename;
	const char *format;
	unsigned int lineno:18;
	unsigned int flags:8;
} _ddebug_t;

typedef struct ddebug_query {
	const char *filename;
	const char *function;
	const char *format;
	const char *class_string;
	unsigned int first_lineno, last_lineno;
}_ddebug_query_t;

typedef struct dyndbg_range {
	_ddebug_t *start;
	_ddebug_t *stop;
	struct dyndbg_range *next;
} dyndbg_range_t;

#define DYNDBG_SECTION  "dyndbg"

extern _ddebug_t __start_dyndbg[] __attribute__((weak));
extern _ddebug_t __stop_dyndbg[]  __attribute__((weak));

typedef struct flag_settings {
	unsigned int flags;
	unsigned int mask;
}_flag_settings_t;


#define QNX_PP_CAT2(a,b) a##b
#define QNX_PP_CAT(a,b)  QNX_PP_CAT2(a,b)

#define qnx_pr_debug(fmt, ...) \
    QNX_DBG_IMPL(fmt, __COUNTER__, ##__VA_ARGS__)

static inline char *dynamic_add_info(const struct _ddebug *desc, char *buf)
{
	int pos_after_tid;
	int pos = 0;

	memset(buf, 0, PREFIX_SIZE);

	if (desc->flags & _DPRINTK_FLAGS_INCL_TID)
		pos += snprintf(buf + pos, PREFIX_SIZE -  pos, "[%d] ", getpid());
	pos_after_tid = pos;
	if (desc->flags & _DPRINTK_FLAGS_INCL_FUNCNAME)
		pos += snprintf(buf + pos, PREFIX_SIZE -  pos, "%s:", desc->function);
	if (desc->flags & _DPRINTK_FLAGS_INCL_LINENO)
		pos += snprintf(buf + pos, PREFIX_SIZE -  pos, "%d:", desc->lineno);
	if (pos - pos_after_tid)
		pos += snprintf(buf + pos, PREFIX_SIZE -  pos, " ");
	if (pos >= PREFIX_SIZE)
		buf[PREFIX_SIZE - 1] = '\0';

	return buf;
}

#define QNX_DBG_IMPL(fmt, _id, ...)                                        \
    ({                                                                     \
        char __buf[PREFIX_SIZE];                                           \
        static _ddebug_t QNX_PP_CAT(_qnx_dbg_, _id)                        \
        __attribute__((section(DYNDBG_SECTION), aligned(8), used)) = {     \
            .function = __func__,                                          \
            .filename = __FILE__,                                          \
            .lineno   = __LINE__,                                          \
            .format   = (fmt),                                             \
            .flags    = 0,                                                 \
        };                                                                 \
        const char *__pfx = dynamic_add_info(&QNX_PP_CAT(_qnx_dbg_, _id),   \
                                             __buf);                      \
        if (QNX_PP_CAT(_qnx_dbg_, _id).flags & _DPRINTK_FLAGS_PRINT)       \
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,               \
                  "%s" fmt, __pfx, ##__VA_ARGS__);                         \
        if (QNX_PP_CAT(_qnx_dbg_, _id).flags & _DPRINTK_FLAGS_PRINT_CONSOLE)\
            printf("%s" fmt, __pfx, ##__VA_ARGS__);                        \
        0;                                                                 \
    })


int dynamic_debug_enable(void);
int dynamic_debug_register_range(dyndbg_range_t * entry);
void dynamic_debug_unregister_range(dyndbg_range_t * entry);


#endif