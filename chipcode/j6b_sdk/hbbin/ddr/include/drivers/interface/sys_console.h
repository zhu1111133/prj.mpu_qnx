/**
 * @file        sys_console.h
 * @brief       header file for system console
 * @details     include console interface layer driver interface
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SYS_CONSOLE_H_
#define SYS_CONSOLE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <interface/sys_ops.h>
#include <interface/sys_spinlock.h>
#include <generated/autoconf.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
enum {
	DDR_LOG_EMERG = 0,
	DDR_LOG_ALERT,
	DDR_LOG_CRIT,
	DDR_LOG_ERR,
	DDR_LOG_WARNING,
	DDR_LOG_NOTICE,
	DDR_LOG_BARE,
	DDR_LOG_INFO,
	DDR_LOG_DEBUG,
	DDR_LOG_MAX
};

// Sample interface
#define i_printf g_ops.printf_func
#if 0
#if defined CONFIG_FVP || defined CONFIG_EDA
#if defined(CONFIG_INIT_R52) && defined(CONFIG_SIGIE)
#undef i_printf
#define i_printf printf
#else
#undef i_printf
#define i_printf printf
#endif /* defined(CONFIG_INIT_R52) && defined(CONFIG_SIGIE) */
#endif
#endif

#define DDR_LOG_LEVEL (DDR_LOG_BARE)

#if defined(CONFIG_EDA)
#define DDR_LOG(level, fmt, ...) {                                                               \
			i_printf(fmt, ##__VA_ARGS__);                                \
	}
#else
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define DDR_LOG(level, fmt, ...) {                                                               \
		if ((level) <= CONFIG_LOGLEVEL) {                                                  \
			i_printf("%s: %s: " fmt "\r", "DDRP", \
				log_level[level], ##__VA_ARGS__);                                \
		}                                                                                \
	}
#endif

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define BARE_LOG(level, fmt, ...)  {                                                             \
		if ((level) <= DDR_LOG_LEVEL) {                                                  \
			i_spinlock_request(&ddr_spinlock_log);                                   \
			i_printf("%s:" fmt, log_level[level], ##__VA_ARGS__);                    \
			i_spinlock_release(&ddr_spinlock_log);                                   \
		}                                                                                \
	}

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
extern const char *log_level[DDR_LOG_MAX];

#endif  // SYS_CONSOLE_H_
