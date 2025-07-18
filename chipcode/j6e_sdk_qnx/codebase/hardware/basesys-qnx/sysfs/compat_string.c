#include "osal.h"
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7.01
void __memcpy_fromio(void *to, const volatile void __iomem *from, size_t count)
{
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	while (count != 0U && !IS_ALIGNED((unsigned long)from, 8)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		*(u8 *)to = __raw_readb(from);
		from++;
		to++;
		count--;
	}

	while (count >= 8U) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		*(u64 *)to = __raw_readq(from);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		from += 8;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		to += 8;
		count -= 8U;
	}

	while (count) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		*(u8 *)to = __raw_readb(from);
		from++;
		to++;
		count--;
	}
}

#if 0
int vscnprintf(char *buf, size_t size, const char *fmt, va_list args)
{
	int i;

	if (unlikely(size == 0U))
		return 0;

	i = vsnprintf(buf, size, fmt, args);

	if (likely(i < (int)size))
		return i;

	return (int32_t)(size - 1u);
}

int scnprintf(char *buf, size_t size, const char *fmt, ...)
{
	va_list args;
	int i;

	va_start(args, fmt);
	i = vscnprintf(buf, size, fmt, args);
	va_end(args);

	return i;
}
#endif

#define KSTRTOX_OVERFLOW  (1U << 31)

static uint decode_digit(int ch)
{
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],  ## violation reason SYSSW_V_10.1_02
	if (isxdigit(ch) == 0)
		return 256;

	ch = tolower(ch);

	return (uint)ch <= (uint)'9' ? (uint)ch - (uint)'0' : (uint)ch - (uint)'a' + 0xaU;
}

static const char *_parse_integer_fixup_radix(const char *s, uint *basep)
{
	/* Look for a 0x prefix */
	if (s[0] == '0') {
		int ch = tolower(s[1]);

		if (ch == (int)'x') {
			*basep = 16;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
			s += 2;
		} else if (*basep == 0U) {
			/* Only select octal if we don't have a base */
			*basep = 8;
		}else{
			osal_pr_err("[%s] block sysfs exit\n", __func__);
		}
	}

	/* Use decimal by default */
	if (*basep == 0U)
		*basep = 10;

	return s;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
unsigned long simple_strtoul(const char *cp, char **endp, unsigned int base)
{
	ulong result = 0;
	uint value;

	cp = _parse_integer_fixup_radix(cp, &base);

	while (value = decode_digit((int)*cp), value < base) {
		result = result * base + value;
		cp++;
	}

	if (endp != NULL)
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		*endp = (char *)cp;

	return result;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
unsigned long long simple_strtoull(const char *cp, char **endp,
					unsigned int base)
{
	unsigned long long result = 0;
	uint value;

	cp = _parse_integer_fixup_radix(cp, &base);

	while (value = decode_digit((int)*cp), value < base) {
		result = result * base + value;
		cp++;
	}

	if (endp != NULL)
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		*endp = (char *) cp;

	return result;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
long simple_strtol(const char *cp, char **endp, unsigned int base)
{
	if (*cp == '-')
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		return -(long)simple_strtoul(cp + 1, endp, base);

	return (long)simple_strtoul(cp, endp, base);
}

static unsigned int _parse_integer_limit(const char *s, unsigned int base, unsigned long long *p,
				  size_t max_chars)
{
	unsigned long long res;
	unsigned int rv;

	res = 0;
	rv = 0;
	while (max_chars--) {
		unsigned int c = (unsigned int)*s;
		unsigned int lc = c | 0x20U; /* don't tolower() this line */
		unsigned int val;

		if ((unsigned int)'0' <= c && c <= (unsigned int)'9')
			val = c - (unsigned int)'0';
		else if ((unsigned int)'a' <= lc && lc <= (unsigned int)'f')
			val = lc - (unsigned int)'a' + 10U;
		else
			break;

		if (val >= base)
			break;
		/*
		 * Check for overflow only if we are within range of
		 * it in the max base we support (16)
		 */
		if (unlikely(res & (~0ull << 60))) {
			if (res > div_u64(ULLONG_MAX - val, base))
				rv |= KSTRTOX_OVERFLOW;
		}
		res = res * base + val;
		rv++;
		s++;
	}
	*p = res;
	return rv;
}


static unsigned int _parse_integer(const char *s, unsigned int base, unsigned long long *p)
{
	return _parse_integer_limit(s, base, p, INT_MAX);
}

static int _kstrtoull(const char *s, unsigned int base, unsigned long long *res)
{
	unsigned long long _res;
	unsigned int rv;

	s = _parse_integer_fixup_radix(s, &base);
	rv = _parse_integer(s, base, &_res);
	if (rv & KSTRTOX_OVERFLOW)
		return -ERANGE;
	if (rv == 0U)
		return -EINVAL;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	s += rv;
	if (*s == '\n')
		s++;
	if (*s)
		return -EINVAL;
	*res = _res;
	return 0;
}

int kstrtoull(const char *s, unsigned int base, unsigned long long *res)
{
	if (s[0] == '+')
		s++;
	return _kstrtoull(s, base, res);
}

int kstrtoll(const char *s, unsigned int base, long long *res)
{
	unsigned long long tmp;
	int rv;

	if (s[0] == '-') {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
		rv = _kstrtoull(s + 1, base, &tmp);
		if (rv < 0)
			return rv;
		if (-(long long)tmp > 0)
			return -ERANGE;
		*res = -(long long)tmp;
	} else {
		rv = kstrtoull(s, base, &tmp);
		if (rv < 0)
			return rv;
		if ((long long)tmp < 0)
			return -ERANGE;
		*res = (long long)tmp;
	}
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
char *kstrndup(const char *s, size_t max, gfp_t gfp)
{
	size_t len;
	char *buf;

	if (s == NULL)
		return NULL;

	len = strnlen(s, max);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = osal_kmalloc(len+1U, gfp);
	if (buf != NULL && 0UL != len) {
		memcpy(buf, s, len);
		buf[len] = '\0';
	}
	return buf;
}
