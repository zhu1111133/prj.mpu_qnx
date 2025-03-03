/**
 * @file hb_bpu.h
 * 
 * @NO{S04E01C01}
 * 
 * @ASIL{B}
 * 
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef HB_BPU_H
#define HB_BPU_H

#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>

#define BPU_VERSION_MAJOR 2
#define BPU_VERSION_MINOR 0
#define BPU_VERSION_PATCH 0

/**
 * @enum hb_bpu_err_t
 *
 * @var HB_AUDIO_ERR_AUDIO_XRUN
 * audio data overrun
 * @var HB_STATUS_AUDIO_CLOSING
 * i2s channel closing
 * @var HB_STATUS_AUDIO_IDLE
 * i2s channel idel
 * @var HB_STATUS_AUDIO_OPENED
 * i2s channel opened
 * @var HB_STATUS_AUDIO_RUNNING
 * i2s channel running
 * @var HB_STATUS_AUDIO_PAUSED
 * i2s channel paused
 */
typedef enum {
	BPU_OK = 0,
	BPU_NO_CORE = -1,
	BPU_INVAL = -2,
	BPU_NOMEM = -3,
	BPU_TIMEOUT = -4,
	BPU_NODATA = -5,
	BPU_NOGRP = -6,
	BPU_NOTSPT = -7,
	BPU_NOPERMISSION = -8,
	BPU_BUSY = -9,
	BPU_CANCEL = -10,
	BPU_UNKNOW = -11,
} hb_bpu_err_t;

typedef enum {
	CORE_TYPE_UNKNOWN,
	CORE_TYPE_4PE,
	CORE_TYPE_1PE,
	CORE_TYPE_2PE,
	CORE_TYPE_ANY,
	CORE_TYPE_INVALID,
} hb_bpu_core_type_t;

typedef enum {
	CHOOSE_BY_CAP = 0,
	CHOOSE_BY_EST_LOAD,
	CHOOSE_BY_UNKNOWN
} hb_bpu_choose_t;

typedef enum {
	TASK_IDLE = 0,
	TASK_CONFIG,
	TASK_BIND,
	TASK_CONFIG_BIND,
	TASK_PROCESS,
	TASK_DONE,
	TASK_ERR,
	TASK_INVALID,
	TASK_UNKOWN,
	TASK_ST_NUM
} hb_task_status_t;

typedef enum {
	TASK_TYPE_SYNC = 0x0000,
	TASK_TYPE_TRIG_TASK = 0x0001,
	TASK_TYPE_TRIG_CORE = 0x0002,
	TASK_TYPE_GRAPH = 0x0004,
} hb_task_type_t;

typedef enum {
	BPU_RD = 0x0001,
	BPU_WR = 0x0002,
} hb_bpu_map_mode_t;

typedef struct {uint64_t opaque;} hb_bpu_core_t;
typedef struct {uint64_t opaque;} hb_bpu_task_t;
typedef struct {uint64_t base; uint32_t size;} hb_bpu_map_t;

/**
 * hb_bpu_version() - Gets the currently BPU library version
 * @major: major version pointer
 * @minor: minor pointer
 * @patch: patch pointer
 *
 * when success version value will be set to the param value
 *
 * Return:
 * * =0                        - success
 * * <0                        - error code
 */
hb_bpu_err_t hb_bpu_version(uint32_t *major, uint32_t *minor, uint32_t *patch);
uint32_t hb_bpu_core_num(void);
hb_bpu_core_type_t hb_bpu_core_type(uint32_t core_index, uint64_t *version);
/**
 * hb_bpu_core_est_load() - estimate total bpu core buffered
 * tasks process time
 *
 * @core_index: bpu core index
 * @prio_level: the priority level
 *
 *
 * Return: <0: error; >= 0: estimate time(us)
 */
hb_bpu_err_t hb_bpu_core_est_load(uint32_t core_index, uint32_t prio, uint64_t *time);
hb_bpu_err_t hb_bpu_core_cap(uint32_t core_index, uint32_t *cap);
hb_bpu_err_t hb_bpu_set_group_proportion(uint32_t group, uint32_t prop);

hb_bpu_err_t hb_bpu_task_alloc(hb_bpu_task_t *task, hb_task_type_t type);
hb_bpu_err_t hb_bpu_task_free(hb_bpu_task_t task);
hb_bpu_err_t hb_bpu_task_config(hb_bpu_task_t task, void* hbdk_task, uint32_t hbdk_task_num);
hb_bpu_err_t hb_bpu_task_set_id(hb_bpu_task_t task, uint64_t id);
hb_bpu_err_t hb_bpu_task_get_id(hb_bpu_task_t task, uint64_t *id);

hb_bpu_err_t hb_bpu_task_set_prio(hb_bpu_task_t task, uint32_t prio);
hb_bpu_err_t hb_bpu_task_set_group(hb_bpu_task_t task, uint32_t group);
hb_bpu_err_t hb_bpu_task_bind(hb_bpu_task_t task, void *extra_data, uint32_t extra_data_size);
hb_bpu_err_t hb_bpu_task_unbind(hb_bpu_task_t task);
hb_bpu_err_t hb_bpu_task_set_alias(hb_bpu_task_t task, char *name);
hb_bpu_err_t hb_bpu_task_get_alias(hb_bpu_task_t task, char *name, uint8_t len);
hb_bpu_err_t hb_bpu_task_cancel(hb_bpu_task_t task);
hb_task_status_t hb_bpu_task_status(hb_bpu_task_t task);
hb_bpu_err_t hb_bpu_task_type(hb_bpu_task_t task, hb_task_type_t *type);
hb_bpu_err_t hb_bpu_task_wait(hb_bpu_task_t task, int32_t timeout);

hb_bpu_err_t hb_bpu_map(hb_bpu_map_t *map, hb_bpu_core_t core, uint64_t addr, uint32_t size);
hb_bpu_err_t hb_bpu_unmap(hb_bpu_map_t map);
hb_bpu_err_t hb_bpu_map_mode_set(hb_bpu_map_t map, uint32_t core_index, uint32_t mode);
hb_bpu_err_t hb_bpu_map_mode_get(hb_bpu_map_t map, uint32_t core_index, uint32_t *mode);

hb_bpu_err_t hb_bpu_core_open(hb_bpu_core_t *core, uint32_t core_mask, hb_bpu_choose_t method);
hb_bpu_err_t hb_bpu_core_close(hb_bpu_core_t core);
hb_bpu_err_t hb_bpu_core_process(hb_bpu_core_t core, hb_bpu_task_t task);
hb_bpu_err_t hb_bpu_core_wait(hb_bpu_core_t core, hb_bpu_task_t *task, int32_t timeout);

int32_t hb_bpu_task_assigned_core(hb_bpu_task_t task);

#define BPU_POWER_OFF    (0)
#define BPU_POWER_ON    (1)
#define BPU_CLK_OFF      (0)
#define BPU_CLK_ON      (1)
/**
 * hb_bpu_set_power() - power on/off bpu core when bpu running
 * @core_index: bpu core index
 * @status: BPU_POWER_OFF/BPU_POWER_ON
 *
 * Only can use after hb_bpu_core_open, and before
 * hb_bpu_core_close
 *
 * Return:
 * * =0                       - success
 * * <0                       - error code
 */
hb_bpu_err_t hb_bpu_set_power(uint32_t core_index, uint32_t status);

hb_bpu_err_t hb_bpu_get_power(uint32_t core_index, uint32_t *status);

/**
 * hb_bpu_set_clk() - set bpu core work clk status or rate
 * @core_index: bpu core index
 * @val: status or rate value
 *
 * BPU_CLK_OFF/BPU_CLK_ON status to clock off or clock on
 * Specific frequency val if not status.
 *
 * NOTE: Don't set clock rate only when you know the
 * exactly available rates
 *
 * Return:
 * * =0                       - success
 * * <0                       - error code
 */
hb_bpu_err_t hb_bpu_set_clk(uint32_t core_index, uint64_t val);

/**
 * hb_bpu_get_clk() - get bpu core clk rate
 * @core_index: bpu core index
 *
 * Return:
 * * >0                       - working clock rate
 * * =0                       - bpu core not power on
 */
hb_bpu_err_t hb_bpu_get_clk(uint32_t core_index, uint64_t *val);

#define BPU_HIGHEST_FRQ  0
/**
 * hb_bpu_frq_level_num() - get bpu core total support frequency level
 * @core_index: bpu core index
 *
 * Return:
 * * >0                       - total frequency level number
 * * <0                       - error code
 */
hb_bpu_err_t hb_bpu_frq_level_num(uint32_t core_index, int32_t *level_num);

/**
 * hb_bpu_set_frq_level() - set bpu core work frequency level
 * @core_index: bpu core index
 * @level: frequency level
 *
 * BPU_HIGHEST_FRQ is the highest frequency level
 * (BPU_HIGHEST_FRQ - n) will lower the frequency
 *
 * Return:
 * * =0                       - success
 * * <0                       - error code
 */
hb_bpu_err_t hb_bpu_set_frq_level(uint32_t core_index, int32_t level);

/**
 * hb_bpu_get_frq() - get bpu core working frequency level
 * @core_index: bpu core index
 *
 * Return:
 * * >=0                      - working frequency level
 * * <0                       - error code
 */
hb_bpu_err_t hb_bpu_get_frq_level(uint32_t core_index, int32_t *level);

#ifdef __cplusplus
}
#endif
#endif
