/**
 * Horizon Robotics
 *
 *  Copyright (C) 2023 Horizon Robotics Inc.
 *  All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>
#include <regex.h>
#include <libgen.h>
#include <limits.h>
#include <pthread.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <sys/un.h>
#ifdef __linux__
#include <sys/syscall.h>
#endif

#ifdef __QNX__
#include <process.h>
#endif

#ifndef DYNDBG_LOG
#define DYNDBG_LOG
#endif
#define LOG_TAG "liblog"
#include "./include/logging.h"

#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif
#ifdef __linux__
#define gettid() syscall(SYS_gettid)
#endif

static const char log_summary[] =
    "dyndbg is a log helper which it's inspired from kernel dynamic_debug.\n"
    "Support change global log level at runtime, can control log output \n"
    "which specified combine module/file/func/line 4-level.\n"
    "flags: ^[-+=][flmpt_acCPsSFL]+$\n"
    "\tf: func\n"
    "\tF: file\n"
    "\tl: line\n"
    "\tm: module\n"
    "\tp: print on/off\n"
    "\tP: pid\n"
    "\tt: tid\n"
    "\ta: alog\n"
    "\tc: console\n"
    "\tC: ANSI color\n"
    "\ts: timestamp\n"
    "\tS: mono timestamp\n"
    "\tL: level char\n"
    "\tA: set all flags\n";

// definantion of shell cmd
typedef int (*cmd_func)(int fd, const char* cmd, void *data);
struct cmd_metadata {
    const char *name;
    const char *desc;
    cmd_func func;
    void *reserved;
};

#define DEFINE_CMD(name_, desc_)                                    \
    static int cmd_##name_(int fd, const char* cmd, void *data);    \
    static AT_SEC(dyndbg_cmd_metadata)                              \
    struct cmd_metadata cmd_md_##name_ = {                          \
        .name = #name_,                                             \
        .desc = desc_,                                              \
        .func = cmd_##name_,                                        \
    };                                                              \
    static int cmd_##name_(int fd, const char* cmd, void *data)     \

struct dyndbg_log_cxt_state {
    int fd;
    struct dyndbg_log_cxt *lc;
    const char *module_name;
};

extern struct cmd_metadata __start_dyndbg_cmd_metadata;
extern struct cmd_metadata __stop_dyndbg_cmd_metadata;

struct shell_header {
    uint32_t body_size;
    union {
        struct {
            uint8_t mode;
        };
        uint32_t reserved;
    };
};
struct shell_body {
    char *data;
};

#define LOGLEVEL_ALOG_OFFSET (10)

#define NONE   "\x1b""[0m"
#define RED    "\x1b""[0;31m"
#define L_RED  "\x1b""[1;31m"
#define GREEN  "\x1b""[0;32m"
#define YELLOW "\x1b""[1;33m"
#define GRAY   "\x1b""[0;37m"
#define WHITE  "\x1b""[1;37m"

#define INVALID_LVL (-1)
#define SRV_EN_DEFAULT 0
static int dyndbg_log_srv_en = SRV_EN_DEFAULT;
static int g_log_level = INVALID_LVL;
static const char *log_level_default_str = "E";
static struct dyndbg_log_module_entry *g_entry = NULL;
static struct {
    const char *str;
    int level;
    const char *ansi_color;
} level_trans_tbl[] = {
    {"F", LOGLEVEL_FATAL, L_RED},
    {"E", LOGLEVEL_ERROR, RED},
    {"W", LOGLEVEL_WARN, YELLOW},
    {"I", LOGLEVEL_INFO, GREEN},
    {"D", LOGLEVEL_DEBUG, WHITE},
    {"V", LOGLEVEL_VERBOSE, GRAY},
};
#define level_trans_tbl_len sizeof(level_trans_tbl)/sizeof(level_trans_tbl[0])

static int ll_a = LOGLEVEL_FATAL, lg_a = LOGLEVEL_VERBOSE;
static int ll_c = LOGLEVEL_FATAL+LOGLEVEL_ALOG_OFFSET, lg_c = LOGLEVEL_VERBOSE+LOGLEVEL_ALOG_OFFSET;

static int dyndbg_log_level_clamp(int level)
{
    if (ll_c <= level && level <= lg_c) {
        level -= LOGLEVEL_ALOG_OFFSET;
    }
    return level;
}

static const char* dyndbg_log_level2str(int level)
{
    const char* ret = "*";
    level = dyndbg_log_level_clamp(level);
    for (uint32_t i = 0; i < level_trans_tbl_len; i++) {
        if (level == level_trans_tbl[i].level) {
            ret = level_trans_tbl[i].str;
            break;
        }
    }
    return ret;
}

static int dyndbg_log_str2level(const char* str)
{
    int ret = g_log_level;
    for (uint32_t i = 0; i < level_trans_tbl_len; i++) {
        if (toupper((uint8_t)str[0]) == level_trans_tbl[i].str[0]) {
            ret = level_trans_tbl[i].level;
            break;
        }
    }
    return ret;
}

static bool is_valid_log_level(int level)
{
    return (ll_c <= level && level <= lg_c) || (ll_a <= level && level <= lg_a);
}

static int dyndbg_log_level_get_internal(void)
{
    return g_log_level;
}

/**
 * @return: 0(ok), 1(no change), -1(invalid level)
 */
static int dyndbg_log_level_set(int level)
{
    if (!is_valid_log_level(level)) {
        return -1;
    }

    if (dyndbg_log_level_get_internal() == level) {
        return 1;
    }
    g_log_level = level;

    return 0;
}

static int dyndbg_log_get_level_from_env(void)
{
    int ret = INVALID_LVL;
    const char *log_level_str = getenv(LOGLEVEL_ENV);
    uint32_t i = 0;
    for (; (NULL != log_level_str) && i < level_trans_tbl_len; i++) {
        if (log_level_str[0] == level_trans_tbl[i].str[0]) {
            ret = level_trans_tbl[i].level;
            break;
        }
    }
    if (level_trans_tbl_len == i) {  /* not found from tbl */
        int ll = atoi(log_level_str);
        if (is_valid_log_level(ll)) {
            ret = ll;
        } else {
            (void)fprintf(stderr, "INVALID ENV[\"%s\"]=%s\n", LOGLEVEL_ENV, log_level_str);
        }
    }

    return ret;
}

static int dyndbg_log_get_default_level()
{
    int ret;
    ret = dyndbg_log_str2level(log_level_default_str);
    ret += DYNDBG_LOG_SINK_DEFAULT*LOGLEVEL_ALOG_OFFSET;
    return ret;
}

static int dyndbg_log_level_get(void)
{
    if (INVALID_LVL == dyndbg_log_level_get_internal()) {
        /* 1. try get from env */
        int lvl = dyndbg_log_get_level_from_env();
        if (INVALID_LVL == lvl) {
            /* 2. get config default */
            lvl = dyndbg_log_get_default_level();
        }
        (void)dyndbg_log_level_set(lvl);
    }

    return dyndbg_log_level_get_internal();
}

/**
 * @return: 0(==), 1(>), -1(<)
 */
static int dyndbg_log_check_level(int level)
{
    int tmp_lvl = dyndbg_log_level_clamp(dyndbg_log_level_get());
    return (level == tmp_lvl) ? 0 : (level > tmp_lvl ? 1 : -1);
}

/**
 * @return: 0(pass), 1(not pass)
 */
int dyndbg_log_precheck(struct dyndbg_log_cxt *lc)
{
    if ((0u == lc->flags.p) && (1 == dyndbg_log_check_level(lc->flags.level_bit))) {
        return 1;
    }
    return 0;
}

static const char *get_ansi_color_by_level(int level)
{
    level = dyndbg_log_level_clamp(level);
    const char* ret = NONE;
    for (uint32_t i = 0u; i < level_trans_tbl_len; i++) {
        if (level == level_trans_tbl[i].level) {
            ret = level_trans_tbl[i].ansi_color;
            break;
        }
    }
    return ret;
}

static const char* dyndbg_tmp_dir_get(void)
{
    const char* dirname = "/tmp";
    const char *env = getenv("DYNDBG_LOG_TMP_DIR");
    if (env) {
        dirname = env;
    }
    return dirname;
}

static int dyndbg_log_get_id(void)
{
    int id = getpid();
    const char *env = getenv("DYNDBG_LOG_ID");
    if (env) {
        id = atoi(env);
    }
    return id;
}

void dyndbg_log_to_con(int level, struct dyndbg_log_cxt *lc, const char *fmt, ...)
{
    char buf[256];
    size_t size = 0;
    if (1u == lc->flags.color) {
        size += snprintf(buf+size, sizeof(buf)-size, "%s", get_ansi_color_by_level(level));
    }
    if (1u == lc->flags.lvlchar) {
        size += snprintf(buf+size, sizeof(buf)-size, "%s:", dyndbg_log_level2str(level));
    }
    if (1u == lc->flags.m) {
        size += snprintf(buf+size, sizeof(buf)-size, "%s: ", lc->module);
    }
    if ((1u == lc->flags.ts) || (1u == lc->flags.ts_mono)) {  /* time stamp */
        size += snprintf(buf+size, sizeof(buf)-size, "[");
        if (1u == lc->flags.ts) {
            static const char *time_fmt = "%H:%M:%S.";
            struct timeval tv;

            char ts_buf[64];
            size_t ts_size = 0;
            struct tm tm;
            time_t lt;

            (void)time(&lt);
            (void)gettimeofday(&tv, 0);
            (void)localtime_r(&lt, &tm);
            ts_size = strftime(ts_buf, sizeof(ts_buf), time_fmt, &tm);
            (void)snprintf(ts_buf+ts_size, sizeof(ts_buf)-ts_size, "%03ld", tv.tv_usec/1000);
            size += snprintf(buf+size, sizeof(buf)-size, "%s", ts_buf);
        }
        if (1u == lc->flags.ts_mono) {
            struct timespec ts;
            (void)clock_gettime(CLOCK_MONOTONIC, &ts);
            size += snprintf(buf+size, sizeof(buf)-size, "%s%04ld.%03ld", (1u == lc->flags.ts) ? " ":""
                             , ts.tv_sec, ts.tv_nsec/1000000);
        }
        size += snprintf(buf+size, sizeof(buf)-size, "] ");
    }
    if ((1u == lc->flags.pid) || (1u == lc->flags.tid)) {
        size += snprintf(buf+size, sizeof(buf)-size, "[");
        if ((1u == lc->flags.pid)) {
            size += snprintf(buf+size, sizeof(buf)-size, "%d", getpid());
        }
        if (1u == lc->flags.tid) {
            size += snprintf(buf+size, sizeof(buf)-size, "%s%ld", (1u == lc->flags.pid) ? "/":"", gettid());
        }
        size += snprintf(buf+size, sizeof(buf)-size, "]:");
    }
    if (1u == lc->flags.func) {
        size += snprintf(buf+size, sizeof(buf)-size, "%s: ", lc->func);
    }
    if (1u == lc->flags.file) {
        char *tmp = strdup(lc->file);
        size += snprintf(buf+size, sizeof(buf)-size, "%s%s", basename(tmp), (1u == lc->flags.line)?"":" ");
        free(tmp);
    }
    if (1u == lc->flags.line) {
        size += snprintf(buf+size, sizeof(buf)-size, ":%d ", lc->line);
    }

    va_list ap;
    va_start(ap, fmt);
    size_t size2 = vsnprintf(buf+size, sizeof(buf)-size, fmt, ap);
    // Remove duplicate or append char('\n')
    size_t offset = size+size2-1u;
    for (; 0u < offset && offset < sizeof(buf)-2u; --offset) {
        if (buf[offset] != '\n') {
            buf[offset+1u] = '\n'; buf[offset+2u] = '\0';
        } else if (buf[offset-1u] == '\n') {
            buf[offset] = '\0';
            continue;
        }
        break;
    }

    FILE *stream = stdout;
    switch (level) {
    case LOGLEVEL_DEBUG:
    case LOGLEVEL_INFO:
        stream = stdout;
        break;
    case LOGLEVEL_WARN:
    case LOGLEVEL_ERROR:
    case LOGLEVEL_VERBOSE:
    default:
        stream = stderr;
        break;
    }
    (void)fprintf(stream, "%s%s", buf, (1u == lc->flags.color) ? NONE : "");
    va_end(ap);
}

/**
 * @return -1: not match, 0: match
 */
static int log_subcmd_pattern_match(const char* pattern, const char* str)
{
    int ret = -1;
    regex_t regex;
    if (0 == regcomp(&regex, pattern, 0)) {
        ret = regexec(&regex, str, (size_t)0, NULL, 0);
        regfree(&regex);
    }

    return ret;
}

static bool shell_write_to_console_flag = false;
static void shell_write_to_console_enable(bool en)
{
    shell_write_to_console_flag = en;
}

static void shell_write_back(int fd, const char* data, size_t size)
{
    int ret = 0;
    if (!shell_write_to_console_flag) {
        struct shell_header header;
        (void)memset(&header, 0, sizeof(header));
        header.body_size = size;
        ret = write(fd, &header, sizeof(header));
        if (-1 == ret) {
            pr_warn("dyndbg shell hreader write error:%d\n", errno);
        }
    }
    ret = write(fd, data, size);
    if (-1 == ret) {
        pr_warn("dyndbg shell data write error:%d\n", errno);
    }
}

static void shell_printf(int fd, const char *fmt, ...)
{
    char buf[512] = {0};
    va_list ap;
    va_start(ap, fmt);
    size_t size = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    shell_write_back(fd, buf, size);
}

static void log_help(int fd)
{
    shell_write_back(fd, log_summary, sizeof(log_summary));
    shell_printf(
        fd,
        "ENV list:\n"
        "\tLOGLEVEL: initial global log level\n"
        "\tDYNDBG_LOG_SRV: enable/disable dyndbg control service, default(%d)\n"
        "\tDYNDBG_LOG_CTRL: initial ctrl cmd\n"
        "\tDYNDBG_LOG_TMP_DIR: default(\"/tmp/\")\n"
        "\tDYNDBG_LOG_ID: log id, default(current process pid)\n"
        , SRV_EN_DEFAULT);
    shell_printf(
        fd,
        "Examples:\n"
        "\tlog status\n"
        "\tlog level n, clog(%d~%d) alog(%d-%d) (fewidv), default(%d)\n"
        "\tlog list\n"
        "\tlog ctrl module module1 +p\n"
        "\tlog ctrl func func1 +p\n"
        "\tlog ctrl file file1 +p\n"
        "\tlog ctrl file file1 line line1 +p\n"
        "\tlog ctrl file file1 line line1 level 1\n"
        "\tlog ctrl module module1 file file1 level 1\n"
        "\tlog ctrl module module1 file file1 +fFlmpPtacCsS\n"
        "\tlog help/h/?\n"
        , ll_c, lg_c, ll_a, lg_a, dyndbg_log_get_default_level());
}

struct ctrl_pattern {
    char *module;
    char *file;
    char *func;
    char *line;
    char *level;
    char *ops;
};

/**
 * @desc: dynamic debug log ctrl cmd parse
 * command ::= match-spec* flags-spec (follow kernel Command Language Reference)
 * match: match-spec ::= 'func' string | 'file' string | 'module' string | 'format' string | 'line' line-range
 *   line-range ::= lineno | '-'lineno | lineno'-' | lineno'-'lineno
 *   lineno ::= unsigned-int
 * flags: regexp ^[-+=][flmpt_]+$
 * @return 0:OK, -1:fail
 */
static int dyndbg_log_ctrl_parse(char *tokens, struct ctrl_pattern *pat)
{
    int ret = 0;
    char *src = NULL;
    char *saveptr = NULL;

    for (src = tokens;;) {
        char *token1 = NULL, *token2 = NULL;
        token1 = strtok_r(src, " ", &saveptr);
        src = NULL;
        if (NULL == token1)
            break;
        token2 = strtok_r(src, " ", &saveptr);
        if (NULL == token2) {
            pat->ops = token1;
            break;
        }

        if (0 == strcmp(token1, "module")) {
            pat->module = token2;
        } else if (0 == strcmp(token1, "file")) {
            pat->file = token2;
        } else if (0 == strcmp(token1, "func")) {
            pat->func = token2;
        } else if (0 == strcmp(token1, "line")) {
            pat->line = token2;
        } else if (0 == strcmp(token1, "level")) {
            pat->level = token2;
        } else {
            ret = -1;
            break;
        }
    }

    return ret;
}

/**
 * @desc: check line range: line, -line, line-, line1-line2
 * @return -1: not match, 0: match
 */
static int log_subcmd_check_line_range(const char *line_range, int32_t line)
{
    int ret = -1;

    int32_t from = INT_MIN, to = INT_MAX;
    char *p = strchr(line_range, '-');
    if (p) {
        if (p != line_range) {
            from = atoi(line_range);
            if (p[1] != '\0') {
                to = atoi(p+1);
            }
        } else {
            to = atoi(p+1);
        }
    } else {
        from = to = atoi(line_range);
    }

    if (from <= line && line <= to) {
        ret = 0;
    }

    return ret;
}

static char* trim_cstr(char *str)
{
    while (isspace((uint8_t)*str)) str++;

    if (*str == '\0')
        return str;

    // Trim trailing space
    char* end = str + strlen(str) - 1;
    while (end > str && isspace((uint8_t)*end)) end--;

    // Write new null terminator
    *(end+1) = '\0';

    return str;
}

static void log_flags_to_str(struct dyndbg_log_cxt *lc, char *buf, size_t size)
{
    if (0u == (~0xffu & lc->flags.all)) {
        (void)snprintf(buf, size, "=_");
        return;
    }
    (void)snprintf(
        buf, size, "=%s%s%s%s%s%s%s%s%s%s%s%s%s"
        , (1u == lc->flags.p)?"p":"", (1u == lc->flags.func)?"f":"", (1u == lc->flags.line)?"l":""
        , (1u == lc->flags.m)?"m":"" , (1u == lc->flags.tid)?"t":"", (1u == lc->flags.alog_en)?"a":""
        , (1u == lc->flags.con_en)?"c":"" , (1u == lc->flags.color)?"C":"", (1u == lc->flags.pid)?"P":""
        , (1u == lc->flags.ts)?"s":"", (1u == lc->flags.ts_mono)?"S":"", (1u == lc->flags.file)?"F":""
        , (1u == lc->flags.lvlchar)?"L":"");
}

static int log_str_to_flags(struct dyndbg_log_cxt_state *lcs, const char *flags_patch)
{
    if (NULL == flags_patch) {
        return 1;
    }
    struct dyndbg_log_cxt *lc = lcs->lc;
    union dyndbg_log_cxt_flags *flags = &lc->flags;

    int op = -1;
    switch (*flags_patch) {
    case '-': op = 0; break;
    case '+': op = 1; break;
    case '=':
        flags->all &= ((1LU << DYNDBG_LOG_CXT_LEVEL_BITS) - 1u);
        op = 1;
        break;
    default:
        break;
    }
    for (; (-1 != op) && (*(++flags_patch) != '\0');) {
        switch (*flags_patch) {
        case 'p': flags->p = op; break;
        case 'f': flags->func = op; break;
        case 'F': flags->file = op; break;
        case 'l': flags->line = op; break;
        case 'L': flags->lvlchar = op; break;
        case 'm': flags->m = op; break;
        case 't': flags->tid = op; break;
        case 'P': flags->pid = op; break;
        case 'a': flags->alog_en = op; break;
        case 'c': flags->con_en = op; break;
        case 'C': flags->color = op; break;
        case 's': flags->ts = op; break;
        case 'S': flags->ts_mono = op; break;
        case 'A': flags->flag_bits = (0 == op) ? 0u : (1LU << DYNDBG_LOG_CXT_FLAGS_BITS)-1u; break;
        default:
            shell_printf(lcs->fd, "unsupport flag:%c\n", *flags_patch);
            op = -1;
            break;
        }
    }
    return op;
}

static void dyndbg_log_list_module(struct dyndbg_log_cxt_state *lcs)
{
    int fd = lcs->fd;
    struct dyndbg_log_cxt *lc = lcs->lc;
    const char* module_name = lcs->module_name;

    char* fmt_line = trim_cstr(strdup(lc->format));
    char flags_str[40] = {0};
    log_flags_to_str(lc, flags_str, sizeof(flags_str));
    shell_printf(
        fd, "[%s] %s:%d %s %s[%d] \"%s\"\n",
        module_name, lc->file, lc->line, lc->func, flags_str, lc->flags.level_bit, fmt_line);
    free(fmt_line);
}

static int dyndbg_log_list(struct dyndbg_log_cxt_state *lcs, char *subcmd)
{
    int ret = 0;

    shell_printf(lcs->fd, "\n# [module] file:line function flags format\n");
    for (struct dyndbg_log_module_entry *cur_entry = g_entry;
         NULL != cur_entry; cur_entry = cur_entry->next) {
        for (struct dyndbg_log_cxt *lc = cur_entry->start; lc < cur_entry->stop; lc++) {
            lcs->lc = lc;
            lcs->module_name = cur_entry->module_name;
            dyndbg_log_list_module(lcs);
        }
    }

    return ret;
}

static int dyndbg_log_ctrl(struct dyndbg_log_cxt_state *lc_state, char *subcmd)
{
    int ret = 0;

    struct ctrl_pattern pat;
    (void)memset(&pat, 0, sizeof(pat));

    char *tokens = strdup(subcmd);
    if (dyndbg_log_ctrl_parse(tokens, &pat) < 0) {
        shell_printf(lc_state->fd, "invalid ctrl params:%s\n", subcmd);
        ret = -2;
    }

    for (struct dyndbg_log_module_entry *cur_entry = g_entry;
         (0 == ret) && (NULL != cur_entry); cur_entry = cur_entry->next) {
        const char *module_name = cur_entry->module_name;
        if ((NULL != pat.module) && (0 != log_subcmd_pattern_match(pat.module, module_name))) {
            continue;
        }
        lc_state->module_name = module_name;
        for (struct dyndbg_log_cxt *lc = cur_entry->start; lc < cur_entry->stop; lc++) {
            lc_state->lc = lc;
            if ((NULL != pat.file) && (0 != log_subcmd_pattern_match(pat.file, lc->file))) {
                continue;
            }
            if ((NULL != pat.func) && (0 != log_subcmd_pattern_match(pat.func, lc->func))) {
                continue;
            }
            if ((NULL != pat.line) && (0 != log_subcmd_check_line_range(pat.line, lc->line))) {
                continue;
            }
            if (NULL != pat.level) {
                int level = atoi(pat.level);
                if (0 != isalpha((uint8_t)pat.level[0])) {
                    lc->flags.level_bit = dyndbg_log_str2level(pat.level);
                } else if (is_valid_log_level(level)) {
                    lc->flags.level_bit = level;
                } else {
                    shell_printf(lc_state->fd, "invalid level:%s\n", pat.level);
                }
                continue;
            }
            if (NULL == pat.ops) {
                dyndbg_log_list_module(lc_state);
                continue;
            }

            int rc = log_str_to_flags(lc_state, pat.ops);
            if (rc < 0) {
                shell_printf(lc_state->fd, "invalid flag op:%s, ret:%d, subcmd:%s\n", pat.ops, rc, subcmd);
                ret = -1;
                break;
            }
        }
    }
    free(tokens);

    return ret;
}

static int dyndbg_log_level(struct dyndbg_log_cxt_state *lcs, char *subcmd)
{
    char c0 = subcmd[0];
    if (0 == isalnum((uint8_t)c0)) {
        if ('\0' == c0) {
            shell_printf(lcs->fd, "global log level: %d\n", dyndbg_log_level_get());
        }
        return 0;
    }

    int ret = 0;
    int ll = -1;

    if (isdigit((uint8_t)c0)) {
        ll = atoi(subcmd);
    } else {
        ll = dyndbg_log_str2level(subcmd);
    }
    if (is_valid_log_level(ll)) {
        shell_printf(lcs->fd, "set log from %d to %d\n", dyndbg_log_level_get(), ll);
        (void)dyndbg_log_level_set(ll);
    }  else {
        shell_printf(lcs->fd, "set log level(%d) failed out of range(alog:%d~%d,con:%d~%d)\n",
            ll, ll_a, lg_a, ll_c, lg_c);
    }

    return ret;
}

static struct cmd_metadata* dyndbg_cmd_metadata_iter(struct cmd_metadata *p)
{
    struct cmd_metadata *start = &__start_dyndbg_cmd_metadata;
    struct cmd_metadata *stop = &__stop_dyndbg_cmd_metadata;

    struct cmd_metadata *ret = NULL;
    if (NULL == p) {
        ret = start;
    } else if (p+1 < stop) {
        ret = p+1;
    } else {
        ret = NULL;
    }

    return ret;
}

/**
 * feature list:
 * 1. change global log level, e.g.: log level error~debug
 * 2. kernel like dynamic debug control methods, e.g.:
 *      log ctrl func func1 +p
 *      log ctrl file file1 +p
 *      log ctrl module module +p
 * 3. list log context, e.g.: log list
 * 4. dump status, e.g.: log status
 */
DEFINE_CMD(log, "log related operations(change log level, dynamic log ...)")
{
    int ret = 0;
    char *saveptr = NULL;
    char *subcmd = strtok_r(data, " ", &saveptr);
    char *subcmd_payload = saveptr;
    if (!subcmd) {
        log_help(fd);
        return 0;
    }

    struct dyndbg_log_cxt_state lcs = { fd };

    if (0 == strcmp("status", subcmd)) {
        shell_printf(fd, "global log level: %d\n", dyndbg_log_level_get());
    } else if (0 == strcmp("list", subcmd)) {
        ret = dyndbg_log_list(&lcs, subcmd_payload);
    } else if (0 == strcmp("level", subcmd)) {
        ret = dyndbg_log_level(&lcs, subcmd_payload);
    } else if (0 == strcmp("ctrl", subcmd)) {
        ret = dyndbg_log_ctrl(&lcs, subcmd_payload);
    } else if ((0 == strcmp("help", subcmd)) || (0 == strcmp("h", subcmd)) || (0 == strcmp("?", subcmd))) {
        log_help(fd);
    } else {
        shell_printf(fd, "unsupport subcmd:%s\n", subcmd);
        log_help(fd);
    }

    return ret;
}

DEFINE_CMD(dump, "dump info")
{
    shell_printf(fd, "log module info:\n");
    struct dyndbg_log_module_entry *cur_entry = g_entry;
    for (; NULL != cur_entry; cur_entry = cur_entry->next) {
        shell_printf(fd, "\tmodule %s %p -> %p\n", cur_entry->module_name, cur_entry->start, cur_entry->stop);
    }
    shell_printf(fd, "meta data:\n");
    shell_printf(fd, "\t__start_dyndbg_cmd_metadata %p\n", &__start_dyndbg_cmd_metadata);
    shell_printf(fd, "\t__stop_dyndbg_cmd_metadata %p\n", &__stop_dyndbg_cmd_metadata);
    shell_printf(fd, "\tsizeof(struct cmd_metadata): %ld\n", sizeof(struct cmd_metadata));
    shell_printf(fd, "define cmd list:\n");
    for (struct cmd_metadata *p = NULL; NULL != (p = dyndbg_cmd_metadata_iter(p));) {
        shell_printf(fd, "\t%s: %s\n", p->name, p->desc);
    }

    return 0;
}

DEFINE_CMD(help, "show cmd list")
{
    for (struct cmd_metadata *p = NULL; NULL != (p = dyndbg_cmd_metadata_iter(p));) {
        shell_printf(fd, "%s: %s\n", p->name, p->desc);;
    }

    return 0;
}

static int shell_handle_POLLIN(int fd)
{
    struct shell_header header;
    int rc = read(fd, &header, sizeof(struct shell_header));
    if (rc <= 0) {
        return -1;
    }
    struct shell_body body;
    body.data = calloc(header.body_size+1u, 1);

    do {
        int data_len = read(fd, body.data, header.body_size);
        if (data_len <= 0) {
            break;
        }

        char *saveptr = NULL;
        char *cmd_name = strtok_r(body.data, " ", &saveptr);
        char *cmd_payload = saveptr;

        if (NULL == cmd_name) {
            break;
        }

        int found = 0;
        for (struct cmd_metadata *p = NULL; NULL != (p = dyndbg_cmd_metadata_iter(p));) {
            size_t len = min(strlen(p->name), (size_t)data_len);
            if ((len > 0) && (0 == strncmp(p->name, cmd_name, len))) {
                if (header.mode) {
                    shell_printf(fd, "\n");
                }
                (void)p->func(fd, cmd_name, cmd_payload);
                found = 1;
                break;
            }
        }

        if (0 == found) {
            shell_printf(fd, "unsupport cmd:%s\n", cmd_name);
            shell_printf(fd, "type 'h' to get help tips\n", cmd_name);
        }
    } while (0);

    free(body.data);

    shell_write_back(fd, NULL, 0);

    return 0;
}

// poller impl begain
struct poller_s;
struct poller_event_s;
typedef void (*poller_event_callback)(int fd, uint32_t events, struct poller_event_s *evt);

typedef struct poller_event_desc_s {
    int fd;
    int events;
    poller_event_callback cb;
    void *arg;
}poller_event_desc_t;

typedef struct poller_event_s {
    struct poller_s *r;
    poller_event_desc_t desc;
    int buf_size;
    int buf_real_size;
    char buf[0];
}poller_event_t;

typedef struct poller_ops_s {
    poller_event_t* (*create_event)(struct poller_s *poller, poller_event_desc_t desc);
    void (*remove_event)(poller_event_t *ev);
    void (*add_event)(poller_event_t *ev);
    void (*update_event)(poller_event_t *ev, int events);
    void (*poll_loop)(struct poller_s *r);
    void (*on_error)(struct poller_s* r, const char *reason);
}poller_ops_t;

typedef struct poller_s {
    int poller_fd;
    poller_ops_t ops;
    bool quit;
}poller_t;

#define EPOLL_WAIT_EVENTS_MAX 10u
#define EVENT_BUF_SIZE 1024u

static poller_event_t *poller_epoll_create_event(poller_t *r, poller_event_desc_t desc)
{
    poller_event_t *ev = calloc(1, sizeof(poller_event_t)+EVENT_BUF_SIZE);
    if (NULL == ev)
        return NULL;

    ev->desc = desc;
    ev->r = r;
    ev->buf_size = EVENT_BUF_SIZE;

    return ev;
}

static void poller_epoll_on_error(poller_t* r, const char *reason)
{
    pr_err("poll on_error:%s\n", reason);
    r->quit = true;
}

static void poller_epoll_add_event(poller_event_t *ev)
{
    struct epoll_event epollev;
    epollev.events = ev->desc.events;
    epollev.data.ptr = ev;

    if (epoll_ctl(ev->r->poller_fd, EPOLL_CTL_ADD, ev->desc.fd, &epollev) == -1)
        ev->r->ops.on_error(ev->r, "epoll_ctl EPOLL_CTL_ADD");
}

static void poller_epoll_del(poller_event_t *ev)
{
    if (epoll_ctl(ev->r->poller_fd, EPOLL_CTL_DEL, ev->desc.fd, NULL) == -1)
        ev->r->ops.on_error(ev->r, "epoll_ctl EPOLL_CTL_DEL");
    (void)close(ev->desc.fd);
    free(ev);
}

static void poller_epoll_update_event(poller_event_t *ev, int events)
{
    struct epoll_event epollev;

    ev->desc.events = events;

    epollev.events = events;
    epollev.data.ptr = ev;

    if (epoll_ctl(ev->r->poller_fd, EPOLL_CTL_MOD, ev->desc.fd, &epollev) == -1)
        ev->r->ops.on_error(ev->r, "epoll_ctl EPOLL_CTL_MOD");
}

static void poller_epoll_poll_loop(poller_t *r)
{
    struct epoll_event events[EPOLL_WAIT_EVENTS_MAX];

    pr_info("poll loop started\n");
    for (; !r->quit;) {
        int nfds = 0;
        do {
            nfds = epoll_wait(r->poller_fd, events, EPOLL_WAIT_EVENTS_MAX, -1);
        } while (-1 == nfds && EINTR == errno);
        if (nfds == -1) {
            r->ops.on_error(r, "epoll_wait");
        }

        for (int n = 0; n < nfds; ++n) {
            struct epoll_event epollev = events[n];
            poller_event_t *ev = (poller_event_t *)epollev.data.ptr;
            ev->desc.cb(ev->desc.fd, epollev.events, ev);
        }
    }
    pr_info("poll loop exited\n");
}

static poller_ops_t poller_ops_epoll =
{
    .create_event = poller_epoll_create_event,
    .remove_event = poller_epoll_del,
    .add_event = poller_epoll_add_event,
    .update_event = poller_epoll_update_event,
    .poll_loop = poller_epoll_poll_loop,
    .on_error = poller_epoll_on_error,
};

static poller_t* poller_create(void)
{
    poller_t *r = calloc(1, sizeof(poller_t));
    r->ops = poller_ops_epoll;

    return r;
}

static int poller_init(poller_t* r)
{
    int poller_fd = epoll_create1(EPOLL_CLOEXEC);
    if (poller_fd == -1) {
        r->ops.on_error(r, "epoll_create1");
    }
    r->poller_fd = poller_fd;

    return 0;
}

static int poller_deinit(poller_t* r)
{
    (void)close(r->poller_fd);
    r->poller_fd = -1;

    return 0;
}

static void poller_destroy(poller_t** r)
{
    if (*r) {
        free(*r);
    }
    *r = NULL;
}
// poller impl end

static void shell_event_handler(int fd, uint32_t events, poller_event_t *evt)
{
    if (events & EPOLLHUP) {
        pr_info("shell client fd:%d is disconnect\n", evt->desc.fd);
        evt->r->ops.remove_event(evt);
        return;
    }
    if (events & EPOLLIN) {
        (void)shell_handle_POLLIN(evt->desc.fd);
    }
    if (events & EPOLLOUT) {
        int ret = write(evt->desc.fd, evt->buf, evt->buf_real_size);
        if (ret <= 0) {
            pr_err("write fd:%d error or peer close\n", evt->desc.fd);
            evt->r->ops.remove_event(evt);
            return;
        }
        evt->r->ops.update_event(evt, EPOLLIN);
    }
}

static void handle_connect(int fd, uint32_t events, poller_event_t *ev)
{
    struct sockaddr addr = {0};
    socklen_t addrlen = sizeof(addr);
    int cfd = accept(fd, (struct sockaddr *)&addr, &addrlen);
    if (cfd == -1)
        ev->r->ops.on_error(ev->r, "accpet");

    pr_info("shell client fd:%d is connected\n", cfd);

    poller_event_desc_t desc = {cfd, EPOLLIN, shell_event_handler, NULL};
    poller_event_t *new_evt = ev->r->ops.create_event(ev->r, desc);
    if (new_evt) {
        ev->r->ops.add_event(new_evt);
    } else {
        ev->r->ops.on_error(ev->r, "create event");
    }
}

static int unix_socket_create(const char* domain)
{
    (void)unlink(domain);

    int s_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (s_fd < 0) {
        pr_err("unix socket create fail:%d\n", errno);
        return -1;
    }

    struct sockaddr_un server_addr;
    server_addr.sun_family = AF_UNIX;
    (void)snprintf(server_addr.sun_path, sizeof(server_addr.sun_path), "%s", domain);

    /* bind with the local file */
    int rc = bind(s_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (rc < 0) {
        pr_err("bind addr(%s) fail:%d\n", server_addr.sun_path, errno);
    }

    rc = listen(s_fd, SOMAXCONN);
    if (rc < 0) {
        pr_err("listen addr(%s) fail:%d\n", server_addr.sun_path, errno);
    }

    return s_fd;
}

static void dyndbg_env_parse(void)
{
    shell_write_to_console_enable(true);

    const char *dyndbg_help_env = getenv("DYNDBG_LOG_HELP");
    if (dyndbg_help_env && (0 != atoi(dyndbg_help_env))) {
        static int once_flag = 0;
        if (!once_flag) {
            once_flag = 1;
            log_help(STDOUT_FILENO);
        }
    }

    const char *dyndbg_env = getenv("DYNDBG_LOG_CTRL");
    if (NULL != dyndbg_env) {
        char *dyndbgs = strdup(dyndbg_env);
        char *saveptr = NULL;
        char *src = dyndbgs;
        char *item = NULL;
        for (; (item = strtok_r(src, ";", &saveptr)); src = NULL) {
            struct dyndbg_log_cxt_state lcs = { STDOUT_FILENO };
            (void)dyndbg_log_ctrl(&lcs, item);
        }
        free(dyndbgs);
    }

    shell_write_to_console_enable(false);
}

static bool dyndbg_log_check_register_safe_skip(void)
{
    bool ret = false;
    if ((NULL == getenv("DYNDBG_LOG_SRV")) && (NULL == getenv("DYNDBG_LOG_CTRL"))) {
        ret = true;
    }
    return ret;
}

static void dyndbg_log_hook_register_module(struct dyndbg_log_module_entry *entry)
{
    int log_level = dyndbg_log_level_get();
    for (struct dyndbg_log_cxt *lc = entry->start; lc < entry->stop; lc++) {
        lc->flags.con_en = (ll_c <= log_level && log_level <= lg_c);
        lc->flags.alog_en = (ll_a <= log_level && log_level <= lg_a);
        lc->module = entry->module_name;
    }
}

void dyndbg_log_register_module(struct dyndbg_log_module_entry *entry)
{
    if (dyndbg_log_check_register_safe_skip()) {
        return;
    }
    if (NULL == g_entry) {
        g_entry = entry;
    } else {
        entry->next = g_entry;
        g_entry = entry;
    }

    dyndbg_log_hook_register_module(entry);
    dyndbg_env_parse();

    pr_debug("dyndbg register module: %s, [%p,%p]\n", entry->module_name, entry->start, entry->stop);
}

void dyndbg_log_unregister_module(struct dyndbg_log_module_entry *entry)
{
    if (dyndbg_log_check_register_safe_skip()) {
        return;
    }

    pr_debug("dyndbg unregister module: %s\n", entry->module_name);
    if (g_entry == entry) {
        g_entry = g_entry->next;
    } else {
        struct dyndbg_log_module_entry *cur_entry = g_entry;
        for (; NULL != cur_entry; cur_entry = cur_entry->next) {
            if ((NULL != cur_entry->next) && (cur_entry->next == entry)) {
                cur_entry->next = cur_entry->next->next;
                break;
            }
        }
    }
}

static void* dyndbg_log_thread_loop(void* p)
{
    int fd = -1;
    {
        struct sockaddr_un sa_tmp;  // only use for sizeof
        char buf[sizeof(sa_tmp.sun_path)] = { 0 };
        (void)snprintf(buf, sizeof(buf), "%s/dyndbg-log-%d.sock", dyndbg_tmp_dir_get(), dyndbg_log_get_id());
        fd = unix_socket_create(buf);
        pr_debug("start listen: %s\n", buf);
    }
    if (-1 == fd) {
        pr_err("dyndbg init socket failed\n");
        return NULL;
    }

    poller_t *r = poller_create();
    (void)poller_init(r);

    poller_event_desc_t desc = {fd, EPOLLIN, handle_connect, NULL};
    poller_event_t* ev = r->ops.create_event(r, desc);

    r->ops.add_event(ev);
    r->ops.poll_loop(r);

    (void)poller_deinit(r);
    poller_destroy(&r);

    (void)close(fd);

    return NULL;
}

/* to support the tools which not link pthread but using libalog */
#define DEF_WEAK_F(...) __VA_ARGS__ __attribute__((weak));
DEF_WEAK_F(int pthread_create(pthread_t* new_th, const pthread_attr_t* attr, void*(*r)(void *), void*arg))
DEF_WEAK_F(int pthread_join(pthread_t th, void**ret))
DEF_WEAK_F(int pthread_detach(pthread_t th))
DEF_WEAK_F(int pthread_setname_np(pthread_t tj, const char* name))

__attribute__((used, constructor))
int dyndbg_log_init(void)
{
    const char *en_str = getenv("DYNDBG_LOG_SRV");
    if (en_str) {
        dyndbg_log_srv_en = atoi(en_str);
    }

    if (0 != dyndbg_log_srv_en) {
        if (NULL == pthread_create) {
            pr_warn("libpthread not be linked and can not start dyndbg log srv thread\n");
            return 0;
        }
        pthread_t thread_id;
        int ret = pthread_create(&thread_id, NULL, dyndbg_log_thread_loop, NULL);
        if (0 == ret) {
            (void)pthread_setname_np(thread_id, "dyndbg_srv");
            (void)pthread_detach(thread_id);
        } else {
            pr_err("dyndbg log create ctrl thread failed\n");
        }
    }
    return 0;
}

__attribute__((used, destructor))
int dyndbg_log_deinit(void)
{
    return 0;
}

DYNDBG_MODULE_DECLARE(liblog)
