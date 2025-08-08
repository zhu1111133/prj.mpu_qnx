/***************************************************************************
 *   Copyright (C) 2019 by horizon.                                        *
 *   zhe01.zhang@horizon.ai                                                  *
 *                                                                         *
 *   Diag test tool header file.                                                 *
 *	 version: v1.0                                                         *
 *                                                                         *
 ***************************************************************************/
#ifndef DRIVERS_SOC_HOBOT_FUSA_DIAG_TEST_H_
#define DRIVERS_SOC_HOBOT_FUSA_DIAG_TEST_H_

#ifdef __linux__
#include <linux/completion.h>
#include <linux/hobot_diag.h>
#else
#include <hobot_diag.h>
#endif

#define DIAG_TEST_IOC_MAGIC  'd'

#define IOCS_DIAG_SEND_SW_TEST  			_IOWR(DIAG_TEST_IOC_MAGIC, 1, int)
#define IOCS_DIAG_SEND_HW_TEST  			_IOWR(DIAG_TEST_IOC_MAGIC, 21, int)
#define IOCS_DIAG_SEND_SW_HW_TEST  			_IOWR(DIAG_TEST_IOC_MAGIC, 22, int)
#define IOCS_DIAG_MORE_THREAD_SW_HW_TEST  	_IOWR(DIAG_TEST_IOC_MAGIC, 23, int)
#define IOCS_TRANSFER_TEST  				_IOWR(DIAG_TEST_IOC_MAGIC, 24, int)

#define SELFTEST_SIZE 4

struct diag_test_arg{
	uint8_t send_type;
	uint16_t module_id;
	uint16_t event_id;
	uint32_t event_level;
	uint8_t event_status;
	uint16_t fchm_id;
	uint16_t fchm_err_code;
	uint32_t fchm_fault_sequence;
	uint32_t send_num;
	uint32_t time_interval;
	uint16_t thread_num;
	uint16_t process_num;
};

#ifdef __QNX__
struct kobj_attribute {
	struct attribute attr;
	ssize_t (*show)(struct kobject *kobj, struct kobj_attribute *attr,
			char *buf);
	ssize_t (*store)(struct kobject *kobj, struct kobj_attribute *attr,
			 const char *buf, size_t count);
};
#endif
extern int32_t __init diag_test_init(void);

#endif //DRIVERS_SOC_HOBOT_FUSA_DIAG_TEST_TOOL_H_

