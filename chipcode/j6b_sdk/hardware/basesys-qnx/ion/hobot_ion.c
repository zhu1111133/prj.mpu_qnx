/*
 * drivers/staging/android/ion/hobot_ion.c
 *
 * Copyright (C) 2020 horizon
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */
/**
 * @file hobot_ion.c
 *
 * @NO{S21E04C01U}
 * @ASIL{B}
 */

#include <errno.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <devctl.h>
#include <fcntl.h>
#include <osal.h>
#include "hb_mem_log.h"
#include "ion.h"
#include "ion_dma.h"

#define TAG "[HbmemServer]"



#define ION_GET_PHY (0)		/**< get physical custom command */
#define ION_CACHE_INVAL (1)	/**< cache invalidate custom command */
#define ION_CACHE_FLUSH (2)	/**< cache flush custom command */
#define ION_MEMCPY (3)		/**< dma copy custom command */
#define ION_CHECK_PHY_HEAP (4)  /**< phy addr check command */

#if defined(CONFIG_HOBOT_FPGA_J5) || defined(CONFIG_HOBOT_J5)
#define MAX_DMA_NUM	(2)
#else
#define MAX_DMA_NUM	(3)
#endif

/*
 * default size carveout size from
 * cma heap if no carveout set in dts
 */
#define DFT_CMA_CARVEOUT_SIZE	(512 * 0x100000)	/**< carveout heap default size from cma heap if no carveout set in dts*/

#define DFT_CMA_SIZE	(256 * 0x100000)		/**< cma heap defualt size if not set in dts*/

#define DFT_LEAST_CMA_SIZE	(128UL * 0x100000UL)	/**< the least cma heap size*/

#define TRUE		(bool)1
#define FALSE		(bool)0

#define DMA_TRANSFER_TIMEOUT_MS		1000	//1s

#define HBMEM_THREAD_STACK_SIZE		(32 * 1024)

#define HOBOT_ION_IN_RANGE(addr, start, len) ((addr) >= (start) && (addr) < ((start) + (len)))

/**
 * Purpose: Store ion device, ion heaps and dma channel information
 * Value: NA
 * Range: NA
 * Attention: NA
 */
/**
 * store ion device, ion heaps and dma channel information
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct hobot_ion *hb_ion;

/**
 * Purpose: Ion device, for other driver use hobot ion device in kernel
 * Value: NA
 * Range: NA
 * Attention: NA
 */
/**
 * ion device for other driver use hobot ion device in kernel
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
struct ion_device *hb_ion_dev;
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01


/**
 * Purpose: all hobot ion can support heaps
 * Value: NA
 * Range: NA
 * Attention: NA
 */
/**
 * all hobot ion can support heaps
 */
static struct ion_platform_heap hobot_heaps[] = {
		{
			.id	= (uint32_t)ION_HEAP_TYPE_SYSTEM,
			.type	= ION_HEAP_TYPE_SYSTEM,
			.name	= TYPED_MEMORY_SYSTEM,
			.alias_name = TYPED_MEMORY_SYSTEM,
			.raw_name = "system",
		},
		{
			.id	= (uint32_t)ION_HEAP_TYPE_SYSTEM_CONTIG,
			.type	= ION_HEAP_TYPE_SYSTEM_CONTIG,
			.name	= TYPED_MEMORY_SYSTEM_CONTIG,
			.alias_name = TYPED_MEMORY_SYSTEM_CONTIG,
			.raw_name = "system_contig",
		},
		{
			.id	= (uint32_t)ION_HEAP_TYPE_CARVEOUT,
			.type	= ION_HEAP_TYPE_CARVEOUT,
			.name	= TYPED_MEMORY_CARVEOUT,
			.alias_name = TYPED_MEMORY_CARVEOUT_ALIAS,
			.raw_name = "carveout",
			.size	= SZ_4M,
		},
		{
			.id	= (uint32_t)ION_HEAP_TYPE_CHUNK,
			.type	= ION_HEAP_TYPE_CHUNK,
			.name	= TYPED_MEMORY_CHUNK,
			.alias_name = TYPED_MEMORY_CHUNK,
			.raw_name = "chunk",
			.size	= SZ_4M,
			.align	= SZ_64K,
			.priv	= (void *)(SZ_64K),
		},
		{
			.id	= (uint32_t)ION_HEAP_TYPE_DMA,
			.type	= ION_HEAP_TYPE_DMA,
			.name	= TYPED_MEMORY_CMA,
			.alias_name = TYPED_MEMORY_CMA_ALIAS,
			.raw_name = "ion_cma",
		},
		{
			.id     = (uint32_t)ION_HEAP_TYPE_CUSTOM,
			.type   = ION_HEAP_TYPE_CUSTOM,
			.name   = TYPED_MEMORY_CUSTOM,
			.alias_name = TYPED_MEMORY_CUSTOM,
			.raw_name = "custom",
		},
		{
			.id 	= (uint32_t)ION_HEAP_TYPE_CMA_RESERVED,
			.type	= ION_HEAP_TYPE_CMA_RESERVED,
			.name	= TYPED_MEMORY_CMA_RESERVED,
			.alias_name = TYPED_MEMORY_CMA_RESERVED_ALIAS,
			.raw_name = "cma_reserved",
			.size	= SZ_4M,
		},
		{
			.id = (uint32_t)ION_HEAP_TYPE_SRAM_LIMIT,
			.type	= ION_HEAP_TYPE_SRAM_LIMIT,
			.name	= TYPED_MEMORY_SRAM_LIMIT,
			.alias_name = TYPED_MEMORY_SRAM_LIMIT,
			.raw_name = "limit_sram",
		},
		{
			.id = (uint32_t)ION_HEAP_TYPE_INLINE_ECC,
			.type	= ION_HEAP_TYPE_INLINE_ECC,
			.name	= TYPED_MEMORY_INLINE_ECC,
			.alias_name = TYPED_MEMORY_INLINE_ECC,
			.raw_name = "inline_ecc",
		},
		{
			.id = (uint32_t)ION_HEAP_TYPE_DMA_EX,
			.type	= ION_HEAP_TYPE_DMA_EX,
			.name	= TYPED_MEMORY_DMA_EX,
			.alias_name = TYPED_MEMORY_DMA_EX,
			.raw_name = "cma_ex",
		},
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t hobot_ion_dma_transfer_buffer(struct ion_buffer *dst_buffer, struct ion_buffer *src_buffer,
		dma_addr_t dst, dma_addr_t src, size_t total_size, size_t *transfered_size)
{
	int32_t ret;
	struct ion_buffer *priv_dst_buffer, *priv_src_buffer;
	size_t dma_copy_size, dst_remain_size, src_remain_size;
	dma_addr_t dst_start_phys_addr1 = 0, dst_start_phys_addr2 = 0;
	size_t dst_len1 = 0, dst_len2 = 0;
	dma_addr_t src_start_phys_addr1 = 0, src_start_phys_addr2 = 0;
	size_t src_len1 = 0, src_len2 = 0;
	dma_addr_t sec_dst_phys_addr, sec_src_phys_addr;

	if (IS_ERR(dst_buffer)) {
		(void)pr_err("%s: error dst buffer ptr:0x%pK\n", __func__, dst_buffer);
		return -EINVAL;
	}

	if (IS_ERR(src_buffer)) {
		(void)pr_err("%s: error src buffer ptr:0x%pK\n", __func__, src_buffer);
		return -EINVAL;
	}

	//get dst buffer information
	ret = dst_buffer->heap->ops->phys(dst_buffer->heap, dst_buffer, &dst_start_phys_addr1, &dst_len1);
	if (ret != 0) {
		pr_err("%s: Failed to get dst physical address\n", __func__);
		return ret;
	}

	if (dst_buffer->priv_buffer != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		priv_dst_buffer = (struct ion_buffer *)dst_buffer->priv_buffer;
		ret =dst_buffer->heap->ops->phys(dst_buffer->heap, priv_dst_buffer, &dst_start_phys_addr2, &dst_len2);
		if (ret != 0) {
			pr_err("%s: Failed to get dst second buffer physical address\n", __func__);
			return ret;
		}
		dst_len1 -= dst_len2;
	} else {
		dst_start_phys_addr2 = dst_start_phys_addr1 + dst_len1;
	}

	//get src buffer information
	ret = src_buffer->heap->ops->phys(src_buffer->heap, src_buffer, &src_start_phys_addr1, &src_len1);
	if (ret != 0) {
		pr_err("%s: Failed to get src physical address\n", __func__);
		return ret;
	}

	if (src_buffer->priv_buffer != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		priv_src_buffer = (struct ion_buffer *)src_buffer->priv_buffer;
		ret = src_buffer->heap->ops->phys(src_buffer->heap, priv_src_buffer, &src_start_phys_addr2, &src_len2);
		if (ret != 0) {
			pr_err("%s: Failed to get src second buffer physical address\n", __func__);
			return ret;
		}
		src_len1 -= src_len2;
	} else {
		src_start_phys_addr2 = src_start_phys_addr1 + src_len1;
	}

	//calculate dst remain size
	if (HOBOT_ION_IN_RANGE(dst, dst_start_phys_addr1, dst_len1)) {
		dst_remain_size = (dst_start_phys_addr1 + dst_len1) - dst;
	} else {
		sec_dst_phys_addr = dst - dst_start_phys_addr1 - dst_len1 + dst_start_phys_addr2;
		if (HOBOT_ION_IN_RANGE(sec_dst_phys_addr, dst_start_phys_addr2, dst_len2)) {
			dst_remain_size = (dst_start_phys_addr2 + dst_len2) - sec_dst_phys_addr;
		} else {
			(void)pr_err("%s: invalid dst addr:0x%lx\n", __func__, dst);
			return -EINVAL;
		}
		dst = sec_dst_phys_addr;
	}

	//calculate src remain size
	if (HOBOT_ION_IN_RANGE(src, src_start_phys_addr1, src_len1)) {
		src_remain_size = (src_start_phys_addr1 + src_len1) - src;
	} else {
		sec_src_phys_addr = src - src_start_phys_addr1 - src_len1 + src_start_phys_addr2;
		if (HOBOT_ION_IN_RANGE(sec_src_phys_addr, src_start_phys_addr2, src_len2)) {
			src_remain_size = (src_start_phys_addr2 + src_len2) - sec_src_phys_addr;
		} else {
			(void)pr_err("%s: invalid src addr:0x%lx\n", __func__, src);
			return -EINVAL;
		}
		src = sec_src_phys_addr;
	}

	dma_copy_size = min(min(dst_remain_size, src_remain_size), total_size);
	ret = hobot_ion_dma_transfer(dst, src, dma_copy_size);
	if (ret != 0) {
		(void)pr_err("%s: failed to dma transfer, dst addr:0x%lx, src addr:0x%lx, size:0x%lx\n",
				__func__, dst, src, dma_copy_size);
		return -EINVAL;
	}
	*transfered_size = dma_copy_size;

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t hobot_ion_dma_copy(struct ion_client *client, int32_t dst_handle_id, int32_t src_handle_id,
		dma_addr_t dst, dma_addr_t src, size_t len)
{

	int32_t ret = 0;
	struct ion_buffer *dst_buffer, *src_buffer;
	struct ion_handle *dst_handle, *src_handle;
	size_t remain_size, complete_size;
	dma_addr_t transfer_src, transfer_dst;

	if (client == NULL) {
		(void)pr_err("%s: client cannot be null\n", __func__);
		return -EINVAL;
	}

	if (len == 0UL) {
		(void)pr_err("%s: invalid input len:0x%lx\n", __func__, len);
		return -EINVAL;
	}

	//1. find the src_handle_id
	osal_mutex_lock(&client->lock);

	dst_handle = ion_handle_get_by_id_nolock(client, dst_handle_id);
	if (IS_ERR(dst_handle)) {
		osal_mutex_unlock(&client->lock);
		(void)pr_err("%s: find ion dst handle failed [%ld].",
				__func__, PTR_ERR(dst_handle));
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(dst_handle);
	}
	dst_buffer = dst_handle->buffer;

	src_handle = ion_handle_get_by_id_nolock(client, src_handle_id);
	if (IS_ERR(src_handle)) {
		osal_mutex_unlock(&client->lock);
		ion_handle_put(dst_handle);
		(void)pr_err("%s: find ion dst handle failed [%ld].",
				__func__, PTR_ERR(src_handle));
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(src_handle);
	}
	src_buffer = src_handle->buffer;
	osal_mutex_unlock(&client->lock);

	remain_size = len;
	transfer_src = src;
	transfer_dst = dst;
	osal_mutex_lock(&hb_ion->dma_lock);
	while (remain_size > 0UL) {
		ret = hobot_ion_dma_transfer_buffer(dst_buffer, src_buffer, transfer_dst,
				transfer_src, remain_size, &complete_size);
		if (ret != 0) {
			(void)pr_err("%s: hobot ion dma transfer failed\n", __func__);
			break;
		}
		remain_size -= complete_size;
		transfer_dst += complete_size;
		transfer_src += complete_size;
	}
	osal_mutex_unlock(&hb_ion->dma_lock);
	ion_handle_put(dst_handle);
	ion_handle_put(src_handle);

	return ret;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief create the heap
 *
 * @param[in] ion_cc: the ion cma carveout heap
 * @param[in] size: the ion cma carveout heap size
 * @param[in] heap_id_mask: the heap mask
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 * @retval ">0": err ptr
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t ion_cma_carveout_range_create(struct ion_cma_carveout *ion_cc, size_t size,
					unsigned int heap_id_mask)
{
	struct ion_platform_heap *heap_data;
	int32_t ret, i;

	if (!ion_cc->cc_is_valid) {
		return 0;
	}

	ion_cc->i_cc_client = ion_client_create(hb_ion->ion_dev,
			"ion_cma_carveout");
	if (ion_cc->i_cc_client == NULL) {
		(void)pr_err("Create ion cma carveout client failed!!\n");
		return -ENOMEM;
	}

	ion_cc->i_cc_handle = ion_alloc(ion_cc->i_cc_client,
			size, 0x10, heap_id_mask, 0xffffU << 16);
	if ((ion_cc->i_cc_handle == NULL)
			|| IS_ERR(ion_cc->i_cc_handle)) {
		ion_client_destroy(ion_cc->i_cc_client);
		ion_cc->i_cc_handle = NULL;
		ion_cc->i_cc_client = NULL;
		(void)pr_err("Alloc ion cma carveout buffer failed!!\n");
		return -ENOMEM;
	}

	ret = ion_phys(ion_cc->i_cc_client,
			ion_cc->i_cc_handle->id,
			&ion_cc->start, &ion_cc->size);
	if (ret != 0) {
		ion_free(ion_cc->i_cc_client,
				ion_cc->i_cc_handle);
		ion_client_destroy(ion_cc->i_cc_client);
		ion_cc->i_cc_handle = NULL;
		ion_cc->i_cc_client = NULL;
		(void)pr_err("Alloced ion cma carveout buffer get phys failed!!\n");
		return -ENOMEM;
	}

	hobot_heaps[ion_cc->heap_type].base = ion_cc->start;
	hobot_heaps[ion_cc->heap_type].size = ion_cc->size;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; (uint64_t)i < ARRAY_SIZE(hobot_heaps); i++) {
		heap_data = &hobot_heaps[i];

		if (heap_data->type == ion_cc->heap_type &&
							heap_data->base != 0ULL) {
			hb_ion->heaps[i] = ion_heap_create(heap_data);
			if (IS_ERR_OR_NULL(hb_ion->heaps[i])) {
				ion_free(ion_cc->i_cc_client,
						ion_cc->i_cc_handle);
				ion_client_destroy(ion_cc->i_cc_client);
				ion_cc->i_cc_handle = NULL;
				ion_cc->i_cc_client = NULL;
				hobot_heaps[ion_cc->heap_type].base = 0;
				hobot_heaps[ion_cc->heap_type].size = 0;
				(void)pr_err("Create ion cma carveout heap failed!!\n");
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				return PTR_ERR(hb_ion->heaps[i]);
			}
			ion_device_add_heap(hb_ion->ion_dev, hb_ion->heaps[i]);
			break;
		}
	}

	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief hobot ion ioctl for get phsical address,flush cache,invalidate cache and dma copy
 *
 * @param[in] client: the ion client
 * @param[in] cmd: the command
 * @param[in] arg: the user data address
 *
 * @retval "0": in the carveout heap range
 * @retval "-EINVAL": out of the carveout heap range
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static long hobot_ion_ioctl(struct ion_client *client,
			    unsigned int cmd, unsigned long arg)
{
	struct ion_phy_data phy_data;
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	memcpy((void *)&phy_data, (void*)arg, sizeof(struct ion_phy_data));

	switch (cmd) {
		case ION_GET_PHY:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			ret = ion_phys(client, (long)phy_data.handle,
					&phy_data.paddr, &phy_data.len);
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
			//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
			if (memcpy((void *)arg, (void *)&phy_data, sizeof(struct ion_phy_data))) {
				(void)pr_err("ION get phy addr[0x%lx] copy to user failed!!\n",
						phy_data.paddr);
				return -EFAULT;
			}

			break;
		case ION_CACHE_FLUSH:
			if (phy_data.paddr == 0ULL) {
				(void)pr_err("ION cache flush addr[0x%lx] error\n", phy_data.paddr);
				return -EINVAL;
			}
			ret = hb_mem_cache_flush(client, &phy_data);
			if (ret) {
				(void)pr_err("ION cache flush addr[0x%lx] error(%d)\n", phy_data.paddr, ret);
				return ret;
			}
			break;
		case ION_CACHE_INVAL:
			if (phy_data.paddr == 0ULL) {
				(void)pr_err("ION cache invalid addr[0x%lx] error\n", phy_data.paddr);
				return -EINVAL;
			}
			ret = hb_mem_cache_invalidate(client, &phy_data);
			if (ret) {
				(void)pr_err("ION cache invalidat addr[0x%lx] error(%d)\n", phy_data.paddr, ret);
				return ret;
			}
			break;
		case ION_MEMCPY:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			ret = hobot_ion_dma_copy(client, phy_data.handle, phy_data.src_handle, phy_data.paddr,
					phy_data.reserved, phy_data.len);
			break;
		case ION_CHECK_PHY_HEAP:
    		ret = ion_check_in_heap_carveout(phy_data.paddr, phy_data.len);
    		break;
		default:
			return -ENOTTY;
	}
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t ion_get_all_heap_size(uint64_t *heap_size, int32_t num)
{
	size_t heap_num = 0;
	int32_t i = 0;

	if (heap_size == NULL) {
		(void)pr_err("Invalid heap size ptr!!\n");
		return -EINVAL;
	}

	if (num <= 0) {
		(void)pr_err("invalid paramter num:%d, should be [%ld, )!!\n", num, heap_num);
		return -EINVAL;
	}

	heap_num = sizeof(hobot_heaps) / sizeof(hobot_heaps[0]);
	if ((size_t)num < heap_num) {
		(void)pr_err("invalid paramter num:%d, should be [%ld, )!!\n", num, heap_num);
		return -EINVAL;
	}

	for (i = 0; (size_t)i < heap_num; i++) {
		heap_size[i] = hobot_heaps[i].size;
	}

	return 0;
}

/**
 * @NO{S21E04C01I}
 * @ASIL{B}
 * @brief Check the memory whether it is within the carveout heap range
 *
 * @param[in] start: the start phyiscal address
 * @param[in] size: the memory size
 *
 * @retval "0": in the carveout heap range
 * @retval "-EINVAL": out of the carveout heap range
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t ion_check_in_heap_carveout(phys_addr_t start, size_t size)
{
	struct ion_platform_heap *cvt = &hobot_heaps[ION_HEAP_TYPE_CARVEOUT];
	struct ion_platform_heap *cma_reserved = &hobot_heaps[ION_HEAP_TYPE_CMA_RESERVED];
	struct ion_platform_heap *dma = &hobot_heaps[ION_HEAP_TYPE_DMA];
	phys_addr_t end_addr = start + size;

	if ((start == 0ULL) || (size == 0UL)) {
		(void)pr_err("invalid input parameter, start: 0x%lx, size: 0x%lx\n", start, size);
		return -EINVAL;
	}

	//rolling
	if (start > end_addr) {
		(void)pr_err("invalid input parameter, start: 0x%lx, size: 0x%lx\n", start, size);
		return -EINVAL;
	}

	if ((start < cvt->base || end_addr > cvt->base + cvt->size)
		&& (start < cma_reserved->base || end_addr > cma_reserved->base + cma_reserved->size)
		&& (start < dma->base || end_addr > dma->base + dma->size)) {
		return -EINVAL;
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief get the heap size by heap_id
 *
 * @param[in] heap_id: the heap id
 *
 * @retval "total_size": the heap size
 * @retval "-EINVAL": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
size_t hobot_get_heap_size(uint32_t heap_id)
{
	size_t total_size = 0;
	uint32_t i = 0;
	struct ion_platform_heap *heap_data;

	if (heap_id > (uint32_t)ION_HEAP_TYPE_DMA_EX)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return -EINVAL;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01s
	for (i = 0U; i < ARRAY_SIZE(hobot_heaps); i++) {
		heap_data = &hobot_heaps[i];

		if (heap_data->id != heap_id)
			continue;
		total_size = heap_data->size;
	}

	return total_size;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if 0
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct ion_device *hobot_ion_get_ion_device(void)
{
	return hb_ion_dev;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#endif

#define HOBOT_ION_MEMORY_END		0x1000000000UL
/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief check whether heap range in memory range
 *
 * @param[in] heap_base: the heap start address
 * @param[in] heap_end: the heap end address
 *
 * @retval "0": success
 * @retval "-EINVAL": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_check_heap_valid(phys_addr_t heap_base, phys_addr_t heap_end)
{
	//uint64_t i = 0;
	phys_addr_t block_start = 0UL;
	phys_addr_t block_end = HOBOT_ION_MEMORY_END;

	//for_each_mem_range(i, &block_start, &block_end) {
	if ((heap_base > block_start) && (heap_end <= block_end)) {
		return 0;
	} else {
		return -EINVAL;
	}
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t hobot_ion_get_heap_info(struct device_node *rnode, char *heap_name, int32_t heap_id,
				size_t default_size)
{
	struct device_node *hb_node;
	struct resource ion_pool_reserved;
	const char *status;
	int32_t ret = 0;

	hb_node = of_find_compatible_node(rnode, NULL, heap_name);
	if (hb_node != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		status = of_get_property(hb_node, "status", NULL);
		if ((status == NULL) || (strcmp(status, "okay") == 0)
				|| (strcmp(status, "ok") == 0)) {
			if (of_address_to_resource(hb_node, 0, &ion_pool_reserved) == 0) {
				hobot_heaps[heap_id].base
					= ion_pool_reserved.start;
				hobot_heaps[heap_id].size
					= resource_size(&ion_pool_reserved);
				(void)pr_info("Reserverd %s MEM start 0x%lx, size 0x%lx\n",
						heap_name,
						hobot_heaps[heap_id].base,
						hobot_heaps[heap_id].size);
				ret = hobot_check_heap_valid(hobot_heaps[heap_id].base,
						hobot_heaps[heap_id].base + hobot_heaps[heap_id].size);
				if (ret < 0) {
					(void)pr_info("Hobot ion-pool not in memory range\n");
					of_node_put(hb_node);
					return -EINVAL;
				}
			}
		} else {
			hobot_heaps[heap_id].size = default_size;
		}
		of_node_put(hb_node);
	} else {
		(void)of_node_get(rnode);
	}

	return ret;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief prepare the heaps, read the information from dts
 *
 * @param[in] hb_ion: the hobot ion information structure
 *
 * @retval "0": in the carveout heap range
 * @retval "-EINVAL": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_heaps_prepare(struct hobot_ion *hb_ion_data)
{
	struct device_node *hb_node, *rnode;
	int32_t err = 0, ret = 0;

	if (hb_ion_data == NULL) {
		return -EINVAL;
	}
#if 0
	/* Allocate a hobot chunk heap */
	hb_ion_data->chunk_ptr = alloc_pages_exact(
			hobot_heaps[ION_HEAP_TYPE_CHUNK].size,
			0);
	if (hb_ion_data->chunk_ptr != NULL) {
		hobot_heaps[ION_HEAP_TYPE_CHUNK].base =
			virt_to_phys(hb_ion_data->chunk_ptr);
	} else {
		(void)pr_err("hobot_ion: Could not allocate chunk\n");
	}
#endif
	rnode = of_find_node_by_path("/reserved-memory");
	if (rnode == NULL) {
		(void)pr_err("Hobot ION can't find reserved mem for heaps\n");
		return 0;
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-pool", (int32_t)ION_HEAP_TYPE_CMA_RESERVED,
							//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
							(size_t)DFT_CMA_CARVEOUT_SIZE);
	if (ret < 0) {
		(void)pr_info("Hobot ion-pool memory range get failed\n");
		return ret;
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-carveout", (int32_t)ION_HEAP_TYPE_CARVEOUT,
							//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
							(size_t)DFT_CMA_CARVEOUT_SIZE);
	if (ret < 0) {
		(void)pr_info("Hobot ion-carveout memory range get failed\n");
		return ret;
	}

	hb_node = of_find_compatible_node(rnode, NULL, "shared-dma-pool");
	if (hb_node != NULL) {
		err = of_property_read_u64(hb_node, "reserved-size", &hb_ion_data->cma_reserved_size);
		if (err != 0) {
			hb_ion_data->cma_reserved_size = 0;
		}
		err = of_property_read_u64(hb_node, "default-size", &hb_ion_data->cma_default_size);
		if (err != 0) {
			hb_ion_data->cma_default_size = DFT_CMA_SIZE;
		}
		of_node_put(hb_node);
	} else {
		(void)of_node_get(rnode);
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-sram", (int32_t)ION_HEAP_TYPE_CUSTOM,
							(size_t)0UL);
	if (ret < 0) {
		(void)pr_info("Hobot ion-sram memory range get failed\n");
		return ret;
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-sram-limit", (int32_t)ION_HEAP_TYPE_SRAM_LIMIT,
							(size_t)0UL);
	if (ret < 0) {
		(void)pr_info("Hobot ion-sram-limit memory range get failed\n");
		return ret;
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-inline-ecc", (int32_t)ION_HEAP_TYPE_INLINE_ECC,
							(size_t)0UL);
	if (ret < 0) {
		(void)pr_info("Hobot ion-inline-ecc memory range get failed\n");
		return ret;
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-cma", (int32_t)ION_HEAP_TYPE_DMA,
							(size_t)0UL);
	if (ret < 0) {
		(void)pr_info("Hobot ion-cma memory range get failed\n");
		return ret;
	}

	return 0;
}

/* code review E1: Linux interface without return value */
/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief unprepare the heaps, free the chunk heap
 *
 * @param[in] hb_ion: the hobot ion information structure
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
static void hobot_heaps_unprepare(struct hobot_ion *hb_ion_data)
{
#if 0
	if (hb_ion_data->chunk_ptr != NULL) {
		free_pages_exact(hb_ion_data->chunk_ptr,
				hobot_heaps[ION_HEAP_TYPE_CHUNK].size);
		hb_ion_data->chunk_ptr = NULL;
	}
#endif
}

/* code review E1: Linux interface without return value */
/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief create cma carveout heaps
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static void hobot_ion_cma_carveout_prepare(struct hobot_ion *hb_ion_data)
{
	size_t ion_cma_size = 0, ion_cma_extra_size = 0;

	if ((hobot_heaps[ION_HEAP_TYPE_CMA_RESERVED].base == 0ULL) ||
		(hobot_heaps[ION_HEAP_TYPE_CARVEOUT].base == 0ULL)) {
		if (hobot_heaps[ION_HEAP_TYPE_DMA].size == 0UL) {
			(void)pr_err("hobot_ion: fail to find dma heap.\n");
			return;
		}
		if (hobot_heaps[ION_HEAP_TYPE_DMA_EX].size == 0UL) {
			(void)osal_pr_info("hobot_ion: No dma extra heap.\n");
			hb_ion_data->multi_cma = 0;
			hb_ion_data->ion_dev->multi_cma = 0;
		} else {
			hb_ion_data->multi_cma = 1;
			hb_ion_data->ion_dev->multi_cma = 1;
		}

		if (hb_ion_data->cma_reserved_size == 0UL) {
			if (hb_ion_data->multi_cma == 0) {
				hb_ion_data->cma_reserved_size = (ion_cma_size > (hobot_heaps[ION_HEAP_TYPE_CARVEOUT].size
					+ hb_ion_data->cma_default_size)) ?
					(ion_cma_size - hobot_heaps[ION_HEAP_TYPE_CARVEOUT].size - hb_ion_data->cma_default_size) :
					((ion_cma_size > hobot_heaps[ION_HEAP_TYPE_CARVEOUT].size) ?
					(ion_cma_size - hobot_heaps[ION_HEAP_TYPE_CARVEOUT].size) : 0U);
			} else {
				hb_ion_data->cma_reserved_size = ion_cma_extra_size;
			}
		}
	}
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	hb_ion_data->ion_cma_cc.cc_is_valid = FALSE;
	if (hb_ion_data->cma_reserved_size != 0UL) {
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
		hb_ion_data->ion_cma_cc.cc_is_valid = TRUE;
		if (hobot_heaps[ION_HEAP_TYPE_CMA_RESERVED].base == 0ULL) {
			hb_ion_data->ion_cma_cc.heap_type = ION_HEAP_TYPE_CMA_RESERVED;
			hobot_heaps[ION_HEAP_TYPE_CMA_RESERVED].size = hb_ion_data->cma_reserved_size;
			(void)osal_pr_info("ion_dummy: user set cma reserved memory, try to alloc from cma\n");

			if (ion_cma_carveout_range_create(&hb_ion_data->ion_cma_cc,
				hobot_heaps[ION_HEAP_TYPE_CMA_RESERVED].size,
				(hb_ion_data->multi_cma == 0) ? ION_HEAP_TYPE_DMA_MASK : ION_HEAP_TYPE_DMA_EX_MASK) == 0) {
				hobot_heaps[ION_HEAP_TYPE_CMA_RESERVED].base = hb_ion_data->ion_cma_cc.start;
				hobot_heaps[ION_HEAP_TYPE_CMA_RESERVED].size = hb_ion_data->ion_cma_cc.size;

				(void)osal_pr_info("ION CMA reserverd MEM start 0x%lx, size 0x%lx\n",
						hobot_heaps[ION_HEAP_TYPE_CMA_RESERVED].base,
						hobot_heaps[ION_HEAP_TYPE_CMA_RESERVED].size);
			} else {
				(void)pr_err("hobot_ion: not reserve memory\n");
			}
		}
	}

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	hb_ion_data->ion_cc.cc_is_valid = FALSE;
	if (hobot_heaps[ION_HEAP_TYPE_CARVEOUT].size != 0UL) {
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
		hb_ion_data->ion_cc.cc_is_valid = TRUE;
		if (hobot_heaps[ION_HEAP_TYPE_CARVEOUT].base == 0ULL) {
			hb_ion_data->ion_cc.heap_type = ION_HEAP_TYPE_CARVEOUT;
			(void)osal_pr_info("ion_dummy: not reserve carveout memory, try to alloc from cma\n");

			// we should reserve some space for cma heap, or some test cases may fail
			if (hobot_heaps[ION_HEAP_TYPE_CARVEOUT].size >=  ion_cma_size) {
				hobot_heaps[ION_HEAP_TYPE_CARVEOUT].size = ion_cma_size - (size_t)DFT_LEAST_CMA_SIZE;
			}
			if (ion_cma_carveout_range_create(&hb_ion_data->ion_cc,
				hobot_heaps[ION_HEAP_TYPE_CARVEOUT].size,
				ION_HEAP_TYPE_DMA_MASK) == 0) {
				hobot_heaps[ION_HEAP_TYPE_CARVEOUT].base = hb_ion_data->ion_cc.start;
				hobot_heaps[ION_HEAP_TYPE_CARVEOUT].size = hb_ion_data->ion_cc.size;

				(void)osal_pr_info("ION Carveout MEM start 0x%lx, size 0x%lx\n",
						hobot_heaps[ION_HEAP_TYPE_CARVEOUT].base,
						hobot_heaps[ION_HEAP_TYPE_CARVEOUT].size);
			} else {
				(void)pr_err("hobot_ion: not reserve memory\n");
			}
		}
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t ion_probe(struct platform_device *pdev)
{
	int32_t ret = 0;

	osal_pr_info(" %s pdev->name:%s, node_name:%s\n", __func__, pdev->name, pdev->dev.of_node->name);

	if (hb_ion == NULL) {
		osal_pr_err("ion_probe: no mem_server\n");
		return -ENOMEM;
	}

	hb_ion->ion_dev->dev = &pdev->dev;
	dev_set_drvdata(&pdev->dev, hb_ion);

	ret = ion_create_sys(hb_ion);
	if (ret != 0) {
		osal_pr_err("ION registe sys failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		return ret;
	}

	return 0;
}


/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief hobot ion driver init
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t hobot_ion_init(struct hobot_ion *mem_server)
{
	struct ion_platform_heap *heap_data;
	struct platform_device *pdev = NULL;
	int32_t i, j, ret = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hb_ion = mem_server;
	if (hb_ion == NULL) {
		(void)pr_err("Hobot ION create failed!!\n");
		return -ENOMEM;
	}

	hb_ion->ion_dev = ion_device_create(hobot_ion_ioctl);
	if (IS_ERR_OR_NULL(hb_ion->ion_dev)) {
		//osal_kfree(hb_ion);
		(void)pr_err("Hobot ION device create failed!!\n");
		return -EINVAL;
	}

	hb_ion_dev = hb_ion->ion_dev;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hb_ion->heaps = (struct ion_heap **)osal_kzalloc(ARRAY_SIZE(hobot_heaps) * sizeof(struct ion_heap *), 0);
	if (hb_ion->heaps == NULL) {
		ion_device_destroy(hb_ion->ion_dev);
		//osal_kfree(hb_ion);
		(void)pr_err("Hobot ION heaps failed!!\n");
		hb_ion = NULL;
		hb_ion_dev = NULL;
		return -ENOMEM;
	}

	pdev = qnx_drv_register_device("reserved-memory", NULL, ion_probe);
	if (pdev == NULL) {
		osal_kfree(hb_ion->heaps);
		ion_device_destroy(hb_ion->ion_dev);
		osal_pr_err("hobot_ion_fdt_init error!\n");
		hb_ion = NULL;
		hb_ion_dev = NULL;
		return -ENXIO;
	}

	ret = hobot_heaps_prepare(hb_ion);//需要增加DTS支持
	if (ret < 0) {
		osal_kfree(hb_ion->heaps);
		ion_device_destroy(hb_ion->ion_dev);
		//osal_kfree(hb_ion);
		(void)pr_err("Hobot ION heaps prepare failed!!\n");
		hb_ion = NULL;
		hb_ion_dev = NULL;
		return ret;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; (size_t)i < ARRAY_SIZE(hobot_heaps); i++) {
		heap_data = &hobot_heaps[i];

		//当前仅使用如下三个内存类型，其它类型不用，不初始化。仍然保留代码，是防止编译告警
		if ((heap_data->type == ION_HEAP_TYPE_CARVEOUT) || (heap_data->type == ION_HEAP_TYPE_CMA_RESERVED)
			|| (heap_data->type == ION_HEAP_TYPE_DMA)) {
			hb_ion->heaps[i] = ion_heap_create(heap_data);
			if (IS_ERR_OR_NULL(hb_ion->heaps[i])) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				ret = PTR_ERR(hb_ion->heaps[i]);
				for (j = i - 1; j >= 0; j--) {
					ion_device_del_heap(hb_ion->ion_dev, hb_ion->heaps[j]);
					ion_heap_destroy(hb_ion->heaps[j]);
				}
				hobot_heaps_unprepare(hb_ion);
				osal_kfree(hb_ion->heaps);
				(void)pr_err("Hobot ION create heaps failed!!\n");
				hb_ion = NULL;
				hb_ion_dev = NULL;
				return -EINVAL;
			}
			MEMLOG(TRACE, "%s <%s:%d> Created heap %s.\n", TAG, __FUNCTION__, __LINE__, hb_ion->heaps[i]->name);
			ion_device_add_heap(hb_ion->ion_dev, hb_ion->heaps[i]);
		}
	}

	hobot_ion_cma_carveout_prepare(hb_ion);
#if 0
	ret = sysfs_create_file(&(hb_ion->ion_dev->dev.this_device->kobj),
						&dev_attr_sram_limit_size.attr);
	if (ret < 0) {
		(void)pr_err("Create sys node failed\n");
	}
#endif	
	osal_mutex_init(&hb_ion->dma_lock);
	osal_complete_init(&hb_ion->dma_completion);
	osal_mutex_init(&hb_ion->ion_dev->dev_share_fd.lock);
	hb_ion->ion_dev->dev_share_fd.share_fd = 1;

	return 0;
}
#ifdef RESERVE_DEFINE_BUT_NOT_USED
/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief hobot ion driver init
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
static void hobot_ion_exit(void)
{
	uint32_t i;

	hobot_ion_cma_carveout_unprepare(hb_ion);
	ion_device_destroy(hb_ion->ion_dev);

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i < ARRAY_SIZE(hobot_heaps); i++) {
		ion_heap_destroy(hb_ion->heaps[i]);
	}

	(void)ion_del_cma_heaps(hb_ion->ion_dev);
	hobot_heaps_unprepare(hb_ion);
	//device_remove_file(hb_ion->ion_dev->dev.this_device, &dev_attr_sram_limit_size);
	kfree(hb_ion->heaps);
	kfree(hb_ion);
	hb_ion = NULL;
	hb_ion_dev = NULL;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#endif
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t qnx_common_alloc(struct ion_heap *heap, struct ion_buffer *buffer, 
        size_t len, uint64_t flags)
{
	int32_t ret = 0;
	int32_t prot_flags = (int32_t)((uint32_t)PROT_READ | (uint32_t)PROT_WRITE);
	int32_t map_flags = 0; //MAP_PHYS | MAP_ANON;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint64_t size = PAGE_ALIGN(len);

	MEMLOG(TRACE, "%s <%s:%d> heap name=%s, len=%lu, flags=%lu [+]\n", TAG, __FUNCTION__, __LINE__,
		heap->name, len, flags);

	if ((flags & (uint64_t)ION_FLAG_CACHED) == 0ULL) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		prot_flags = (int32_t)((uint32_t)prot_flags | (uint32_t)PROT_NOCACHE);
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	map_flags = (int32_t)((uint32_t)map_flags | (uint32_t)MAP_SHARED | (uint32_t)MAP_NOINHERIT);

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	buffer->vaddr = mmap(NULL, size, prot_flags, map_flags, heap->fd, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if (buffer->vaddr == MAP_FAILED) {
		ret = errno;
		MEMLOG(TRACE, "%s <%s:%d> Fail to do mmap(%s).\n", TAG, __FUNCTION__, __LINE__, strerror(ret));
		return -EFAULT;
	}
    //依据虚拟地址得到物理地址
	ret = mem_offset64(buffer->vaddr, NOFD, 1, (off64_t *)&buffer->priv_phys, NULL);
	if (ret != 0) {
		ret = errno;
		munmap(buffer->vaddr, size);
		MEMLOG(TRACE, "%s <%s:%d> Fail to do mem_offset64(%s).\n", TAG, __FUNCTION__, __LINE__, strerror(ret));
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->shm_fd = shm_open(SHM_ANON, O_RDWR, 0666);
	if (buffer->shm_fd < 0) {
		ret = errno;
		munmap(buffer->vaddr, size);
		MEMLOG(ERR, "%s <%s:%d> Fail to do shm_open(%s).\n",
			TAG, __func__, __LINE__, strerror(ret));
		return -ret;
	}

	/* if (ftruncate(buffer->shm_fd, size) == -1) {
		ret = errno;
		close(buffer->shm_fd);
		munmap(buffer->vaddr, size);
		MEMLOG(ERR, "%s <%s:%d> Fail to do ftruncate(%s).\n",
			TAG, __func__, __LINE__, strerror(ret));
		return -ret;
	} */

	//ret = shm_ctl(buffer->shm_fd, SHMCTL_REVOCABLE | SHMCTL_PHYS, (uint64_t)buffer->priv_phys, size);
	ret = shm_ctl(buffer->shm_fd, SHMCTL_PHYS, (uint64_t)buffer->priv_phys, size);
	if (ret < 0) {
		ret = errno;
		close(buffer->shm_fd);
		munmap(buffer->vaddr, size);
		MEMLOG(ERR, "%s <%s:%d> Fail to do shm_ctl(%s).\n",
			TAG, __func__, __LINE__, strerror(ret));
		return -ret;
	}

	buffer->size = size;

	if ((flags & (uint64_t)ION_FLAG_INITIALIZED) != 0ULL) {
		memset(buffer->vaddr, 0x00, size);
		if ((flags & (uint64_t)ION_FLAG_CACHED) != 0ULL) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			CACHE_FLUSH(&heap->dev->cinfo, buffer->vaddr, buffer->priv_phys, size);
		}
	} else {
		MEMLOG(TRACE, "%s <%s:%d> Uninitialize memory.\n", TAG, __FUNCTION__, __LINE__);
	}

	MEMLOG(TRACE, "%s <%s:%d> Buffer phys=0x%llx, virt=0x%llx, size=%llu [-]\n", TAG, __FUNCTION__, __LINE__,
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		buffer->priv_phys, (uint64_t)buffer->vaddr, buffer->size);

	return 0;
}

void qnx_buffer_free(struct ion_buffer *buffer)
{
	MEMLOG(TRACE, "%s <%s:%d> Buffer phys=0x%lx, virt=%p, size=%lu [+]\n", TAG, __func__, __LINE__,
		buffer->priv_phys, buffer->vaddr, buffer->size);

	/* if (munmap(buffer->vaddr, buffer->size) != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do munmap(%s).\n", TAG, __func__, __LINE__, strerror(errno));
	} */
	/* if(shm_revoke(buffer->shm_fd, -1) != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do shm_revoke(shm_fd=%d)(%s).\n",
			TAG, __func__, __LINE__, buffer->shm_fd, strerror(errno));
	} */
	if(close(buffer->shm_fd) != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do close(fd=%d)(%s).\n",
			TAG, __func__, __LINE__, buffer->shm_fd, strerror(errno));
	}

	MEMLOG(TRACE, "%s <%s:%d> [-]\n", TAG, __func__, __LINE__);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t qnx_buffer_map(struct ion_heap *heap, phys_addr_t heap_base,
		struct ion_buffer *buffer, phys_addr_t paddr, size_t len,
		uint64_t align, uint64_t flags)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint64_t size = PAGE_ALIGN(len);

	MEMLOG(TRACE, "%s <%s:%d> heap name=%s, len=%lu, flags=%lu [+]\n", TAG, __FUNCTION__, __LINE__,
		heap->name, len, flags);
	MEMLOG(TRACE, "%s <%s:%d> heap base:0x%lx, paddr:0x%lx, vaddr_base:0x%lx [+]\n", TAG, __FUNCTION__, __LINE__,
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		heap_base, paddr, (uint64_t)buffer->vaddr);

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	buffer->vaddr = (void *)(paddr - heap_base + align);
	buffer->priv_phys = paddr;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->shm_fd = shm_open(SHM_ANON, O_RDWR, 0666);
	if (buffer->shm_fd < 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to do shm_open(%s).\n",
			TAG, __func__, __LINE__, strerror(ret));
		return -ret;
	}

	ret = shm_ctl(buffer->shm_fd, SHMCTL_PHYS, (uint64_t)buffer->priv_phys, size);
	if (ret < 0) {
		ret = errno;
		close(buffer->shm_fd);
		MEMLOG(ERR, "%s <%s:%d> Fail to do shm_ctl(%s).\n",
			TAG, __func__, __LINE__, strerror(ret));
		return -ret;
	}
	buffer->size = size;

	if ((flags & (uint64_t)ION_FLAG_INITIALIZED) != 0ULL) {
		memset(buffer->vaddr, 0x00, size);
		if ((flags & (uint64_t)ION_FLAG_CACHED) != 0ULL) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			CACHE_FLUSH(&heap->dev->cinfo, buffer->vaddr, buffer->priv_phys, size);
		}
	} else {
		MEMLOG(TRACE, "%s <%s:%d> Uninitialize memory.\n", TAG, __FUNCTION__, __LINE__);
	}

	MEMLOG(TRACE, "%s <%s:%d> Buffer phys=0x%llx, virt=0x%llx, size=%llu, pid=%d [-]\n", TAG, __FUNCTION__, __LINE__,
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		buffer->priv_phys, (uint64_t)buffer->vaddr, buffer->size, buffer->hb_pid);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void qnx_buffer_unmap(struct ion_buffer *buffer)
{
	MEMLOG(TRACE, "%s <%s:%d> Buffer phys=0x%llx, virt=0x%llx, size=%llu [+]\n", TAG, __FUNCTION__, __LINE__,
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		buffer->priv_phys, (uint64_t)buffer->vaddr, buffer->size);

	if (munmap(buffer->vaddr, buffer->size) != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do munmap(%s).\n", TAG, __FUNCTION__, __LINE__, strerror(errno));
	}

	//MEMLOG(TRACE, "%s <%s:%d> [-]\n", TAG, __FUNCTION__, __LINE__);
}

static int32_t hb_mem_server_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	return -EIO;
}

static int32_t hb_mem_server_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	return -EIO;
}

static int32_t hb_mem_server_open(resmgr_context_t *ctp, io_open_t *msg,
		RESMGR_HANDLE_T *handle, void *extra)
{
	int32_t ret;
	struct hobot_ion *mem_server = ((struct hb_mem_attr *)handle)->mem_server;
	struct hb_mem_ctx *ctx;
	iofunc_ocb_t *ocb;
	struct ion_device *dev = mem_server->ion_dev;
	struct ion_client *client;
	char debug_name[64];
	struct _client_info client_info;
	int32_t rc;

	MEMLOG(TRACE, "%s <%s:%d> [+]\n", TAG, __FUNCTION__, __LINE__);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ocb = (iofunc_ocb_t *)osal_calloc (1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate ocb.\n", TAG, __FUNCTION__, __LINE__);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ctx = (struct hb_mem_ctx *)osal_calloc(1, sizeof(struct hb_mem_ctx));
	if (ctx == NULL) {
		osal_free(ocb);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate user.\n", TAG, __FUNCTION__, __LINE__);
		return -ENOMEM;
	}
	ctx->server = mem_server;

	iofunc_attr_lock(&mem_server->dev.attr_base);
	if ((rc = iofunc_open(ctp, msg, &mem_server->dev.attr_base, NULL, NULL)) != EOK) {
		osal_pr_err("%s iofunc_open error, rc %d \n", __func__, rc);
		iofunc_attr_unlock(&mem_server->dev.attr_base);
		osal_free(ctx);
		osal_free(ocb);
		return -EFAULT;
	}

	ret = iofunc_ocb_attach(ctp, msg, ocb, &mem_server->dev.attr_base, NULL);
	iofunc_attr_unlock(&mem_server->dev.attr_base);
	if (ret != 0) {
		osal_free(ctx);
		osal_free(ocb);
		MEMLOG(ERR, "%s <%s:%d> Fail to attach ocb.\n", TAG, __FUNCTION__, __LINE__);
		return -EFAULT;
	}

	if (get_process_name_by_pid(ctp->info.pid, debug_name, (int32_t)sizeof(debug_name))) {
        (void)snprintf(debug_name, sizeof(debug_name), "%u", ctp->info.pid);
    }

	client = ion_client_create(dev, debug_name); //这个函数需要check
	if (IS_ERR(client)) {
		iofunc_ocb_detach(ctp, ocb);
		osal_free(ctx);
		osal_free(ocb);
		MEMLOG(ERR, "%s <%s:%d> Fail to create client.\n", TAG, __FUNCTION__, __LINE__);
		return (int32_t)PTR_ERR(client);
	}
	if (ConnectClientInfo(ctp->info.scoid, &client_info, 0) == -1) {
		ion_client_destroy(client);
		iofunc_ocb_detach(ctp, ocb);
		osal_free(ctx);
		osal_free(ocb);
		MEMLOG(ERR, "%s <%s:%d> Fail to connect client info.\n", TAG, __FUNCTION__, __LINE__);
		return -EFAULT;
	}
	client->hb_pid = ctp->info.pid; //hb_pid保存了client的进程id
	client->hb_tid = ctp->info.tid; //hb_tid保持了client的线程id
	client->hb_uid = client_info.cred.ruid;
	client->hb_gid = client_info.cred.rgid;
	ctx->client = client;

	ocb->reserved = (void *)ctx;

	MEMLOG(TRACE, "%s <%s:%d> opened by client <%d>, uid<%d>, gid<%d>[-]\n", TAG, __FUNCTION__, __LINE__,
			ctp->info.pid, client->hb_uid, client->hb_gid);

	return 0;
}

static int32_t hb_mem_server_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hb_mem_ctx *ctx = (struct hb_mem_ctx *)ocb->reserved;
	struct hobot_ion *mem_server = (struct hobot_ion *)ctx->server;

	MEMLOG(TRACE, "%s <%s:%d> share client=%d <%d>[+]\n", TAG, __FUNCTION__, __LINE__, ctx->share_client, ctp->info.pid);

	if (ctx->share_client != 0) {
		if ((ctx->share_handle != 0) && (ctx->share_buffer != NULL)) {
			ion_buffer_put(ctx->share_buffer);
		}
	} else {
		ion_client_destroy(ctx->client);
	}
	iofunc_attr_lock(&mem_server->dev.attr_base);
	iofunc_ocb_detach(ctp, ocb);
	iofunc_attr_unlock(&mem_server->dev.attr_base);
	osal_free((void *)ctx);
	osal_free(ocb);

	MEMLOG(TRACE, "%s <%s:%d> <%d>[-]\n", TAG, __FUNCTION__, __LINE__, ctp->info.pid);

	return 0;
}

static int32_t hb_mem_server_openfd(resmgr_context_t *ctp, io_openfd_t *msg, RESMGR_OCB_T *ocb)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hb_mem_ctx *ctx = (struct hb_mem_ctx *)ocb->reserved;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_ion *mem_server = (struct hobot_ion*)ctx->server;
	struct ion_client *client = ctx->client;
	iofunc_ocb_t * new_ocb;
	io_open_t	io_open;

	MEMLOG(TRACE, "%s <%s:%d> [+]\n", TAG, __FUNCTION__, __LINE__);

	memset(&io_open, 0x00, sizeof io_open);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	io_open.connect.ioflag = (uint32_t)msg->i.ioflag & ((uint32_t)_IO_FLAG_MASK | (uint32_t)O_SETFLAG | (uint32_t)O_TRUNC);
	io_open.connect.sflag = msg->i.sflag;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	io_open.connect.access = (uint64_t)(uint32_t)ocb->ioflag & (uint32_t)_IO_FLAG_MASK;

	/* We want to compare the operational permissions (R,W,RW) and not open attributes */
	if((io_open.connect.ioflag & io_open.connect.access) != (io_open.connect.ioflag & (uint32_t)_IO_FLAG_MASK)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid permissions.\n", TAG, __FUNCTION__, __LINE__);
		return -EACCES;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	new_ocb = (iofunc_ocb_t *)osal_calloc(1, sizeof(iofunc_ocb_t));
	if (new_ocb == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate ocb.\n", TAG, __FUNCTION__, __LINE__);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ctx = (struct hb_mem_ctx *)osal_calloc(1, sizeof(struct hb_mem_ctx));
	if (ctx == NULL) {
		osal_free(new_ocb);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate user.\n", TAG, __FUNCTION__, __LINE__);
		return -ENOMEM;
	}
	ctx->server = mem_server;

	ret = iofunc_ocb_attach(ctp, &io_open, new_ocb, &mem_server->dev.attr_base, NULL);
	if (ret != 0) {
		osal_free(ctx);
		osal_free(new_ocb);
		MEMLOG(ERR, "%s <%s:%d> Fail to attach ocb.\n", TAG, __FUNCTION__, __LINE__);
		return -EFAULT;
	}

	ctx->client = client;
	ctx->share_client = 1;

	new_ocb->reserved = (void *)ctx;

	MEMLOG(TRACE, "%s <%s:%d> [-]\n", TAG, __FUNCTION__, __LINE__);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void ion_buf_rw_def_permission_set(uint32_t permission_flags)
{
	if (hb_ion_dev == NULL) {
		MEMLOG(ERR, "%s <%s:%d> hb_ion_dev has not been init.\n", TAG, __FUNCTION__, __LINE__);
	}

	hb_ion_dev->def_perm_flags = permission_flags;
	MEMLOG(INFO, "%s <%s:%d> default permission flags :0x%x.\n",
			TAG, __FUNCTION__, __LINE__, hb_ion_dev->def_perm_flags);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct hobot_ion * hb_mem_server_init(uint32_t default_perm)
{
	struct hobot_ion *mem_server;
	struct hb_mem_attr *mem_attr;
	thread_pool_attr_t pool_attr;
	pthread_attr_t pattr;
	thread_pool_t *tpp;
	int32_t i;
	//int32_t j;
	//struct ion_platform_heap *heap_data;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mem_attr = (struct hb_mem_attr *)osal_calloc(1, sizeof(struct hb_mem_attr));
	if (mem_attr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate mem_attr.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mem_server = (struct hobot_ion *)osal_calloc(1, sizeof(struct hobot_ion));
	if (mem_server == NULL) {
		osal_free(mem_attr);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate mem_server.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	ThreadCtl(_NTO_TCTL_IO, NULL);
	mem_server->dev.dpp = dispatch_create();
	if (mem_server->dev.dpp == NULL) {
		osal_free(mem_server);
		osal_free(mem_attr);
		MEMLOG(ERR, "%s <%s:%d> Fail to dispatch handle(%s).\n", TAG, __FUNCTION__, __LINE__, strerror(errno));
		return NULL;
	}

	memset(&mem_server->dev.resmgr_attr, 0x00, sizeof(mem_server->dev.resmgr_attr));
	mem_server->dev.resmgr_attr.nparts_max = 1;
	mem_server->dev.resmgr_attr.msg_max_size = 2048;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &mem_server->dev.connect_funcs,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
					_RESMGR_IO_NFUNCS, &mem_server->dev.io_funcs);
	mem_server->dev.connect_funcs.open = hb_mem_server_open;
	mem_server->dev.io_funcs.devctl = hb_mem_server_devctl;
	mem_server->dev.io_funcs.read = hb_mem_server_read;
	mem_server->dev.io_funcs.write = hb_mem_server_write;
	mem_server->dev.io_funcs.close_ocb = hb_mem_server_close;
	mem_server->dev.io_funcs.openfd = hb_mem_server_openfd;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	iofunc_attr_init(&mem_server->dev.attr_base, (uint32_t)S_IFNAM | 0666, NULL, NULL);
	mem_server->dev.attr_base.nbytes = 2048;
	mem_server->dev.run_in_irq = false;

	mem_attr->mem_server = mem_server;
	mem_server->dev.id = resmgr_attach(mem_server->dev.dpp, &mem_server->dev.resmgr_attr,
				"/dev/hbmem", _FTYPE_ANY, 0,
				&mem_server->dev.connect_funcs, &mem_server->dev.io_funcs, (struct _iofunc_attr *)mem_attr);
	if (mem_server->dev.id < 0) {
		dispatch_destroy(mem_server->dev.dpp);
		osal_free(mem_server);
		osal_free(mem_attr);
		MEMLOG(ERR, "%s <%s:%d> Fail to attach resmgr(%s).\n", TAG, __FUNCTION__, __LINE__, strerror(errno));
		return NULL;
	}

	if (hobot_ion_init(mem_server)) {
		ion_device_destroy(mem_server->ion_dev);
		resmgr_detach(mem_server->dev.dpp, mem_server->dev.id, 0);
		dispatch_destroy(mem_server->dev.dpp);
		osal_free(mem_server);
		osal_free(mem_attr);
		MEMLOG(ERR, "%s <%s:%d> Fail to init hobot ion.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	ion_buf_rw_def_permission_set(default_perm);

	hb_mem_print_cmd();
	memset(&pool_attr, 0, sizeof pool_attr);
	pool_attr.handle = mem_server->dev.dpp;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.context_alloc = (void *) dispatch_context_alloc;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.block_func = (void *) dispatch_block;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.unblock_func = (void *) dispatch_unblock;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.handler_func = (void *) dispatch_handler;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.context_free = (void *) dispatch_context_free;
	pool_attr.lo_water = 2;
	pool_attr.hi_water = 12;
	pool_attr.increment = 1;
	pool_attr.maximum = 50;
	pool_attr.tid_name = "hbmem_thread_pool";
	pool_attr.attr = &pattr;

	pthread_attr_init(pool_attr.attr);
	pthread_attr_setstacksize(pool_attr.attr, HBMEM_THREAD_STACK_SIZE);

	if((tpp = thread_pool_create(&pool_attr, POOL_FLAG_EXIT_SELF)) == NULL) {
		for (i = 0; (size_t)i < ARRAY_SIZE(hobot_heaps); i++) {
			ion_heap_destroy(mem_server->heaps[i]);
		}
		osal_free(mem_server->heaps);
		ion_device_destroy(mem_server->ion_dev);
		resmgr_detach(mem_server->dev.dpp, mem_server->dev.id, 0);
		dispatch_destroy(mem_server->dev.dpp);
		osal_free(mem_server);
		osal_free(mem_attr);
		MEMLOG(ERR, "%s <%s:%d> Fail to initialize thread pool.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	MEMLOG(TRACE, "%s <%s:%d> Success to initialize hbmem server.\n", TAG, __FUNCTION__, __LINE__);

	/* Never returns */
	thread_pool_start(tpp);

	return mem_server;
}
