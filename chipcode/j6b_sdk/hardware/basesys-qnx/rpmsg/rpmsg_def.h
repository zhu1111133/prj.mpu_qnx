

#ifndef _LINUX_COMPAT_RPMSG_DEF_H
#define _LINUX_COMPAT_RPMSG_DEF_H
#include <osal_debug.h>

#ifdef RPROC_DEBUG
#define rproc_dbg(fmt, ...)	printf("rproc:%s(%d): "fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define rproc_dbg(fmt, ...)	do {} while(0)
#endif

#define rproc_err(fmt, ...)	printf("rproc ERR:%s(%d): "fmt, __func__, __LINE__, ##__VA_ARGS__)

#endif // _LINUX_COMPAT_RPMSG_DEF_H