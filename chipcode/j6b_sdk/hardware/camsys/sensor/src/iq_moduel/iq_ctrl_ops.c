/**
 * @file iq_ctrl_ops.c
 *
 * @NO{S10E02C09}
 * @ASIL{B}
 */

#define osdev_pre	"[IQ]"

#include "iq_ctrl_ops.h"
#include "iq_ctrl.h"
#ifdef __linux__
#include "linux/string.h"
#endif
#include "hobot_sensor_ops.h"

// sensor iq call back
static int32_t s_sensor_iq_change_rgbir_mode(uint32_t flow_id, color_mode_t mode)
{
	int32_t ret = 0;
	ret = sensor_iq_change_rgbir_mode(flow_id, mode);
	return ret;
}

static int32_t s_sensor_iq_get_calib_data(uint32_t flow_id, uint32_t index, calib_table *lut)
{
	int32_t ret = 0;
	ret = sensor_iq_get_calibration_data(flow_id, index, lut);
	return ret;
}

static int32_t s_sensor_iq_api_calib(uint32_t flow_id, uint32_t id, uint32_t direction, void *data, uint32_t data_size)
{
	int32_t ret = 0;
	ret = sensor_iq_api_calibration(flow_id, id, direction, data, data_size);
	return ret;
}

static int32_t s_sensor_iq_calib_name(uint32_t flow_id, char *name, uint32_t size)
{
	int32_t ret = 0;
	ret = sensor_iq_get_calib_name(flow_id, name, size);
	return ret;
}

static int32_t s_sensor_iq_set_ir_remove_ratio(uint32_t flow_id, uint32_t flag, uint32_t ratio_id)
{
	int32_t ret = 0;
	ret = sensor_iq_set_ir_remove_ratio(flow_id, flag, ratio_id);
	return ret;
}

static int32_t s_sensor_iq_set_fireware_status(uint32_t flow_id, uint32_t status)
{
	int32_t ret = 0;
	ret = sensor_iq_set_fireware_status(flow_id, status);
	return ret;
}

int32_t sensor_iq_register_ops(void)
{
	int32_t ret = 0;
	static struct sensor_iq_ops_s sensor_iq_cops = {
		.p_sensor_iq_calib_name = s_sensor_iq_calib_name,
		.p_sensor_iq_change_rgbir_mode = s_sensor_iq_change_rgbir_mode,
		.p_sensor_iq_get_calib_data = s_sensor_iq_get_calib_data,
		.p_sensor_iq_api_calib = s_sensor_iq_api_calib,
		.p_sensor_iq_set_ir_remove_ratio = s_sensor_iq_set_ir_remove_ratio,
		.p_sensor_iq_set_fireware_status = s_sensor_iq_set_fireware_status,
		.end_magic = VIN_IQ_SUB_OPS_END_MAGIC(COPS_6),
	};
	DECLARE_VIO_CALLBACK_OPS(sensor_iq_ops, 1, &sensor_iq_cops);

	ret = vio_register_callback_ops(&cb_sensor_iq_ops, VIN_MODULE, COPS_6);

	return ret;
}

void sensor_iq_unregister_ops(void)
{
	vio_unregister_callback_ops(VIN_MODULE, COPS_6);
}

// ynr call back
static int32_t iq_ynr_set_device_noise_reduction_parameter(uint32_t flow_id, uint32_t slave_mode,
							   struct hobot_ynr_channel_config_data *data, uint32_t m_choose)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sen_err(dev, "[%s-%d]:ynr func is not register.\n", __func__, __LINE__);
	return -1;
}

static uint32_t iq_ynr_tool_read32_register(uint32_t flow_id, uint32_t slave_mode, uint32_t offset)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sen_err(dev, "[%s-%d]:ynr func is not register\n", __func__, __LINE__);
	return 0u;
}

static void iq_ynr_tool_write32_register(uint32_t flow_id, uint32_t slave_mode, uint32_t offset, uint32_t value)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sen_err(dev, "[%s-%d]:ynr func is not register\n", __func__, __LINE__);
	return;
}

static int32_t iq_ynr_set_reference_frame_deviation_range(uint32_t flow_id, uint32_t slave_mode, uint32_t value)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sen_err(dev, "[%s-%d]:ynr func is not register\n", __func__, __LINE__);
	return -1;
}

static uint32_t iq_ynr_ynr_get_status(uint32_t flow_id, uint32_t slave_mode)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sen_info(dev, "[%s-%d]:ynr func is not register\n", __func__, __LINE__);
	return 0;
}

struct vio_callback_ops *sensor_iq_get_ynr_func_ops(void)
{
	static struct ynr_interface_ops ynr_interface_cops = {
		.hobot_ynr_set_device_noise_reduction_parameter = iq_ynr_set_device_noise_reduction_parameter,
		.hobot_ynr_set_reference_frame_deviation_range = iq_ynr_set_reference_frame_deviation_range,
		.hobot_ynr_tool_read32_register = iq_ynr_tool_read32_register,
		.hobot_ynr_tool_write32_register = iq_ynr_tool_write32_register,
		.hobot_ynr_get_status = iq_ynr_ynr_get_status,
	};

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct vio_callback_ops *cb_ops = vio_get_callback_ops(&ynr_interface_cops, YNR_MODULE, COPS_0);
	return cb_ops;
}

// cim call back
static void iq_cim_get_frame_id(struct vio_node *vnode, struct frame_id_desc *frameid)
{
	struct os_dev *dev = (vnode != NULL) ? sensor_osdev_get(vnode->flow_id) : NULL;
	sen_err(dev, "[%s-%d]:cim func is not register\n", __func__, __LINE__);
}
static int32_t iq_cim_isp_update_calib_param(uint32_t flow_id, uint32_t module_type, void *param)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sen_err(dev, "[%s-%d]:cim func is not register\n", __func__, __LINE__);
	return -1;
}

static void iq_cim_isp_write_reg(uint32_t flow_id, uint32_t offset, uint32_t *value)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sen_err(dev, "[%s-%d]:cim func is not register\n", __func__, __LINE__);
}

static int32_t iq_cim_isp_read_reg(uint32_t flow_id, uint32_t offset, uint32_t *value)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sen_err(dev, "[%s-%d]:cim func is not register\n", __func__, __LINE__);
	return -1;
}

static int32_t iq_cim_check_module_support(uint32_t flow_id, uint32_t module_type)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sen_err(dev, "[%s-%d]:cim func is not register\n", __func__, __LINE__);
	return -1;
}

static int32_t sensor_cim_set_pre_stop(uint32_t flow_id)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sen_err(dev, "[%s-%d]:cim func is not register\n", __func__, __LINE__);
	return -1;
}

static int32_t sensor_cim_set_pre_start(uint32_t flow_id)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sen_err(dev, "[%s-%d]:cim func is not register\n", __func__, __LINE__);
	return -1;
}

struct vio_callback_ops *sensor_iq_get_cim_func_ops(void)
{
	static struct cim_interface_ops iq_cim_interface_cops = {
		.get_frame_id = iq_cim_get_frame_id,
		.cim_isp_write_reg = iq_cim_isp_write_reg,
		.cim_isp_read_reg = iq_cim_isp_read_reg,
		.cim_isp_update_calib_param = iq_cim_isp_update_calib_param,
		.cim_check_module_support = iq_cim_check_module_support,
		.cim_sensor_pre_stop = sensor_cim_set_pre_stop,
		.cim_sensor_pre_start = sensor_cim_set_pre_start,
	};

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct vio_callback_ops *cb_ops = vio_get_callback_ops(&iq_cim_interface_cops, VIN_MODULE, COPS_1);
	return cb_ops;
}
