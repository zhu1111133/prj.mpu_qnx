#ifndef DRIVERS_HOBOT_BOARDINFO_H_
#define DRIVERS_HOBOT_BOARDINFO_H_

#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

#ifndef IP_NAME
#define IP_NAME "BOARDINFO"
#endif

#ifndef pr_err
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_err(fmt, ...)	(void)osal_pr_err("[E|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_warn
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_warn(fmt, ...)	(void)osal_pr_warn("[W|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_dbg
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_dbg(fmt, ...)	(void)osal_pr_debug("[D|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_info
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_info(fmt, ...)	(void)osal_pr_info("[I|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif

/* debug marco */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define DEBUG(format, ...)							\
	osal_pr_err("%s, %s, %d. " format "\n", __FILE__, __func__, __LINE__,	\
		##__VA_ARGS__)

#endif