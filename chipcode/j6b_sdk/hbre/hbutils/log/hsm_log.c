//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2024 Horizon Robotics Inc.
 *  All rights reserved.
 */

#include <sys/types.h>
#include <sys/stat.h>
#include <tee_client_api.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <errno.h>

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_err(fmt, args...)	printf("[ERROR]" fmt, ##args)
#define SIZE_1KB				0x400
#define BUF_SIZE                0x200

#define PTA_HSMLOG_UUID \
    { 0x92b87c34, 0x2f19, 0x45a8, \
        { 0xa8, 0x7b, 0xbe, 0x04, 0x82, 0x5b, 0x48, 0x22 } }

#define TA_HSMLOG_READ              0x1


#define DEFAULT_LOG_ROTATE_SIZE_KBYTES	16
#define DEFAULT_MAX_ROTATED_LOGS		4

struct hsm_log_dev {
	TEEC_Context ctx;
	TEEC_Session sess;
	TEEC_SharedMemory shm;
	char *buf;
	int fd;						///< log file
	int max_rotated_logs;		///< max log files
	int log_rotated_size;		///< max log file size in kB
	char *log_file;
	int output_cnt;				///< file current size;
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct hsm_log_dev g_hsm_log;

static int hsm_log_ctx_init(struct hsm_log_dev *dev)
{
	TEEC_Result res;
	TEEC_UUID uuid = PTA_HSMLOG_UUID;
	unsigned int err_origin;
	TEEC_Operation op;

	memset(&op, 0, sizeof(op));
	if (NULL == dev) {
		pr_err("invalid dev .\n");
		return -1;
	}

	res = TEEC_InitializeContext(NULL, &dev->ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		pr_err("teec context init failed .\n");
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_NONE, TEEC_NONE,
					TEEC_NONE, TEEC_NONE);
	res = TEEC_OpenSession(&dev->ctx, &dev->sess, &uuid, TEEC_LOGIN_PUBLIC, NULL, &op, &err_origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		pr_err("open session failed .\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit_initcontext;
	}

	dev->shm.buffer = dev->buf;
	dev->shm.flags = TEEC_MEM_OUTPUT;
	dev->shm.size = BUF_SIZE;
	res = TEEC_RegisterSharedMemory(&dev->ctx, &dev->shm);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit_opensession;
	}

	return 0;
exit_opensession:
	TEEC_CloseSession(&dev->sess);
exit_initcontext:
	TEEC_FinalizeContext(&dev->ctx);
	return -1;
}

static void  hsm_log_ctx_deinit(struct hsm_log_dev *dev)
{
	if (NULL == dev) {
		pr_err("invalid parameter .\n");
		return;
	}
	TEEC_ReleaseSharedMemory(&dev->shm);
	TEEC_CloseSession(&dev->sess);
	TEEC_FinalizeContext(&dev->ctx);
}

static int hsm_log_dev_init(struct hsm_log_dev *dev)
{
	int ret = 0;

	if (NULL == dev || NULL == dev->log_file) {
		pr_err("invalid parameter .\n");
		return -1;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	dev->buf = (char *)malloc(BUF_SIZE);
	if (NULL == dev->buf) {
		pr_err("alloc buf failed .\n");
		return -1;
	}

	ret = hsm_log_ctx_init(dev);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit_alloc;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dev->fd = open(dev->log_file, O_WRONLY | O_SYNC | O_APPEND | O_CREAT, 0666);
	if (dev->fd < 0) {
		pr_err("open log file %s, failed .\n", dev->log_file);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit_ctx_init;
	}

	if (0 == dev->max_rotated_logs) {
		dev->max_rotated_logs = DEFAULT_MAX_ROTATED_LOGS;
	}

	if (0 == dev->log_rotated_size) {
		dev->log_rotated_size = DEFAULT_LOG_ROTATE_SIZE_KBYTES;
	}

	printf("hsm log file size: %x\n", dev->log_rotated_size);
	printf("hsm log file max num: %x \n", dev->max_rotated_logs);
	printf("hsm log file: %s\n", dev->log_file);

	return 0;
exit_ctx_init:
	hsm_log_ctx_deinit(dev);
exit_alloc:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(dev->buf);
	return -1;
}

static void hsm_log_dev_deinit(struct hsm_log_dev *dev)
{
	if (NULL == dev) {
		return ;
	}
	fsync(dev->fd);
	close(dev->fd);
	hsm_log_ctx_deinit(dev);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(dev->buf);
}

static int rotate_logs(struct hsm_log_dev *dev, ssize_t log_size)
{
	int i = 0, ret = 0;
	static char file0[256];
	static char file1[256];

	if (NULL == dev->log_file) {
		printf("invalid log handle \n");
		return -1;
	}

	dev->output_cnt += (int)log_size;
	if (dev->output_cnt < 0) {
		printf("invalid output cnt \n");
		return -1;
	}

	if (dev->output_cnt < (SIZE_1KB * dev->log_rotated_size)) {
		return 0;
	}

	close(dev->fd);
	for (i = dev->max_rotated_logs; i > 0; i--) {
        // coverity[cert_err33_c_violation:SUPPRESS]
        sprintf(file1, "%s.%d", dev->log_file, i);
        if (i - 1 == 0) {
            // coverity[cert_err33_c_violation:SUPPRESS]
            sprintf(file0, "%s", dev->log_file);
        } else {
            // coverity[cert_err33_c_violation:SUPPRESS]
            sprintf(file0, "%s.%d", dev->log_file, i - 1);
        }

        ret = rename (file0, file1);
        if (ret < 0 && errno != ENOENT) {
            printf("while rotating log files\n");
        }
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dev->fd = open(dev->log_file, O_WRONLY | O_SYNC | O_APPEND | O_CREAT, 0666);
	if (dev->fd < 0) {
		pr_err("open log file %s, failed .\n", dev->log_file);
		return -1;
	}
	dev->output_cnt = 0;
	return 0;
}

static int hsm_log_restore(struct hsm_log_dev *dev)
{
	unsigned int err_origin;
	int ret = -1;
	ssize_t wlen;
	TEEC_Operation op;
	TEEC_Result res;

	op.params[0].memref.parent = &dev->shm;
	op.params[0].memref.size   = BUF_SIZE;
	op.params[0].memref.offset = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_MEMREF_PARTIAL_OUTPUT, TEEC_NONE,
									TEEC_NONE, TEEC_NONE);

	while (1) {
		op.params[0].memref.size = BUF_SIZE;
		res = TEEC_InvokeCommand(&dev->sess, TA_HSMLOG_READ, &op, &err_origin);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEEC_SUCCESS) {
			pr_err("get log failed .\n");
			return -1;
		}
		if (0U == op.params[0].memref.size) {
			usleep(100000);
			continue;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		wlen = write(dev->fd, dev->buf, op.params[0].memref.size);
		if (wlen < 0) {
			pr_err("output data failed \n");
			break;
		}
		if (rotate_logs(dev, wlen) < 0) {
			break;
		}
	}
	return ret;
}


static void signal_handler(int signum)
{
	if (signum == SIGTERM || signum == SIGINT) {
		// coverity[cert_sig30_c_violation:SUPPRESS]
		hsm_log_dev_deinit(&g_hsm_log);
#ifdef __linux__
		raise(SIGKILL);
#elif __QNX__
		//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
		// coverity[cert_sig30_c_violation:SUPPRESS]
		exit(0);
#endif
	}
}

static void show_help(const char *cmd)
{
    printf("options include:\n"
                    "  -f <filename>   Log to file. Default to stdout\n"
                    "  -r [<kbytes>]   Rotate log every kbytes. default 16. Requires -f\n"
                    "  -n <count>      Sets max number of rotated logs to <count>, default 4\n"
                    "  -a              Append to current log file, should not use in first time after boot \n");
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int main(int argc, char *argv[])
{
	int ret = 0;

	if (argc == 2 && 0 == strcmp(argv[1], "--help")) {
		show_help(argv[0]);
		return 0;
	}

	memset (&g_hsm_log, 0, sizeof(g_hsm_log));

	for (;;) {
		ret = getopt(argc, argv, "f:r:n:a");
		if (ret < 0) {
			break;
		}

		switch((char)ret) {
			case 'f':
				/* redirect output to a file */
				g_hsm_log.log_file = optarg;
				break;
			case 'r':
				errno = 0;
				//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
				//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
				g_hsm_log.log_rotated_size = (int)strtol(optarg, NULL, 10);
				if (errno != 0) {
					pr_err("get rotated size failed .\n");
					return -1;
				}
				break;
			case 'n':
				errno = 0;
				//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
				//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
				g_hsm_log.max_rotated_logs = (int)strtol(optarg, NULL, 10);
				if (errno != 0) {
					pr_err("getmax rotated logs failed .\n");
					return -1;
				}
				break;
			default:
				printf("Unrecognized Option\n");
				show_help(argv[0]);
				return -1;
		}
	}

	ret = hsm_log_dev_init(&g_hsm_log);
	if (ret < 0) {
		pr_err("hsm log dev init failed \n");
		return ret;
	}

#ifdef __linux__
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	if (signal(SIGTERM, signal_handler) == NULL) {
		printf("install SIGTERM failed .\n");
	}
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	if (signal(SIGINT, signal_handler) == NULL) {
		printf("install SIGINT failed .\n");
	}
#elif __QNX__
	errno = 0;
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	signal(SIGTERM, signal_handler);
	if (errno != 0)
		printf("install SIGTERM failed.%d\n", errno);

	errno = 0;
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	signal(SIGINT, signal_handler);
	if (errno != 0)
		printf("install SIGINT failed.%d\n", errno);
#endif

	ret = hsm_log_restore(&g_hsm_log);

	hsm_log_dev_deinit(&g_hsm_log);
	return ret;
}

