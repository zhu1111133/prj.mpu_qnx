//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file mem_allocator_osal.h
 *
 * @NO{S21E04C02I}
 * @ASIL{B}
 */
#ifndef HB_MEM_OSAL_H
#define HB_MEM_OSAL_H

#include "hb_mem_mgr.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
	#define PRIVATE_USER_MODULE_MEM_BIT_SHIFT  48	/**< private user module memory shift bits.*/

	int32_t mem_osal_get_buffer_process_info(
			int32_t fd, int32_t share_id, int32_t *pid, int32_t num, int32_t *ret_num);

	typedef uint64_t mem_osal_alloc_handle_t;		/**< user space alloc handle id.*/
	int32_t mem_osal_allocator_open(void);
	int32_t mem_osal_allocator_close(int32_t fd);

	int32_t mem_osal_alloc_com_buf(int32_t fd, uint64_t size, int64_t flags,
				hb_mem_common_buf_t * buf, mem_osal_alloc_handle_t * handle);
	int32_t mem_osal_free_com_buf(int32_t fd,
				hb_mem_common_buf_t * buf, mem_osal_alloc_handle_t * handle);

	void mem_osal_allocator_inc_ref(int32_t fd, mem_osal_alloc_handle_t * handle);
	int32_t mem_osal_allocator_dec_ref(int32_t fd, mem_osal_alloc_handle_t * handle);

	int32_t mem_osal_alloc_graph_buf(int32_t fd, hb_mem_graphic_buf_t *in_buf,
			hb_mem_graphic_buf_t * buf, mem_osal_alloc_handle_t * handle0,
			mem_osal_alloc_handle_t * handle1,
			mem_osal_alloc_handle_t * handle2);
	int32_t mem_osal_free_graph_buf(int32_t fd,
			hb_mem_graphic_buf_t * buf, mem_osal_alloc_handle_t * handle0,
		mem_osal_alloc_handle_t * handle1,
		mem_osal_alloc_handle_t * handle2);

	int32_t mem_osal_invalidate_buf(int32_t fd, mem_osal_alloc_handle_t *handle,
				uint64_t phys_addr, uint64_t virt_addr, size_t len);

	int32_t mem_osal_flush_buf(int32_t fd, mem_osal_alloc_handle_t *handle,
				uint64_t phys_addr, uint64_t virt_addr, size_t len);

#ifdef CONFIG_HOBOT_HBMEM_PAC
	int32_t mem_osal_invalidate_pac_buf(int32_t fd, mem_osal_alloc_handle_t *handle,
				uint64_t phys_addr, uint64_t offset, size_t len);

	int32_t mem_osal_flush_pac_buf(int32_t fd, mem_osal_alloc_handle_t *handle,
				uint64_t phys_addr, uint64_t offset, size_t len);
#endif

	int32_t mem_osal_import_com_buf(int32_t fd,
				hb_mem_common_buf_t * buf, hb_mem_common_buf_t * out_buf,
				mem_osal_alloc_handle_t * handle, size_t *size_phy);

	int32_t mem_osal_import_graph_buf(int32_t fd,
				hb_mem_graphic_buf_t * buf, hb_mem_graphic_buf_t * out_buf,
				mem_osal_alloc_handle_t * handle0,
				mem_osal_alloc_handle_t * handle1,
				mem_osal_alloc_handle_t * handle2,
				size_t *size_phy);

	int32_t mem_osal_get_rgb_info(int32_t w, int32_t h, int32_t format, int32_t stride, int32_t vstride,
					int32_t *planes, size_t *luma_size, size_t *total_size);
	int32_t mem_osal_get_ycbcr_info(hb_mem_graphic_buf_t * in_buf,
					int32_t *planes, size_t *luma_size, size_t *chroma_size,
					size_t * total_size);
	int32_t mem_osal_get_raw_info(int32_t w, int32_t h, int32_t format, int32_t stride, int32_t vstride,
					int32_t *planes, size_t *luma_size, size_t *total_size);
	int32_t mem_osal_import_com_buf_without_shareid(int32_t fd, hb_mem_common_buf_t * buf,
				hb_mem_common_buf_t * out_buf, mem_osal_alloc_handle_t * handle);
	int32_t mem_osal_dma_copy(int32_t fd,
				uint64_t dst_paddr, uint64_t src_paddr, uint64_t size,
				mem_osal_alloc_handle_t * dst_handle,
				mem_osal_alloc_handle_t * src_handle);
	int32_t mem_osal_import_com_buf_with_pool(int32_t fd, hb_mem_common_buf_t * buf,
				mem_osal_alloc_handle_t * in_handle,
				hb_mem_common_buf_t * out_buf, mem_osal_alloc_handle_t * handle);
	int32_t mem_osal_get_share_info(int32_t fd, mem_osal_alloc_handle_t *handle,
				int32_t * share_client_cnt);
	int32_t mem_osal_wait_share_info(int32_t fd, mem_osal_alloc_handle_t *handle,
				int32_t share_client_cnt, int64_t timeout, int32_t * result_cnt);
	int32_t mem_osal_share_pool_register(
				int32_t fd, int32_t share_id, int32_t share_fd);
	int32_t mem_osal_share_pool_unregister(
				int32_t fd, int32_t share_id, int32_t share_fd);
	int32_t mem_osal_monitor_ref_cnt_internal(int32_t fd,
			int32_t *share_id, int32_t *share_fd, int32_t * refcnt);
	int32_t mem_osal_monitor_internal(
		int32_t fd, int32_t share_id, int32_t ref_cnt);
	int32_t mem_osal_set_ref_cnt(
		mem_osal_alloc_handle_t *handle, int32_t sp_ref_cnt);
	int32_t mem_osal_get_ref_cnt(
		mem_osal_alloc_handle_t *handle, int32_t* sp_ref_cnt);
	int32_t mem_osal_sub_ref_cnt(
		mem_osal_alloc_handle_t *handle, int32_t* sp_ref_cnt);
	int32_t mem_osal_get_cur_ref_cnt(
		mem_osal_alloc_handle_t *handle, int32_t* cur_ref_cnt);
	int32_t mem_osal_set_cur_ref_cnt(
		mem_osal_alloc_handle_t *handle, int32_t cur_ref_cnt);
	int32_t mem_osal_inc_com_buf_consume_cnt(int32_t fd, hb_mem_common_buf_t * buf);
	int32_t mem_osal_dec_com_buf_consume_cnt(int32_t fd, hb_mem_common_buf_t * buf);
	int32_t mem_osal_get_consume_info(int32_t fd, mem_osal_alloc_handle_t *handle,
			int32_t * share_consume_cnt);
	int32_t mem_osal_wait_consume_info(int32_t fd, mem_osal_alloc_handle_t *handle,
			int32_t share_consume_cnt, int64_t timeout, int32_t * result_cnt);
	int32_t mem_osal_check_version(int32_t fd, uint32_t major, uint32_t minor);
	int32_t mem_osal_inc_graph_buf_consume_cnt(int32_t fd, hb_mem_graphic_buf_t * buf);
	int32_t mem_osal_dec_graph_buf_consume_cnt(int32_t fd, hb_mem_graphic_buf_t * buf);
	int32_t mem_osal_register_graph_buf(int32_t fd, hb_mem_graphic_buf_group_t *buf_group, int32_t *group_id);
	int32_t mem_osal_unregister_graph_buf(int32_t fd, int32_t group_id);
	int32_t mem_osal_import_graph_buf_group(int32_t fd, hb_mem_graphic_buf_group_t *buf_group);
	int32_t mem_osal_free_graph_buf_group(int32_t fd, hb_mem_graphic_buf_group_t *buf_group);
#ifdef __linux__
	int32_t mem_osal_set_buf_label(int32_t fd, mem_osal_alloc_handle_t *handle, const char *label);
	int32_t osal_mem_get_sg_info(int32_t fd, mem_osal_alloc_handle_t *handle,
			uint64_t *sg_phys_addr, uint64_t *sg_size);
#else
	int32_t mem_osal_check_in_heap_carveout(int32_t fd, uint64_t phy_addr, uint64_t len, int32_t *p_ret);
	int32_t mem_osal_import_dma_buf_with_share_id(int32_t fd, int32_t share_id, 
            hb_mem_common_buf_t * buf, mem_osal_alloc_handle_t *handle);
	int32_t mem_osal_set_permission(int32_t fd, int32_t share_id,
		int64_t owner_flags, int64_t group_flags, int64_t other_flags);
	int32_t mem_osal_set_gid(int32_t fd, int32_t share_id, gid_t hb_gid);
#endif
	int32_t mem_get_ion_heap_mask_id(uint64_t flags);
	int32_t osal_mem_get_heap_size(int32_t fd, uint64_t *heap_size, int32_t num);
	int32_t mem_osal_scatter_alloc_com_buf_with_label(int32_t fd, uint64_t* sizes,
			int64_t* flags, uint32_t num, const char* label, bool shared,
			hb_mem_common_buf_t *buf, mem_osal_alloc_handle_t *handle);
	int32_t mem_osal_get_buffer_process_cons_info(
	int32_t fd, int32_t share_id, int32_t *hb_pid, int32_t *cnt, int32_t num, int32_t *ret_num);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* HB_MEM_OSAL_H */
