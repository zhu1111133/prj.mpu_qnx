/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright 2024 Horizon Robotics Co., Ltd
 */
#ifndef _LINUX_COMPAT_BUG_H
#define _LINUX_COMPAT_BUG_H

#include <stdint.h>
#include <stdbool.h>

#ifndef likely
#define likely(x) 	__builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
#endif

#define __WARN_printf printf

#define WARN(condition, format...) ({		\
	bool __ret_warn_on = !!(condition);	\
	if (unlikely(__ret_warn_on))		\
		__WARN_printf(format);		\
	unlikely(__ret_warn_on);		\
})

#define WARN_ON(condition) ({					\
	bool __ret_warn_on = !!(condition);			\
	if (unlikely(__ret_warn_on))				\
		__WARN_printf("assertion failed at %s:%d\n",	\
				__FILE__, __LINE__);		\
	unlikely(__ret_warn_on);				\
})

#define WARN_ON_ONCE(condition) ({			\
	static bool __warned;				\
	bool __ret_warn_once = !!(condition);		\
							\
	if (unlikely(__ret_warn_once && !__warned)) {	\
		__warned = true;			\
		WARN_ON(1);				\
	}						\
	unlikely(__ret_warn_once);			\
})

#define WARN_ONCE(condition, format...)	({	\
	static bool __warned;			\
	bool __ret_warn_once = !!(condition);	\
						\
	if (unlikely(__ret_warn_once))		\
		if (WARN(!__warned, format)) 	\
			__warned = true;		\
	unlikely(__ret_warn_once);		\
})

#define BUG()	printf("\n%s:%d, bug occurs!\n", __FUNCTION__, __LINE__)

#define BUG_ON(condition) do { if (unlikely(condition)) BUG(); } while (0)
#endif /* _LINUX_COMPAT_BUG_H */

