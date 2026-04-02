/**
 * @file bpu_debug.h
 *
 * @NO{S04E02C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __BPU_DEBUG_H__
#define __BPU_DEBUG_H__

#define TRACE_MEM_SIZE			(0x1000000)
#define TRACE_BUFFER_SIZE		(128U)
#define LOG_MEM_SIZE			(0x100000)
#define BUF_NUM					(2)
#define MAX_TASK_TIME_RECORD	(32)

typedef enum {
	BUF_EMPTY = 0,
	BUF_HALF,
	BUF_FULL,
	BUF_STATE_END,
} log_buf_state_t;

typedef struct log_buf_header{
	uint32_t buf_num;
	uint32_t state[BUF_NUM];
	uint32_t base_offset[BUF_NUM];
	uint32_t head_offset[BUF_NUM];
	uint32_t tail_offset[BUF_NUM];
} log_buf_header_t;

typedef struct trace_element {
	uint64_t timestamp;
	uint32_t task_id;
	uint32_t model_id;
	uint32_t u_id;
	uint8_t prio;
	uint8_t vm_id;
	uint8_t type;
	char t_name;
	uint64_t frame;
	char info[32];
} trace_element_t;

typedef struct trace_buf_header {
	uint32_t r_index;
	uint32_t r_reserved[15];
	uint32_t w_index;
	uint32_t w_reserved[15];
	uint32_t elt_size;
	uint32_t elt_reserved[15];
} trace_buf_header_t;

typedef enum _bpu_debug_cmd {
	DEBUG_UNKNOWN = 0,
	DEBUG_TRACE,
	DEBUG_CMD_NUM
} bpu_debug_cmd;

enum remote_debug_type {
	DEBUG_REG_READ = 0U,
	DEBUG_REG_WRITE,
	DEBUG_STR_WRITE,
	DEBUG_SPU_LOG = 0x80000000U,
	DEBUG_SPU_TRACE,
	DEUBG_TYPE_NUM
};

typedef struct {
	uint32_t type;
	uint32_t reg_num;
	uint64_t reg_base;
} reg_read_data_t;

typedef struct {
	uint32_t type;
	uint32_t reg_val;
	uint64_t reg_base;
} reg_write_data_t;

typedef struct {
	uint32_t type;
	uint32_t size;
	uint64_t base;
} spu_log_data_t;

typedef struct {
	uint32_t type;
	uint32_t size;
	uint64_t base;
} spu_trace_data_t;

typedef struct {
	uint32_t type;
	uint32_t len;
	uint64_t reserverd;
	char buf[0];
} str_write_data_t;

typedef union {
	uint32_t type;
	reg_read_data_t reg_read;
	reg_write_data_t reg_write;
	spu_log_data_t spu_log;
	str_write_data_t str_write;
	spu_trace_data_t spu_trace;
} bpu_core_fw_debug_t;

struct bpu_core_fw_debug_node {
	osal_list_head_t list;
	bpu_core_fw_debug_t fw_debug;
	char *ext_data;
};

struct bpu_core_debug {
	int32_t fw_aon_debug;
	osal_list_head_t fw_debug_list;
};

uint32_t bpu_msg_read(char __user *buf, size_t count, void *msg_base);

#endif /* __BPU_DEBUG_H__ */
