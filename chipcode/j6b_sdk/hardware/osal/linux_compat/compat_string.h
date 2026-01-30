#ifndef _LINUX_STRING_H_
#define _LINUX_STRING_H_

typedef uint32_t gfp_t;
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
unsigned long simple_strtoul(const char *cp, char **endp, unsigned int base);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
unsigned long long simple_strtoull(const char *cp, char **endp,
					unsigned int base);

static inline int kstrtoint(const char *s, unsigned int base, int *res)
{
	unsigned long long tmp;
	int result;
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	tmp = strtoull(s, NULL, (int)base);
	result = (int)tmp;
	if (tmp != (unsigned long long)result)
		return -ERANGE;

	*res = result;
	return 0;
}

static inline int kstrtouint(const char *s, unsigned int base, unsigned int *res)
{
	unsigned long long tmp;
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	tmp = strtoull(s, NULL, (int)base);
	if (tmp != (unsigned int)tmp) {
		return -ERANGE;
	}

	*res = (unsigned int)tmp;
	return 0;
}

static inline int kstrtou8(const char *s, unsigned int base, unsigned char *res)
{
	unsigned long tmp;
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	tmp = strtoul(s, NULL, (int)base);
	if (tmp != (unsigned char)tmp) {
		return -ERANGE;
	}

	*res = (unsigned char)tmp;
	return 0;
}

#define kstrtou32 kstrtouint

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int kstrtoull(const char *s, unsigned int base, unsigned long long *res);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int kstrtoll(const char *s, unsigned int base, long long *res);

/* ues QNX string to implemtent later
#define simple_strtoul strtoul
#define simple_strtoull strtoull
#define kstrtoull strtoull
#define kstrtoll strtoll
#define kstrtol strtol
#define kstrtoul strtoul
#define kstrtoul strtoul
*/

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
void __memcpy_fromio(void *to, const volatile void *from, size_t count);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
char *kstrndup(const char *s, size_t max, gfp_t gfp);


#endif
