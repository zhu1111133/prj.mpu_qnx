/**
 * @file        assert.h
 * @brief       Provide assert related macro definitions
 * @details     For debugging, include assert macro and static check macro definitions
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef ASSERT_H_
#define ASSERT_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
/**
 * @brief abort the program if expression is false
 * @param file assert file name
 * @param line assert file number
 * @param expression assert expression
 * @return None
 */
void __assert(const char *file, unsigned int line, const char *func, const char *expression);

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define __ASSERT_VOID_CAST (void)

/*assert - abort the program if expression is false*/
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define assert(expr) ((expr) ? __ASSERT_VOID_CAST (0) : __assert(__FILE__, __LINE__, __FUNCTION__, #expr))

/*assert - abort the program and printf msg if expression is false*/
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define assert_msg(expr, msg_fmt, ...) ((expr) ? __ASSERT_VOID_CAST (0) : ({ \
									i_printf("ASSERT: %s:%d:%s:" msg_fmt "\n", __FILE__, __LINE__, __FUNCTION__, ##__VA_ARGS__); \
									while(1) { \
										continue; \
									} \
								 }));


/* static check */
#define static_assert _Static_assert

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

#endif /* ASSERT_H_ */
