#ifndef BOOTLOADER_LOG_H
#define BOOTLOADER_LOG_H

#ifdef __QNX__
//coverity[misra_c_2012_directive_4_10_violation:SUPPRESS], ## violation reason SYSSW_V_4.10_01
#include "osal.h"
#endif

#define BOOTLOADER_LOG_PROC "bootloader_log"
struct log_mem_buf {
	char *start; 	/* the start of the buffer */
	char *end; 		/* the end of the buffer (start + length) */
	uint64_t paddr; /* from dts */
	uint64_t size; 	/* from dts */
	char *vaddr; 	/* vmap indicates the virtual address of the mapping */
};

extern const struct proc_ops log_proc_ops;
#endif