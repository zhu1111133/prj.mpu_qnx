#if !defined(__SBUF_DEV_OS_H__)
#define __SBUF_DEV_OS_H__
#ifdef __linux__

#elif defined(__QNX__)
#include "qnx_cdev.h"
#endif

int sbuf_alloc_share_memory_os(struct sbuf_mgr *p_sbuf_mgr);
#endif
