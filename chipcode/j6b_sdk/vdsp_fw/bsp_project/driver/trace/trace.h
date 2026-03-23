/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025-2025, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file trace.h
 *
 * @NO{S05E03C01U}
 * @ASIL{B}
 */
#ifndef TRACE_H
#define TRACE_H

/**
 * @struct trace_frame_manager
 * @brief Define the descriptor of trace frame manager.
 * @NO{S05E03C01}
 */
typedef struct trace_frame_manager {
	volatile uint32_t w_index;/**< frame write index*/
	volatile uint32_t r_index;/**< frame read index*/
	volatile uint64_t w_num;/**< frame write number*/
	volatile uint64_t r_num;/**< frame read number*/
	volatile char	version[8];/**< trace version*/
} frame_manager_t;

/**
 * @struct trace_frame_elem
 * @brief Define the descriptor of trace frame element.
 * @NO{S05E03C01}
 */
typedef struct trace_frame_elem {
	volatile uint64_t timestamp;/**< frame timestamp*/
	volatile uint64_t u_id;/**< unique task id*/
	volatile uint64_t model_id;/**< module id*/
	volatile uint64_t graph_id;/**< grapg id */
	volatile uint64_t frame_id;/**< frame index*/
	volatile char custom[32];/**< private info*/
	volatile uint32_t p_id;/**< pid*/
	volatile uint8_t prio;/**< priority*/
	volatile uint8_t type;/**< type*/
	volatile uint8_t core_id;/**< core id*/
	volatile char frame_name;/**< frame name*/
} frame_elem_t;

/**
 * @struct trace_context
 * @brief Define the descriptor of trace context.
 * @NO{S05E03C01}
 */
typedef struct trace_context {
	uint32_t trace_enable;/**< trace enable status*/
	uint32_t elem_num;/**< shm element number*/
	bool is_ver_match;/**< trace version match status*/
	frame_manager_t *mngr;/**< shm frame manager*/
	frame_elem_t *elem;/**< shm frame element*/
	XosMutex w_idx_lock;/**< write index lock */
} trace_cxt_t;

/**
 * @NO{S05E03C01U}
 * @ASIL{B}
 * @brief trace enable
 *
 * @param[in] addr: trace share memory address
 * @param[in] size: trace share memory size
 *
 * @return none
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void hb_trace_enable(uint32_t addr, uint32_t size);

#endif
