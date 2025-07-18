/* SPDX-License-Identifier: GPL-2.0 */
//coverity[misra_c_2012_directive_4_10_violation:SUPPRESS],  ## violation reason SYSSW_V_4.10_01
#undef TRACE_SYSTEM
#define TRACE_SYSTEM vio_trace

#if !defined(_TRACE_VIO_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_VIO_H
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS],  ## violation reason SYSSW_V_20.1_01
#include <linux/tracepoint.h>

TRACE_EVENT(vio_frame_info,

	TP_PROTO(u8 module_id, u8 param_type, u8 flow_id, u8 chnid, u32 frame_id, u64 timestamps),

	TP_ARGS(module_id, param_type, flow_id, chnid, frame_id, timestamps),

	TP_STRUCT__entry(
		__field(	u8,		module_id	)
		__field(	u8,		param_type	)
		__field(	u8,		flow_id		)
		__field(	u8,		chnid		)
		__field(	u32,		frame_id	)
		__field(	u64,		timestamps	)
	),

	TP_fast_assign(
		__entry->module_id = module_id;
		__entry->param_type = param_type;
		__entry->flow_id = flow_id;
		__entry->chnid = chnid;
		__entry->frame_id = frame_id;
		__entry->timestamps = timestamps;
	),

	TP_printk("[vps frmae info] flow_id: %d, module_id: %d, chnid: %d, type: %d, frame_id: %d, timestamps = %lld",
			__entry->flow_id, __entry->module_id, __entry->chnid, __entry->param_type, __entry->frame_id, __entry->timestamps)
);


TRACE_EVENT(vio_gtask_status,

	TP_PROTO(u8 flow_id, u8 module_id, u8 chnid, u8 hw_resource_en, u8 rcount),

	TP_ARGS(flow_id, module_id, chnid, hw_resource_en, rcount),

	TP_STRUCT__entry(
		__field(	u8,		flow_id		)
		__field(	u8,		module_id	)
		__field(	u8,		chnid		)
		__field(	u8,		hw_resource_en	)
		__field(	u8,		rcount		)
	),

	TP_fast_assign(
		__entry->flow_id = flow_id;
		__entry->module_id = module_id;
		__entry->chnid = chnid;
		__entry->hw_resource_en = hw_resource_en;
		__entry->rcount = rcount;
	),

	TP_printk("[vps frmae info] flow_id: %d, module_id: %d, chnid: %d, hw_resource_en: %d, rcount: %d",
			__entry->flow_id, __entry->module_id, __entry->chnid, __entry->hw_resource_en, __entry->rcount)
);

#endif /* _TRACE_PRINTK_H */

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .

#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE vio_trace
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS],  ## violation reason SYSSW_V_20.1_01
#include <trace/define_trace.h>


