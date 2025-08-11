/**
 * @file: vio_debug_api.h
 * @
 * @NO{S09E05C03}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef VIO_DEBUG_API_H
#define VIO_DEBUG_API_H

#include "osal.h"
#include "vio_framemgr.h"

/* debug sys */
#define VIO_DBG_GET_FMGR_STATS   0xf500001
#define VIO_DBG_GET_ACTIVE_CTX   0xf500002
#define VIO_DBG_SET_CTX_ID   	 0xf500003
#define VIO_DBG_GET_BUF_NUM		 0xf500004
#define VIO_DBG_CHK_DMA_OUT   	 0xf500005
#define VIO_DBG_GET_PATH_INFO	 0xf500006

#define DEBUG_SIZE ((size_t)8192)
#define TMP_BUF ((size_t)1024)

#define FS_EVENT 1u
#define FE_EVENT 2u
#define QBUF_EVENT 3u
#define DQBUF_EVENT 4u
#define DROP_EVENT 5u

#define LOADING_DEFAULT_SAMPLING_TIME 200u

/**
 * @enum vio_stat_type
 * Describe vio statistic type
 */
enum vio_stat_type {
	STAT_FS,
	STAT_FE,
	STAT_QB,
	STAT_DQ,
	STAT_NUM,
};

/**
 * @enum vio_drop_type
 * Describe frame drop type
 * @NO{S09E05C03}
 */
enum vio_drop_type {
    HW_DROP,
    SW_DROP,
    USER_DROP,
	DROP_TYPE_NUM,
};

/**
 * @struct vio_hw_loading
 * @brief Define the descriptor of hardware loading.
 * @NO{S09E05C03}
 */
struct vio_hw_loading {
	u64 start_timestamp;
	u64 pre_fs_timestamp;
	u64 loading_time;
	u32 loading_value; // xx.xx%
	u32 sampling_time;
	osal_atomic_t enable_loading;
};

#ifdef __linux__
#define osal_msleep_interruptible msleep_interruptible
#else
#define VIO_DEBUG_PAGE_SIZE_64K 65536
#define osal_msleep_interruptible osal_msleep
#endif

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VPF_LOADING_SHOW_MACRO(_name, _private_struct, _member) \
	static ssize_t _name##_loading_show(struct device *dev, struct device_attribute *attr, char* buf) \
	{ \
		_private_struct *private_dev; \
		struct vio_hw_loading *loading; \
		private_dev = dev_get_drvdata(dev); \
		loading = &private_dev->_member; \
		if (loading->sampling_time == 0u) \
			loading->sampling_time = LOADING_DEFAULT_SAMPLING_TIME; \
		vio_loading_calculate(loading, STAT_QB); \
		osal_msleep_interruptible(loading->sampling_time); \
		vio_loading_calculate(loading, STAT_DQ); \
		vio_dbg("loading->loading_time = %lld, loading->loading_value = %d, loading->sampling_time = %d\n", \
				loading->loading_time, loading->loading_value, loading->sampling_time); \
		return snprintf(buf, PAGE_SIZE, "loading: %d.%d %%, sampling: %d ms\n", \
				loading->loading_value/100u, loading->loading_value%100u, loading->sampling_time); \
	}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VPF_LOADING_STORE_MACRO(_name, _private_struct, _member) \
	static ssize_t _name##_loading_store(struct device *dev, struct device_attribute *attr, \
									const char* buf, size_t len) \
	{ \
		_private_struct *private_dev; \
		struct vio_hw_loading *loading; \
		private_dev = dev_get_drvdata(dev); \
		loading = &private_dev->_member; \
		if (sscanf(buf, "%u", &loading->sampling_time) != 1) { \
			loading->sampling_time = LOADING_DEFAULT_SAMPLING_TIME; \
			vio_err("invalid sampleing time\n"); \
			return -EINVAL; \
		} \
		if (loading->sampling_time > 10000u || loading->sampling_time == 0u) { \
			vio_err("sampleing time limit (0, 10 000]ms, sampling_time = %d\n", \
					loading->sampling_time); \
			loading->sampling_time = LOADING_DEFAULT_SAMPLING_TIME; \
			return -EINVAL; \
		} \
		vio_dbg("loading->sampling_time = %d\n", loading->sampling_time); \
		return (ssize_t)len; \
	}


/**
 * @struct fps_stats
 * @brief Define the descriptor of fps statistic.
 * @NO{S09E05C03}
 */
struct fps_stats {
	u64 last_time;
	u32 last_frame_count;
	u32 cur_frame_count;
	u32 last_update;
    u64 last_timestamps;
    u64 cur_timestamps;
};

/**
 * @struct frame_delay
 * @brief Define the descriptor of frame delay information.
 * @NO{S09E05C03}
 */
struct frame_delay {
    u32 cur_delay_ns;
    u32 min_delay_ns;
    u32 max_delay_ns;
    u64 avg_delay_ns;
    u32 fcount;
};

/**
 * @struct frame_drop_stats
 * @brief Define the descriptor of frame drop statistic.
 * @NO{S09E05C03}
 */
struct frame_drop_stats {
    u32 last_drop_id;
	u32 drop_count;
    u64 last_timestamps;
    u64 cur_timestamps;
};

/**
 * @struct id_set
 * @brief Define the descriptor of id set.
 * @NO{S09E05C03}
 */
struct id_set {
    u32 flow_id;
    u32 module_id;
    u32 hw_id;
    u32 ctx_id;
    u32 chn_id;
};

/**
 * @struct frame_debug
 * @brief Define the descriptor of frame debug information.
 * @NO{S09E05C03}
 */
struct frame_debug {
    u32 frame_id;
    u32 fcount;
    u64 init_timestamps;
    struct frame_drop_stats drop_stats[DROP_TYPE_NUM];
	struct fps_stats fps;
    struct frame_delay fdelay;
    struct id_set idset;
};

/**
 * @struct statinfo
 * @brief Describes debug information about frame id and timestamp;
 * @NO{S09E05C03}
 */
struct statinfo {
	u32 frameid;
	u64 tv_sec;
	u64 tv_usec;
};

#define vio_trace_log_warpper(...) trace_printk(__VA_ARGS__)

/**
 * @struct module_stat
 * @brief Define the descriptor of module debug information.
 * @NO{S09E05C03}
 */
struct module_stat {
	struct statinfo sinfo[STAT_NUM];
};

void vio_fps_calculate(struct frame_debug *fdebug, struct frame_id_desc *frameid);
void vio_set_stat_info(u32 flow_id, u32 module_id, enum vio_stat_type stype, u32 frameid);
void vio_drop_calculate(struct frame_debug *fdebug, enum vio_drop_type drop_type,
    struct frame_id_desc *frameid);
s32 vio_fps_snapshot(char* buf, size_t size, u64 flowid_mask);
s32 vio_fmgr_stats(char* buf, size_t size, u32 head_index, u64 flowid_mask);
s32 vio_fps_stats(char* buf, size_t size, u64 flowid_mask);
s32 vio_drop_stats(char* buf, size_t size, u64 flowid_mask);
s32 vio_delay_stats(char* buf, size_t size, u64 flowid_mask);
void vio_loading_calculate(struct vio_hw_loading* loading, enum vio_stat_type stype);
#endif//VIO_DEBUG_API_H