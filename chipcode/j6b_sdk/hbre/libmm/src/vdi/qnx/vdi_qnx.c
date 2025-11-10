/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "../vdi.h"
#include "../vdi_osal.h"
#include <fcntl.h>		/* fcntl */
#include <sys/mman.h>		/* mmap */
#include <sys/ioctl.h>		/* fopen/fread */
#include <sys/types.h>
#include "hb_mem_mgr.h"
#include "hbmem.h"

#define FILE_TAG "[VDI]"

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
uint64_t vdi_mmap_register_addr(uint64_t phys, uint32_t size)
{
	uint64_t vaddr = 0UL;
	vaddr = mmap_device_io(size, phys);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	return (vaddr != 0UL)? vaddr:(uint64_t)MAP_FAILED;
}

void vdi_munmap_register_addr(uint64_t virt, uint32_t size)
{
	(void)munmap_device_io(virt, size);
}

uint64_t vdi_mmap_instance_pool(const char *shm_path, uint32_t size, int32_t *shm_fd)
{
	int32_t fd;
	uint64_t vaddr = 0UL;
	fd = shm_open(shm_path, O_RDWR, 0600);
	if (fd < 0) {
		VLOG(INFO, "%s <%s:%d> Failed to open shm_fd(%d).\n",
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
		VLOG(INFO, "%s <%s:%d> Failed to mmap shm_fd(%d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, fd);
		close(fd);
		return vaddr;
	}
	*shm_fd = fd;
	VLOG(INFO, "%s <%s:%d> get instance pool shm success.\n", FILE_TAG, __FUNCTION__, __LINE__);
	return vaddr;
}

void vdi_munmap_instance_pool(uint64_t virt, uint32_t size, int32_t shm_fd)
{
	if (virt != 0UL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		(void)munmap((void *)virt, size);
	}
	if (shm_fd > 0) {
		close(shm_fd);
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint64_t vdi_mmap_combuf_vaddr(hb_vpu_drv_buffer_t *vdb)
{
	Int32 ret;
	uint64_t hbmem_flags = (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	com_buf.flags = (int64_t)hbmem_flags;
	com_buf.phys_addr = vdb->phys_addr;
	com_buf.share_id = vdb->share_id;
	com_buf.size = vdb->size;

	ret = hb_mem_import_com_buf(&com_buf, &out_buf);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		return (uint64_t)MAP_FAILED;
	}
	vdb->fd = out_buf.fd;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	return (uint64_t)out_buf.virt_addr;
}

void vdi_munmap_combuf_vaddr(hb_vpu_drv_buffer_t *vdb)
{
	(void)hb_mem_free_buf_with_vaddr(vdb->virt_addr);
}