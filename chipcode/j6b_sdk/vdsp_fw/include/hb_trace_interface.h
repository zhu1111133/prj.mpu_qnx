/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025-2025, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_trace_interface.h
 *
 * @NO{S05E03C01I}
 * @ASIL{B}
 */
#ifndef HB_TRACE_H
#define HB_TRACE_H

/**
 * @struct dsp_trace
 * @brief Define the descriptor of vdsp trace.
 * @NO{S05E03C01}
 */
typedef struct dsp_trace {
	uint64_t u_id;/**< ucp task id*/
	uint64_t model_id;/**< module id*/
	uint64_t graph_id;/**< grapg id */
	uint32_t p_id;/**< pid*/
	uint8_t prio;/**< priority*/
	uint8_t type;/**< type*/
} dsp_trace_t;

/**
 * @enum trace_type
 * Define the descriptor of vdsp trace type.
 */
typedef enum trace_type {
	TYPE_START,
	TYPE_MID,
	TYPE_END,
} trace_type_t;

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief trace event point
 *
 * @param[in] trace: trace
 * @param[in] t_type: trace type.
 * @param[out] info: custom information, strlen [0, 32).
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
void hb_trace_event_point(dsp_trace_t *trace, trace_type_t t_type, const char *info);

#endif
