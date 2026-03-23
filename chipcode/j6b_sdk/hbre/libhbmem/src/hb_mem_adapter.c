//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_mem_adapter.c 
 *
 * @NO{S21E04C02U}
 * @ASIL{B}
 */
#include <stdlib.h>
#include <string.h>
#ifdef __QNX__
#include <stdio.h>
#endif
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "hb_mem_allocator.h"
#include "hbmem.h"
#include "utils/mem_log.h"
#include "hb_mem_share.h"

#define TAG "[HBMEM]"
#define U32_MAX   (~(uint32_t)0)
#define USER_FLAG_MASK 0xFFFFUL
#define USER_FLAG_BIT_SHIFT 48

/* flag direct to backend */
#define BACKEND_FLAG_RAW(_flag)	((uint32_t)((uint64_t)_flag >> 32))
/* backend type which value from enum hbmem_backends */
#define BACKEND_TYPE_RAW(backend)	(((uint64_t)(backend) >> (uint64_t)24) & 0xFFu)

#define ENV_HBMEM_CACHEABLE "HBMEM_CACHEABLE"

/**
 * Purpose: Store reference number of hbmem module
 * Value: initialize as 0
 * Range: always is a non-negative integer
 * Attention: NA
 */
static int32_t hbmems_ref_cnt = 0;

/**
 * Purpose: Protect @hbmems_ref_cnt from simultaneous access
 * Value: initialize as PTHREAD_MUTEX_INITIALIZER
 * Range: NA
 * Attention: NA
 */
static pthread_mutex_t hbmems_lock = PTHREAD_MUTEX_INITIALIZER; /* PRQA S 3004 */

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief increase the module count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_OPEN_FAIL": Unable to open memory module
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t inc_module_cnt(void)
{
	int32_t ret = 0;

	(void)pthread_mutex_lock(&hbmems_lock);
	if (hbmems_ref_cnt == 0) {
		ret = hb_mem_module_open();
	}

	if (ret == 0) {
		hbmems_ref_cnt++;
	}
	(void)pthread_mutex_unlock(&hbmems_lock);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief decrease the module count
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
static void dec_module_cnt(void)
{
	(void)pthread_mutex_lock(&hbmems_lock);
	if (hbmems_ref_cnt > 0) {
		hbmems_ref_cnt--;
		if (hbmems_ref_cnt == 0) {
			(void)hb_mem_module_close();
		}
	}
	(void)pthread_mutex_unlock(&hbmems_lock);

	return;
}

#ifdef __linux__
/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief get the hbmem version
 *
 * @param[out] major: Major version number
 * @param[out] minor: Minor version number
 * @param[out] patch: Patch version number
 *
 * @retval "0": succeed
 * @retval "-1": failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbmem_version(uint32_t *major, uint32_t *minor, uint32_t *patch)
{
	int32_t ret = -1;

	if (hb_mem_get_version(major, minor, patch) == 0) {
		ret = 0;
	}

	return ret;
}
#endif

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the hbmem heap flags
 *
 * @param[in] flag: the base flag
 *
 * @retval hbmem_flags: the new flag
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t get_hbmem_flags(uint64_t flag)
{
	uint64_t type;
	uint64_t hbmem_flags = (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN;;

	type = BACKEND_TYPE_RAW(flag);
	if (type == (uint64_t)BACKEND_ION_CMA) {
		hbmem_flags = (uint64_t)hbmem_flags | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_DMA;
	} else if (type == (uint64_t)BACKEND_ION_CARVEOUT) {
		hbmem_flags = (uint64_t)hbmem_flags | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	} else if (type == (uint64_t)BACKEND_ION_SRAM) {
		hbmem_flags = (uint64_t)hbmem_flags | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM;
	} else {
		hbmem_flags = (uint64_t)hbmem_flags | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_DMA;
	}

	return hbmem_flags;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief alloc hobot memory
 *
 * @param[in] size: Size of memory space to be allocated
					range: (0, ); default: 0
 * @param[in] flag: Request identifier @hbmem_backends
 * @param[in] lable: String to identify the memory space
 *
 * @retval "=0": failed
 * @retval "!=0": succeed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbmem_addr_t hbmem_alloc(uint32_t size, uint64_t flag, const char* label)
{
	int32_t ret = -1;
	hbmem_addr_t vaddr = 0ULL;
	uint64_t hbmem_flags;
	hb_mem_common_buf_t buf = {0, };
	const char * hbmem_cacheable;

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return vaddr;
	}

	hbmem_flags = get_hbmem_flags(flag);

	if ((flag & (uint64_t)MEM_CACHEABLE) != 0ULL) {
		hbmem_cacheable = getenv(ENV_HBMEM_CACHEABLE);
		if (hbmem_cacheable != NULL) {
			if (strcmp(hbmem_cacheable, "false") == 0) {
				flag &= (~(uint64_t)MEM_CACHEABLE);
			}
		}
	}
	if ((flag & (uint64_t)MEM_CACHEABLE) != 0ULL) {
		hbmem_flags = (uint64_t)hbmem_flags | (uint64_t)HB_MEM_USAGE_CACHED;
	}
	hbmem_flags = (uint64_t)hbmem_flags | (((flag >> USER_FLAG_BIT_SHIFT) & USER_FLAG_MASK) <<
					(PRIVATE_USER_MODULE_MEM_BIT_SHIFT));

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = hb_mem_alloc_com_buf_with_lable(size, hbmem_flags, label, &buf);
	if (ret == 0) {
		ret = inc_module_cnt();
		if (ret == 0) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			vaddr = (hbmem_addr_t)buf.virt_addr;
		} else {
			(void)hb_mem_free_buf(buf.fd);
		}
	}
	dec_module_cnt();
	if (vaddr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	return vaddr;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief free hobot memory
 *
 * @param[in] addr: the return value of hbmem_alloc
					range: (0, ); default: 0
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hbmem_free(hbmem_addr_t addr)
{
	int32_t ret = -1;

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return;
	}

	ret = hb_mem_free_buf_with_vaddr(addr);
	if (ret == 0) {
		dec_module_cnt();
	}
	dec_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Map the memory space of the known physical address with hbmem
 *
 * @param[in] phyaddr: Start address (page alignment)
					   range: (0, ); default: 0
 * @param[in] size: Size of mmap
					range: (0, ); default: 0
 * @param[in] flag: Request identifier @hbmem_backends
 *
 * @retval "=0": failed
 * @retval "!=0": succeed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbmem_addr_t hbmem_mmap(uint64_t phyaddr, uint32_t size, uint64_t flag)
{
	int32_t ret = -1;
	hbmem_addr_t vaddr = 0ULL;
	uint64_t hbmem_flags = (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN;
	const char * hbmem_cacheable;
	hb_mem_common_buf_t buf = {0, };

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return vaddr;
	}

	if ((flag & (uint64_t)MEM_CACHEABLE) != 0ULL) {
		hbmem_cacheable = getenv(ENV_HBMEM_CACHEABLE);
		if (hbmem_cacheable != NULL) {
			if (strcmp(hbmem_cacheable, "false") == 0) {
				flag &= (~(uint64_t)MEM_CACHEABLE);
			}
		}
	}
	if ((flag & (uint64_t)MEM_CACHEABLE) != 0ULL) {
		hbmem_flags = (uint64_t)hbmem_flags | (uint64_t)HB_MEM_USAGE_CACHED;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = hb_mem_import_com_buf_with_paddr(phyaddr, size, hbmem_flags, &buf);
	if (ret == 0) {
		ret = inc_module_cnt();
		if (ret == 0) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			vaddr = (hbmem_addr_t)buf.virt_addr;
		} else {
			(void)hb_mem_free_buf(buf.fd);
		}
	}
	dec_module_cnt();
	if (vaddr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	return vaddr;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Use share_id maps the memory space of the known physical address to hbmem
 *
 * @param[in] phyaddr: Start address (page alignment)
					   range: (0, ); default: 0
 * @param[in] size: Map Size
					range: (0, ); default: 0
 * @param[in] flag: Request identifier @hbmem_backends
 * @param[in] share_id: the share id
						range: [0, ); default: 0
 *
 * @retval "=0": failed
 * @retval "!=0": succeed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbmem_addr_t hbmem_mmap_with_share_id(uint64_t phyaddr, uint32_t size,
				uint64_t flag, int32_t share_id)
{
	int32_t ret = -1;
	hbmem_addr_t vaddr = 0ULL;
	uint64_t hbmem_flags = (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN;
	const char * hbmem_cacheable;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return vaddr;
	}

	if ((flag & (uint64_t)MEM_CACHEABLE) != 0ULL) {
		hbmem_cacheable = getenv(ENV_HBMEM_CACHEABLE);
		if (hbmem_cacheable != NULL) {
			if (strcmp(hbmem_cacheable, "false") == 0) {
				flag &= (~(uint64_t)MEM_CACHEABLE);
			}
		}
	}
	if ((flag & (uint64_t)MEM_CACHEABLE) != 0ULL) {
		hbmem_flags = (uint64_t)hbmem_flags | (uint64_t)HB_MEM_USAGE_CACHED;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	in_buf.flags = hbmem_flags;
	in_buf.phys_addr = phyaddr;
	in_buf.share_id = share_id;
	in_buf.size = size;
	ret = hb_mem_import_com_buf(&in_buf, &out_buf);
	if (ret == 0) {
		ret = inc_module_cnt();
		if (ret == 0) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			vaddr = (hbmem_addr_t)out_buf.virt_addr;
		} else {
			(void)hb_mem_free_buf(out_buf.fd);
		}
	}
	dec_module_cnt();
	if (vaddr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	return vaddr;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief release the hbmem_mmap
 *
 * @param[in] addr: the return value of hbmem_alloc
					range: (0, ); default: 0
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hbmem_munmap(hbmem_addr_t addr)
{
	hbmem_free(addr);
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Use the system's dma to complete the copy operation of data in two hbmem memory spaces
 *
 * @param[in] dst: Start address of target hbmem space
				   range: (0, ); default: 0
 * @param[in] src: Start address of source hbmem space
				   range: (0, ); default: 0
 * @param[in] size: Memory space size to be copied
					range: (0, ); default: 0
 *
 * @retval "=0": succeed
 * @retval "<0": failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbmem_dmacpy(hbmem_addr_t dst, hbmem_addr_t src, uint32_t size)
{
	int32_t ret = -1;

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to dmacpy buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return -1;
	}

	ret = hb_mem_dma_copy(dst, src, size);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to dmacpy buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		ret = -1;
	}
	dec_module_cnt();

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get the hidden object type of hbmem space corresponding to hbmem_addr_t
 *
 * @param[in] addr: the return value of hbmem_alloc
					range: (0, ); default: 0
 *
 * @retval "=0": uncacheable
 * @retval ">0": cacheable
 * @retval "<0": invalid hbmem_addr_t
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbmem_is_cacheable(hbmem_addr_t addr)
{
	int32_t ret = -1, result = -1;
	hbmem_addr_t start;
	uint64_t size;
	int64_t flags;

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to check cachable buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return -1;
	}

	ret = hb_mem_get_buf_info(addr, &start, &size, &flags);
	if (ret == 0) {
		result = (0UL != ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_CACHED)) ? 1 : 0;
	} else {
		MEMLOG(ERR, "%s <%s:%d> Fail to check cachable buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		result = -1;
	}
	dec_module_cnt();

	return result;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Invalid operation on hidden objects in hbmem memory space
 *
 * @param[in] addr: the return value of hbmem_alloc
					range: (0, ); default: 0
 * @param[in] size: the invalid size
					range: (0, ); default: 0
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hbmem_cache_invalid(hbmem_addr_t addr, uint32_t size)
{
	int32_t ret = -1;

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to invalidate buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return;
	}

	ret = hb_mem_invalidate_buf_with_vaddr(addr, size);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to invalidate buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}
	dec_module_cnt();
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Clean operation on hidden objects in hbmem memory space
 *
 * @param[in] addr: the return value of hbmem_alloc
					range: (0, ); default: 0
 * @param[in] size: the clean size
					range: (0, ); default: 0
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hbmem_cache_clean(hbmem_addr_t addr, uint32_t size)
{
	int32_t ret = -1;

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to clean buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return;
	}

	ret = hb_mem_flush_buf_with_vaddr(addr, size);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to clean buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}
	dec_module_cnt();
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get the actual ddr physical address corresponding to the hbmem memory space address
 *
 * @param[in] addr: valid hbmem_addr_t
					range: (0, ); default: 0
 *
 * @retval "=0": failed
 * @retval "!=0": succeed,physical address
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint64_t hbmem_phyaddr(hbmem_addr_t addr)
{
	int32_t ret = -1;
	uint64_t paddr = 0ULL;

	if (addr == 0ULL) {
		return 0;
	}

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get physical buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return paddr;
	}

	ret = hb_mem_get_phys_addr(addr, &paddr);
	if (ret != 0) {
		MEMLOG(INFO, "%s <%s:%d> Fail to get physical buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		paddr = 0ULL;
	}
	dec_module_cnt();

	return paddr;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get the real virtual address corresponding to the hbmem memory space address
 *
 * @param[in] addr: the return value of hbmem_alloc
					range: (0, ); default: 0
 *
 * @retval "=0": Invalid virtual address
 * @retval "!=0": virtual address
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint64_t hbmem_virtaddr(hbmem_addr_t addr)
{
	int32_t ret = -1;
	hbmem_addr_t vaddr = 0ULL;
	hbmem_addr_t start;
	uint64_t size;
	int64_t flags;

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get virtual buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return vaddr;
	}

	ret = hb_mem_get_buf_info(addr, &start, &size, &flags);
	if (ret == 0) {
		vaddr = addr;
	} else {
		MEMLOG(INFO, "%s <%s:%d> Fail to get virtual buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		vaddr = 0ULL;
	}
	dec_module_cnt();

	return vaddr;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get incoming hbmem_addr_t address value information
 *
 * @param[in] addr: the return value of hbmem_alloc
					range: (0, ); default: 0
 * @param[out] start: Corresponding starting virtual address
 * @param[out] size: the hbmem alloc size
 *
 * @retval "=0": succeed
 * @retval "<0": the hbmem_addr_t is not in hbmem space
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbmem_info(hbmem_addr_t addr, hbmem_addr_t *start, uint32_t *size)
{
	int32_t ret = -1;
	int64_t flags = 0;
	uint64_t out_size = 0;

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get buffer info(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return -1;
	}

	ret = hb_mem_get_buf_info(addr, start, &out_size, &flags);
	if (ret == 0) {
		if (out_size > U32_MAX) {
			MEMLOG(ERR, "%s <%s:%d> The output size(%llu) is larger than max U32.\n",
				TAG, __FUNCTION__, __LINE__, out_size);
			ret = -1;
		} else {
			*size = (uint32_t)out_size;
		}
	} else {
		MEMLOG(INFO, "%s <%s:%d> Fail to get buffer info(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		ret = -1;
	}
	dec_module_cnt();

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get the share_id of virtual address
 *
 * @param[in] addr: the return value of hbmem_alloc
					range: (0, ); default: 0
 * @param[out] share_id: the share_id
 *
 * @retval "=0": succeed
 * @retval "<0": Virtual address not found
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbmem_get_share_id(hbmem_addr_t addr, int32_t *share_id)
{
	int32_t ret = -1, i;
	hb_mem_common_buf_t com_buf = {0, };

	if (share_id == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL share_id ptr.\n",
			TAG, __FUNCTION__, __LINE__);
		return -1;
	}

	ret = inc_module_cnt();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share id(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return -1;
	}

	ret = hb_mem_get_com_buf_with_vaddr(addr, &com_buf);
	if (ret == 0) {
		*share_id = com_buf.share_id;
	} else {
		hb_mem_graphic_buf_t graph_buf = {0, };

		ret = hb_mem_get_graph_buf_with_vaddr(addr, &graph_buf);
		if (ret == 0) {
			if (((uint64_t)graph_buf.flags & (uint64_t)HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF) != 0UL) {
				*share_id = graph_buf.share_id[0];
			} else {
				for (i = 0; i < graph_buf.plane_cnt; i++) {
					//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
					if ((addr >= (hbmem_addr_t)graph_buf.virt_addr[i]) &&
						//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
						(addr < ((hbmem_addr_t)graph_buf.virt_addr[i] + graph_buf.size[i]))) {
						*share_id = graph_buf.share_id[i];
						break;
					}
				}
				if (i == graph_buf.plane_cnt) {
					MEMLOG(ERR, "%s <%s:%d> Fail to get share id(not found).\n",
						TAG, __FUNCTION__, __LINE__);
					ret = -1;
				}
			}
		} else {
			MEMLOG(ERR, "%s <%s:%d> Fail to get share id(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
			ret = -1;
		}
	}
	dec_module_cnt();

	return ret;
}

