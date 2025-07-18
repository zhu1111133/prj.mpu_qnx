#ifndef __ISP_BUFFER_H__
#define __ISP_BUFFER_H__ /*PRQA S 0603*/

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */
#include "acamera_aframe.h"
#include "init.h"
#include "acamera_frame_stream_api.h"
#include "vio_node_api.h"
#include "hobot_vpf_manager.h"

extern void isp_frame_work(struct vio_node *vnode);
extern void isp_frame_done(uint32_t hw_id, uint32_t slot_id, uint32_t block);
extern void isp_set_hw_free(uint32_t hw_id, uint32_t slot_id);
extern int32_t isp_output_sync_vframe(uint32_t hw_id, uint32_t slot_id, uint32_t peek_count);
extern int32_t isp_input_sync_vframe(uint32_t hw_id, uint32_t slot_id, uint32_t peek_count);
extern int32_t default_streamer_get_count(uint32_t hw_id, uint32_t slot_id, const aframe_type_t type,
					  const aframe_state_t state);
extern void isp_local_sensor_qbuf(uint32_t hw_id, uint32_t slot_id);
extern int32_t refresh_bufset(uint32_t hw_id, uint32_t slot_id);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
