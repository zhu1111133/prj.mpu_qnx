/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "../jdi.h"
#include "vdi_osal.h"
#include <fcntl.h>
#include <sys/mman.h>		/* mmap */
#include <sys/ioctl.h>		/* fopen/fread */
#include <sys/types.h>

#define FILE_TAG "[JDI]"

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
uint64_t jdi_mmap_register_addr(uint64_t phys, uint32_t size)
{
	uint64_t vaddr = 0UL;
	vaddr = mmap_device_io(size, phys);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	return (vaddr != 0UL)? vaddr:(uint64_t)MAP_FAILED;
}

void jdi_munmap_register_addr(uint64_t virt, uint32_t size)
{
	(void)munmap_device_io(virt, size);
}

uint64_t jdi_mmap_instance_pool(const char *shm_path, uint32_t size, int32_t *shm_fd)
{
	int32_t fd;
	uint64_t vaddr = 0UL;
	fd = shm_open(shm_path, O_RDWR, 0600);
	if (fd < 0) {
		JLOG(INFO, "%s <%s:%d> Failed to open shm_fd(%d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, fd);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		return (uint64_t)MAP_FAILED;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	vaddr = (uint64_t)mmap(0, size, (int)((uint32_t)PROT_READ | (uint32_t)PROT_WRITE), MAP_SHARED, fd, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if (vaddr == (uint64_t)MAP_FAILED) {
		JLOG(INFO, "%s <%s:%d> Failed to mmap shm_fd(%d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, fd);
		close(fd);
		return vaddr;
	}
	*shm_fd = fd;
	JLOG(INFO, "%s <%s:%d> get instance pool shm success.\n", FILE_TAG, __FUNCTION__, __LINE__);
	return vaddr;
}

void jdi_munmap_instance_pool(uint64_t virt, uint32_t size, int32_t shm_fd)
{
	if (virt != 0UL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		(void)munmap((void *)virt, size);
	}
	if (shm_fd > 0) {
		close(shm_fd);
	}
}