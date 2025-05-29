#include <stdint.h>
#include <osal.h>
#include "bootloader_log.c"

#ifndef SZ_64K
#define SZ_64K				0x00010000
#endif

static int bootloader_log_probe_qnx(struct platform_device *pdev)
{
	struct device_node *np = pdev->dev.of_node;
	struct device *dev = &pdev->dev;
	struct log_mem_buf *lmb = NULL;
	int32_t common_fd, ret;
	int32_t map_flags = 0, map_prot = 0;

	if (np == NULL) {
		dev_err(dev, "of_node is NULL\n");
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	lmb = osal_kzalloc(sizeof(struct log_mem_buf), OSAL_KMALLOC_ATOMIC);

	if (lmb == NULL) {
		dev_err(dev, "alloc private structure failed\n");
		return -ENOMEM;
	}
	dev_set_drvdata(dev, lmb);

	/* check the validity of reserved memory */
	if (of_property_read_u64(np, "membuff-size", &lmb->size)) {
		dev_err(dev, "get membuff-size failed\n");
		return -ENOENT;
	}

	if (lmb->size > (uint64_t)SZ_64K) {
		dev_err(dev, "membuff-size is too large 0x%llx\n", lmb->size);
		return -EINVAL;
	}

	if (of_property_read_u64(np, "membuff-start", &lmb->paddr)) {
		dev_err(dev, "get membuff-start failed\n");
		return -ENOENT;
	}

	common_fd = posix_typed_mem_open("/memory", O_RDWR, POSIX_TYPED_MEM_MAP_ALLOCATABLE);
	if (common_fd <= 0) {
		dev_err(dev, "open /memory failed\n");
		ret = errno;
		return ret;
	}
	uint32_t type_flags = (uint32_t)MAP_SHARED | (uint32_t)MAP_BELOW;
	map_flags = (int32_t)type_flags;
	uint32_t type_prot = (uint32_t)PROT_READ | (uint32_t)PROT_WRITE | (uint32_t)PROT_NOCACHE;
	map_prot = (int32_t)type_prot;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	lmb->vaddr = (void *)mmap((void*)((uint64_t)1 << 32), lmb->size, map_prot, map_flags, common_fd, (off_t)lmb->paddr);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_04
	if (lmb->vaddr  == MAP_FAILED) {
		ret = errno;
		dev_err(dev, "mmap failed %d\n", ret);
		(void)close(common_fd);
		return -1;
	}
	lmb->start = lmb->vaddr;

	dev_info(dev, "log stored in 0x%llx, size 0x%llx\n", lmb->paddr, lmb->size);

	if (proc_create_data(BOOTLOADER_LOG_PROC, 0, NULL, &log_proc_ops, lmb) == NULL) {
		dev_err(dev, "failed to creat proc %s\n", BOOTLOADER_LOG_PROC);
		lmb->vaddr = NULL;
		lmb->start = NULL;
		return -ENOMEM;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_bootloader_log_probe_qnx(void)
{
	struct platform_device *pdev = NULL;

        pdev = qnx_drv_register_device(NULL, "hobot,uboot-log", bootloader_log_probe_qnx);
	if (pdev == NULL) {
		return -1;
	}

	return 0;
}

int main(int argc, char **argv)
{
        hobot_bootloader_log_probe_qnx();

        while(1) {
		osal_msleep(1000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}