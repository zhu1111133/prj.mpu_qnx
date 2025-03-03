/**
 * @file module_ctrl_ops.h
 *
 * @NO{S08E01C03}
 * @ASIL{B}
 */

#ifndef __MODULE_CTRL_OPS_H__
#define __MODULE_CTRL_OPS_H__

#include "vio_node_api.h" //Temporary modification for mcu

struct vio_callback_ops *isp_module_sensor_func_ops(void);
struct vio_callback_ops *isp_module_iq_func_ops(void);
struct vio_callback_ops *isp_module_ynr_func_ops(void);
struct vio_callback_ops *isp_module_cim_func_ops(void);
void isp_module_init_ops(void);
void isp_module_deinit_ops(void);

#endif /* __CALIB_CHARDEV_H__ */
