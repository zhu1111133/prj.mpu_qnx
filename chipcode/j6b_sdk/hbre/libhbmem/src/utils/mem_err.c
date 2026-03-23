//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "hb_mem_err.h"

struct error_entry {
	int32_t num;
	const char * tag;
	const char * str;
};

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ERR_TAG(tag) HB_MEM_ERR_##tag, #tag
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define EERR_TAG(tag) HB_MEM_ERR(tag), #tag

/**
 * Purpose: A string that describes the error code, similar to strerror
 * Value: see below
 * Range: see below
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct error_entry error_entries[] = {
	{ERR_TAG(UNKNOWN), "Unknown error"},
	{ERR_TAG(INVALID_PARAMS), "Invalid parameters"},
	{ERR_TAG(INVALID_FD), "Invalid file descriptor"},
	{ERR_TAG(INVALID_VADDR), "Invalid virtual address"},
	{ERR_TAG(INSUFFICIENT_MEM), "Insufficient memory"},
	{ERR_TAG(TOO_MANY_FD), "Too many opened fd"},
	{ERR_TAG(TIMEOUT), "Timeout to wait operation finishing"},
	{ERR_TAG(MODULE_NOT_FOUND), "Memory module is not opened"},
	{ERR_TAG(MODULE_OPEN_FAIL), "Fail to open memory module"},
	{ERR_TAG(QUEUE_NOT_FOUND), "Buffer queue is not created"},
	{ERR_TAG(QUEUE_DESTROYED), "Buffer queue is destroyed"},
	{ERR_TAG(QUEUE_WRONG_SLOT), "Buffer queue slot is wrong"},
	{ERR_TAG(QUEUE_NO_AVAILABLE_SLOT), "No availabel buffer queue slot"},
	{ERR_TAG(QUEUE_ALREADY_EXIST), "Buffer queue has been created"},
	{ERR_TAG(POOL_NOT_FOUND), "Memory pool is not created"},
	{ERR_TAG(POOL_DESTROYED), "Memory pool is destroyed"},
	{ERR_TAG(POOL_BUSY), "Memory pool is busy"},
	{ERR_TAG(WAIT_SHARE_FAILURE), "Fail to wait share client count."},
#if !HAVE_STRERROR_R /* PRQA S 3332 */
	{EERR_TAG(E2BIG), "Argument list too long"},
	{EERR_TAG(EACCES), "Permission denied"},
	{EERR_TAG(EAGAIN), "Resource temporarily unavailable"},
	{EERR_TAG(EBADF), "Bad file descriptor"},
	{EERR_TAG(EBUSY), "Device or resource busy"},
	{EERR_TAG(ECHILD), "No child processes"},
	{EERR_TAG(EDEADLK), "Resource deadlock avoided"},
	{EERR_TAG(EDOM), "Numerical argument out of domain"},
	{EERR_TAG(EEXIST), "File exists"},
	{EERR_TAG(EFAULT), "Bad address"},
	{EERR_TAG(EFBIG), "File too large"},
	{EERR_TAG(EILSEQ), "Illegal byte sequence"},
	{EERR_TAG(EINTR), "Interrupted system call"},
	{EERR_TAG(EINVAL), "Invalid argument"},
	{EERR_TAG(EIO), "I/O error"},
	{EERR_TAG(EISDIR), "Is a directory"},
	{EERR_TAG(EMFILE), "Too many open files"},
	{EERR_TAG(EMLINK), "Too many links"},
	{EERR_TAG(ENAMETOOLONG), "File name too long"},
	{EERR_TAG(ENFILE), "Too many open files in system"},
	{EERR_TAG(ENODEV), "No such device"},
	{EERR_TAG(ENOENT), "No such file or directory"},
	{EERR_TAG(ENOEXEC), "Exec format error"},
	{EERR_TAG(ENOLCK), "No locks available"},
	{EERR_TAG(ENOMEM), "Cannot allocate memory"},
	{EERR_TAG(ENOSPC), "No space left on device"},
	{EERR_TAG(ENOSYS), "Function not implemented"},
	{EERR_TAG(ENOTDIR), "Not a directory"},
	{EERR_TAG(ENOTEMPTY), "Directory not empty"},
	{EERR_TAG(ENOTTY), "Inappropriate I/O control operation"},
	{EERR_TAG(ENXIO), "No such device or address"},
	{EERR_TAG(EPERM), "Operation not permitted"},
	{EERR_TAG(EPIPE), "Broken pipe"},
	{EERR_TAG(ERANGE), "Result too large"},
	{EERR_TAG(EROFS), "Read-only file system"},
	{EERR_TAG(ESPIPE), "Illegal seek"},
	{EERR_TAG(ESRCH), "No such process"},
	{EERR_TAG(EXDEV), "Cross-device link"},
#endif
};

static size_t hb_mem_strlcpy(char *dst, const char *src, size_t size)
{
	size_t len = 0;

	while ((len++ < size) && ((*src) != '\0')) {
		*dst++ = *src++;
	}
	if (len <= size) {
		*dst = (char)0;
	}

	return len + strlen(src) - 1U;
}

int32_t hb_mem_strerror(int32_t err_num, char * err_buf, size_t errbuf_size)
{
	int32_t ret = 0;
	uint32_t i;
	const struct error_entry *entry = NULL;

	if (err_buf == NULL) {
		return -1;
	}

	for (i = 0; i < (sizeof(error_entries)/sizeof(error_entries[0])); i++) {
		if (err_num == error_entries[i].num) {
			entry = &error_entries[i];
			break;
		}
	}
	if (entry != NULL) {
		(void)hb_mem_strlcpy(err_buf, entry->str, errbuf_size);
	} else {
#if HAVE_STRERROR_R /* PRQA S 3332 */
		ret = HB_MEM_ERR(strerror_r(HB_MEM_UNERR(err_num), err_buf,
				errbuf_size));
#else
		ret = -1;
#endif
		(void)snprintf(err_buf, errbuf_size,
				"Error number %d occurred", err_num);
	}

	return ret;
}
