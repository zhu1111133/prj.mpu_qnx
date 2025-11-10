/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file mem_linux_allocator.c 
 *
 * @NO{S21E04C02U}
 * @ASIL{B}
 */

#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>
#include <devctl.h>


#include "hb_mem_err.h"
#include "mem_allocator/mem_allocator_osal.h"
#include "utils/mem_log.h"
#include "ion.h"


#ifdef CONFIG_HOBOT_HBMEM_PAC
#include <stdio.h>
#include "hobot_ep_drv_hbmem_pc_alloc.h"
#define ENV_HBMEM_PAC_BUS_ID "HOBOT_PAC_BUS_ID"
#define HOBOT_MAX_DEV_NAME_LEN 64	/**< the max device name*/
struct hbmem_cmd_data {
	uint64_t size;
	uint64_t phys;
	int32_t share_fd;
};
#endif

#define HB_MEM_DEVICE "/dev/hbmem"

#define MEM_TAG "[ION_ALLOCATOR]"

#define DMA_MAX_SIZE 0x1000000u		/**< dma max size.*/

#define MEM_READ_FLAG	0x4U
#define MEM_WRITE_FLAG	0x2U

//move MACROS to hb_mem_mgr.h
#if 0
#define DEFAULT_ION_ALIGNMENT       0x10	/**< ion default aligment.*/
#define ION_ALIGNMENT_0X20          0x20	/**< ion aligment.*/
#define ION_ALIGNMENT_0X40          0x40	/**< ion aligment.*/
#define ION_ALIGNMENT_0X80          0x80	/**< ion aligment.*/
#define ION_ALIGNMENT_0X100         0x100	/**< ion aligment.*/

#define ION_MODULE_TYPE_BIT_SHIFT  28	/**< the shift bits of ion module type.*/
#define ION_MODULE_TYPE_INTERNAL   0x0	/**< the internal module type.*/
#define ION_MODULE_TYPE_BPU        0x1	/**< the BPU module type.*/
#define ION_MODULE_TYPE_VPU        0x2	/**< the VPU module type.*/
#define ION_MODULE_TYPE_JPU        0x3	/**< the JPU module type.*/
#define ION_MODULE_TYPE_MASK       0xF	/**< the module type mask.*/

#define ION_MEM_TYPE_BIT_SHIFT     16	/**< the shift bit of the ion memory type.*/
#define ION_MEM_TYPE_MASK          0xFFF	/**< the ion memory type mask.*/

/**
 * @enum ion_mem_type
 * @brief Define the ion memory type.
 * @NO{S21E04C02U}
 */
typedef enum ion_mem_type {
	ION_MEM_TYPE_PYRAMID = 0x7,		/**< pryamid ion memory type.*/
	ION_MEM_TYPE_ISP = 0xB,			/**< isp ion memory type.*/
	ION_MEM_TYPE_GDC_OUT,			/**< gdc out ion memory type.*/
	ION_MEM_TYPE_DISPLAY,			/**< display ion memory type.*/
	ION_MEM_TYPE_GDC,				/**< gdc ion memory type.*/
	ION_MEM_TYPE_BPU = 0x11,		/**< bpu ion memory type.*/
	ION_MEM_TYPE_VIDEO_CODEC = 0x13,/**< video codec ion memory type.*/
	ION_MEM_TYPE_CIM = 0x19,		/**< cim ion memory type.*/
	ION_MEM_TYPE_STITCH = 0x1C,		/**< sticth ion memory type.*/
	ION_MEM_TYPE_OPTICAL_FLOW,		/**< optical flow ion memory type.*/
	ION_MEM_TYPE_JPEG_CODEC,		/**< jpeg codec ion memory type.*/
	ION_MEM_TYPE_VDSP,				/**< vdsp ion memory type.*/
	ION_MEM_TYPE_IPC,				/**< ipc ion memory type.*/
	ION_MEM_TYPE_PCIE,				/**< pcie ion memory type.*/
	ION_MEM_TYPE_YNR,				/**< ynr ion memory type.*/
	ION_MEM_TYPE_OTHER,				/**< other ion memory type.*/
}ion_mem_type;
#endif

#define ION_DRIVER_ALLOC_FLAG_MASK 0xFFE7	/**< ion driver alloc flag mask.*/

/**
 * @struct mem_ion_handle_t
 * Define the descriptor of ion handle.
 * @NO{S21E04C02U}
 */
typedef struct mem_ion_handle_t {
	ion_user_handle_t hb_ion_handle;	/**< ion handle id.*/
	ion_share_handle_t share_hd;	/**< ion share handle id.*/
	int32_t share_fd;				/**< share fd of the buffer.*/
	uint64_t vaddr;					/**< the start vaddr address.*/
	uint64_t paddr;					/**< the start paddr address.*/
#ifdef CONFIG_HOBOT_HBMEM_PAC
	uint64_t paddr_pc;
	int32_t pool_buffer_fd;
#endif
	uint64_t size;					/**< the buffer size.*/
	int32_t cached;					/**< whether cacheable.*/
	int64_t flag;					/**< the alloc flag @mem_usage_t.*/
	volatile int32_t ref_cnt;		/**< the reference count of the buffer.*/
	int32_t pool_buf;				/**< whether alloc from memory pool.*/
	volatile int32_t sp_ref_cnt;	/**< the reference count of the buffer which alloc form share memory pool.*/
	volatile int32_t cur_ref_cnt;	/**< whether the buffer is alloc from share memory pool.*/
	int32_t common_fd;				/**< real share fd of the buffer, from typed memory.*/
} mem_ion_handle_t;

#define ION_GET_PHY (0)		/**< ion custom command for get physical.*/
#define ION_CACHE_INVAL (1)	/**< ion custom command for invalid cache.*/
#define ION_CACHE_FLUSH (2)	/**< ion custom command for flush cache.*/
#define ION_MEMCPY (3)		/**< ion custom command for memory copy.*/
#define ION_CHECK_PHY_HEAP (4)  /**< phy addr check command */

static int32_t mem_free_handle_and_buf(int32_t fd, mem_ion_handle_t * handle);

static int32_t mem_map_vaddr_priv(uint64_t paddr, size_t len, uint64_t *p_vaddr, int32_t map_prot, int64_t flags)
{
	int32_t common_fd;
	void *vaddr_up_limit = NULL;
	void *tmp_vaddr;
	int ret = 0;
	int32_t map_flags = 0;
	uint64_t user_flags = ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_HW_MASK);

	common_fd = posix_typed_mem_open("/memory", O_RDWR, POSIX_TYPED_MEM_MAP_ALLOCATABLE);
	if (common_fd < 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> posix_typed_mem_open returned negative fd(%d)(%d)(%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, common_fd, ret, strerror(ret));
		if (ret == EMFILE) {
			return HB_MEM_ERR_TOO_MANY_FD;
		}
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (common_fd == 0) {
		MEMLOG(ERR, "%s <%s:%d> **** Return fd(%d), need to update rlimit and run hb_mem_module_close!*****\n",
			MEM_TAG, __FUNCTION__, __LINE__, common_fd);
		(void)close(common_fd);
		return HB_MEM_ERR_TOO_MANY_FD;
	}

	//依据flags判断虚拟地址范围.BPU地址线36bit,PCIE没有限制,其余IP都是32bit
	if ((uint64_t)HB_MEM_USAGE_HW_BPU == user_flags) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
		vaddr_up_limit = (void*)((uint64_t)1 << 36);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		map_flags = MAP_SHARED | MAP_BELOW;
	} else if ((uint64_t)HB_MEM_USAGE_HW_PCIE == user_flags) {
		map_flags = MAP_SHARED;
	} else {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
		vaddr_up_limit = (void*)((uint64_t)1 << 32);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		map_flags = MAP_SHARED | MAP_BELOW;
	}
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	tmp_vaddr = (void *)mmap(vaddr_up_limit, len, map_prot, map_flags, common_fd, (long)paddr);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if (tmp_vaddr == MAP_FAILED) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap physical address 0x%llx(%s).\n", MEM_TAG, __FUNCTION__, __LINE__, paddr, strerror(errno));
		(void)close(common_fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//PCIE不必限定虚拟地址范围
	if ((uint64_t)HB_MEM_USAGE_HW_PCIE != user_flags) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
		if ((uint64_t)tmp_vaddr >= (uint64_t)vaddr_up_limit) {
			MEMLOG(ERR, "%s <%s:%d> mmap ion memory illegal vaddr is 0x%lx, larger than 0x%lx.\n",
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
				MEM_TAG, __FUNCTION__, __LINE__, (uint64_t)tmp_vaddr, (uint64_t)vaddr_up_limit);
			(void)munmap(tmp_vaddr, len);
			(void)close(common_fd);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	*p_vaddr = (uint64_t)tmp_vaddr;

	return common_fd;
}

static int32_t mem_map_vaddr_priv_with_fd(int32_t fd, size_t len, uint64_t *p_vaddr,
			int32_t map_prot, int64_t flags)
{
	void *vaddr_up_limit = NULL;
	void *tmp_vaddr;
	int ret = 0;
	int32_t map_flags = 0;
	uint64_t user_flags = ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_HW_MASK);

	if ((uint64_t)HB_MEM_USAGE_HW_BPU == user_flags) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
		vaddr_up_limit = (void*)((uint64_t)1 << 36);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		map_flags = MAP_SHARED | MAP_BELOW;
	} else if ((uint64_t)HB_MEM_USAGE_HW_PCIE == user_flags) {
		map_flags = MAP_SHARED;
	} else {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
		vaddr_up_limit = (void*)((uint64_t)1 << 32);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		map_flags = MAP_SHARED | MAP_BELOW;
	}
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	tmp_vaddr = (void *)mmap(vaddr_up_limit, len, map_prot, map_flags, fd, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	if (tmp_vaddr == MAP_FAILED) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap physical address (%s).\n", MEM_TAG, __FUNCTION__, __LINE__, strerror(errno));
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if ((uint64_t)HB_MEM_USAGE_HW_PCIE != user_flags) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
		if ((uint64_t)tmp_vaddr >= (uint64_t)vaddr_up_limit) {
			MEMLOG(ERR, "%s <%s:%d> mmap ion memory illegal vaddr is 0x%lx, larger than 0x%lx.\n",
				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
				MEM_TAG, __FUNCTION__, __LINE__, (uint64_t)tmp_vaddr, (uint64_t)vaddr_up_limit);
			(void)munmap(tmp_vaddr, len);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	*p_vaddr = (uint64_t)tmp_vaddr;

	return ret;
}

static int32_t ion_free(int32_t fd, ion_user_handle_t handle)
{
	struct ion_handle_data data = {
		.handle = handle,
		.user_pid = {getpid(), gettid()}
	};
    return ioctl(fd, ION_IOC_FREE, (void *)&data);
}

static int32_t ion_share_and_phys(int32_t fd, ion_user_handle_t handle,
		int32_t *share_fd, void **paddr, size_t *len)
{
	int32_t ret, flags;
	uint64_t permission_flags;

	if (share_fd == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid share_fd!\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (paddr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid paddr!\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (len == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid len!\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	struct ion_share_and_phy_data data = {
		.handle = handle,
	};

	ret = ioctl(fd, ION_IOC_SHARE_AND_PHY, (void *)&data);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Failed to do ION_IOC_SHARE_AND_PHYS(ret=%d)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}
#ifdef __QNX__
	permission_flags = data.reserved;
	MEMLOG(TRACE, "%s <%s:%d> permission_flags(0x%lx)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, permission_flags);
	if (((permission_flags & ION_PERMISSION_WRITE) != 0U) &&
		((permission_flags & ION_PERMISSION_READ) != 0U)) {
		flags = O_RDWR;
	} else if ((permission_flags & ION_PERMISSION_READ) != 0U) {
		flags = O_RDONLY;
	} else if ((permission_flags & ION_PERMISSION_WRITE) != 0U) {
		flags = O_RDWR;
	} else {
		flags = 0;
	}
	MEMLOG(TRACE, "%s <%s:%d> flags(0x%x), shm_handle 0x%lx, pid:%d!\n",
			MEM_TAG, __FUNCTION__, __LINE__, flags, data.shm_handle, data.hb_pid);
	*share_fd = shm_open_handle_pid(data.shm_handle, flags, data.hb_pid);
#endif
/* #if 1
	*share_fd = data.fd; //注意，从server回传的data.fd仅供用户程序挂链，无法使用其进行mmap动作
	MEMLOG(TRACE, "%s <%s:%d> data.fd is (%d)!\n", MEM_TAG, __FUNCTION__, __LINE__, *share_fd);
#else
	*share_fd = posix_typed_mem_open("/memory", O_RDWR, POSIX_TYPED_MEM_MAP_ALLOCATABLE);
#endif */
	if (*share_fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> share ioctl returned negative fd(%d)(%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, *share_fd, strerror(errno));
		ret = -errno;
		return ret;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	*paddr = (void *)data.paddr;
	*len = data.len;

	return ret;
}

static int32_t ion_cache_invalid(int32_t fd, ion_user_handle_t handle, void *paddr, void *vaddr, size_t len)
{
	struct ion_custom_data custom_data = {0};
	struct ion_phy_data phy_data = {0};
	int32_t ret;
	if (paddr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid paddr!\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (vaddr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid vaddr!\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	phy_data.handle = handle;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	phy_data.paddr = (uint64_t)paddr;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	phy_data.reserved = (uint64_t)vaddr;
	phy_data.len = len;
	custom_data.cmd = ION_CACHE_INVAL;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//custom_data.arg = (unsigned long)&phy_data;
	memcpy(&custom_data.arg, &phy_data, sizeof(struct ion_phy_data));

	ret = ioctl(fd, ION_IOC_CUSTOM, (void *)&custom_data);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Failed to do ION_CACHE_INVAL(ret=%d)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	return 0;
}

static int32_t ion_cache_flush(int32_t fd, ion_user_handle_t handle, void *paddr, void *vaddr, size_t len)
{
	struct ion_custom_data custom_data = {0};
	struct ion_phy_data phy_data = {0};
	int32_t ret;

	if (paddr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid paddr!\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (vaddr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid vaddr!\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	phy_data.handle = handle;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	phy_data.paddr = (uint64_t)paddr;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	phy_data.reserved = (uint64_t)vaddr;
	phy_data.len = len;
	custom_data.cmd = ION_CACHE_FLUSH;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//custom_data.arg = (unsigned long)&phy_data;
	memcpy(&custom_data.arg, &phy_data, sizeof(struct ion_phy_data));
	ret = ioctl(fd, ION_IOC_CUSTOM, (void *)&custom_data);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Failed to do ION_CACHE_FLUSH(ret=%d)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	return 0;
}

static int32_t ion_memcpy(int32_t fd, ion_user_handle_t handle, ion_user_handle_t src_handle,
			void *dst_paddr, void *src_paddr, size_t len)
{
	struct ion_custom_data custom_data = {0};
	struct ion_phy_data phy_data = {0};
	int32_t ret;

	if (dst_paddr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid dst_paddr!\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (src_paddr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid src_paddr!\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	phy_data.handle = handle;
	phy_data.src_handle = src_handle;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	phy_data.paddr = (uint64_t)dst_paddr;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	phy_data.reserved = (uint64_t)src_paddr;
	phy_data.len = len;
	custom_data.cmd = ION_MEMCPY;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//custom_data.arg = (unsigned long)&phy_data;
	memcpy(&custom_data.arg, &phy_data, sizeof(struct ion_phy_data));
	ret = ioctl(fd, ION_IOC_CUSTOM, (void *)&custom_data);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Failed to do ION_MEMCPY(ret=%d)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Open the ion device.
 *
 * @retval ">0": succeed
 * @retval "<0": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_allocator_open(void)
{
	int32_t fd;
#ifdef CONFIG_HOBOT_HBMEM_PAC
	char devname[HOBOT_MAX_DEV_NAME_LEN] = {0};
	char *pac_bus_id;
	pac_bus_id = getenv(ENV_HBMEM_PAC_BUS_ID);
	(void)snprintf(devname, HOBOT_MAX_DEV_NAME_LEN, "/dev/ion_pac%s", pac_bus_id);
	fd = open(devname, O_RDWR);
#else
	fd = open(HB_MEM_DEVICE, O_RDWR);
#endif
	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to open ion device(ret=%d)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd);
	}

	return fd;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Close the ion device
 *
 * @param[in] fd: the file descriptor
 *
 * @retval "=0": succeed
 * @retval "<0": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_allocator_close(int32_t fd)
{
	int32_t ret;

	ret = close(fd);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to close ion device(ret=%d)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the heap type mask
 *
 * @param[in] flags: the alloc flag
 *
 * @retval "=0": succeed
 * @retval "<0": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static uint32_t mem_get_ion_heap_mask(int64_t flags)
{
	uint32_t heap_mask;
	uint64_t heap_flags = (uint64_t)flags & (uint64_t)HB_MEM_USAGE_PRIV_MASK;

	if ((uint64_t)heap_flags == (uint64_t)HB_MEM_USAGE_PRIV_HEAP_DMA) {/* PRQA S 2995,2991 */
		heap_mask = ION_HEAP_DMA_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_RESERVED) != 0ULL) {
		heap_mask = ION_HEAP_CARVEOUT_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM) != 0ULL) {
		heap_mask = ION_HEAP_CUSTOM_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_2_RESERVED) != 0ULL) {
		heap_mask = ION_HEAP_CMA_RESERVED_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT) != 0ULL) {
		heap_mask = ION_HEAP_TYPE_SRAM_LIMIT_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC) != 0ULL) {
		heap_mask = ION_HEAP_TYPE_INLINE_ECC_MASK;
	} else {
		heap_mask = ION_HEAP_DMA_MASK;
	}

	return heap_mask;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the heap type mask id
 *
 * @param[in] flags: the heap flag
 *
 * @retval ">=0": succeed
 * @retval "<0": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
int32_t mem_get_ion_heap_mask_id(uint64_t flags)
{
	int32_t heap_mask_id;

	if ((uint64_t)flags == (uint64_t)HB_MEM_USAGE_PRIV_HEAP_DMA) {/* PRQA S 2995,2991 */
		heap_mask_id = (int32_t)ION_HEAP_TYPE_DMA;
	} else if (((uint64_t)flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_RESERVED) != 0ULL) {
		heap_mask_id = (int32_t)ION_HEAP_TYPE_CARVEOUT;
	} else if (((uint64_t)flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM) != 0ULL) {
		heap_mask_id = (int32_t)ION_HEAP_TYPE_CUSTOM;
	} else if (((uint64_t)flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_2_RESERVED) != 0ULL) {
		heap_mask_id = (int32_t)ION_HEAP_TYPE_CMA_RESERVED;
	} else if (((uint64_t)flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT) != 0ULL) {
		heap_mask_id = (int32_t)ION_HEAP_TYPE_SRAM_LIMIT;
	} else if (((uint64_t)flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC) != 0ULL) {
		heap_mask_id = (int32_t)ION_HEAP_TYPE_INLINE_ECC;
	} else {
		heap_mask_id = -1;
	}

	return heap_mask_id;
}

// TODO realize the ion flag to flags
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the user flag
 *
 * @param[in] flags: the alloc flag
 * @param[in] ion_flag: the ion flag
 *
 * @retval ion_flag: succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_get_user_flag(int64_t flags, uint32_t ion_flag)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return ion_flag;
}

// here we should consider the debug ion tag
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the ion flag
 *
 * @param[in] flags: the alloc flag
 *
 * @retval alloc_flags: succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static uint32_t mem_get_ion_flag(int64_t flags)
{
	uint32_t alloc_flags = 0;
	uint64_t user_flags = ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_TRIVIAL_MASK);
	uint64_t user_rw_flags = ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_CPU_READ_MASK) |
		((uint64_t)flags & (uint64_t)HB_MEM_USAGE_CPU_WRITE_MASK);

	if (((user_rw_flags & (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN) != 0ULL)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		alloc_flags = alloc_flags | (uint32_t)ION_FLAG_READ_PORT;
	}
	if ((user_rw_flags & (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN) != 0ULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		alloc_flags = alloc_flags | (uint32_t)ION_FLAG_WRITE_PORT;
	}

	if ((user_flags & (uint64_t)HB_MEM_USAGE_CACHED) != 0ULL) {
		alloc_flags |= ((uint32_t)ION_FLAG_CACHED | (uint32_t)ION_FLAG_CACHED_NEEDS_SYNC);
	}

	if ((user_flags & (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED) != 0ULL) {
		alloc_flags |= (uint32_t)ION_FLAG_INITIALIZED;
	} else if ((user_flags & (uint64_t)HB_MEM_USAGE_MAP_UNINITIALIZED) != 0ULL) {
		alloc_flags |= (uint32_t)ION_FLAG_UNINITIALIZED;
	} else {
		//do nothing
		;
	}

	if ((user_flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0ULL) {
		alloc_flags |= (uint32_t)ION_FLAG_USE_POOL;
	}

	// alloc flag's high 16 bit meaning:
	// xxxx (vpu/jpu type id)xxxx xx(vpu/jpu instance id)xx xxxx(vpu/jpu memory
	// type)
	//alloc_flags |= (ionType << 12 | instIndex << 6 | memoryType) << 16;

	// now we can only set the module type to bpu to make the heap mask work
	// we should fix this
	user_flags = ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_HW_MASK);
	switch (user_flags) {
		case (uint64_t)HB_MEM_USAGE_HW_CIM:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_CIM << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_PYRAMID:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_PYRAMID << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_GDC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_GDC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_STITCH:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_STITCH << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_OPTICAL_FLOW:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_OPTICAL_FLOW << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_BPU:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_BPU << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_BPU << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_ISP:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_ISP << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_DISPLAY:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_DISPLAY << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_VIDEO_CODEC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_VIDEO_CODEC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_JPEG_CODEC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_JPEG_CODEC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_VDSP:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_VDSP << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_GDC_OUT:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_GDC_OUT << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_IPC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_IPC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_PCIE:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_PCIE << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_YNR:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_YNR << ION_MEM_TYPE_BIT_SHIFT);
			break;
		default:
			if (((uint64_t)flags >> PRIVATE_USER_MODULE_MEM_BIT_SHIFT) != 0ULL) {
				alloc_flags |= (uint32_t)(((uint64_t)flags >> PRIVATE_USER_MODULE_MEM_BIT_SHIFT) << ION_MEM_TYPE_BIT_SHIFT);
			} else {
				alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
					((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
			}
			break;
	}

	return alloc_flags;
}

//read and write flag
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the map flag
 *
 * @param[in] flags: the alloc flag
 *
 * @retval map_prot: succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_get_map_flag(int64_t flags)
{
	int32_t map_prot = PROT_NONE;
	uint64_t user_flags = ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_CPU_READ_MASK) |
		((uint64_t)flags & (uint64_t)HB_MEM_USAGE_CPU_WRITE_MASK);

	if (((user_flags & (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN) != 0ULL)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		map_prot = (uint32_t)map_prot | (uint32_t)PROT_READ;
	}
	if ((user_flags & (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN) != 0ULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		map_prot = (uint32_t)map_prot | (uint32_t)PROT_WRITE;
	}

	if (((uint64_t)flags & (uint64_t)HB_MEM_USAGE_CACHED) == 0ULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		map_prot = (uint32_t)map_prot | (uint32_t)PROT_NOCACHE;
	}

	return map_prot;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the aligne flag
 *
 * @param[in] flags: the alloc flag
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t mem_get_ion_align_flag(int64_t flags)
{
	uint32_t align;
	uint64_t align_flags = (uint64_t)flags & (uint64_t)HB_MEM_USAGE_ALIGN_MASK;

	if ((uint64_t)align_flags == (uint64_t)HB_MEM_USAGE_ALLOC_ALIGN_0x10) {/* PRQA S 2995,2991 */
		align = DEFAULT_ION_ALIGNMENT;
	} else if (((uint64_t)align_flags & (uint64_t)HB_MEM_USAGE_ALLOC_ALIGN_0x20) != 0ULL) {
		align = ION_ALIGNMENT_0X20;
	} else if (((uint64_t)align_flags & (uint64_t)HB_MEM_USAGE_ALLOC_ALIGN_0x40) != 0ULL) {
		align = ION_ALIGNMENT_0X40;
	} else if (((uint64_t)align_flags & (uint64_t)HB_MEM_USAGE_ALLOC_ALIGN_0x80) != 0ULL) {
		align = ION_ALIGNMENT_0X80;
	} else if (((uint64_t)align_flags & (uint64_t)HB_MEM_USAGE_ALLOC_ALIGN_0x100) != 0ULL) {
		align = ION_ALIGNMENT_0X100;
	} else {
		align = DEFAULT_ION_ALIGNMENT;
	}

	return align;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief alloc memory
 *
 * @param[in] fd: the file descriptor
 * @param[in] len: the memory size
 * @param[in] align: the page align
 * @param[in] heap_mask: the heap type
 * @param[in] flags: the memory flags
 * @param[out] handle: the ion user handle
 * @param[out] share_hd: the ion share handle
 *
 * @retval "=0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_ion_alloc_internal(int32_t fd, size_t len, size_t align, uint32_t heap_mask,
				uint32_t flags, ion_user_handle_t *handle, ion_share_handle_t *share_hd)
{
	int32_t ret;
	struct ion_allocation_data data = {
		.len = len,
		.align = align,
		.heap_mask = heap_mask,
		.flags = flags,
	};

	if (handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid handle!\n", MEM_TAG, __FUNCTION__, __LINE__);
		return -EINVAL;
	}
	
    MEMLOG(TRACE, "%s <%s:%d> mem_ion_alloc_internal, flags = 0x%x!\n", 
        MEM_TAG, __FUNCTION__, __LINE__, flags);
        
	ret = ioctl(fd, ION_IOC_ALLOC, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_ALLOC(ret=%s, %d)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret), ret);
		MEMLOG(ERR, "len=%d, align=%d, heap_mask=0x%x, flags=0x%x!\n",
			len, align, heap_mask, flags);
		return ret;
	}

	*handle = data.handle;
	*share_hd = data.sh_handle;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief increase the ion user handle ref count
 *
 * @param[in] fd: the file descriptor
 * @param[out] handle: the ion user handle
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void mem_osal_allocator_inc_ref(int32_t fd, mem_osal_alloc_handle_t * handle)
{
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(WARN, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL ) ? *handle : 0ULL);
	} else {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		new_handle = (mem_ion_handle_t *) *handle;
		__sync_fetch_and_add(&new_handle->ref_cnt, 1);/* PRQA S 3335 */
	}
}
#ifdef CONFIG_HOBOT_HBMEM_PAC
static int32_t mem_alloc_from_pc(uint64_t size, mem_ion_handle_t *new_handle,
			int32_t map_prot, int32_t flags, off_t offset)
{
	int32_t ret = 0;
	struct hbmem_cmd_data cmd_data = {
		.size = size,
		.share_fd = new_handle->share_fd,
	};
	//share_fd replace by pc alloc fd
	char devname[HOBOT_MAX_DEV_NAME_LEN] = {0};
	char *pac_bus_id;
	pac_bus_id = getenv(ENV_HBMEM_PAC_BUS_ID);
	(void)snprintf(devname, HOBOT_MAX_DEV_NAME_LEN, "/dev/hbmem_pac%s", pac_bus_id);

	//new_handle->share_fd = open("/dev/hbmem_pac1c", O_RDWR);
	new_handle->share_fd = open(devname, O_RDWR);
    if (new_handle->share_fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to open hbmem pac(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, new_handle->share_fd);
		new_handle->share_fd = cmd_data.share_fd;
        return HB_MEM_ERR_INSUFFICIENT_MEM;
    }

    ret = ioctl(new_handle->share_fd, HOBOT_HBMEM_PMEM_IOC_ALLOC_MEM, &cmd_data);
    if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate memory from pc(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
        //close(new_handle->share_fd);
        return HB_MEM_ERR_INSUFFICIENT_MEM;
    }
    new_handle->paddr_pc = cmd_data.phys;

    new_handle->vaddr = (uint64_t)mmap(0, size, map_prot, flags, new_handle->share_fd, offset);
    if ((void *)new_handle->vaddr == MAP_FAILED) {
        ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap memory from pc(ret=%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(ret));
        //close(new_handle->share_fd);
        return HB_MEM_ERR_INVALID_PARAMS;
    }
	return ret;
}
#endif

static void mem_get_permission_flags(uint32_t flags, int64_t *permission_flags)
{
	uint64_t per_flags = 0ULL;

	if ((flags & MEM_READ_FLAG) != 0U) {
		per_flags |= (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN;
	}

	if ((flags & MEM_WRITE_FLAG) != 0U) {
		per_flags |= (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN;
		per_flags |= (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	*permission_flags = per_flags;
}

static int32_t mem_osal_get_permission(int32_t fd, int32_t share_id, int64_t *permission_flags)
{
	int32_t ret = 0;
	uint32_t ion_owner_flags = 0, ion_group_flags = 0, ion_other_flags = 0;
	uint32_t ion_pid_flags = 0;

	struct ion_permission_data data = {
		.share_id = share_id,
	};

	ret = ioctl(fd, ION_IOC_PERMISSION_GET, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_PERMISSION_SET(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	ion_pid_flags = data.pid_flags;
	ion_owner_flags = data.owner_flags;
	ion_group_flags = data.group_flags;
	ion_other_flags = data.other_flags;

	MEMLOG(TRACE, "%s <%s:%d> owner_flags:0x%x, group_flags:0x%x, other_flags:0x%x!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ion_owner_flags, ion_group_flags, ion_other_flags);

	if (ion_pid_flags != 0U) {
		mem_get_permission_flags(ion_pid_flags, permission_flags);
	} else if (ion_owner_flags != 0U) {
		mem_get_permission_flags(ion_owner_flags, permission_flags);
	} else if (ion_group_flags != 0U) {
		mem_get_permission_flags(ion_group_flags, permission_flags);
	} else if (ion_other_flags != 0U) {
		mem_get_permission_flags(ion_other_flags, permission_flags);
	} else {
		MEMLOG(ERR, "%s <%s:%d> invalid permission_flags, owner_flags:0x%x, group_flags:0x%x, other_flags:0x%x!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ion_owner_flags, ion_group_flags, ion_other_flags);
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Allocate mem_ion_handle structure and allocate buffer
 *
 * @param[in] fd: Handle obtained by opening/dev/ion
 * @param[in] size: alloc memory size
 * @param[in] flags: memory flags
 * @param[out] handle: Contains the virtual address, physical address, and related handle of the allocated memory.
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 * @retval "HB_MEM_ERR_INVALID_PARAMS": call mmap failed or call ion_phys failed

 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_alloc_handle_and_buf(int32_t fd, uint64_t size, int64_t flags,
				mem_ion_handle_t ** handle)
{
	int32_t ret, map_prot;
	uint32_t alloc_flags;
	uint32_t heap_mask;
	uint32_t data_align;
	mem_ion_handle_t * new_handle;
	size_t size_phy = 0UL;
	int64_t permission_flags;

#ifdef CONFIG_HOBOT_HBMEM_PAC
	if (((uint64_t)flags & HB_MEM_USAGE_CACHED) == 0) {
		MEMLOG(ERR, "%s <%s:%d> Can only alloc cacheable memory!!.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
#endif

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_handle = (mem_ion_handle_t *)malloc(sizeof(mem_ion_handle_t));/* PRQA S 5118,2707 */
	if (new_handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate ion handle.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_handle, 0x00, sizeof(*new_handle));

	heap_mask = mem_get_ion_heap_mask(flags);

	alloc_flags = mem_get_ion_flag(flags);

	map_prot = mem_get_map_flag(flags);

	data_align =  mem_get_ion_align_flag(flags);

	new_handle->flag = (int64_t)alloc_flags;
	if ((alloc_flags & (uint32_t)ION_FLAG_CACHED) != 0U) {
		new_handle->cached = 1;
	}
	ret = mem_ion_alloc_internal(fd, size, data_align, heap_mask,
			alloc_flags, &new_handle->hb_ion_handle, &new_handle->share_hd);
	if (ret != 0) {
		(void)mem_free_handle_and_buf(fd, new_handle);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate ion memory(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		if (ret == -EMFILE) {
			return HB_MEM_ERR_TOO_MANY_FD;
		}
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	new_handle->size = size;

	ret = ion_share_and_phys(fd, new_handle->hb_ion_handle, &new_handle->share_fd, (void **)&new_handle->paddr, &size_phy);
	if (ret != 0) {
		(void)mem_free_handle_and_buf(fd, new_handle);
		MEMLOG(ERR, "%s <%s:%d> Fail to share ion memory or get ion memory physical(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		if (ret == -EMFILE) {
			return HB_MEM_ERR_TOO_MANY_FD;
		}
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (new_handle->share_fd == 0) {
		MEMLOG(WARN, "%s <%s:%d> ******************* ion_share_and_phys returned share_fd(%d)! **************************\n",
			MEM_TAG, __FUNCTION__, __LINE__, new_handle->share_fd);
	}

#ifndef CONFIG_HOBOT_HBMEM_PAC
    //size为用户原始大小，size_phy为ion驱动page对齐后的大小
    if (size != size_phy) {
        MEMLOG(TRACE, "%s <%s:%d> size is 0x%lx, but size_phy is 0x%lx.\n", MEM_TAG, __FUNCTION__, __LINE__, size, size_phy);
    }

	new_handle->common_fd = new_handle->share_fd;
	ret = mem_osal_get_permission(fd, new_handle->share_hd, &permission_flags);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> mem_osal_get_permission failed.\n", MEM_TAG, __FUNCTION__, __LINE__);
		(void)mem_free_handle_and_buf(fd, new_handle);
		return ret;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	map_prot = mem_get_map_flag(((uint64_t)permission_flags | ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_CACHED)));
	MEMLOG(TRACE, "mem_get_map_flag, map_port:0x%x, permission_flags:0x%lx\n", map_prot, permission_flags);
	ret = mem_map_vaddr_priv_with_fd(new_handle->share_fd, size, &new_handle->vaddr, map_prot, flags);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> mem_map_vaddr_priv_with_fd failed ret(%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, ret);
		(void)mem_free_handle_and_buf(fd, new_handle);
		return ret;
	}
#endif
#ifdef CONFIG_HOBOT_HBMEM_PAC
	ret = mem_alloc_from_pc(size, new_handle, map_prot, MAP_SHARED, 0);
	if (ret != 0) {
		(void)mem_free_handle_and_buf(fd, new_handle);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate memory from pc(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
#endif

	__sync_fetch_and_add(&new_handle->ref_cnt, 1);
	*handle = new_handle;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free buffer and free mem_ion_handle structure
 *
 * @param[in] fd: Handle obtained by opening/dev/ion
 * @param[in] handle: Contains the virtual address, physical address, and related handle of the allocated memory.
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_free_handle_and_buf(int32_t fd,
				mem_ion_handle_t * handle)
{
	int32_t ret = 0, ret2 = 0;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if ((handle->vaddr != 0ULL) && ((void *)handle->vaddr != MAP_FAILED)) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ret = munmap((void *)handle->vaddr, handle->size);
		if (ret != 0) {
			ret = errno;
			MEMLOG(ERR, "%s <%s:%d> Fail to unmap virtual address(0x%llx, %llu)(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__, handle->vaddr, handle->size, strerror(ret));
		}
	}

	if (handle->common_fd > 0) {
		//ret = close(handle->share_fd);
		ret = close(handle->common_fd);
		if (ret != 0) {
			ret = errno;
			MEMLOG(ERR, "%s <%s:%d> Fail to close fd %d(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__, handle->share_fd, strerror(ret));
		}
	}
	if ((handle->hb_ion_handle != 0) && (handle->pool_buf == 0)) {
		ret2 = ion_free(fd, handle->hb_ion_handle);
		if (ret2 != 0) {
			if ((handle->share_fd > 0) && (ret == 0)) {
				MEMLOG(WARN, "%s <%s:%d> Fail to free ion handle 0x%llx(%s). It maybe have been freed.\n",
					MEM_TAG, __FUNCTION__, __LINE__, handle->hb_ion_handle, strerror(-ret2));
			} else {
				MEMLOG(WARN, "%s <%s:%d> Fail to free ion handle 0x%llx(%s).\n",
					MEM_TAG, __FUNCTION__, __LINE__, handle->hb_ion_handle, strerror(-ret2));
				ret = ret2;
			}
		}
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(handle);/* PRQA S 5118 */

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief decrease the ion user handle ref count
 *
 * @param[in] fd: the file descriptor
 * @param[out] handle: the ion user handle
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_allocator_dec_ref(int32_t fd, mem_osal_alloc_handle_t * handle)
{
	int32_t ret = 0;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(WARN, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		ret = HB_MEM_ERR_INVALID_PARAMS;
	} else {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		mem_ion_handle_t * new_handle = (mem_ion_handle_t *) *handle;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		int32_t ref_cnt = __sync_sub_and_fetch(&new_handle->ref_cnt, 1);/* PRQA S 3335 */
		MEMLOG(TRACE, "%s <%s:%d> ref_cnt: %d.\n", MEM_TAG, __FUNCTION__, __LINE__, ref_cnt);
		if (ref_cnt == 0) {
			ret = mem_free_handle_and_buf(fd, new_handle);
		}
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Allocate mem_ion_handle structure and allocate buffer
 *
 * @param[in] fd: Handle obtained by opening/dev/ion
 * @param[in] size: alloc memory size
 * @param[in] flags: memory flags
 * @param[out] buf: the common buffer
 * @param[out] handle: Contains the virtual address, physical address, and related handle of the allocated memory.
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 * @retval "HB_MEM_ERR_INVALID_PARAMS": call mmap failed or call ion_phys failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_alloc_com_buf(int32_t fd, uint64_t size, int64_t flags,
			hb_mem_common_buf_t * buf, mem_osal_alloc_handle_t * handle)
{
	int32_t ret;
	mem_ion_handle_t * new_handle = NULL;

	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL handle ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_alloc_handle_and_buf(fd, size, flags, &new_handle);
	if ((ret != 0) || (new_handle == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate handle and buf(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	buf->size = size;
	buf->fd = new_handle->share_fd; //qnx里，share_fd来自typed memory，取代linux dma_buf fd
	buf->share_id = new_handle->share_hd;
	buf->flags = flags;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buf->virt_addr = (uint8_t *)new_handle->vaddr;
	buf->phys_addr = new_handle->paddr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle = (mem_osal_alloc_handle_t)new_handle;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free buffer and free mem_ion_handle structure
 *
 * @param[in] fd: Handle obtained by opening/dev/ion
 * @param[in] buf: the common buffer
 * @param[in] handle: Contains the virtual address, physical address, and related handle of the allocated memory.
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_free_com_buf(int32_t fd,
			hb_mem_common_buf_t * buf, mem_osal_alloc_handle_t * handle)
{
	int32_t ret = 0;

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL handle ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_osal_allocator_dec_ref(fd, handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free handle and buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the rgb info
 *
 * @param[in] w: Image width
 * @param[in] h: Image height
 * @param[in] format: Image format, divided into RGB and YUV
 * @param[in] stride: Image horizontal span
 * @param[in] vstride: Image vertical span
 * @param[out] planes: the planes
 * @param[out] luma_size: the luma size
 * @param[out] total_size: the total size
 *
 * @retval "0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_get_rgb_info(int32_t w, int32_t h, int32_t format, int32_t stride, int32_t vstride,
				int32_t *planes, size_t *luma_size, size_t *total_size)
{
	int32_t ret = 0, width, height, bpp;

	*planes = 1;

	switch (format) {
		case (int32_t)MEM_PIX_FMT_RGB565:
			bpp = 2;
			break;
		case (int32_t)MEM_PIX_FMT_RGB24:
		case (int32_t)MEM_PIX_FMT_BGR24:
			bpp = 3;
			break;
		case (int32_t)MEM_PIX_FMT_ARGB:
		case (int32_t)MEM_PIX_FMT_RGBA:
		case (int32_t)MEM_PIX_FMT_ABGR:
		case (int32_t)MEM_PIX_FMT_BGRA:
			bpp = 4;
			break;
		default:
			bpp = 0;
			break;
	}

	width = (0 != stride) ? stride : (w * bpp);
	height = (0 != vstride) ? vstride : h;

	*luma_size = (size_t)width * (size_t)height;
	*total_size = *luma_size;

	return ret;
}

// we should do alignment for w and h???
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Memory size required to allocate pixel format @ flags
 *
 * @param[in] fd: Handle obtained by opening/dev/ion
 * @param[in] w: Image width
 * @param[in] h: Image height
 * @param[in] format: Image format, divided into RGB and YUV
 * @param[in] flags: buffer flags
 * @param[in] stride: Image horizontal span
 * @param[in] vstride: Image vertical span
 * @param[out] buf: graphic buffer
 * @param[out] handle0: graphic handle0
 * @param[out] handle1: NULL
 * @param[out] handle2: NULL
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_PARAMS": Invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_alloc_rgb_buf(int32_t fd, hb_mem_graphic_buf_t *in_buf,
		hb_mem_graphic_buf_t * buf, mem_osal_alloc_handle_t * handle0,
		mem_osal_alloc_handle_t * handle1,
		mem_osal_alloc_handle_t * handle2)
{
	int32_t ret, planes;
	size_t luma_size, total_size;
	mem_ion_handle_t * new_handle = NULL;
	int32_t w, h;
	int32_t format;
	int64_t flags;
	int32_t stride, vstride;

	w = in_buf->width;
	h = in_buf->height;
	format = in_buf->format;
	flags = in_buf->flags;
	stride = in_buf->stride;
	vstride = in_buf->vstride;

	(void)mem_osal_get_rgb_info(w, h, format, stride, vstride,
		&planes, &luma_size, &total_size);
	if ((planes == 0) || (luma_size == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid format %d(planes=%d or luma_size=%llu).\n",
			MEM_TAG, __FUNCTION__, __LINE__, format, planes, luma_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_alloc_handle_and_buf(fd, total_size, flags, &new_handle);
	if ((ret != 0) || (new_handle == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate handle and buf(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return (0 != ret) ? ret : HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	(void)memset(buf, 0x00, sizeof(*buf));
	buf->plane_cnt = planes;
	buf->size[0] = total_size;
	buf->fd[0] = new_handle->share_fd;
	buf->fd[1] = -1;
	buf->fd[2] = -1;
	buf->share_id[0] = new_handle->share_hd;
	buf->flags = flags;
	buf->format = format;
	buf->width = w;
	buf->height = h;
	buf->stride = stride;
	buf->vstride = vstride;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buf->virt_addr[0] = (uint8_t *)new_handle->vaddr;
	buf->phys_addr[0] = new_handle->paddr;
	buf->is_contig = 1;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle0 = (mem_osal_alloc_handle_t)new_handle;
	*handle1 = 0;
	*handle2 = 0;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the yuv info
 *
 * @param[in] w: Image width
 * @param[in] h: Image height
 * @param[in] format: Image format, divided into RGB and YUV
 * @param[in] stride: Image horizontal span
 * @param[in] vstride: Image vertical span
 * @param[out] planes: the planes
 * @param[out] luma_size: the luma size
 * @param[out] chroma_size: the chroma size
 * @param[out] total_size: the total size
 *
 * @retval "0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t mem_osal_get_ycbcr_info(hb_mem_graphic_buf_t *in_buf,
				int32_t *planes, size_t *luma_size, size_t *chroma_size,
				size_t * total_size)
{
	int32_t ret = 0, width, height, w, h;
	int32_t format;
	int32_t stride, vstride;

	w = in_buf->width;
	h = in_buf->height;
	format = in_buf->format;
	stride = in_buf->stride;
	vstride = in_buf->vstride;

	width = (0 != stride) ? stride : w;
	height = (0 != vstride) ? vstride : h;

	switch (format) {
		case (int32_t)MEM_PIX_FMT_YUV420P:
			*luma_size = (size_t)width * (size_t)height;
			*chroma_size = *luma_size / 4ULL;
			*planes = 3;
			break;
		case (int32_t)MEM_PIX_FMT_NV12:
		case (int32_t)MEM_PIX_FMT_NV21:
			*luma_size = (size_t)width * (size_t)height;
			*chroma_size = *luma_size / 2ULL;
			*planes = 2;
			break;
		case (int32_t)MEM_PIX_FMT_YUV422P:
			*luma_size = (size_t)width * (size_t)height;
			*chroma_size = *luma_size / 2ULL;
			*planes = 3;
			break;
		case (int32_t)MEM_PIX_FMT_NV16:
		case (int32_t)MEM_PIX_FMT_NV61:
			*luma_size = (size_t)width * (size_t)height;
			*chroma_size = *luma_size;
			*planes = 2;
			break;
		case (int32_t)MEM_PIX_FMT_YUYV422:
		case (int32_t)MEM_PIX_FMT_YVYU422:
		case (int32_t)MEM_PIX_FMT_UYVY422:
		case (int32_t)MEM_PIX_FMT_VYUY422:
			width = (0 != stride) ? stride : (w * 2);
			*luma_size = (size_t)width * (size_t)height;
			*planes = 1;
			break;
		case (int32_t)MEM_PIX_FMT_YUV444:
			width = (0 != stride) ? stride : (w * 3);
			*luma_size = (size_t)width * (size_t)height;
			*planes = 1;
			break;
		case (int32_t)MEM_PIX_FMT_YUV444P:
			*luma_size = (size_t)width * (size_t)height;
			*chroma_size = *luma_size;
			*planes = 3;
			break;
		case (int32_t)MEM_PIX_FMT_NV24:
		case (int32_t)MEM_PIX_FMT_NV42:
			*luma_size = (size_t)width * (size_t)height;
			*chroma_size = *luma_size * 2ULL;
			*planes = 2;
			break;
		case (int32_t)MEM_PIX_FMT_YUV440P:
			*luma_size = (size_t)width * (size_t)height;
			*chroma_size = *luma_size / 2ULL;
			*planes = 3;
			break;
		case (int32_t)MEM_PIX_FMT_YUV400:
			*luma_size = (size_t)width * (size_t)height;
			*planes = 1;
			break;
		case (int32_t)MEM_PIX_FMT_YUV420P_10_8_8:
		case (int32_t)MEM_PIX_FMT_YUV420P_12_8_8:
			width = (0 != stride) ? stride : (w * 2);
			*luma_size = (size_t)width * (size_t)height;
			*chroma_size = *luma_size / 8ULL;
			*planes = 3;
			break;
		case (int32_t)MEM_PIX_FMT_NV12_10_8_8:
		case (int32_t)MEM_PIX_FMT_NV12_12_8_8:
			width = (0 != stride) ? stride : (w * 2);
			*luma_size = (size_t)width * (size_t)height;
			*chroma_size = *luma_size / 4ULL;
			*planes = 2;
			break;
		case (int32_t)MEM_PIX_FMT_NV16_10_8_8:
		case (int32_t)MEM_PIX_FMT_NV16_12_8_8:
			width = (0 != stride) ? stride : (w * 2);
			*luma_size = (size_t)width * (size_t)height;
			*chroma_size = *luma_size / 2ULL;
			*planes = 2;
			break;
		default:
			*luma_size = 0;
			*planes = 0;
			break;
	}

	if (*planes != 0) {
		*total_size = *luma_size + (((size_t)*planes -1U) * (*chroma_size));
	} else {
		*total_size = 0;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Memory size required to allocate pixel format @ flags
 *
 * @param[in] fd: Handle obtained by opening/dev/ion
 * @param[in] w: Image width
 * @param[in] h: Image height
 * @param[in] format: Image format, divided into RGB and YUV
 * @param[in] flags: buffer flags
 * @param[in] stride: Image horizontal span
 * @param[in] vstride: Image vertical span
 * @param[out] buf: graphic buffer
 * @param[out] handle0: graphic handle0
 * @param[out] handle1: graphic handle0
 * @param[out] handle2: graphic handle0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_PARAMS": Invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_alloc_yuv_buf(int32_t fd, hb_mem_graphic_buf_t *in_buf,
		hb_mem_graphic_buf_t * buf, mem_osal_alloc_handle_t * handle0,
		mem_osal_alloc_handle_t * handle1,
		mem_osal_alloc_handle_t * handle2)
{
	int32_t ret = 0, planes = 0, i, j, count;
	size_t luma_size = 0, chroma_size = 0, total_size = 0, size;
	mem_ion_handle_t * new_handle[MAX_GRAPHIC_BUF_COMP] = { NULL, NULL, NULL};
	hb_mem_graphic_buf_t out_buf = { 0, };
	int32_t w, h;
	int32_t format;
	int64_t flags;
	int32_t stride, vstride;

	w = in_buf->width;
	h = in_buf->height;
	format = in_buf->format;
	flags = in_buf->flags;
	stride = in_buf->stride;
	vstride = in_buf->vstride;

	(void)mem_osal_get_ycbcr_info(in_buf, &planes, &luma_size, &chroma_size, &total_size);
	if ((planes == 0) || (luma_size == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid format %d(planes=%d or luma_size=%llu).\n",
			MEM_TAG, __FUNCTION__, __LINE__, format, planes, luma_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (((uint64_t)flags & (uint64_t)HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF) != 0ULL) {
		count = 1;
	} else {
		count = planes;
	}
	for (i = 0; i < MAX_GRAPHIC_BUF_COMP; i++) {
		out_buf.fd[i] = -1;
	}
	for (i = 0; i < planes; i++) {
		if (count == 1) {
			size = total_size;
		} else {
			size = (i == 0) ? luma_size : chroma_size;
		}
		if (i < count) {
			ret = mem_alloc_handle_and_buf(fd, size, flags, &new_handle[i]);
			if ((ret != 0) || (new_handle[i] == NULL)) {
				for (j = 0; j < i; j++) {
					(void)mem_free_handle_and_buf(fd, new_handle[j]);
					new_handle[j] = NULL;
				}
				MEMLOG(ERR, "%s <%s:%d> Fail to allocate handle and buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
				return (0 != ret) ? ret : HB_MEM_ERR_INSUFFICIENT_MEM;
			}
			out_buf.fd[i] = new_handle[i]->share_fd;
			out_buf.share_id[i] = new_handle[i]->share_hd;
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			out_buf.virt_addr[i] = (uint8_t *)new_handle[i]->vaddr;
			out_buf.phys_addr[i] = new_handle[i]->paddr;
		} else {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			out_buf.virt_addr[i] = (uint8_t *)(new_handle[0]->vaddr + luma_size + (((size_t)i - 1U) * chroma_size));
			out_buf.phys_addr[i] = new_handle[0]->paddr + luma_size + (((size_t)i - 1U) * chroma_size);
		}
		out_buf.size[i] = (i == 0) ? luma_size : chroma_size;
	}
	out_buf.plane_cnt = planes;
	out_buf.flags = flags;
	out_buf.format = format;
	out_buf.width = w;
	out_buf.height = h;
	out_buf.stride = stride;
	out_buf.vstride = vstride;
	out_buf.is_contig = (count == 1) ? 1 : 0;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle0 = (mem_osal_alloc_handle_t)new_handle[0];
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle1 = (mem_osal_alloc_handle_t)new_handle[1];
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle2 = (mem_osal_alloc_handle_t)new_handle[2];
	*buf = out_buf;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the raw info
 *
 * @param[in] w: Image width
 * @param[in] h: Image height
 * @param[in] format: Image format, divided into RGB and YUV
 * @param[in] stride: Image horizontal span
 * @param[in] vstride: Image vertical span
 * @param[out] planes: the planes
 * @param[out] luma_size: the luma size
 * @param[out] total_size: the total size
 *
 * @retval "0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t mem_osal_get_raw_info(int32_t w, int32_t h, int32_t format, int32_t stride, int32_t vstride,
				int32_t *planes, size_t *luma_size, size_t *total_size)
{
	int32_t ret = 0, width, height;

	height = (0 != vstride) ? vstride : h;

	switch (format) {
		case (int32_t)MEM_PIX_FMT_RAW8:
			width = (0 != stride) ? stride : w;
			break;
		case (int32_t)MEM_PIX_FMT_RAW10:
			width = (0 != stride) ? stride : (w * 10 / 8);
			break;
		case (int32_t)MEM_PIX_FMT_RAW12:
			width = (0 != stride) ? stride : (w * 12 / 8);
			break;
		case (int32_t)MEM_PIX_FMT_RAW14:
			width = (0 != stride) ? stride : (w * 14 / 8);
			break;
		case (int32_t)MEM_PIX_FMT_RAW16:
			width = (0 != stride) ? stride : (w * 2);
			break;
		case (int32_t)MEM_PIX_FMT_RAW20:
			width = (0 != stride) ? stride : (w * 20 / 8);
			break;
		case (int32_t)MEM_PIX_FMT_RAW24:
			width = (0 != stride) ? stride : (w * 3);
			break;
		default:
			width = 0;
			break;
	}

	*luma_size = (size_t)((size_t)width * (size_t)height);
	*total_size = *luma_size;
	*planes = 1;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Memory size required to allocate pixel format @ flags
 *
 * @param[in] fd: Handle obtained by opening/dev/ion
 * @param[in] w: Image width
 * @param[in] h: Image height
 * @param[in] format: Image format, divided into RGB and YUV
 * @param[in] flags: buffer flags
 * @param[in] stride: Image horizontal span
 * @param[in] vstride: Image vertical span
 * @param[out] buf: graphic buffer
 * @param[out] handle0: graphic handle0
 * @param[out] handle1: graphic handle0
 * @param[out] handle2: graphic handle0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_PARAMS": Invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_alloc_raw_buf(int32_t fd, hb_mem_graphic_buf_t *in_buf,
		hb_mem_graphic_buf_t * buf, mem_osal_alloc_handle_t * handle0,
		mem_osal_alloc_handle_t * handle1,
		mem_osal_alloc_handle_t * handle2)
{
	int32_t ret, planes;
	size_t luma_size, total_size;
	mem_ion_handle_t * new_handle = NULL;
	int32_t w, h;
	int32_t format;
	int64_t flags;
	int32_t stride, vstride;

	w = in_buf->width;
	h = in_buf->height;
	format = in_buf->format;
	flags = in_buf->flags;
	stride = in_buf->stride;
	vstride = in_buf->vstride;

	(void)mem_osal_get_raw_info(w, h, format, stride, vstride,
		&planes, &luma_size, &total_size);
	if ((planes == 0) || (luma_size == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid format %d(planes=%d or luma_size=%llu).\n",
			MEM_TAG, __FUNCTION__, __LINE__, format, planes, luma_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_alloc_handle_and_buf(fd, total_size, flags, &new_handle);
	if ((ret != 0) || (new_handle == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate handle and buf(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return (0 != ret) ? ret : HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	(void)memset(buf, 0x00, sizeof(*buf));
	buf->plane_cnt = planes;
	buf->size[0] = total_size;
	buf->fd[0] = new_handle->share_fd;
	buf->fd[1] = -1;
	buf->fd[2] = -1;
	buf->share_id[0] = new_handle->share_hd;
	buf->flags = flags;
	buf->format = format;
	buf->width = w;
	buf->height = h;
	buf->stride = stride;
	buf->vstride = vstride;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buf->virt_addr[0] = (uint8_t *)new_handle->vaddr;
	buf->phys_addr[0] = new_handle->paddr;
	buf->is_contig = 1;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle0 = (mem_osal_alloc_handle_t)new_handle;
	*handle1 = 0;
	*handle2 = 0;

	return 0;
}

static int32_t mem_osal_alloc_graph_buf_params_check(hb_mem_graphic_buf_t *in_buf,
		hb_mem_graphic_buf_t * buf, mem_osal_alloc_handle_t * handle0,
		mem_osal_alloc_handle_t * handle1,
		mem_osal_alloc_handle_t * handle2)
{
	int32_t ret = 0;
	int32_t w, h;
	int32_t format;
	int32_t stride, vstride;

	w = in_buf->width;
	h = in_buf->height;
	format = in_buf->format;
	stride = in_buf->stride;
	vstride = in_buf->vstride;

	if ((w < 0) || (h < 0)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid w %d or h %d\n",
			MEM_TAG, __FUNCTION__, __LINE__, w, h);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if ((stride < 0) || ((stride != 0) && (stride < w))) {
		MEMLOG(ERR, "%s <%s:%d> Invalid stride %d. Should be 0 or [%d, )\n",
			MEM_TAG, __FUNCTION__, __LINE__, stride, w);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if ((vstride < 0) || ((vstride != 0) && (vstride < h))) {
		MEMLOG(ERR, "%s <%s:%d> Invalid stride %d. Should be 0 or [%d, )\n",
			MEM_TAG, __FUNCTION__, __LINE__, vstride, h);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if ((format <= (int32_t)MEM_PIX_FMT_NONE) || (format >= (int32_t)MEM_PIX_FMT_TOTAL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid format %d. Should be (%d, %d)\n",
			MEM_TAG, __FUNCTION__, __LINE__, format, MEM_PIX_FMT_NONE, MEM_PIX_FMT_TOTAL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if ((handle0 == NULL) || (handle1 == NULL) || (handle2 == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL handle ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Allocate memory according to image format
 *
 * @param[in] fd: Handle obtained by opening/dev/ion
 * @param[in] w: Image width
 * @param[in] h: Image height
 * @param[in] format: Image format, divided into RGB and YUV
 * @param[in] flags: buffer flags
 * @param[in] stride: Image horizontal span
 * @param[in] vstride: Image vertical span
 * @param[out] buf: graphic buffer
 * @param[out] handle0: graphic handle0
 * @param[out] handle1: graphic handle1
 * @param[out] handle2: graphic handle2
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_PARAMS": Invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mem_osal_alloc_graph_buf(int32_t fd, hb_mem_graphic_buf_t *in_buf,
		hb_mem_graphic_buf_t * buf, mem_osal_alloc_handle_t * handle0,
		mem_osal_alloc_handle_t * handle1,
		mem_osal_alloc_handle_t * handle2)
{
	int32_t ret = 0;
	int32_t format;

	ret = mem_osal_alloc_graph_buf_params_check(in_buf, buf, handle0, handle1, handle2);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid parameters.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return ret;
	}

	format = in_buf->format;
	if (format <= (int32_t)MEM_PIX_FMT_BGRA) {
		ret = mem_alloc_rgb_buf(fd, in_buf, buf,
				handle0, handle1, handle2);
	} else if (format <= (int32_t)MEM_PIX_FMT_YUV400) {
		ret = mem_alloc_yuv_buf(fd, in_buf, buf,
				handle0, handle1, handle2);
	} else if (format <= (int32_t)MEM_PIX_FMT_RAW24) {
		ret = mem_alloc_raw_buf(fd, in_buf, buf,
				handle0, handle1, handle2);
	} else {
		ret = mem_alloc_yuv_buf(fd, in_buf, buf,
				handle0, handle1, handle2);
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free the graph buffer
 *
 * @param[in] fd: Handle obtained by opening/dev/ion
 * @param[in] buf: graphic buffer
 * @param[in] handle0: graphic handle0
 * @param[in] handle1: graphic handle1
 * @param[in] handle2: graphic handle2
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 * @retval "HB_MEM_ERR_INVALID_PARAMS": Invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_free_graph_buf(int32_t fd,
		hb_mem_graphic_buf_t * buf, mem_osal_alloc_handle_t * handle0,
		mem_osal_alloc_handle_t * handle1,
		mem_osal_alloc_handle_t * handle2)
{
	int32_t ret = 0;

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if ((handle0 == NULL) || (*handle0 == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle0, (handle0 != NULL) ? *handle0 : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_osal_allocator_dec_ref(fd, handle0);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free handle and buf fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, buf->fd[0]);
		//return ret;
	}

	if ((handle1 != NULL) && (*handle1 != 0ULL)) {
		ret = mem_osal_allocator_dec_ref(fd, handle1);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to free handle and buf fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, buf->fd[1]);
			//return ret;
		}
	}

	if ((handle2 != NULL) && (*handle2 != 0ULL)) {
		ret = mem_osal_allocator_dec_ref(fd, handle2);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to free handle and buf fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, buf->fd[2]);
			//return ret;
		}
	}

	return ret;
}

#ifdef CONFIG_HOBOT_HBMEM_PAC
int32_t mem_osal_invalidate_pac_buf(int32_t fd, mem_osal_alloc_handle_t *handle,
			uint64_t phys_addr, uint64_t offset, size_t len)
{
	int32_t ret = 0;
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, handle ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	new_handle = (mem_ion_handle_t *) *handle;
	if (new_handle->cached == 0) {
		MEMLOG(WARN, "%s <%s:%d> No need to do invalidate for uncached buffer.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return 0;
	}
	//dma copy total buffer from EP to RC
	ret = ion_cache_invalid(fd, new_handle->hb_ion_handle,
			(void *)(phys_addr),
			(void *)(new_handle->paddr_pc + (uint64_t)offset), len);
	if (ret != 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to invalidate memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(ret));
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (new_handle->share_fd > 0) {
		ret = ioctl(new_handle->share_fd, HOBOT_HBMEM_PMEM_IOC_INVAILD_MEM);
	} else if (new_handle->pool_buffer_fd > 0) {
		ret = ioctl(new_handle->pool_buffer_fd, HOBOT_HBMEM_PMEM_IOC_INVAILD_MEM);
	}
    if (ret < 0) {
        //hbmem_err("ioctl invaild handle fail\n");
		MEMLOG(ERR, "%s <%s:%d> Fail to invalidate memory(%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
        return HB_MEM_ERR_INVALID_PARAMS;
    }

	return ret;
}

int32_t mem_osal_flush_pac_buf(int32_t fd, mem_osal_alloc_handle_t *handle,
			uint64_t phys_addr, uint64_t offset, size_t len)
{
	int32_t ret = 0;
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, handle ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	new_handle = (mem_ion_handle_t *) *handle;
	if (new_handle->cached == 0) {
		MEMLOG(WARN, "%s <%s:%d> No need to do flush for uncached buffer.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	if (new_handle->share_fd > 0) {
		ret = ioctl(new_handle->share_fd, HOBOT_HBMEM_PMEM_IOC_FLUSH_MEM);
	} else if (new_handle->pool_buffer_fd > 0) {
		ret = ioctl(new_handle->pool_buffer_fd, HOBOT_HBMEM_PMEM_IOC_FLUSH_MEM);
	}
    if (ret < 0) {
        //hbmem_err("ioctl flush handle fail\n");
		MEMLOG(WARN, "%s <%s:%d> No need to do flush for uncached buffer.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
        return HB_MEM_ERR_INVALID_PARAMS;
    }

	ret = ion_cache_flush(fd, new_handle->hb_ion_handle,
			(void *)(phys_addr),
			(void *)(new_handle->paddr_pc + offset), len);
	if (ret != 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to flush memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(ret));
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}
#endif

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief invalidate buffer by fd
 *
 * @param[in] fd: file descriptor
 * @param[in] handle: the ion user handle
 * @param[in] phys_addr: the physical address
 * @param[in] virt_addr: the virtual address
 * @param[in] len: the invalidate size
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_invalidate_buf(int32_t fd, mem_osal_alloc_handle_t *handle,
			uint64_t phys_addr, uint64_t virt_addr, size_t len)
{
	int32_t ret = 0;
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *handle;
	if (new_handle->cached == 0) {
		MEMLOG(WARN, "%s <%s:%d> No need to do invalidate for uncached buffer.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	ret = ion_cache_invalid(fd, new_handle->hb_ion_handle,
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
			(void *)phys_addr, (void *)virt_addr, len);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to invalidate memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief flush buffer by fd
 *
 * @param[in] fd: file descriptor
 * @param[in] handle: the ion user handle
 * @param[in] phys_addr: the physical address
 * @param[in] virt_addr: the virtual address
 * @param[in] len: the flush size
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_flush_buf(int32_t fd, mem_osal_alloc_handle_t *handle,
			uint64_t phys_addr, uint64_t virt_addr, size_t len)
{
	int32_t ret = 0;
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *handle;
	if (new_handle->cached == 0) {
		MEMLOG(WARN, "%s <%s:%d> No need to do flush for uncached buffer.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	ret = ion_cache_flush(fd, new_handle->hb_ion_handle,
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
			(void *)phys_addr, (void *)virt_addr, len);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to flush memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Import the shared memory
 *
 * @param[in] fd: the file descriptor
 * @param[in] share_hd: input graphic buffer
 * @param[out] handle: output graphic buffer
 * @param[out] flags: the buffer flags
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_ion_import_internal(int32_t fd, int32_t share_hd, uint64_t phys_addr, uint64_t size,
									   ion_user_handle_t *handle, int64_t *flags)
{
	int32_t ret;

	struct ion_share_handle_data data = {
		.sh_handle = share_hd,
		.phys_addr = phys_addr,
		.size = size,
		.user_pid = {getpid(), gettid()}
	};
	if (handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid handle.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return -EINVAL;
	}
	if (flags == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid flags!\n", MEM_TAG, __FUNCTION__, __LINE__);
		return -EINVAL;
	}
	MEMLOG(TRACE, "%s <%s:%d> ioctl(ION_IOC_IMPORT_SHARE_ID): sh_handle=%d, phys_addr=0x%lx, size=%ld, user_pid=%ld:%ld.\n", \
		MEM_TAG, __FUNCTION__, __LINE__, share_hd, phys_addr, size, data.user_pid[0], data.user_pid[1]);
	ret = ioctl(fd, ION_IOC_IMPORT_SHARE_ID, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_IMPORT(ret=%d, %s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret, strerror(-ret));
		return ret;
	}
	*handle = data.handle;
	*flags = data.flags;
#ifdef CONFIG_HOBOT_HBMEM_PAC
	//the alloc flag in EP is uncacheable
	*flags |= (ION_FLAG_CACHED | ION_FLAG_CACHED_NEEDS_SYNC);
#endif

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief create new share fd corresponding the import buffer
 *
 * @param[in] fd: the file descriptor
 * @param[in] new_handle: the memory ion handle structure
 * @param[in] size: the import size
 * @param[in] map_prot: the memory attribute
 * @param[out] size_phy: the size of the input buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_share_ion_handle(int32_t fd, mem_ion_handle_t * new_handle,
				uint64_t size, int32_t map_prot, size_t *size_phy, int64_t flags)
{
	int32_t ret = 0;
	int64_t permission_flags;
	uint64_t input_rw_permission = 0ULL;
	uint64_t avail_rw_permission = 0ULL;

	ret = ion_share_and_phys(fd, new_handle->hb_ion_handle, &new_handle->share_fd, (void **)&new_handle->paddr, size_phy);
	if ((ret != 0) || (size > *size_phy)) {
		//ret = errno;
		(void)mem_free_handle_and_buf(fd, new_handle);
		if (ret == -EMFILE) {
			MEMLOG(ERR, "%s <%s:%d> Fail to share ion memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(EMFILE));
			ret = HB_MEM_ERR_TOO_MANY_FD;
		} else if (size > *size_phy) {
			MEMLOG(ERR, "%s <%s:%d> Invalid input size %llu. Should be (0, %llu].\n",
				MEM_TAG, __FUNCTION__, __LINE__, size, *size_phy);
			ret = HB_MEM_ERR_INVALID_PARAMS;
		} else {
			MEMLOG(ERR, "%s <%s:%d> Fail to share ion memory or get ion memory physical address(size %llu)(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, *size_phy, strerror(-ret));
			ret = HB_MEM_ERR_INVALID_PARAMS;
		}
		return ret;
	}
#ifdef CONFIG_HOBOT_HBMEM_PAC
	ret = mem_alloc_from_pc(*size_phy, new_handle, map_prot, MAP_SHARED, 0);
	if (ret != 0) {
		(void)mem_free_handle_and_buf(fd, new_handle);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate memory from pc(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
#else
	// TODO can we only map the region?
	new_handle->common_fd = new_handle->share_fd;
	ret = mem_osal_get_permission(fd, new_handle->share_hd, &permission_flags);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> mem_osal_get_permission failed.\n", MEM_TAG, __FUNCTION__, __LINE__);
		(void)mem_free_handle_and_buf(fd, new_handle);
		return ret;
	}

	avail_rw_permission = (uint64_t)permission_flags & ((uint64_t)HB_MEM_USAGE_CPU_READ_MASK | (uint64_t)HB_MEM_USAGE_CPU_WRITE_MASK);
	input_rw_permission = (uint64_t)flags & ((uint64_t)HB_MEM_USAGE_CPU_READ_MASK | (uint64_t)HB_MEM_USAGE_CPU_WRITE_MASK);
	if (((uint64_t)input_rw_permission & (uint64_t)HB_MEM_USAGE_CPU_WRITE_MASK) != 0ULL) {
		input_rw_permission = (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN;
	}

	if (avail_rw_permission < input_rw_permission) {
		MEMLOG(WARN, "%s <%s:%d> Import permissions are greater than available permissions, \
				import permissions:0x%lx, available permissions:0x%lx.\n", MEM_TAG, __FUNCTION__, __LINE__,
				((uint64_t)flags & ((uint64_t)HB_MEM_USAGE_CPU_READ_MASK | (uint64_t)HB_MEM_USAGE_CPU_WRITE_MASK)),
				avail_rw_permission);
		if (((uint64_t)flags & (uint64_t)HB_MEM_USAGE_STRICT_RW_PERMISSION) != 0ULL) {
			MEMLOG(ERR, "%s <%s:%d> Can't change permission when HB_MEM_USAGE_STRICT_RW_PERMISSION flags set.\n",
					MEM_TAG, __FUNCTION__, __LINE__);
			(void)mem_free_handle_and_buf(fd, new_handle);
			return HB_MEM_ERR_PERMISSION_ERR;
		}
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	map_prot = mem_get_map_flag(((uint64_t)permission_flags | ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_CACHED)) & (uint64_t)flags);
	ret = mem_map_vaddr_priv_with_fd(new_handle->share_fd, *size_phy, &new_handle->vaddr, map_prot, flags);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> mem_map_vaddr_priv_with_fd failed.\n", MEM_TAG, __FUNCTION__, __LINE__);
		(void)mem_free_handle_and_buf(fd, new_handle);
		return ret;
	}
#endif
	new_handle->size = *size_phy;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief alloc ion user handle and import the buffer
 *
 * @param[in] fd: the file descriptor
 * @param[in] share_id: the share id
 * @param[in] size: the import size
 * @param[in] flags: the memory flags
 * @param[out] handle: the ion user handle
 * @param[out] size_phy: the size of the input buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_alloc_handle_and_import_buf(int32_t fd, int32_t share_id,
				uint64_t phys_addr, uint64_t size, int64_t flags, mem_ion_handle_t ** handle, size_t *size_phy)
{
	int32_t ret = 0, map_prot;
	mem_ion_handle_t * new_handle;
	uint32_t alloc_flags;

	map_prot = mem_get_map_flag(flags);

	alloc_flags = mem_get_ion_flag(flags);

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_handle = (mem_ion_handle_t *)malloc(sizeof(mem_ion_handle_t));/* PRQA S 5118,2707 */
	if (new_handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate ion handle.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_handle, 0x00, sizeof(*new_handle));

	ret = mem_ion_import_internal(fd, share_id, phys_addr, size, &new_handle->hb_ion_handle, &new_handle->flag);
	if (ret != 0) {
		(void)mem_free_handle_and_buf(fd, new_handle);
		MEMLOG(ERR, "%s <%s:%d> Fail to import ion memory share id %d(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, share_id, ret);
		if (ret == EMFILE) {
			ret = HB_MEM_ERR_TOO_MANY_FD;
		} else {
			ret = HB_MEM_ERR_INVALID_PARAMS;
		}
		return ret;
	}

	// due to ion driver, we should only compare the low 16bit
	if (((uint64_t)alloc_flags & (uint64_t)ION_DRIVER_ALLOC_FLAG_MASK) != ((uint64_t)new_handle->flag & (uint64_t)ION_DRIVER_ALLOC_FLAG_MASK)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid allocation flags 0x%llx. Should be 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, alloc_flags, (int64_t)mem_get_user_flag(flags, (uint32_t)new_handle->flag));
		(void)mem_free_handle_and_buf(fd, new_handle);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	new_handle->share_hd = share_id;
	ret = mem_share_ion_handle(fd, new_handle, size, map_prot, size_phy, flags);
	if (ret != 0) {
		return ret;
	}

	alloc_flags = mem_get_ion_flag(flags);
	new_handle->flag = (int64_t)alloc_flags;
	if ((alloc_flags & (uint32_t)ION_FLAG_CACHED) != 0U) {
		new_handle->cached = 1;
	}
	__sync_fetch_and_add(&new_handle->ref_cnt, 1);
	*handle = new_handle;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief alloc ion user handle and import the buffer
 *
 * @param[in] fd: the file descriptor
 * @param[in] buf: the input buffer
 * @param[out] out_buf: the output buffer
 * @param[out] handle: the new ion user handle
 * @param[out] size_phy: the size of the input buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mem_osal_import_com_buf(int32_t fd, hb_mem_common_buf_t * buf,
			hb_mem_common_buf_t * out_buf,
 mem_osal_alloc_handle_t * handle, size_t *size_phy)
{
	int32_t ret;
	mem_ion_handle_t * new_handle = NULL;

	if (buf->size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf->share_id <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer share id %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, buf->share_id);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL handle ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (size_phy == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL size_phy ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_alloc_handle_and_import_buf(fd, buf->share_id,
			buf->phys_addr, buf->size, buf->flags, &new_handle, size_phy);
	if ((ret != 0) || (new_handle == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate handle and import buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return (0 != ret) ? ret : HB_MEM_ERR_INVALID_PARAMS;
	}

/* 	if ((buf->phys_addr < new_handle->paddr) || ((buf->phys_addr + buf->size) <= new_handle->paddr) ||
		((buf->phys_addr + buf->size) > (new_handle->paddr + new_handle->size)) ||
		(buf->phys_addr >= (new_handle->paddr + new_handle->size))) {
		MEMLOG(ERR, "%s <%s:%d> Invalid common buffer physical address 0x%llx, size %llu. "
			"Should be 0x%llx and %llu.\n",
			MEM_TAG, __FUNCTION__, __LINE__, buf->phys_addr, buf->size, new_handle->paddr, new_handle->size);
		(void)mem_free_handle_and_buf(fd, new_handle);
		return HB_MEM_ERR_INVALID_PARAMS;
	} */

	out_buf->fd = new_handle->share_fd;
	out_buf->share_id = new_handle->share_hd;
	out_buf->flags = buf->flags;
	out_buf->size = buf->size;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	out_buf->virt_addr = (uint8_t *)(new_handle->vaddr + (buf->phys_addr - new_handle->paddr));
	out_buf->phys_addr = buf->phys_addr;
	out_buf->offset = buf->offset;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle = (mem_osal_alloc_handle_t)new_handle;

	return ret;
}

static int32_t mem_ion_inc_consume_cnt(int32_t fd, int32_t share_hd)
{
	int32_t ret;

	struct ion_share_handle_data data = {
		.sh_handle = share_hd,
	};

	ret = ioctl(fd, ION_IOC_INC_CONSUME_CNT, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_INC_CONSUME_CNT(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	return ret;
}

int32_t mem_osal_inc_com_buf_consume_cnt(int32_t fd, hb_mem_common_buf_t * buf)
{
	int32_t ret;

	if (buf->size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf->share_id <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer share id %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, buf->share_id);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_ion_inc_consume_cnt(fd, buf->share_id);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import consume cnt with share id %d(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, buf->share_id, ret);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

static int32_t mem_ion_dec_consume_info(int32_t fd, int32_t share_hd)
{
	int32_t ret;

	struct ion_share_handle_data data = {
		.sh_handle = share_hd,
	};

	ret = ioctl(fd, ION_IOC_DEC_CONSUME_CNT, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_DEC_CONSUME_CNT(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	return ret;
}

int32_t mem_osal_dec_com_buf_consume_cnt(int32_t fd, hb_mem_common_buf_t * buf)
{
	int32_t ret;

	if (buf->size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf->share_id <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer share id %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, buf->share_id);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_ion_dec_consume_info(fd, buf->share_id);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import consume cnt with share id %d(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, buf->share_id, ret);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

int32_t mem_osal_inc_graph_buf_consume_cnt(int32_t fd, hb_mem_graphic_buf_t * buf)
{
	int32_t ret;
	int32_t count = 0, j = 0, i = 0;
	int32_t planes = 0;
	size_t luma_size = 0, chroma_size = 0, total_size = 0;
	int32_t buf_format;

	buf_format = buf->format;
	if ((buf_format >= (int32_t)MEM_PIX_FMT_RGB565) && (buf_format <= (int32_t)MEM_PIX_FMT_BGRA)) {
		(void)mem_osal_get_rgb_info(buf->width, buf->height, buf_format, buf->stride, buf->vstride,
			&planes, &luma_size, &total_size);
	} else if ((buf_format >= (int32_t)MEM_PIX_FMT_YUV420P) && (buf_format <= (int32_t)MEM_PIX_FMT_YUV400)){
		(void)mem_osal_get_ycbcr_info(buf, &planes, &luma_size, &chroma_size, &total_size);
	} else if ((buf_format >= (int32_t)MEM_PIX_FMT_RAW8) && (buf_format <= (int32_t)MEM_PIX_FMT_RAW24)) {
		(void)mem_osal_get_raw_info(buf->width, buf->height, buf_format, buf->stride, buf->vstride,
			&planes, &luma_size, &total_size);
	} else {
		(void)mem_osal_get_ycbcr_info(buf, &planes, &luma_size, &chroma_size, &total_size);
	}
	if ((planes == 0) || (luma_size == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid format %d(planes=%d or luma_size=%llu).\n",
			MEM_TAG, __FUNCTION__, __LINE__, buf_format, planes, luma_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	count = (buf->is_contig != 0) ? 1 : buf->plane_cnt;
	for (i = 0; i < count; i++) {
		ret = mem_ion_inc_consume_cnt(fd, buf->share_id[i]);
		if (ret != 0) {
			for (j=0; j< i; j++) {
				(void)mem_ion_dec_consume_info(fd, buf->share_id[j]);
			}
			MEMLOG(ERR, "%s <%s:%d> Fail to import consume cnt with share id %d(ret=%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, buf->share_id[i], ret);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}

	return ret;
}

int32_t mem_osal_dec_graph_buf_consume_cnt(int32_t fd, hb_mem_graphic_buf_t * buf)
{
	int32_t ret;
	int32_t count = 0, i = 0, j = 0;

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	count = (buf->is_contig != 0) ? 1 : buf->plane_cnt;
	for (i = 0; i < count; i++) {
		ret = mem_ion_dec_consume_info(fd, buf->share_id[i]);
		if (ret != 0) {
			for (j = 0; j < i; j++) {
				(void)mem_ion_inc_consume_cnt(fd, buf->share_id[j]);
			}
			MEMLOG(ERR, "%s <%s:%d> Fail to dec consume cnt with share id %d(ret=%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, buf->share_id[i], ret);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}

	return ret;
}

static int32_t mem_get_graph_buf_image_info(hb_mem_graphic_buf_t * buf, int32_t *planes,
				size_t *luma_size, size_t *chroma_size, size_t *total_size)
{
	int32_t ret = 0;

	if ((buf->format >= (int32_t)MEM_PIX_FMT_RGB565) && (buf->format <= (int32_t)MEM_PIX_FMT_BGRA)) {
		(void)mem_osal_get_rgb_info(buf->width, buf->height, buf->format, buf->stride, buf->vstride,
			planes, luma_size, total_size);
	} else if ((buf->format >= (int32_t)MEM_PIX_FMT_YUV420P) && (buf->format <= (int32_t)MEM_PIX_FMT_YUV400)){
		(void)mem_osal_get_ycbcr_info(buf, planes, luma_size, chroma_size, total_size);
	} else if ((buf->format >= (int32_t)MEM_PIX_FMT_RAW8) && (buf->format <= (int32_t)MEM_PIX_FMT_RAW24)) {
		(void)mem_osal_get_raw_info(buf->width, buf->height, buf->format, buf->stride, buf->vstride,
			planes, luma_size, total_size);
	} else {
		(void)mem_osal_get_ycbcr_info(buf, planes, luma_size, chroma_size, total_size);
	}
	if ((*planes == 0) || (*luma_size == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid format %d(planes=%d or luma_size=%llu).\n",
			MEM_TAG, __FUNCTION__, __LINE__, buf->format, *planes, *luma_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Import the graphic shared memory
 *
 * @param[in] fd: the file descriptor
 * @param[in] buf: the input graphic buffer
 * @param[out] out_buf: the output graphic buffer
 * @param[out] size_phy: the size of the input graphic buffer
 * @param[out] handle0: the ion user handle0
 * @param[out] handle1: the ion user handle1
 * @param[out] handle2: the ion user handle2
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t mem_import_graph_buf_internal(int32_t fd, hb_mem_graphic_buf_t * buf,
				hb_mem_graphic_buf_t * out_buf, size_t *size_phy,
				mem_osal_alloc_handle_t * handle0,
				mem_osal_alloc_handle_t * handle1,
				mem_osal_alloc_handle_t * handle2)
{
	int32_t ret = 0, planes = 0, i, j, count;
	size_t luma_size = 0, chroma_size = 0, total_size = 0, size = 0;
	mem_ion_handle_t * new_handle[MAX_GRAPHIC_BUF_COMP] = {NULL, NULL, NULL};
	uint64_t tmp_phys;

	ret = mem_get_graph_buf_image_info(buf, &planes, &luma_size, &chroma_size, &total_size);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Get graph buf image info failed.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	out_buf->fd[0] = -1;
	out_buf->fd[1] = -1;
	out_buf->fd[2] = -1;

	count = (buf->is_contig != 0) ? 1 : buf->plane_cnt;
	for (i = 0; i < planes; i++) {
		if (count != 1) {
			size = (i == 0) ? luma_size : chroma_size;
		} else {
			size = total_size;
		}
		if (i < count) {
			ret = mem_alloc_handle_and_import_buf(fd, buf->share_id[i],
					buf->phys_addr[i], size, buf->flags, &new_handle[i], size_phy);
			if ((ret != 0) || (new_handle[i] == NULL)) {
				for (j = 0; j < i; j++) {
					(void)mem_free_handle_and_buf(fd, new_handle[j]);
					new_handle[j] = NULL;
				}
				MEMLOG(ERR, "%s <%s:%d> Fail to allocate handle and import buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
				return (0 != ret) ? ret : HB_MEM_ERR_INSUFFICIENT_MEM;
			}
			out_buf->fd[i] = new_handle[i]->share_fd;
			out_buf->share_id[i] = new_handle[i]->share_hd;
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			out_buf->virt_addr[i] = (uint8_t *)new_handle[i]->vaddr;

			// TODO check whether the output phys and virt is same with input buffer.
			if (buf->phys_addr[i] != new_handle[i]->paddr) {
				MEMLOG(ERR, "%s <%s:%d> Invalid common buffer physical address 0x%llx. Should be 0x%llx.\n",
					MEM_TAG, __FUNCTION__, __LINE__, buf->phys_addr[i], new_handle[i]->paddr);
				for (j = 0; j <= i; j++) {
					(void)mem_free_handle_and_buf(fd, new_handle[j]);
				}
				return HB_MEM_ERR_INVALID_PARAMS;
			}
			out_buf->phys_addr[i] = new_handle[i]->paddr;
		} else {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			out_buf->virt_addr[i] = (uint8_t *)(new_handle[0]->vaddr + luma_size + (((size_t)i - 1ULL) * chroma_size));
			tmp_phys = new_handle[0]->paddr + luma_size + (((size_t)i - 1ULL) * chroma_size);
			// TODO check whether the output phys and virt is same with input buffer.
			if ((buf->phys_addr[i] != tmp_phys) || (total_size > *size_phy)) {
				if (buf->phys_addr[i] != tmp_phys) {
					MEMLOG(ERR, "%s <%s:%d> Invalid common buffer physical address 0x%llx. Should be 0x%llx.\n",
						MEM_TAG, __FUNCTION__, __LINE__, buf->phys_addr[i], tmp_phys);
				}
				if (total_size > *size_phy) {
					MEMLOG(ERR, "%s <%s:%d> Invalid total size %llu. Should be (0, %llu].\n",
						MEM_TAG, __FUNCTION__, __LINE__, total_size, *size_phy);
				}
				for (j = 0; ((j <= i) && (j < count)); j++) {
					(void)mem_free_handle_and_buf(fd, new_handle[j]);
				}
				return HB_MEM_ERR_INVALID_PARAMS;
			}
			out_buf->phys_addr[i] = tmp_phys;
		}
		out_buf->size[i] = (i == 0) ? luma_size : chroma_size;
		out_buf->offset[i] = buf->offset[i];
	}

	out_buf->plane_cnt = buf->plane_cnt;
	out_buf->flags = buf->flags;
	out_buf->width = buf->width;
	out_buf->height = buf->height;
	out_buf->format = buf->format;
	out_buf->stride = buf->stride;
	out_buf->vstride = buf->vstride;
	out_buf->is_contig = (count == 1) ? 1 : 0;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle0 = (mem_osal_alloc_handle_t)new_handle[0];
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle1 = (mem_osal_alloc_handle_t)new_handle[1];
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle2 = (mem_osal_alloc_handle_t)new_handle[2];

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Import the graphic shared memory
 *
 * @param[in] fd: the file descriptor
 * @param[in] buf: the input graphic buffer
 * @param[out] out_buf: the output graphic buffer
 * @param[out] handle0: the ion user handle0
 * @param[out] handle1: the ion user handle1
 * @param[out] handle2: the ion user handle2
 * @param[out] size_phy: the size of the input graphic buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_import_graph_buf(int32_t fd,
			hb_mem_graphic_buf_t * buf, hb_mem_graphic_buf_t * out_buf,
			mem_osal_alloc_handle_t * handle0,
			mem_osal_alloc_handle_t * handle1,
			mem_osal_alloc_handle_t * handle2,
			size_t *size_phy)
{
	int32_t ret = 0;

	ret = HB_MEM_ERR_INVALID_PARAMS;
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
	} else if (out_buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL out_buf ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
	} else if ((handle0 == NULL) || (handle1 == NULL) || (handle2 == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
	} else if (size_phy == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL size_phy ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
	} else {
		ret = 0;
	}
	if (ret != 0) {
		return ret;
	}

	ret = mem_import_graph_buf_internal(fd, buf, out_buf, size_phy, handle0, handle1, handle2);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief mmap with the paddr
 *
 * @param[in] paddr: the physical address
 * @param[in] len: the mmap size
 * @param[in] flags: the map flags
 * @param[out] vaddr: the virtual address
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_map_mem_with_paddr(int32_t hb_fd, uint64_t paddr, uint64_t len,
				int64_t flags, uint64_t *vaddr)
{
	//const char *dev_name = HB_MEM_DEVICE;  /* "/dev/mem";  */
	int32_t fd, map_prot;
	uint64_t tmp_vaddr;
	uint32_t page_size = 4U* 1024U;
	int32_t ion_ret = 0, ret = 0;
	//uint32_t alloc_flags;

	map_prot = mem_get_map_flag(flags);
	if ((paddr & ((uint64_t)page_size - 1UL)) != 0UL) {
        MEMLOG(ERR, "%s <%s:%d> paddr(0x%lx) is not page aligned.\n",
			MEM_TAG, __FUNCTION__, __LINE__, paddr);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_osal_check_in_heap_carveout(hb_fd, paddr, len, &ion_ret);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> check paddr failed, ret:%d(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret, strerror(errno));
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (ion_ret != 0) {
        MEMLOG(ERR, "%s <%s:%d> paddr(0x%lx) is not in ion range.\n",
			MEM_TAG, __FUNCTION__, __LINE__, paddr);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	fd = mem_map_vaddr_priv(paddr, len, &tmp_vaddr, map_prot, flags);
	if (fd < 0) {
		return fd;
	}

	*vaddr = tmp_vaddr;
	(void)close(fd);

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief import common buffer without share id
 *
 * @param[in] fd: the file descriptor
 * @param[in] buf: the input common buffer
 * @param[out] out_buf: the output commonu buffer
 * @param[out] handle: the ion user handle
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mem_osal_import_com_buf_without_shareid(int32_t fd, hb_mem_common_buf_t * buf,
			hb_mem_common_buf_t * out_buf, mem_osal_alloc_handle_t * handle)
{
	int32_t ret = 0;
	mem_ion_handle_t * new_handle = NULL;
	uint32_t alloc_flags;

	if (buf->size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf->phys_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid physical address 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL handle ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	alloc_flags = mem_get_ion_flag(buf->flags);

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_handle = (mem_ion_handle_t *)malloc(sizeof(mem_ion_handle_t));/* PRQA S 5118,2707 */
	if (new_handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate ion handle.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_handle, 0x00, sizeof(*new_handle));
#ifdef CONFIG_HOBOT_HBMEM_PAC
	int32_t map_prot;
	map_prot = mem_get_map_flag(buf->flags);
	new_handle->share_fd = -1;
	ret = mem_alloc_from_pc(buf->size, new_handle, map_prot, MAP_SHARED | MAP_POPULATE, buf->phys_addr);
	if (ret != 0) {
		if(new_handle->share_fd > 0)
			close(new_handle->share_fd);
		free(new_handle);/* PRQA S 5118 */
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate memory from pc(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
#else
	ret = mem_map_mem_with_paddr(fd, buf->phys_addr, buf->size, buf->flags,
		&new_handle->vaddr);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(new_handle);/* PRQA S 5118 */
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap ion memory(%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}
#endif
	new_handle->size = buf->size;
	new_handle->paddr = buf->phys_addr;
	new_handle->flag = (int64_t)alloc_flags;
	if ((alloc_flags & (uint32_t)ION_FLAG_CACHED) != 0U) {
		new_handle->cached = 1;
	}

	out_buf->flags = buf->flags;
	out_buf->size = buf->size;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	out_buf->virt_addr = (uint8_t *)new_handle->vaddr;
	out_buf->phys_addr = new_handle->paddr;
	__sync_fetch_and_add(&new_handle->ref_cnt, 1);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle = (mem_osal_alloc_handle_t)new_handle;

	return ret;
}

static int32_t mem_osal_dma_copy_params_check(uint64_t dst_paddr, uint64_t src_paddr,
			uint64_t size, mem_osal_alloc_handle_t * dst_handle, mem_osal_alloc_handle_t * src_handle)
{
	int32_t ret = 0;

	if (dst_paddr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid dst_paddr 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (src_paddr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid src_paddr 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if ((dst_handle == NULL) || (*dst_handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, dst_handle, (dst_handle != NULL) ? *dst_handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if ((src_handle == NULL) || (*src_handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, src_handle, (src_handle != NULL) ? *src_handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Use the system's dma to complete the copy operation of data in two hbmem memory spaces
 *
 * @param[in] fd: the file descriptor
 * @param[in] dst_paddr: Start address of target hbmem space
 * @param[in] src_paddr: Start address of source hbmem space
 * @param[in] size: Memory space size to be copied
 * @param[in] dst_handle: the target buffer ion user handle
 *
 * @retval "=0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_dma_copy(int32_t fd,
			uint64_t dst_paddr, uint64_t src_paddr, uint64_t size,
			mem_osal_alloc_handle_t * dst_handle,
			mem_osal_alloc_handle_t * src_handle)
{
	mem_ion_handle_t * new_handle;
	mem_ion_handle_t * new_src_handle;
	int32_t ret = 0;
	uint64_t copy_size, left_size;
	uint64_t tmp_dst_paddr, tmp_src_paddr;

	ret = mem_osal_dma_copy_params_check(dst_paddr, src_paddr, size,
							dst_handle, src_handle);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid parameters.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return ret;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *dst_handle;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_src_handle = (mem_ion_handle_t *) *src_handle;

	// here we use warning log for mem_try_dma_copy_locked doing memcpy after this failure
	if ((new_handle->hb_ion_handle == 0) && (new_handle->share_hd <= 0)) {
		MEMLOG(WARN, "%s <%s:%d> Invalid NULL ion dts handle.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if ((new_src_handle->hb_ion_handle == 0) && (new_src_handle->share_hd <= 0)) {
		MEMLOG(WARN, "%s <%s:%d> Invalid NULL ion src handle.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	left_size = size;
	tmp_dst_paddr = dst_paddr;
	tmp_src_paddr = src_paddr;
	while (left_size != 0ULL) {
		copy_size = (left_size >= DMA_MAX_SIZE) ? DMA_MAX_SIZE : left_size;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ret = ion_memcpy(fd, new_handle->hb_ion_handle, new_src_handle->hb_ion_handle, (void *)tmp_dst_paddr,
					//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
					(void *)tmp_src_paddr, copy_size);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to do ion memcpy(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
			return HB_MEM_ERR_INVALID_PARAMS;
		}

		left_size -= copy_size;
		tmp_dst_paddr += copy_size;
		tmp_src_paddr += copy_size;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief import the memory buffer from memory pool.
 *
 * @param[in] fd: the fd of memory pool
 * @param[in] buf: the input common buffer
 * @param[in] in_handle: the input ion user handle
 * @param[out] out_buf: the output common buffer
 * @param[out] handle: the out put ion user handle
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mem_osal_import_com_buf_with_pool(int32_t fd, hb_mem_common_buf_t * buf,
			mem_osal_alloc_handle_t * in_handle,
			hb_mem_common_buf_t * out_buf, mem_osal_alloc_handle_t * handle)
{
	int32_t ret = 0;
	mem_ion_handle_t * prev_handle, * new_handle = NULL;
	uint32_t alloc_flags;

	ret = HB_MEM_ERR_INVALID_PARAMS;
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
	} else if (buf->size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
	} else if (buf->phys_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid physical address 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
	} else if (in_handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL in_handle ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
	} else if (out_buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL out_buf ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
	} else {
		ret = 0;
	}
	if (ret != 0) {
		return ret;
	}
	if (handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL handle ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	prev_handle = (mem_ion_handle_t *) *in_handle;
	alloc_flags = mem_get_ion_flag(buf->flags);

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_handle = (mem_ion_handle_t *)malloc(sizeof(mem_ion_handle_t));/* PRQA S 5118,2707 */
	if (new_handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate ion handle.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_handle, 0x00, sizeof(*new_handle));

	new_handle->hb_ion_handle = prev_handle->hb_ion_handle;
	new_handle->pool_buf = 1;
	new_handle->size = buf->size;
	new_handle->paddr = buf->phys_addr;
	new_handle->flag = (int64_t)alloc_flags;
	new_handle->vaddr = 0;
	new_handle->share_hd = buf->share_id;
#ifdef CONFIG_HOBOT_HBMEM_PAC
	new_handle->pool_buffer_fd = buf->fd;
	new_handle->paddr_pc = prev_handle->paddr_pc + buf->offset;
#endif
	if ((alloc_flags & (uint32_t)ION_FLAG_CACHED) != 0U) {
		new_handle->cached = 1;
	}

	out_buf->fd = buf->fd;
	out_buf->share_id = buf->share_id;
	out_buf->flags = buf->flags;
	out_buf->size = buf->size;
	out_buf->virt_addr = (uint8_t *)buf->virt_addr;
	out_buf->phys_addr = buf->phys_addr;
	out_buf->offset = 0;
	__sync_fetch_and_add(&new_handle->ref_cnt, 1);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle = (mem_osal_alloc_handle_t)new_handle;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the buffer share client count.
 *
 * @param[in] fd: the fd of memory pool
 * @param[in] handle: the ion user handle
 * @param[in] share_client_cnt: the share client count
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_ion_get_share_internal(int32_t fd, ion_user_handle_t handle,
				int32_t * share_client_cnt)
{
	int32_t ret;

	struct ion_share_info_data data = {
		.handle = handle,
		.timeout = 0,
		.target_client_cnt = 0,
		.cur_client_cnt = 0,
	};

	ret = ioctl(fd, ION_IOC_GET_SHARE_INFO, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_GET_SHARE_INFO(ret=%d)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	*share_client_cnt = data.cur_client_cnt;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the buffer share client count.
 *
 * @param[in] fd: the fd of memory pool
 * @param[in] handle: the ion user handle
 * @param[in] share_client_cnt: the share client count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_get_share_info(int32_t fd, mem_osal_alloc_handle_t *handle,
			int32_t * share_client_cnt)
{
	int32_t ret = 0;
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *handle;
	ret = mem_ion_get_share_internal(fd, new_handle->hb_ion_handle, share_client_cnt);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share information(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief wait the buffer share client count to be reached
 *
 * @param[in] fd: the fd of memory pool
 * @param[in] handle: the ion user handle
 * @param[in] share_client_cnt: the share client count to be reached
 * @param[in] timeout: the wait time out
 * @param[in] result_cnt: the result share client count
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_ion_wait_share_internal(int32_t fd, ion_user_handle_t handle,
				int32_t share_client_cnt, int64_t timeout, int32_t * result_cnt)
{
	int32_t ret;

	struct ion_share_info_data data = {
		.handle = handle,
		.timeout = timeout,
		.target_client_cnt = share_client_cnt,
		.cur_client_cnt = 0,
		.user_pid = {getpid(), gettid()}
	};

	ret = ioctl(fd, ION_IOC_WAIT_SHARE_ID, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_WAIT_SHARE_ID return ret=%d, errno=%d, ETIME is %d!\n",
				MEM_TAG, __FUNCTION__, __LINE__, ret, errno, ETIME);
		/*示例，ret < 0后的打印如下：ret=-62, errno=3, ETIME is 62!*/
		/*可见，errno无法承载实际的返回值，只要ret<0，就认为No such process*/
		//ret = errno;
		if (ret != -ETIME) {
			MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_WAIT_SHARE_ID(ret=%s)!\n",
				MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		}
	}

	*result_cnt = data.cur_client_cnt;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief wait the buffer share client count to be reached
 *
 * @param[in] fd: the fd of memory pool
 * @param[in] handle: the ion user handle
 * @param[in] share_client_cnt: the share client count to be reached
 * @param[in] timeout: the wait time out
 * @param[in] result_cnt: the result share client count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_TIMEOUT": Wait timeout
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_wait_share_info(int32_t fd, mem_osal_alloc_handle_t *handle,
			int32_t share_client_cnt, int64_t timeout, int32_t * result_cnt)
{
	int32_t ret = 0;
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (result_cnt == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL result_cnt.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *handle;
	ret = mem_ion_wait_share_internal(fd, new_handle->hb_ion_handle,
			share_client_cnt, timeout, result_cnt);
	if (ret != 0) {
		if (ret == -ETIME) {
			ret = HB_MEM_ERR_TIMEOUT;
		} else {
			MEMLOG(ERR, "%s <%s:%d> Fail to wait share information(ret=%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, ret);
			ret = HB_MEM_ERR_INVALID_PARAMS;
		}
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief set the handle reference count, whether alloc from share memory pool
 *
 * @param[in] handle: the user space osal alloc handle
 * @param[in] cur_ref_cnt: the current reference count, whether alloc from share memory pool
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_set_cur_ref_cnt(mem_osal_alloc_handle_t *handle, int32_t cur_ref_cnt)
{
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *handle;
	new_handle->cur_ref_cnt = cur_ref_cnt;

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the handle reference count, whether alloc from share memory pool
 *
 * @param[in] handle: the user space osal alloc handle
 * @param[out] cur_ref_cnt: the current reference count, whether alloc from share memory pool
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_get_cur_ref_cnt(mem_osal_alloc_handle_t *handle, int32_t* cur_ref_cnt)
{
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *handle;
	*cur_ref_cnt = new_handle->cur_ref_cnt;

	MEMLOG(INFO, "%s <%s:%d> get %p cur_ref_cnt %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, new_handle, new_handle->cur_ref_cnt);

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief set the handle reference count
 *
 * @param[in] handle: the user space osal alloc handle
 * @param[in] sp_ref_cnt: the current buffer reference count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_set_ref_cnt(mem_osal_alloc_handle_t *handle, int32_t sp_ref_cnt)
{
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *handle;
	new_handle->sp_ref_cnt = sp_ref_cnt;

	MEMLOG(INFO, "%s <%s:%d> set %p sp_ref_cnt %d\n",
			MEM_TAG, __FUNCTION__, __LINE__, new_handle, new_handle->sp_ref_cnt);

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the handle reference count
 *
 * @param[in] handle: the user space osal alloc handle
 * @param[out] sp_ref_cnt: the current buffer reference count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_get_ref_cnt(mem_osal_alloc_handle_t *handle, int32_t* sp_ref_cnt)
{
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *handle;
	*sp_ref_cnt = new_handle->sp_ref_cnt;

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief decrease the handle reference count
 *
 * @param[in] handle: the user space osal alloc handle
 * @param[out] sp_ref_cnt: the current buffer reference count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_sub_ref_cnt(mem_osal_alloc_handle_t *handle, int32_t* sp_ref_cnt)
{
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *handle;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	*sp_ref_cnt = __sync_sub_and_fetch(&new_handle->sp_ref_cnt, 1);
    MEMLOG(TRACE, "%s <%s:%d> sp_ref_cnt = %d.\n", MEM_TAG, __FUNCTION__, __LINE__, *sp_ref_cnt);
	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief wake up the monitor wait function
 *
 * @param[in] fd: the file descriptor
 * @param[in] share_id: the share id of the buffer
 * @param[in] ref_cnt: the reference count of the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_ion_monitor_internal(int32_t fd, int32_t share_id, int32_t ref_cnt)
{
	int32_t ret;

	struct ion_share_pool_data data = {
		.sh_handle = share_id,
		.ref_cnt = ref_cnt,
	};
    MEMLOG(TRACE, "%s <%s:%d> In mem_ion_monitor_internal, share_id=%d, ref_cnt=%d\n",
			MEM_TAG, __FUNCTION__, __LINE__, share_id, ref_cnt);
	ret = ioctl(fd, ION_IOC_SHARE_POOL_WAKE_UP_MONITOR, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(WARN, "%s <%s:%d> Fail to do ION_IOC_SHARE_POOL_WAKE_UP_MONITOR(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief wake up the monitor wait function
 *
 * @param[in] fd: the file descriptor
 * @param[in] share_id: the share id of the buffer
 * @param[in] ref_cnt: the reference count of the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_monitor_internal(int32_t fd, int32_t share_id, int32_t ref_cnt)
{
	int32_t ret = 0;

	ret = mem_ion_monitor_internal(fd, share_id, ref_cnt);
	if (ret != 0) {
		MEMLOG(WARN, "%s <%s:%d> Fail to mem_ion_monitor_internal(%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the reference of the buffer
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[out] share_id: the share id of the buffer
 * @param[out] share_fd: the share fd of the buffer
 * @param[out] refcnt: the reference count of the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_ion_monitor_ref_cnt_internal(int32_t fd,
			int32_t *share_id, int32_t *share_fd, int32_t * refcnt)
{
	int32_t ret = 0;

	struct ion_share_pool_data data = {
		.user_pid = {getpid(), gettid()}
	};

	ret = ioctl(fd, ION_IOC_SHARE_POOL_MONITOR_REF_CNT, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(WARN, "%s <%s:%d> Fail to do ION_IOC_SHARE_POOL_MONITOR_REF_CNT(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

    *refcnt = data.ref_cnt;
	*share_id = data.sh_handle;
	*share_fd = data.sh_fd;
	
	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the reference of the buffer
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[out] share_id: the share id of the buffer
 * @param[out] share_fd: the share fd of the buffer
 * @param[out] refcnt: the reference count of the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_monitor_ref_cnt_internal(int32_t fd,
			int32_t *share_id, int32_t *share_fd, int32_t * refcnt)
{
	int32_t ret = 0;

	if (refcnt == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL refcnt handle.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_ion_monitor_ref_cnt_internal(fd, share_id, share_fd, refcnt);
	if (ret != 0) {
		MEMLOG(WARN, "%s <%s:%d> Fail to mem_ion_monitor_ref_cnt_internal(%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief register the buffer
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[in] share_id: the share id of the buffer
 * @param[in] share_fd: the share fd of the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_ion_share_pool_register(
		int32_t fd, int32_t share_id, int32_t share_fd)
{
	int32_t ret;

	struct ion_share_pool_data data = {
		.sh_handle = share_id,
		.sh_fd = share_fd,
	};

	ret = ioctl(fd, ION_IOC_SHARE_POOL_REGISTER, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_SHARE_POOL_REGISTER,(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief register the buffer
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[in] share_id: the share id of the buffer
 * @param[in] share_fd: the share fd of the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_share_pool_register(int32_t fd, int32_t share_id, int32_t share_fd)
{
	int32_t ret = 0;

	ret = mem_ion_share_pool_register(fd, share_id, share_fd);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share information(%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief unregister the buffer
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[in] share_id: the share id of the buffer
 * @param[in] share_fd: the share fd of the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_ion_share_pool_unregister(
		int32_t fd, int32_t share_id, int32_t share_fd)
{
	int32_t ret;

	struct ion_share_pool_data data = {
		.sh_handle = share_id,
		.sh_fd = share_fd,
	};

	ret = ioctl(fd, ION_IOC_SHARE_POOL_UNREGISTER, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_SHARE_POOL_UNREGISTER(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief unregister the buffer
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[in] share_id: the share id of the buffer
 * @param[in] share_fd: the share fd of the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_share_pool_unregister(int32_t fd, int32_t share_id, int32_t share_fd)
{
	int32_t ret = 0;

	ret = mem_ion_share_pool_unregister(fd, share_id, share_fd);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to unregister share pool(%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the buffer's process info
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[in] share_id: the share id of the buffer
 * @param[out] pid: the process pid
 * @param[in] num: the target process number
 * @param[out] num: total num of the process which hold the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_ion_get_buffer_process_info(
	int32_t fd, int32_t share_id, int32_t *pid, int32_t num, int32_t *ret_num)
{
	int32_t ret;
	int32_t i = 0;

	struct ion_process_info_data data = {
		.share_id = share_id,
		.num = num,
	};

	ret = ioctl(fd, ION_IOC_GET_BUFFER_PROCESS_INFO, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_GET_BUFFER_PROCESS_INFO(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	for (i = 0; i < data.num; i++) {
		pid[i] = data.pid[i];
	}
	*ret_num = data.num;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the buffer's process info
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[in] share_id: the share id of the buffer
 * @param[out] pid: the process pid
 * @param[in] num: the target process number
 * @param[out] num: total num of the process which hold the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_get_buffer_process_info(
	int32_t fd, int32_t share_id, int32_t *pid, int32_t num, int32_t *ret_num)
{
	int32_t ret = 0;

	ret = mem_ion_get_buffer_process_info(fd, share_id, pid, num, ret_num);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get buffer process info(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the buffer's conusme count
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[in] handle: the ion user handle
 * @param[out] share_consume_cnt: the consume conut for the buffer
 *
 * @retval "0": succeed
 * @retval "-errno": error in ion driver
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_ion_get_consume_internal(int32_t fd, ion_user_handle_t handle,
				int32_t * share_consume_cnt)
{
	int32_t ret;

	struct ion_consume_info_data data = {
		.handle = handle,
		.timeout = 0,
		.target_consume_cnt = 0,
		.cur_consume_cnt = 0,
	};

	ret = ioctl(fd, ION_IOC_GET_CONSUME_INFO, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_GET_CONSUME_CNT(ret=%d)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	*share_consume_cnt = data.cur_consume_cnt;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the buffer's conusme count
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[in] handle: the ion user handle
 * @param[out] share_consume_cnt: the consume conut for the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_get_consume_info(int32_t fd, mem_osal_alloc_handle_t *handle,
			int32_t * share_consume_cnt)
{
	int32_t ret = 0;
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *handle;
	ret = mem_ion_get_consume_internal(fd, new_handle->hb_ion_handle, share_consume_cnt);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share information(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief wiat for the buffer's conusme count
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[in] handle: the ion user handle
 * @param[in] share_consume_cnt: the target consume conut for the buffer
 * @param[in] timeout: the wait time
 * @param[out] result_cnt: the current consume count
 *
 * @retval "0": succeed
 * @retval "-errno": error in ion driver
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_ion_wait_consume_internal(int32_t fd, ion_user_handle_t handle,
				int32_t share_consume_cnt, int64_t timeout, int32_t * result_cnt)
{
	int32_t ret;

	struct ion_consume_info_data data = {
		.handle = handle,
		.timeout = timeout,
		.target_consume_cnt = share_consume_cnt,
		.cur_consume_cnt = 0,
		.user_pid = {getpid(), gettid()}
	};

	ret = ioctl(fd, ION_IOC_WAIT_CONSUME_STATUS, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		if (ret != -ETIME) {
			MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_WAIT_CONSUME_STATUS(ret=%s)!\n",
				MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		}
	}

	*result_cnt = data.cur_consume_cnt;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief wiat for the buffer's conusme count
 *
 * @param[in] fd: the file descriptor of the buffer
 * @param[in] handle: the ion user handle
 * @param[in] share_consume_cnt: the target consume conut for the buffer
 * @param[in] timeout: the wait time
 * @param[out] result_cnt: the current consume count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_wait_consume_info(int32_t fd, mem_osal_alloc_handle_t *handle,
			int32_t share_consume_cnt, int64_t timeout, int32_t * result_cnt)
{
	int32_t ret = 0;
	mem_ion_handle_t * new_handle;

	if ((handle == NULL) || (*handle == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ion handle(%p or 0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__, handle, (handle != NULL) ? *handle : 0ULL);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (result_cnt == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL result_cnt.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	new_handle = (mem_ion_handle_t *) *handle;
	ret = mem_ion_wait_consume_internal(fd, new_handle->hb_ion_handle,
			share_consume_cnt, timeout, result_cnt);
	if (ret != 0) {
		if (ret == -ETIME) {
			ret = HB_MEM_ERR_TIMEOUT;
		} else {
			MEMLOG(ERR, "%s <%s:%d> Fail to wait share information(ret=%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, ret);
			ret = HB_MEM_ERR_INVALID_PARAMS;
		}
		return ret;
	}

	return ret;
}

int32_t mem_osal_check_version(int32_t fd, uint32_t major, uint32_t minor)
{
	int32_t ret;

	struct ion_version_info_data data = {
		.major = 0,
		.minor = 0,
	};

	ret = ioctl(fd, ION_IOC_GET_VERSION_INFO, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_GET_VERSION_INFO(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	if ((data.major != major) || (minor > data.minor)) {
		MEMLOG(ERR, "%s <%s:%d> check version failed, lib magor:%d, lib minor:%d, driver major:%d, driver minor:%d!\n",
			MEM_TAG, __FUNCTION__, __LINE__, major, minor, data.major, data.minor);
		return HB_MEM_ERR_CHECK_VER_FAIL;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief register graphic buffers which in graphic buffer group
 *
 * @param[in] fd: the ion device fd
 * @param[in] buf_group: the graphic buffer group
 * @param[out] group_id: the group id of graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
static int32_t mem_osal_register_graph_buf_internal(int32_t fd, hb_mem_graphic_buf_group_t *buf_group, int32_t *group_id)
{
	int32_t ret;
	uint32_t i, j;
	uint32_t bitmap = buf_group->bit_map;
	struct ion_register_buf_group_data data = {
		.bitmap = bitmap,
		.group_id = *group_id,
	};

	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			for (j = 0; j < (uint32_t)MAX_GRAPHIC_BUF_COMP; j++) {
				data.share_id[(i * (uint32_t)MAX_GRAPHIC_BUF_COMP) + j] = buf_group->graph_group[i].share_id[j];
			}
		}
	}

	ret = ioctl(fd, ION_IOC_REGISTER_GRAPH_BUF_GROUP, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_REGISTER_GRAPH_BUF_GROUP(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}
	*group_id = data.group_id;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief register graphic buffers which in graphic buffer group
 *
 * @param[in] fd: the ion device fd
 * @param[in] buf_group: the graphic buffer group
 * @param[out] group_id: the group id of graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
int32_t mem_osal_register_graph_buf(int32_t fd, hb_mem_graphic_buf_group_t *buf_group, int32_t *group_id)
{
	int32_t ret = 0;

	if (buf_group == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf_group.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (group_id == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL group_id.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_osal_register_graph_buf_internal(fd, buf_group, group_id);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to register graphic buffer group(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		ret = HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief unregister graphic buffers which in graphic buffer group
 *
 * @param[in] fd: the ion device fd
 * @param[in] group_id: the group id of graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
static int32_t mem_osal_unregister_graph_buf_internal(int32_t fd, int32_t group_id)
{
	int32_t ret;
	struct ion_register_buf_group_data data = {
		.group_id = group_id,
	};

	ret = ioctl(fd, ION_IOC_UNREGISTER_GRAPH_BUF_GROUP, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_UNREGISTER_GRAPH_BUF_GROUP(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief unregister graphic buffers which in graphic buffer group
 *
 * @param[in] fd: the ion device fd
 * @param[in] group_id: the group id of graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
int32_t mem_osal_unregister_graph_buf(int32_t fd, int32_t group_id)
{
	int32_t ret = 0;

	if (group_id <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL group id(%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, group_id);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_osal_unregister_graph_buf_internal(fd, group_id);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to unregister graphic buffer group(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		ret = HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief import graphic buffer group
 *
 * @param[in] fd: the ion device fd
 * @param[in] buf_group: the in graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
static int32_t mem_osal_import_graph_buf_group_internel(int32_t fd, hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret = 0;
	uint32_t i, j;
	uint32_t bitmap = buf_group->bit_map;
	int32_t group_id = buf_group->group_id;
	struct ion_import_buf_group_data data = {
		.bitmap = bitmap,
		.group_id = group_id,
	};

	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			for (j = 0; j < (uint32_t)MAX_GRAPHIC_BUF_COMP; j++) {
				data.share_id[(i * (uint32_t)MAX_GRAPHIC_BUF_COMP) + j] = buf_group->graph_group[i].share_id[j];
				data.paddr[(i * (uint32_t)MAX_GRAPHIC_BUF_COMP) + j] = buf_group->graph_group[i].phys_addr[j];
				data.len[(i * (uint32_t)MAX_GRAPHIC_BUF_COMP) + j] = buf_group->graph_group[i].size[j];
			}
		}
	}

	ret = ioctl(fd, ION_IOC_IMPORT_GRAPH_BUF_GROUP, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_IMPORT_GRAPH_BUF_GROUP(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief import graphic buffer group
 *
 * @param[in] fd: the ion device fd
 * @param[in] buf_group: the in graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
int32_t mem_osal_import_graph_buf_group(int32_t fd, hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret = 0;

	if (buf_group == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf_group.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_osal_import_graph_buf_group_internel(fd, buf_group);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import graphic buffer group(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		ret = HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free graphic buffer group with fd
 *
 * @param[in] buf_group: graphic buffer group
 * @param[in] fd: the ion device fd
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_osal_free_graph_buf_group_internel(int32_t fd, hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret = 0;
	uint32_t i, j;
	uint32_t bitmap = buf_group->bit_map;
	int32_t group_id = buf_group->group_id;
	struct ion_import_buf_group_data data = {
		.bitmap = bitmap,
		.group_id = group_id,
	};

	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			for (j = 0; j < (uint32_t)MAX_GRAPHIC_BUF_COMP; j++) {
				data.share_id[(i * (uint32_t)MAX_GRAPHIC_BUF_COMP) + j] = buf_group->graph_group[i].share_id[j];
			}
		}
	}

	ret = ioctl(fd, ION_IOC_FREE_GRAPH_BUF_GROUP, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_FREE_GRAPH_BUF_GROUP(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free graphic buffer group with fd
 *
 * @param[in] buf_group: graphic buffer group
 * @param[in] fd: the ion device fd
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_free_graph_buf_group(int32_t fd, hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret = 0;

	if (buf_group == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf_group.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_osal_free_graph_buf_group_internel(fd, buf_group);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free graphic buffer group(ret=%d), maybe has been failed.\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		ret = HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

int32_t mem_osal_check_in_heap_carveout(int32_t fd, uint64_t phy_addr, uint64_t len, int32_t *p_ret)
{
	struct ion_custom_data custom_data = {0};
	struct ion_phy_data phy_data = {0};
	int32_t ret;

	if (phy_addr == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid paddr!\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	phy_data.paddr = phy_addr;
	phy_data.len = len;
	custom_data.cmd = ION_CHECK_PHY_HEAP;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//custom_data.arg = (unsigned long)&phy_data;
	memcpy(&custom_data.arg, &phy_data, sizeof(struct ion_phy_data));
	ret = devctl(fd, ION_IOC_CUSTOM, (void *)&custom_data, sizeof(custom_data), p_ret);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Failed to do ION_CHECK_IN_HEAP(ret=%d)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	return ret;
}

int32_t mem_osal_import_dma_buf_with_share_id(int32_t fd, int32_t share_id, 
    hb_mem_common_buf_t * buf, mem_osal_alloc_handle_t *handle)
{
	int32_t ret;
	struct ion_import_share_id_data data;
    mem_ion_handle_t * new_handle;
	size_t size_phy = 0UL;
	int32_t map_prot;
	
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	new_handle = (mem_ion_handle_t *)malloc(sizeof(mem_ion_handle_t));/* PRQA S 5118,2707 */
	if (new_handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate ion handle.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_handle, 0x00, sizeof(*new_handle));

	data.sh_handle = share_id;
	ret = ioctl(fd, ION_IOC_IMPROT_DMA_BUF_SHARE_ID, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
	    (void)mem_free_handle_and_buf(fd, new_handle);
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_IMPROT_DMA_BUF_SHARE_ID(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	map_prot = mem_get_map_flag(data.flags);

	new_handle->hb_ion_handle = data.handle;
	new_handle->share_hd = data.sh_handle;
	ret = mem_share_ion_handle(fd, new_handle, data.len, map_prot, &size_phy, (int64_t)data.flags);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do mem_share_ion_handle(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
		return ret;
	}

	new_handle->flag = (int64_t)data.flags;
	__sync_fetch_and_add(&new_handle->ref_cnt, 1);

	buf->size = new_handle->size;
	buf->fd = new_handle->share_fd;
	buf->share_id = new_handle->share_hd;
	buf->flags = new_handle->flag;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buf->virt_addr = (uint8_t *)new_handle->vaddr;
	buf->phys_addr = new_handle->paddr;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle = (mem_osal_alloc_handle_t)new_handle;
	return ret;
}

int32_t mem_osal_set_permission(int32_t fd, int32_t share_id,
		int64_t owner_flags, int64_t group_flags, int64_t other_flags)
{
	int32_t ret = 0;
	uint32_t ion_owner_flags = 0, ion_group_flags = 0, ion_other_flags = 0;

	ion_owner_flags = mem_get_ion_flag(owner_flags);
	ion_group_flags = mem_get_ion_flag(group_flags);
	ion_other_flags = mem_get_ion_flag(other_flags);

	struct ion_permission_data data = {
		.share_id = share_id,
		.owner_flags = ion_owner_flags,
		.group_flags = ion_group_flags,
		.other_flags = ion_other_flags,
	};

	ret = ioctl(fd, ION_IOC_PERMISSION_SET, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		ret = -errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_PERMISSION_SET(ret=%d, %s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret, strerror(-ret));
		if (ret == -EINVAL) {
			return HB_MEM_ERR_INVALID_PARAMS;
		} else {
			return HB_MEM_ERR_NOT_ALLOW;
		}
	}

	return ret;
}

int32_t mem_osal_set_gid(int32_t fd, int32_t share_id, gid_t hb_gid)
{
	int32_t ret = 0;

	struct ion_gid_data data = {
		.share_id = share_id,
		.hb_gid = hb_gid,
	};

	ret = ioctl(fd, ION_IOC_GID_SET, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		ret = -errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_PERMISSION_SET(ret=%d, %s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret, strerror(-ret));
		if (ret == -EINVAL) {
			return HB_MEM_ERR_INVALID_PARAMS;
		} else {
			return HB_MEM_ERR_NOT_ALLOW;
		}
	}

	return ret;
}

int32_t osal_mem_get_heap_size(int32_t fd, uint64_t *heap_size, int32_t num)
{
	int32_t ret = 0, i = 0;

	if (heap_size == NULL) {
		MEMLOG(ERR, "%s <%s:%d> invalid heap size ptr!\n",
			MEM_TAG, __FUNCTION__, __LINE__);

		return HB_MEM_ERR_INVALID_PARAMS;
	}

	struct ion_heap_info_data data = {
		.num = num,
	};

	ret = ioctl(fd, ION_IOC_HEAP_INFO_GET, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		ret = -errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_HEAP_INFO_GET(ret=%s)!\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(errno));
		return ret;
	}

	for (i = 0; i < num; i++) {
		heap_size[i] = data.heap_size[i];
	}

	return ret;
}

static int32_t mem_ion_scatter_alloc_internal(int32_t fd, struct ion_scatter_allocation_data *data,
				ion_user_handle_t *handle, ion_share_handle_t *share_hd)
{
	int32_t ret;

	if (handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid handle!\n", MEM_TAG, __FUNCTION__, __LINE__);
		return -EINVAL;
	}

	if (share_hd == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid share_hd!\n", MEM_TAG, __FUNCTION__, __LINE__);
		return -EINVAL;
	}

	ret = ioctl(fd, ION_IOC_SCATTER_ALLOC, (void *)data);/* PRQA S 4513 */
	if (ret < 0) {
		ret = errno;
		if (ret == EINVAL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_SCATTER_ALLOC(ret=%s)!\n",
				MEM_TAG, __FUNCTION__, __LINE__, strerror(ret));
			ret = HB_MEM_ERR_INVALID_PARAMS;
		} else {
			MEMLOG(ERR, "%s <%s:%d> Fail to do ION_IOC_SCATTER_ALLOC(ret=%s)!\n",
				MEM_TAG, __FUNCTION__, __LINE__, strerror(ret));
			ret = HB_MEM_ERR_INSUFFICIENT_MEM;
		}

		return ret;
	}

	*handle = data->handle;
	*share_hd = data->sh_handle;

	return ret;
}

static void mem_ion_scatter_data_prepare(uint64_t* sizes, uint32_t flags, uint32_t num, uint32_t *heap_mask,
			const char* label, bool shared, size_t align, struct ion_scatter_allocation_data *data)
{
	int32_t i = 0;

	data->num = num;
	data->shared = shared;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	(void)strlcpy(data->label, label, strlen(label) + 1);
	data->flags = flags;
	data->align = align;
	for (i = 0; (uint32_t)i < num; i++) {
		data->len[i] = sizes[i];
		data->heap_mask[i] = heap_mask[i];
	}
}

static int32_t mem_scatter_alloc_handle_and_buf(int32_t fd, uint64_t* sizes,
			int64_t* flags, uint32_t num, const char* label, bool shared,
			mem_ion_handle_t ** handle)
{
	int32_t ret, map_prot, i;
	uint32_t alloc_flags;
	uint32_t *heap_mask;
	mem_ion_handle_t * new_handle;
	size_t size_phy;
	struct ion_scatter_allocation_data data = {0, };
#ifdef CONFIG_HOBOT_HBMEM_PAC
	if (((uint64_t)flags & HB_MEM_USAGE_CACHED) == 0) {
		MEMLOG(ERR, "%s <%s:%d> Can only alloc cacheable memory!!.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
#endif

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_handle = (mem_ion_handle_t *)malloc(sizeof(mem_ion_handle_t));/* PRQA S 5118,2707 */
	if (new_handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate ion handle.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_handle, 0x00, sizeof(*new_handle));

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	heap_mask = (uint32_t *)malloc(sizeof(uint32_t) * (size_t)num);
	if (heap_mask == NULL) {
		(void)mem_free_handle_and_buf(fd, new_handle);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate heap_mask.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(heap_mask, 0x00, sizeof(uint32_t) * num);

	for (i = 0; (uint32_t)i < num; i++) {
		heap_mask[i] = mem_get_ion_heap_mask(flags[i]);
	}

	alloc_flags = mem_get_ion_flag(flags[0]);

	map_prot = mem_get_map_flag(flags[0]);

	new_handle->flag = (int64_t)alloc_flags;
	if ((alloc_flags & (uint32_t)ION_FLAG_CACHED) != 0U) {
		new_handle->cached = 1;
	}

	mem_ion_scatter_data_prepare(sizes, alloc_flags, num, heap_mask, label, shared, DEFAULT_ION_ALIGNMENT, &data);

	ret = mem_ion_scatter_alloc_internal(fd, &data, &new_handle->hb_ion_handle, &new_handle->share_hd);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(heap_mask);
	if (ret != 0) {
		(void)mem_free_handle_and_buf(fd, new_handle);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate ion memory(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}
	new_handle->size = 0;
	for (i = 0; (uint32_t)i < num; i++) {
		new_handle->size += sizes[i];
	}

	ret = ion_share_and_phys(fd, new_handle->hb_ion_handle, &new_handle->share_fd, (void **)&new_handle->paddr, &size_phy);
	if (ret != 0) {
		ret = errno;
		(void)mem_free_handle_and_buf(fd, new_handle);
		MEMLOG(ERR, "%s <%s:%d> Fail to share ion memory or get ion memory physical(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(ret));
		if (ret == EMFILE) {
			return HB_MEM_ERR_TOO_MANY_FD;
		}
		return HB_MEM_ERR_INVALID_PARAMS;
	}

#ifndef CONFIG_HOBOT_HBMEM_PAC
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	new_handle->vaddr = (uint64_t)mmap(NULL, new_handle->size, map_prot,
						MAP_SHARED, new_handle->share_fd, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if ((void *)new_handle->vaddr == MAP_FAILED) {
		ret = errno;
		(void)mem_free_handle_and_buf(fd, new_handle);
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap ion memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(ret));
		return HB_MEM_ERR_INVALID_PARAMS;
	}
#endif

#ifdef CONFIG_HOBOT_HBMEM_PAC
	ret = mem_alloc_from_pc(new_handle->size, new_handle, map_prot, MAP_SHARED, 0);
	if (ret != 0) {
		(void)mem_free_handle_and_buf(fd, new_handle);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate memory from pc(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
#endif

	__sync_fetch_and_add(&new_handle->ref_cnt, 1);
	*handle = new_handle;

	return ret;
}

int32_t mem_osal_scatter_alloc_com_buf_with_label(int32_t fd, uint64_t* sizes,
			int64_t* flags, uint32_t num, const char* label, bool shared,
			hb_mem_common_buf_t *buf, mem_osal_alloc_handle_t *handle)
{
	int32_t ret = 0, i;
	mem_ion_handle_t * new_handle = NULL;

	if (sizes == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL size ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (flags == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL flags ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL handle ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_scatter_alloc_handle_and_buf(fd, sizes, flags, num, label, shared, &new_handle);
	if ((ret != 0) || (new_handle == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate handle and buf(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	buf->size = 0;
	for (i = 0; (uint32_t)i < num; i++) {
		buf->size += sizes[i];
	}
	buf->fd = new_handle->share_fd;
	buf->share_id = new_handle->share_hd;
	buf->flags = flags[0];
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buf->virt_addr = (uint8_t *)new_handle->vaddr;
	buf->phys_addr = new_handle->paddr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*handle = (mem_osal_alloc_handle_t)new_handle;

	return ret;
}
