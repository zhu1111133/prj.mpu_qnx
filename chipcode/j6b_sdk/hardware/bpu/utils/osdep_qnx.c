/**
 * @file qnx_osdev.c
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#include <stddef.h>
#include "osdep_qnx.h"

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
unsigned long find_next_zero_bit(const unsigned long *bitmap, unsigned long bits, unsigned long start)
{
	unsigned long byte_idx = start / (sizeof(unsigned long) * 8U);
	unsigned long bit_idx = start % (sizeof(unsigned long) * 8U);

	// Ensure the search starts within a valid range
	if (byte_idx >= (bits / (sizeof(unsigned long) * 8U))) {
		return bits; // Out of range
	}

	// Traverse the bitmap
	for (; byte_idx < (bits / (sizeof(unsigned long) * 8U)); byte_idx++) {
		unsigned long current_byte = bitmap[byte_idx];

		// Look for a 0 bit in the current byte
		for (bit_idx = (bit_idx % (sizeof(unsigned long) * 8U)); bit_idx < (sizeof(unsigned long) * 8U); bit_idx++) {
			//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
			if (!(bool)(current_byte & (1UL << bit_idx))) {
				return byte_idx * (sizeof(unsigned long) * 8U) + bit_idx; // Return the found bit index
			}
		}
		bit_idx = 0; // Reset bit index to check the next byte
	}

	return bits; // Not found
}
#define LOG_BUFFER_SIZE 1024

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS] ## violation reason SYSSW_V_17.1_01
void dev_vprintk_emit(int level, const struct device *dev,
			 const char *fmt, va_list args)
{
	char buffer[LOG_BUFFER_SIZE];
	int len;
	len = vsnprintf(buffer, sizeof(buffer), fmt, args);
	if (len > LOG_BUFFER_SIZE - 1) {
		len = LOG_BUFFER_SIZE - 1;
		buffer[len] = '\0';
	}
	osal_pr_err("%s", buffer);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS] ## violation reason SYSSW_V_17.1_01
void vprintk_emit(int facility, int level,
				void* dev_info_p, const char *fmt, va_list args)
{
	dev_vprintk_emit(level, NULL, fmt, args);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
struct file* filp_open(const char *filename, int flags, umode_t mode)
{
	int64_t fd = open(filename, flags, mode);
	if (fd < 0) {
		int errno_ = errno;
		osal_pr_err("open file(%s) failed with errno:%d(%s)\n", filename, errno_, strerror(errno_));
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
		return (struct file *)ERR_PTR(-errno_);
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	struct file *fp = (struct file *)calloc(sizeof(struct file), 1);
	if (fp == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		close(fd);
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
		return (struct file *)ERR_PTR(-ENOMEM);
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	fp->private_data = (void *)fd;
	fp->f_pos = 0;
	return fp;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
int filp_close(struct file *fp, ...)
{
	if (NULL == fp) {
		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	close((int64_t)fp->private_data);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(fp);

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
ssize_t kernel_write(struct file *fp, const void *buf, size_t count, loff_t *pos)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	ssize_t w_count = write((uint64_t)fp->private_data, buf, count);
	return w_count;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
void init_default_attr(pthread_attr_t *attr)
{
	struct sched_param param = {0};
	pthread_attr_init(attr);
	pthread_attr_setschedpolicy(attr, SCHED_FIFO);
	param.sched_priority = DEFAULT_DISPATCH_PRIORITY;
	pthread_attr_setschedparam(attr, &param);
	sched_setparam(0, &param);
	pthread_attr_setstacksize(attr, 64 * 1024 * 2);
	pthread_attr_setdetachstate(attr, PTHREAD_CREATE_DETACHED);
	pthread_attr_setinheritsched(attr, PTHREAD_EXPLICIT_SCHED);
}
