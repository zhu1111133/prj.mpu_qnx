/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __ALIGN_H__
#define __ALIGN_H__


#define roundup(x, y) (					\
{							\
	const __typeof__(y) __y = y;			\
	(((x) + (__y - 1)) / __y) * __y;		\
}							\
)

#define rounddown(x, y) (				\
{							\
	__typeof__(x) __x = (x);				\
	__x - (__x % (y));				\
}							\
)

#endif /* __ALIGN_H__*/
