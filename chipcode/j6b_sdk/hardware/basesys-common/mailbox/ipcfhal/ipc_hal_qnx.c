#ifdef __QNX__
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>

#include <ipc_os.h>
#include <of_fdt.h>
#include <mbox_os.h>
#include <osal_log_ctx.h>
#include "ipc_hal.h"

int32_t hb_ipcfhal_probe(struct platform_device *pdev);

#define TEST_BUF_SIZE (32)
#define CDEV_STACK_SIZE (32 * 1024)/**< cdev stack size */

/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
int32_t main(int32_t argc, char *argv[])
{
	shm_info("IPCF: main init...\n");

	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);
	qnx_drv_register_device("mailbox1", NULL, hb_pl320_probe);

	qnx_drv_register_device("ipc_instance0", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance1", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance2", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance3", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance4", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance5", NULL, hb_ipc_probe);
	// qnx_drv_register_device("ipc_instance6", NULL, hb_ipc_probe);
	// qnx_drv_register_device("ipc_instance7", NULL, hb_ipc_probe);
	// qnx_drv_register_device("ipc_instance8", NULL, hb_ipc_probe);
	// qnx_drv_register_device("ipc_instance9", NULL, hb_ipc_probe);
	// qnx_drv_register_device("ipc_instance10", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance22", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance23", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance24", NULL, hb_ipc_probe);

	qnx_drv_register_device("ipcfhal_cfg", NULL, hb_ipcfhal_probe);

	shm_info("IPCF: main init: OK\n");

	return 0;
}

int32_t kstrtoint_from_user(const char __user *s, size_t count, unsigned int base, int32_t *res)
{
	/* sign, base 2 representation, newline, terminator */
	char buf[1 + sizeof(int32_t) * 8 + 1 + 1];

	count = min(count, sizeof(buf) - 1U);
	if (copy_from_user(buf, s, count))
		return -EFAULT;
	buf[count] = '\0';

	errno = 0;
	*res = (int32_t)strtoul(buf, NULL, (int)base);
	if (*res == (int32_t)ULONG_MAX) {
		return -EFAULT;
	}

	if (errno != 0) {
		osal_pr_err("%s: strtoul error!\n", __func__);
		return -EFAULT;
	}

	return 0;
}

void init_default_attr(pthread_attr_t *attr)
{
	struct sched_param param;

	memset(&param, 0, sizeof(param));
	pthread_attr_init(attr);
	pthread_attr_setschedpolicy(attr, SCHED_FIFO);
	param.sched_priority = DEFAULT_DISPATCH_PRIORITY;
	pthread_attr_setschedparam(attr, &param);
	pthread_attr_setstacksize(attr, CDEV_STACK_SIZE);
	pthread_attr_setinheritsched(attr, PTHREAD_EXPLICIT_SCHED);
}
#endif
