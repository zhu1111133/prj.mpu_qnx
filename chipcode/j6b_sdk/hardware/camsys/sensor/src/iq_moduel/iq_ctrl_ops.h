/**
 * @file iq_ctrl_ops.h
 *
 * @NO{S10E02C09}
 * @ASIL{B}
 */

#ifndef __CALIB_IQ_CTRL_OPS_H__
#define __CALIB_IQ_CTRL_OPS_H__ /* PRQA S 0603*/ /*macro*/
#ifdef __linux__
#include <linux/types.h>
#endif
#include "vio_node_api.h"

struct vio_callback_ops *sensor_iq_get_ynr_func_ops(void);
struct vio_callback_ops *sensor_iq_get_cim_func_ops(void);

int32_t sensor_iq_register_ops(void);
void sensor_iq_unregister_ops(void);

#endif /* __CALIB_CHARDEV_H__ */
