/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "hb_media_error.h"

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct error_entry {
	hb_s32 num;
	const hb_string tag;
	const hb_string str;
};

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ERR_TAG(tag) HB_MEDIA_ERR_##tag, #tag
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define EERR_TAG(tag) HB_MEDIA_ERR(tag), #tag

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct error_entry error_entries[] = {
	{ERR_TAG(UNKNOWN), "Unknown error"},
	{ERR_TAG(CODEC_NOT_FOUND), "Codec not found"},
	{ERR_TAG(CODEC_OPEN_FAIL), "Failed to open codec"},
	{ERR_TAG(CODEC_RESPONSE_TIMEOUT), "Codec can't response in time"},
	{ERR_TAG(CODEC_INIT_FAIL), "Failed to initialize codec"},
	{ERR_TAG(OPERATION_NOT_ALLOWED), "Operation not allowed"},
	{ERR_TAG(INSUFFICIENT_RES), "Insufficient resource"},
	{ERR_TAG(NO_FREE_INSTANCE), "No free instance left"},
	{ERR_TAG(INVALID_PARAMS), "Invalid parameters"},
	{ERR_TAG(INVALID_INSTANCE), "Invalid instance"},
	{ERR_TAG(INVALID_BUFFER), "Invalid buffer"},
	{ERR_TAG(INVALID_COMMAND), "Invalid command"},
	{ERR_TAG(WAIT_TIMEOUT), "Timeout to wait operation finishing"},
	{ERR_TAG(FILE_OPERATION_FAILURE), "Failed to operate file"},
	{ERR_TAG(PARAMS_SET_FAILURE), "Failed to set parameters"},
	{ERR_TAG(PARAMS_GET_FAILURE), "Failed to get parameters"},
	{ERR_TAG(CODING_FAILED), "Failed to coding audio codec"},
	{ERR_TAG(OUTPUT_BUF_FULL), "Audio output buffer full"},
	{ERR_TAG(UNSUPPORTED_FEATURE), "Unsupported feature"},
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
	{ERR_TAG(INVALID_PRIORITY), "Invalid priority"},
#endif
#if !HAVE_STRERROR_R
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

static size_t hb_mm_strlcpy(char *dst, const char *src, size_t size)
{
	size_t len = 0;

	while (++len < size && *src != (char)0) {
		*dst++ = *src++;
	}
	if (len <= size) {
		*dst = (char)0;
	}

	return len + strlen(src) - 1U;
}

hb_s32 hb_mm_strerror(hb_s32 err_num, hb_string err_buf, size_t errbuf_size)
{
	hb_s32 ret = 0;
	hb_u32 i;
	const struct error_entry *entry = NULL;

	if (err_buf == NULL) {
		return -1;
	}

	for (i = 0; i < HB_ARRAY_ELEMS(error_entries); i++) {
		if (err_num == error_entries[i].num) {
			entry = &error_entries[i];
			break;
		}
	}
	if (entry != NULL) {
		hb_mm_strlcpy(err_buf, entry->str, errbuf_size);
	} else {
#if HAVE_STRERROR_R
		ret = HB_MEDIA_ERR(strerror_r(HB_MEDIA_UNERR(err_num), err_buf,
				errbuf_size));
#else
		ret = -1;
#endif
		if (ret < 0) {
			(void)snprintf(err_buf, errbuf_size,
				"Error number %d occurred", err_num);
		}
	}

	return ret;
}
