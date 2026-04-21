/**
 * @file: vio_chain_api.h
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef VIO_CHAIN_API_H
#define VIO_CHAIN_API_H

#include "vio_node_api.h"

#define DROP_INFO_NUM 6u
#define CMN_META_NUM 10u
#define META_OVERFLOW_EWARN (CMN_META_NUM - 2u)
#define METADATA_SIZE (4u * 1024u) //4KB

#define PATH_SIZE ((size_t) 128)
/**
 * @struct vio_drop_mgr
 * @brief Define the descriptor of frame drop information manager.
 * @NO{S09E05C01}
 */
struct vio_drop_mgr {
	osal_raw_spinlock_t raw_slock;
	u32	drop_frameid[DROP_INFO_NUM];
	u32	head_index;
	u32 last_drop_frameid;
};

/**
 * @struct vio_metadata_mgr
 * @brief Define the descriptor of frame metadata manager.
 * @NO{S09E05C01}
 */
struct vio_metadata_mgr {
	osal_spinlock_t slock;
	u32 frameid[CMN_META_NUM];
	u32 max_frameid;
	u32 metadata_size;
	void *metadata;
};

#define MAX_VNODE_NUM 8u
/**
 * @struct vio_node_mgr
 * @brief Define the descriptor of vio node manager.
 * @NO{S09E05C01}
 */
struct vio_node_mgr {
	u32 id;
	osal_spinlock_t slock;
	struct vio_node *vnode[MAX_VNODE_NUM];
};

/**
 * @struct vio_recovery_mgr
 * @brief Define the descriptor of vio recovery manager;
 * @NO{S09E05C01}
 */
struct vio_recovery_mgr {
	u8 rec_policy;
	osal_spinlock_t slock;
	u32 notify_flag;
	u32 cur_notify;
	u64 notify_time;
	u32 recovery_flag;
	u32 cur_recovery;
};

/**
 * @struct vio_chain
 * @brief Describes one flow chain;
 * @NO{S09E05C01}
 */
struct vio_chain {
	u32 id;
	u64 state;
	struct vio_node_mgr vnode_mgr[MODULE_NUM];
	struct vio_drop_mgr drop_mgr;
	struct vio_metadata_mgr meta_mgr;
	struct vio_recovery_mgr rec_mgr;
	struct module_stat mstat[MODULE_NUM][MAX_DELAY_FRAMES];
	u32 info_idx[MODULE_NUM][STAT_NUM];
	char vpath[PATH_SIZE];
	size_t path_info_size;
	char *debug_buf;
	u8 save_debug_info;
	size_t debug_info_size;
};

/**
 * @struct vio_chain
 * @brief Describes the manager of all flow chains;
 * @NO{S09E05C01}
 */
struct vio_core {
	struct vio_chain vchain[VIO_MAX_STREAM];
	osal_mutex_t mlock;
	osal_atomic_t rsccount;
};

s32 vio_chain_init(struct vio_chain *vchain, u32 id);
void vio_chain_deinit(struct vio_chain *vchain);
s32 vnode_mgr_add_member(struct vio_node_mgr *vnode_mgr, struct vio_node *vnode);
s32 vnode_mgr_del_member(struct vio_node_mgr *vnode_mgr, struct vio_node *vnode);
struct vio_node *vnode_mgr_find_member(struct vio_node_mgr *vnode_mgr, u32 vnode_id, u32 ctx_id);
void vio_chain_path_show(struct vio_chain *vchain);

#endif
