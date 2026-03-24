#include "dynamic_debug.h"
#include <hb_hwctrl_ioctl.h>
#include <osal_debug.h>
#include <osal.h>
#include <debugfs.h>

static pthread_mutex_t dynamic_mutex = PTHREAD_MUTEX_INITIALIZER;
static dyndbg_range_t dyndbg_range_list = { 0 };

static struct { unsigned flag:8; char opt_char; } opt_array[] = {
	{ _DPRINTK_FLAGS_PRINT, 'p' },
	{ _DPRINTK_FLAGS_INCL_MODNAME, 'm' },
	{ _DPRINTK_FLAGS_INCL_FUNCNAME, 'f' },
	{ _DPRINTK_FLAGS_INCL_LINENO, 'l' },
	{ _DPRINTK_FLAGS_INCL_TID, 't' },
	{ _DPRINTK_FLAGS_PRINT_CONSOLE, 'c' },
	{ _DPRINTK_FLAGS_NONE, '_' },
};
/* Fast check for octal digit */
static inline int isodigit(const char c)
{
	return c >= '0' && c <= '7';
}

static int hex_to_bin(unsigned char ch)
{
	unsigned char cu = ch & 0xdf;
	return -1 +
		((ch - '0' +  1) & (unsigned)((ch - '9' - 1) & ('0' - 1 - ch)) >> 8) +
		((cu - 'A' + 11) & (unsigned)((cu - 'F' - 1) & ('A' - 1 - cu)) >> 8);
}

static bool unescape_space(char **src, char **dst)
{
    const char c = **src;

    switch (c) {
    case 'n': **dst = '\n'; break;
    case 'r': **dst = '\r'; break;
    case 't': **dst = '\t'; break;
    case 'v': **dst = '\v'; break;
    case 'f': **dst = '\f'; break;
    default:
        return false;
    }

    (*dst)++;
    (*src)++;
    return true;
}

static bool unescape_octal(char **src, char **dst)
{
    const char *q = *src;
    u8 num;

    if (!isodigit(*q))
        return false;

    /* first octal digit */
    num = (u8)(*q & 7);
    q++;

    /* up to 3 digits total, keep old condition: num < 32 */
    while (num < 32 && isodigit(*q) && (q - *src < 3)) {
        num = (u8)((num << 3) + ((u8)(*q & 7)));
        q++;
    }

    **dst = (char)num;
    (*dst)++;
    *src = (char *)q;
    return true;
}

static bool unescape_hex(char **src, char **dst)
{
    const char *q = *src;
    int hi, lo;
    u8 num;

    if (*q != 'x')
        return false;
    q++;

    hi = hex_to_bin((unsigned char)*q);
    if (hi < 0)
        return false;
    q++;

    lo = hex_to_bin((unsigned char)*q);
    num = (u8)hi;
    if (lo >= 0) {
        num = (u8)((num << 4) | (u8)lo);
        q++;
    }

    **dst = (char)num;
    (*dst)++;
    *src = (char *)q;
    return true;
}

static bool unescape_special(char **src, char **dst)
{
	char *p = *dst, *q = *src;

	switch (*q) {
	case '\"':
		*p = '\"';
		break;
	case '\\':
		*p = '\\';
		break;
	case 'a':
		*p = '\a';
		break;
	case 'e':
		*p = '\e';
		break;
	default:
		return false;
	}
	*dst += 1;
	*src += 1;
	return true;
}

int string_unescape(char *src, char *dst, size_t size, unsigned int flags)
{
	char *out = dst;

	while (*src && --size) {
		if (src[0] == '\\' && src[1] != '\0' && size > 1) {
			src++;
			size--;

			if (flags & UNESCAPE_SPACE &&
					unescape_space(&src, &out))
				continue;

			if (flags & UNESCAPE_OCTAL &&
					unescape_octal(&src, &out))
				continue;

			if (flags & UNESCAPE_HEX &&
					unescape_hex(&src, &out))
				continue;

			if (flags & UNESCAPE_SPECIAL &&
					unescape_special(&src, &out))
				continue;

			*out++ = '\\';
		}
		*out++ = *src++;
	}
	*out = '\0';

	return out - dst;
}

static inline int string_unescape_inplace(char *buf, unsigned int flags)
{
	if (!buf)
		return 0;
	/* must pass a valid size, otherwise it never runs */
	return string_unescape(buf, buf, strlen(buf) + 1, flags);
}

bool match_wildcard(const char *pattern, const char *str)
{
	const char *s = str;
	const char *p = pattern;
	bool star = false;

	while (*s) {
		switch (*p) {
		case '?':
			s++;
			p++;
			break;
		case '*':
			star = true;
			str = s;
			if (!*++p)
				return true;
			pattern = p;
			break;
		default:
			if (*s == *p) {
				s++;
				p++;
			} else {
				if (!star)
					return false;
				str++;
				s = str;
				p = pattern;
			}
			break;
		}
	}

	if (*p == '*')
		++p;
	return !*p;
}

static int check_set(const char **dest, char *src, char *name)
{
	int rc = 0;

	if (*dest) {
		rc = -EINVAL;
		osal_pr_err("match-spec:%s val:%s overridden by %s\n",
			   name, *dest, src);
	}
	*dest = src;
	return rc;
}

static char *ltrim(char *s)
{
	char *p = s;

	if (s == NULL)
		return NULL;

	while (*p && isspace((unsigned char)*p)) {
		p++;
	}

	if (p != s) {
		memmove(s, p, strlen(p) + 1);
	}

	return s;
}

int dynamic_debug_register_range(dyndbg_range_t * entry)
{
	dyndbg_range_t *p = &dyndbg_range_list;

	if (!entry->start || !entry->stop || entry->stop <= entry->start)
		return -EINVAL;

	pthread_mutex_lock(&dynamic_mutex);

	for (dyndbg_range_t *r = dyndbg_range_list.next; r; r = r->next) {
		if (r->start == entry->start && r->stop == entry->stop) {
			pthread_mutex_unlock(&dynamic_mutex);
			return 0;
		}
	}

	entry->next = NULL;

	while (p->next != NULL)
		p = p->next;
	p->next = entry;

	pthread_mutex_unlock(&dynamic_mutex);
	return 0;
}

void dynamic_debug_unregister_range(dyndbg_range_t * entry)
{
	pthread_mutex_lock(&dynamic_mutex);

	dyndbg_range_t **pp = &dyndbg_range_list.next;

	while (*pp != NULL) {
		dyndbg_range_t *cur = *pp;
		if (cur == entry) {
			*pp = cur->next;
			cur->next = NULL;
			break;
		}
		pp = &cur->next;
	}

	pthread_mutex_unlock(&dynamic_mutex);
}

static int ddebug_tokenize(char *buf, char *words[], int maxwords)
{
	int nwords = 0;

	while (*buf) {
		char *end;

		buf = ltrim(buf);

		if (!*buf)
			break;	/* oh, it was trailing whitespace */
		if (*buf == '#')
			break;	/* token starts comment, skip rest of line */

		if (*buf == '"' || *buf == '\'') {
			int quote = *buf++;
			for (end = buf; *end && *end != quote; end++)
				;
			if (!*end) {
				osal_pr_err("unclosed quote: %s\n", buf);
				return -EINVAL;	/* unclosed quote */
			}
		} else {
			for (end = buf; *end && !isspace(*end); end++)
				;
			if (end == buf) {
				osal_pr_err("parse err after word:%d=%s\n", nwords,
					   nwords ? words[nwords - 1] : "<none>");
				return -EINVAL;
			}
		}

		/* `buf' is start of word, `end' is one past its end */
		if (nwords == maxwords) {
			osal_pr_err("too many words, legal max <=%d\n", maxwords);
			return -EINVAL;	/* ran out of words[] before bytes */
		}
		if (*end)
			*end++ = '\0';	/* terminate the word */
		words[nwords++] = buf;
		buf = end;
	}

	return nwords;
}

static int ddebug_parse_flags(const char *str, struct flag_settings *modifiers)
{
	int op, i;

	switch (*str) {
	case '+':
	case '-':
	case '=':
		op = *str++;
		break;
	default:
		osal_pr_err("bad flag-op %c, at start of %s\n", *str, str);
		return -EINVAL;
	}
	for (; *str ; ++str) {
		for (i = ARRAY_SIZE(opt_array) - 1; i >= 0; i--) {
			if (*str == opt_array[i].opt_char) {
				modifiers->flags |= opt_array[i].flag;
				break;
			}
		}
		if (i < 0) {
			osal_pr_err("unknown flag '%c'\n", *str);
			return -EINVAL;
		}
	}

	/* calculate final flags, mask based upon op */
	switch (op) {
	case '=':
		/* modifiers->flags already set */
		modifiers->mask = 0;
		break;
	case '+':
		modifiers->mask = ~0U;
		break;
	case '-':
		modifiers->mask = ~modifiers->flags;
		modifiers->flags = 0;
		break;
	}

	return 0;
}
static inline int parse_lineno(const char *str, unsigned int *val)
{
	if (*str == '\0') {
		*val = 0;
		return 0;
	}

	if (kstrtouint(str, 10, val) < 0) {
		osal_pr_err("bad line-number: %s\n", str);
		return -EINVAL;
	}

	return 0;
}

static int parse_linerange(struct ddebug_query *query, char *first)
{
    char *dash;
    char *begin = first;
    char *end = NULL;

    /* same: disallow using line spec twice */
    if ((query->first_lineno != 0) || (query->last_lineno != 0)) {
        osal_pr_err("match-spec: line used 2x\n");
        return -EINVAL;
    }

    /* same: split "a-b" into "a\0b" */
    dash = strchr(begin, '-');
    if (dash != NULL) {
        *dash = '\0';
        end = dash + 1;
    }

    /* same: parse first part */
    if (parse_lineno(begin, &query->first_lineno) < 0)
        return -EINVAL;

    if (end == NULL) {
        /* same: single number => last = first */
        query->last_lineno = query->first_lineno;
        return 0;
    }

    /* same: parse second part */
    if (parse_lineno(end, &query->last_lineno) < 0)
        return -EINVAL;

    /* same: "a-" => last==0 => UINT_MAX */
    if (query->last_lineno == 0)
        query->last_lineno = UINT_MAX;

    /* same: validate ordering */
    if (query->last_lineno < query->first_lineno) {
        osal_pr_err("last-line:%d < 1st-line:%d\n",
                    query->last_lineno,
                    query->first_lineno);
        return -EINVAL;
    }

    return 0;
}

static int ddebug_parse_query(char *words[], int nwords,
			struct ddebug_query *query)
{
	unsigned int i;
	int rc = 0;
	char *fline;
	/* check we have an even number of words */
	if (nwords % 2 != 0) {
		osal_pr_err("expecting pairs of match-spec <value>\n");
		return -EINVAL;
	}

	for (i = 0; i < nwords; i += 2) {
		char *keyword = words[i];
		char *arg = words[i+1];

		if (!strcmp(keyword, "func")) {
			rc = check_set(&query->function, arg, "func");
		} else if (!strcmp(keyword, "file")) {
			if (check_set(&query->filename, arg, "file"))
				return -EINVAL;
			/* tail :$info is function or line-range */
			fline = strchr(query->filename, ':');
			if (!fline)
				continue;
			*fline++ = '\0';
			if (isalpha(*fline) || *fline == '*' || *fline == '?') {
				/* take as function name */
				if (check_set(&query->function, fline, "func"))
					return -EINVAL;
			} else {
				if (parse_linerange(query, fline))
					return -EINVAL;
			}
		} else if (!strcmp(keyword, "line")) {
			if (parse_linerange(query, arg))
				return -EINVAL;
		} else if (!strcmp(keyword, "format")) {
			string_unescape_inplace(arg, UNESCAPE_SPACE |
								UNESCAPE_OCTAL |
								UNESCAPE_SPECIAL);
			if (check_set(&query->format, arg, "format"))
				return -EINVAL;
		}
		else {
			osal_pr_err("unknown keyword \"%s\"\n", keyword);
			return -EINVAL;
		}
		if (rc)
			return rc;
	}

	return 0;
}

static const char * file_get_name(const char *path)
{
	char *p;

	if (path == NULL) {
		osal_pr_err("path is NULL");
		return NULL;
	}

	p = strrchr(path, '/');

	if (p == NULL)
		return path;

	return p+1;
}

static int ddebug_change(const struct ddebug_query *query,
			 struct flag_settings *modifiers)
{
	int match = 0;
	pthread_mutex_lock(&dynamic_mutex);

	for (dyndbg_range_t *r = dyndbg_range_list.next; r; r = r->next) {
		for (_ddebug_t *ptr = r->start; ptr < r->stop; ptr++) {
			if (query->function != NULL && !match_wildcard(query->function, ptr->function))
				continue;
			if (query->filename != NULL
				&& !match_wildcard(query->filename, file_get_name(ptr->filename))
				&& !match_wildcard(query->filename, ptr->filename)
				&& !match_wildcard(file_get_name(query->filename), ptr->filename)
				&& !match_wildcard(file_get_name(query->filename), file_get_name(ptr->filename)))
				continue;
			if (query->format != NULL && !strstr(ptr->format, query->format))
				continue;
			if (query->first_lineno > 0 && query->first_lineno > ptr->lineno)
				continue;
			if (query->last_lineno > 0 && query->last_lineno < ptr->lineno)
				continue;

			ptr->flags = (ptr->flags & modifiers->mask) | modifiers->flags;
			match++;
		}
	}

	pthread_mutex_unlock(&dynamic_mutex);

	return match;
}

static int ddebug_exec_query(char *query_string)
{
	_flag_settings_t flag_setting;
	_ddebug_query_t query;
	int words_num, ret, nfound;
#define MAXWORDS 9
	char *words[MAXWORDS];

	memset(words, 0, sizeof(words));
	memset(&flag_setting, 0, sizeof(flag_setting));
	memset(&query, 0, sizeof(query));

	words_num = ddebug_tokenize(query_string, words, MAXWORDS);

	if (words_num < 2) {
		osal_pr_err("words_num is invalid:[%d] for query:[%s]\n", words_num, query_string);
		return -EINVAL;
	}

	ret = ddebug_parse_flags(words[words_num-1], &flag_setting);
	if (ret) {
		osal_pr_err("[%s]:parse flags error,flags:[%s]",__FUNCTION__,words[words_num-1]);
		return ret;
	}

	ret = ddebug_parse_query(words, words_num-1, &query);
	if (ret) {
		osal_pr_err("[%s]:parse quert error,ret:[%d]",__FUNCTION__,ret);
		return ret;
	}

	nfound = ddebug_change(&query, &flag_setting);

	return nfound;
}
static int ddebug_exec_queries(char *query)
{
	char *split;
	int i, errs = 0, exitcode = 0, rc, nfound = 0;

	for (i = 0; query; query = split) {
		split = strpbrk(query, ";\n");
		if (split)
			*split++ = '\0';

		query = ltrim(query);
		if (!query || !*query || *query == '#')
			continue;

		rc = ddebug_exec_query(query);
		if (rc < 0) {
			errs++;
			exitcode = rc;
		} else {
			nfound += rc;
		}
		i++;
	}

	if (exitcode)
		return exitcode;
	return nfound;
}

static ssize_t dynamic_debug_store(struct file *filp, const char *buf, size_t len, loff_t *ppos)
{
	char query_buf[QUERY_BUF_MAX];
	size_t copy;
	int ret;

	if(!len)
		return 0;

	if(len >= QUERY_BUF_MAX) {
		osal_pr_warn("query buf max size is %d",QUERY_BUF_MAX);
		return -E2BIG;
	}

	memset(query_buf, 0, sizeof(query_buf));

	copy = (len < QUERY_BUF_MAX-1) ? len : (QUERY_BUF_MAX-1);
	memcpy(query_buf, buf ,copy);
	query_buf[copy] = '\0';

	if (copy > 0 && query_buf[copy-1] == '\n') {
		query_buf[copy-1] = '\0';
		copy--;
	}

	osal_pr_debug("[%s]:query buf: [%s]", __FUNCTION__, query_buf);

	ret = ddebug_exec_queries(query_buf);
	if (ret < 0) {
		osal_pr_err("ddebug_exec_queries failed, ret=%d, query=%s\n", ret, query_buf);
		return ret;
	}

	*ppos += copy;

	return copy;
}

static int32_t dynamic_debug_open(struct inode *inodep, struct file *filp)
{
	filp->private_data = inodep->i_private;

	return 0;
}

static int build_dyndbg_dump(char **out_buf, size_t *out_len)
{
	const size_t init_cap = 4096;
	size_t cap = init_cap;
	size_t used = 0;
	int written = 0;
	char *buf = malloc(cap);

	if (!buf)
		return -ENOMEM;

	buf[0] = '\0';

	pthread_mutex_lock(&dynamic_mutex);

	written = snprintf(buf + used, cap - used, "# filename:lineno [function] [flags]\n");
	if (written < 0) {
			free(buf);
			pthread_mutex_unlock(&dynamic_mutex);
			return -EIO;
		}
	used += (size_t)written;

	for (dyndbg_range_t *r = dyndbg_range_list.next; r; r = r->next) {
		for (_ddebug_t *ptr = r->start; ptr < r->stop; ptr++) {
			const char *fn  = ptr->filename  ? ptr->filename  : "<null>";
			const char *fun = ptr->function  ? ptr->function  : "<null>";

			int need_i = snprintf(NULL, 0,
								"%s:%u [%s] [0x%x]\n", fn, (unsigned)ptr->lineno, fun, (unsigned)ptr->flags);
			if (need_i < 0) {
				free(buf);
				pthread_mutex_unlock(&dynamic_mutex);
				return -EIO;
			}

			size_t need = (size_t)need_i;

			if (used + need + 1 > cap) {
				size_t new_cap = cap;
				while (used + need + 1 > new_cap) {
					new_cap *= 2;
					if (new_cap < cap) {
						free(buf);
						pthread_mutex_unlock(&dynamic_mutex);
						return -EOVERFLOW;
					}
				}
				char *tmp = realloc(buf, new_cap);
				if (!tmp) {
					free(buf);
					pthread_mutex_unlock(&dynamic_mutex);
					return -ENOMEM;
				}
				buf = tmp;
				cap = new_cap;
			}

			written = snprintf(buf + used, cap - used,
								"%s:%u [%s] [0x%x]\n", fn, (unsigned)ptr->lineno, fun, (unsigned)ptr->flags);
			if (written < 0) {
				free(buf);
				pthread_mutex_unlock(&dynamic_mutex);
				return -EIO;
			}
			used += (size_t)written;
		}
	}
	pthread_mutex_unlock(&dynamic_mutex);

	*out_buf = buf;
	*out_len = used;
	return 0;
}

ssize_t dynamic_debug_read(struct file *file, char *ubuf, size_t len, loff_t *ppos)
{
	char *kbuf = NULL;
	size_t total = 0;
	int rc;

	if (!ubuf || !ppos)
		return -EINVAL;

	if (len == 0)
		return 0;

	rc = build_dyndbg_dump(&kbuf, &total);
	if (rc < 0)
		return rc;

	if ((size_t)*ppos >= total) {
		free(kbuf);
		return 0;
	}

	size_t remain = total - (size_t)*ppos;
	size_t to_copy = (remain > len) ? len : remain;

	if (copy_to_user(ubuf, kbuf + (size_t)*ppos, to_copy)) {
		free(kbuf);
		return -EFAULT;
	}

	*ppos += (loff_t)to_copy;
	free(kbuf);
	return (ssize_t)to_copy;
}

static const struct file_operations dynamic_debug = {
	.owner		= THIS_MODULE,
	.open		= dynamic_debug_open,
	.read		= dynamic_debug_read,
	.write		= dynamic_debug_store,
};

__attribute__((constructor))
int dynamic_debug_enable(void)
{
	struct dentry *dentry_pointer;
	char dir_name[16] = "dynamic_debug";
	char dynamic_debug_name[256];
	struct dentry *dynamic_debugfs = NULL;
	char path[128];

	_cmdname(path);

	snprintf(dynamic_debug_name, sizeof(dynamic_debug_name), "%s/%s_%d",dir_name, file_get_name(path), getpid());

	dynamic_debugfs = debugfs_create_dir(dynamic_debug_name, NULL);
	if (IS_ERR_OR_NULL((const void*)dynamic_debugfs)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__,path);
		return -EFAULT;
	}

	dentry_pointer = debugfs_create_file("control", S_IFREG | S_IRUGO,
			dynamic_debugfs, NULL, &dynamic_debug);
	if (IS_ERR_OR_NULL((const void*)dentry_pointer)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__, "dynamic_debug");
		debugfs_remove_recursive(dynamic_debugfs);
		dynamic_debugfs = NULL;
		return -EFAULT;
	}

	return 0;
}
