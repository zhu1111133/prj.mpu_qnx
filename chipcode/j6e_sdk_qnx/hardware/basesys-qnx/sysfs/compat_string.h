#ifndef _LINUX_STRING_H_
#define _LINUX_STRING_H_

typedef uint32_t gfp_t;

unsigned long simple_strtoul(const char *cp, char **endp, unsigned int base);

unsigned long long simple_strtoull(const char *cp, char **endp,
					unsigned int base);

static inline int kstrtoint(const char *s, unsigned int base, int *res)
{
	unsigned long long tmp;

	tmp = strtoull(s, NULL, base);
	if (tmp != (unsigned long long)(int)tmp)
		return -ERANGE;

	return (int)tmp;
}

static inline int kstrtouint(const char *s, unsigned int base, int *res)
{
	unsigned long long tmp;

	tmp = strtoull(s, NULL, base);
	if (tmp != (unsigned long long)(int)tmp)
		return -ERANGE;

	return (unsigned int)tmp;
}


int kstrtoull(const char *s, unsigned int base, unsigned long long *res);
int kstrtoll(const char *s, unsigned int base, long long *res);

/* ues QNX string to implemtent later
#define simple_strtoul strtoul
#define simple_strtoull strtoull
#define kstrtoull strtoull
#define kstrtoll strtoll
#define kstrtol strtol
#define kstrtoul strtoul
*/

void __memcpy_fromio(void *to, const volatile void *from, size_t count);
char *kstrndup(const char *s, size_t max, gfp_t gfp);


#endif
