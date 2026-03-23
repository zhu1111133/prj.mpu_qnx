//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEM_POOL_H
#define HB_MEM_POOL_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

	int32_t mem_try_destroy_pool_locked(mem_manager_ctx_t * ctx, int32_t fd);
	int32_t mem_try_free_pool_buf_locked(mem_manager_ctx_t * ctx, uint64_t vaddr);
	int32_t hb_mem_free_mem_pool_tree(mem_manager_ctx_t * ctx);
	int32_t hb_mem_free_mem_share_pool_tree(mem_manager_ctx_t * ctx);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* HB_MEM_POOL_H */
