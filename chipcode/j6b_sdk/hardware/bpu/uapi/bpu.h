/*
 * Copyright (C) 2019 Horizon Robotics
 *
 * Zhang Guoying <guoying.zhang@horizon.ai>
 *
 * This file is licensed under the terms of the GNU General Public
 * License version 2.  This program is licensed "as is" without any
 * warranty of any kind, whether express or implied.
 *
 */

#ifndef _UAPI_HOBOT_BPU_H
#define _UAPI_HOBOT_BPU_H

#ifdef __linux__
#include <linux/ioctl.h>
#include <linux/types.h>
#else
#include "osal.h"
#endif

/* The magic IOCTL value for this interface. */
#define BPU_IOC_MAGIC 0x42u //'B'

#define BPU_TASK_NAME_LEN	(16)

/**
 * struct user_bpu_task - userspace bpu task task header and status
 * @id: communicate id with user
 * @slice_num: contained slice task number
 * @length: band data length if the struct is data head
 * @core_mask: user set task can run cores bit
 * @run_c_mask: real task run cores bit, 0 is anyone
 * @g_id: bpu task task bind group id
 * @priority: bpu task task priority level
 * @status: the follow element read after task process done
 * 			0: process succeed, not 0: error code
 * @process_time: maybe the real time bpu core process
 *
 * when userspace set bpu task task to kernel, struct user_bpu_task
 * is the header of the bpu task, following raw task data.
 * In this scenario:
 * run_c_mask can use specify the running bpu core
 * process_time use to set the the estimate elapsed time
 * of the task
 *
 * when userspace get the bpu task process result, struct
 * user_bpu_task is the status of the bpu task.
 * In this scenario:
 * run_c_mask show the real run bpu core bit;
 * status show the task process status;
 * process_time show the driver duration time of the bpu task
 */
struct user_bpu_task {
	uint64_t id;

	uint64_t user_id;

	uint64_t model_id;

	char name[BPU_TASK_NAME_LEN];

	uint32_t slice_num;

	uint32_t slice_size;

	uint32_t length;

	uint64_t core_mask;

	uint64_t run_c_mask;

	uint32_t type;

	uint32_t g_id;

	uint32_t priority;

	int32_t status;

	uint64_t process_time;

	uint64_t task_mem;
	uint32_t task_mem_size;
	uint64_t bind_mem;
	uint32_t bind_mem_size;

	uint64_t reserved[2];
};

#define BPU_EXT_DATA_VERSION        (1)
enum bpu_ext_data_type {
	EXT_TYPE_MEM_ID = 0,
	EXT_TYPE_NUM
};

struct bpu_ext_data {
	uint16_t version;
	uint16_t type;
	uint32_t size;
};

/**
 * struct bpu_group - group ioctl data format
 * @group_id: group id to for distinguish groups
 * @prop: group run proportion
 * @ratio: the running ratio of the group
 *
 * ratio valid when use get ioctl
 */
struct bpu_group {
	uint32_t group_id;
	uint32_t prop;
	uint32_t ratio;
};

/**
 * struct bpu_map_addr - struct to store bpu map addrs format
 * @device: the bpu devices addr
 * @device: the bpu host(bpu controller) addr
 *
 * bpu host may use different iommu for bpu host and deivce
 */
struct bpu_map_addr {
	uint64_t dev;
	uint64_t host;
};

/**
 * struct bpu_iommu_map - iommu map/unmap ioctl data format
 * @raw_addr: raw ddr address
 * @map_addr: mapped iommu address
 * @size: map/unmap address size
 * @mode: map mode
 *
 * when map, set raw address and return map address
 * when unmap, set map address
 */
struct bpu_iommu_map {
	uint64_t raw_addr;
	struct bpu_map_addr map_addr;
	uint64_t size;
	uint32_t mode;
	uint32_t share_id;
};

/**
 * struct bpu_iommu_map_legacy - iommu map/unmap ioctl data format for legacy
 * @raw_addr: raw ddr address
 * @map_addr: mapped iommu address
 * @size: map/unmap address size
 *
 * when map, set raw address and return map address
 * when unmap, set map address
 */
struct bpu_iommu_map_legacy {
	uint64_t raw_addr;
	struct bpu_map_addr map_addr;
	uint64_t size;
};

/*
 * For user to get the special task processed time by bpu hw
 * the time is alculated by the software to be close to
 * the true processed time (Lack of accuracy)
 */
struct bpu_task_run_time {
	/* the core mask checked by the user */
	uint64_t core_mask;
	/*
	 * the of of the task, which same with struct user_bpu_task id
	 * if the id == 0, use the recent core mask task processed time
	 * to user
	 */
	uint32_t id;
	/*
	 * the processed time(us) by bpu hardware, if hasn't been
	 * processed yet, of has been processed done, return 0.
	 */
	uint32_t run_time;
};

#define BPU_SET_GROUP _IOW(BPU_IOC_MAGIC, 1u, struct bpu_group) /* set group information */
#define BPU_GET_RATIO _IOWR(BPU_IOC_MAGIC, 2u, uint32_t) /* get bpu(core) ratio */
#define BPU_GET_CAP _IOWR(BPU_IOC_MAGIC, 3u, uint16_t) /* get bpu(core) capacity */
#define BPU_RESET _IOW(BPU_IOC_MAGIC, 4u, uint16_t) /* reset bpu(core) */
#define BPU_GET_GROUP _IOWR(BPU_IOC_MAGIC, 5u, struct bpu_group) /* get group information */
#define BPU_OPT_CORE _IOWR(BPU_IOC_MAGIC, 6u, uint64_t) /* get optimal bpu core */
#define BPU_SET_POWER _IOW(BPU_IOC_MAGIC, 7u, int16_t) /* set bpu core power level */
#define BPU_SET_FREQ_LEVEL _IOW(BPU_IOC_MAGIC, 9u, int16_t) /* set bpu core frequency level */
#define BPU_GET_FREQ_LEVEL _IOR(BPU_IOC_MAGIC, 10u, int16_t) /* get bpu core frequency level */
#define BPU_GET_FREQ_LEVEL_NUM _IOR(BPU_IOC_MAGIC, 11u, int16_t) /* get all bpu core frequency level number */
#define BPU_SET_LIMIT _IOW(BPU_IOC_MAGIC, 12u, uint32_t) /* set bpu(core) software priority buffer limit */
#define BPU_SET_CLK _IOW(BPU_IOC_MAGIC, 13u, uint64_t) /* set bpu core clock on/off/rate */
#define BPU_GET_CLK _IOR(BPU_IOC_MAGIC, 14u, uint64_t) /* get bpu core clock rate */
#define BPU_CORE_TYPE _IOR(BPU_IOC_MAGIC, 15u, uint16_t) /* get bpu core support type */
#define BPU_IOMMU_MAP_LEGACY _IOW(BPU_IOC_MAGIC, 16u, struct bpu_iommu_map_legacy) /* bpu iommu map address */
#define BPU_IOMMU_UNMAP_LEGACY _IOW(BPU_IOC_MAGIC, 17u, struct bpu_iommu_map_legacy) /* bpu iommu unmap address */
#ifdef __linux__
#define BPU_IOMMU_MAP _IOW(BPU_IOC_MAGIC, 16u, struct bpu_iommu_map) /* bpu iommu map address */
#define BPU_USER_VERSION _IOW(BPU_IOC_MAGIC, 23u, uint64_t)
#endif

#ifdef __QNX__
#define BPU_IOMMU_MAP _IOWR(BPU_IOC_MAGIC, 16u, struct bpu_iommu_map) /* bpu iommu map address */
#define BPU_USER_VERSION _IOWR(BPU_IOC_MAGIC, 23u, uint64_t)
#endif
#define BPU_IOMMU_UNMAP _IOW(BPU_IOC_MAGIC, 17u, struct bpu_iommu_map) /* bpu iommu unmap address */
#define BPU_TASK_RUN_TIME _IOR(BPU_IOC_MAGIC, 18u, struct bpu_task_run_time)
#define BPU_EST_TIME _IOWR(BPU_IOC_MAGIC, 19u, uint64_t)
#define BPU_UPDATE _IOW(BPU_IOC_MAGIC, 20u, uint64_t)
#define BPU_GET_ID _IOR(BPU_IOC_MAGIC, 21u, uint64_t)
#define BPU_PUT_ID _IOW(BPU_IOC_MAGIC, 22u, uint64_t)
#define BPU_TASK_CANCEL _IOW(BPU_IOC_MAGIC, 24u, struct user_bpu_task)
#define BPU_ERR_REPORT _IOW(BPU_IOC_MAGIC, 25u, uint32_t)
#define BPU_TASK_DEBUG _IOW(BPU_IOC_MAGIC, 26u, struct user_bpu_task)
#define BPU_BUFCNT_ALLOC _IOWR(BPU_IOC_MAGIC, 27u, uint64_t)
#define BPU_BUFCNT_FREE _IOW(BPU_IOC_MAGIC, 28u, uint64_t)
#define BPU_IOMEM_BASE	_IOR(BPU_IOC_MAGIC, 29u, uint64_t)
#define BPU_CORE_LOCK _IOWR(BPU_IOC_MAGIC, 30u, uint64_t)
#define BPU_CORE_UNLOCK _IOWR(BPU_IOC_MAGIC, 31u, uint64_t)

#endif
