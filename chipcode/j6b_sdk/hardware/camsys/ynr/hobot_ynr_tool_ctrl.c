#include "hobot_dev_ynr.h"
#include "hobot_ynr_api.h"

#define NR2D_EN_MAX 1u
#define NR3D_EN_MAX 1u
#define NR2D_Y_SIGMA_LUT_THD_O_MAX 255u
#define NR2D_Y_SIGMA_LUT_SLOPE_MAX 16383u
#define NR2D_UV_SIGMA_LUT_THD_O_MAX 255u
#define NR2D_UV_SIGMA_LUT_SLOPE_MAX 8191u
#define NR2D_UV_MATCH_DIST_THD_MAX 255u
#define NR2D_Y_MATCH_DIST_THD_MAX 255u
#define NR3D_PIX_BLK_EN_MAX 1u
#define NR3D_BLK_UVD_EN_MAX 1u
#define NR3D_MD_BLK_STRENGTH_MAX 127u
#define NR3D_MD_PIX_STRENGTH_MAX 31u
#define NR3D_MD_MODE_MAX 3u
#define NR3D_MR_BLEND_WGT_MAX 255u
#define NR3D_MR_THD_H_MAX 255u
#define NR3D_MR_THD_L_MAX 255u
#define NR3D_MOTION_LUT_SLOPE_MAX 65535u
#define NR3D_MOTION_LUT_THD_O_MAX 255u
#define NR3D_MOTION_LUT_THD_I_MAX 255u
#define NR3D_MOTION_LUT_SLOPE_COUNT 4

#define NR2D_Y_SIGMA_LUT_THD_O_I_COUNT 4
#define NR2D_Y_SIGMA_LUT_THD_O_COUNT 32
#define NR2D_Y_SIGMA_LUT_SLOPE_COUNT 32
#define NR2D_UV_SIGMA_LUT_THD_O_COUNT 16
#define NR2D_UV_SIGMA_LUT_SLOPE_COUNT 16


#define TO_IQ_NO_YNR_NODE 1
#define TO_IQ_EFAULT -1
#define TO_IQ_UNKNOWN_STATUS -1
#define TO_IQ_YNR_ON 1
#define TO_IQ_YNR_OFF 0
#define TO_IQ_OK 0

static void show_channel_data(struct hobot_ynr_channel_config_data *data);

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Read Register
 * @param[in] *base_addr: Base Address
 * @param[in] offset: Base address offset
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline u32 ynr_sw_reg_read(u32 *base_addr, u32 offset)
{
	return base_addr[offset];
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Write Register
 * @param[in] *base_addr: Base Address
 * @param[in] offset: Base address offset
 * @param[in] value: value
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void ynr_sw_reg_write(u32 *base_addr, u32 offset, u32 value)
{
	base_addr[offset] = value;
}

/**
 * @NO{S09E01C01I}
 * @ASIL{B}
 * @brief Ctrl tool read
 * @param[in] flow_id: flow id
 * @param[in] slave_mode: slave mode
 * @param[in] offset: Base address offset
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 ynr_tool_read(u32 flow_id, u32 slave_mode, u32 offset)
{
	struct hobot_ynr_dev *ynr = NULL;
	struct vio_node *vnode;
	struct hobot_ynr_subdev *subdev;
	struct ynr_config *cfg;

	vnode = vio_get_vnode(flow_id, YNR_MODULE);
	if (vnode == NULL || offset >= sizeof(struct ynr_shadow_cfg)) {
		ynr_err("invlid parameter, flow_id = %d, offset = %d\n", flow_id, offset);
		return YNR_INVLID_DATA;
	}
	offset = (u32)(offset / sizeof(u32));
	ynr = get_ynr_private_dev(vnode->hw_id);
	//coverity[cert_exp34_c_violation:SUPPRESS]
	//coverity[NULL_RETURNS:SUPPRESS]
	subdev = &ynr->ref_subdev[vnode->ctx_id];
	cfg = subdev->ynr_cfg;

	ynr_info("offset = %#x, value = %#x\n", offset, ynr_sw_reg_read((u32 *)&cfg->shd_cfg, offset));
	return ynr_sw_reg_read((u32 *)&cfg->shd_cfg, offset);
}

/**
 * @NO{S09E01C01I}
 * @ASIL{B}
 * @brief Ctrl tool write
 * @param[in] flow_id: flow id
 * @param[in] slave_mode: slave mode
 * @param[in] offset: Base address offset
 * @param[in] value: The value to write
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_tool_write(u32 flow_id, u32 slave_mode, u32 offset, u32 value)
{
	struct hobot_ynr_dev *ynr = NULL;
	struct vio_node *vnode;
	struct hobot_ynr_subdev *subdev;
	struct ynr_config *cfg;
	struct ynr_init_attr *attr;

	vnode = vio_get_vnode(flow_id, YNR_MODULE);
	if (vnode== NULL || offset >= sizeof(struct ynr_shadow_cfg)) {
		ynr_err("invalid parameter, flow_id = %d, offset = %d\n", flow_id, offset);
		return;
	}
	offset = (u32)(offset / sizeof(u32));
	//不会做参数检查
	ynr = get_ynr_private_dev(vnode->hw_id);
	//coverity[cert_exp34_c_violation:SUPPRESS]
	//coverity[NULL_RETURNS:SUPPRESS]
	subdev = &ynr->ref_subdev[vnode->ctx_id];
	cfg = subdev->ynr_cfg;
	attr = &cfg->attr;

	ynr_sw_reg_write((u32 *)&cfg->shd_cfg, offset, value);
	if (offset == (u32)CH_NR2D_EN_CTRL) {
		attr->nr2d_en = value & (attr->nr_static_switch & (u32)YNR_2D_CHOOSE);
	}
	if (offset == (u32)CH_NR3D_EN_CTRL) {
		subdev->next_nr3d_en = value & ((attr->nr_static_switch & (u32)YNR_3D_CHOOSE) >> 1u);
	}
	ynr_info("offset = %#x, value = %#x\n", offset, value);
	osal_atomic_set(&subdev->shd_updated, (int32_t)(YNR_3D_CHOOSE | YNR_2D_CHOOSE));
}

/**
 * @NO{S09E01C01I}
 * @ASIL{B}
 * @brief Set the number of reference frames
 * @param[in] flow_id: flow id
 * @param[in] slave_mode: slave mode
 * @param[in] value: The value to write
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ynr_set_ref_frame_deviation_range(u32 flow_id, u32 slave_mode, u32 value)
{
	struct hobot_ynr_dev *ynr = NULL;
	struct vio_node *vnode;

	vnode = vio_get_vnode(flow_id, YNR_MODULE);
	if (vnode== NULL) {
		return -1;
	}

	ynr = get_ynr_private_dev(vnode->hw_id);
	//coverity[cert_exp34_c_violation:SUPPRESS]
	//coverity[NULL_RETURNS:SUPPRESS]
	ynr->ref_subdev[vnode->ctx_id].ref_deviation_num = value;
	ynr_info("[S%d] Set the deviation range of the reference frame to %d", flow_id, value);

	return 0;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief 2d noise reduction information check
 * @param[in] data: Noise Reduction Configuration Parameters
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ynr_nr2d_info_check(struct hobot_ynr_channel_config_data *data)
{
	int32_t i, err_count = 0;
	struct hobot_2dnr_channel_dynamic_config_data *info;
	info = &data->channel_dynamic_config_2dnr_data;

	if (data->ch0_nr2d_en > NR2D_EN_MAX)
	{
		ynr_err("ch0_nr2d_en is %d, should be [0-%d]", data->ch0_nr2d_en, NR2D_EN_MAX);
		err_count++;
	}
	for (i = 0; i < NR2D_Y_SIGMA_LUT_THD_O_COUNT; i++) {
		if (info->ch_nr2d_y_sigma_lut_thd_o[i] > NR2D_Y_SIGMA_LUT_THD_O_MAX) {
			ynr_err("ch_nr2d_y_sigma_lut_thd_o is %d, should be [0-%d]", info->ch_nr2d_y_sigma_lut_thd_o[i],
			 NR2D_Y_SIGMA_LUT_THD_O_MAX);
			err_count++;
		}
	}
	for (i = 0; i < NR2D_Y_SIGMA_LUT_THD_O_COUNT; i++) {
		if (info->ch_nr2d_y_sigma_lut_slope[i] > NR2D_Y_SIGMA_LUT_SLOPE_MAX) {
			ynr_err("ch_nr2d_y_sigma_lut_slope is %d, should be [0-%d]", info->ch_nr2d_y_sigma_lut_slope[i],
			 NR2D_Y_SIGMA_LUT_SLOPE_MAX);
			err_count++;
		}
	}
	for (i = 0; i < NR2D_UV_SIGMA_LUT_THD_O_COUNT; i++) {
		if (info->ch_nr2d_uv_sigma_lut_thd_o[i] > NR2D_UV_SIGMA_LUT_THD_O_MAX) {
			ynr_err("ch_nr2d_uv_sigma_lut_thd_o is %d, should be [0-%d]", info->ch_nr2d_uv_sigma_lut_thd_o[i],
			 NR2D_UV_SIGMA_LUT_THD_O_MAX);
			err_count++;
		}
	}
	for (i = 0; i < NR2D_UV_SIGMA_LUT_THD_O_COUNT; i++) {
		if (info->ch_nr2d_uv_sigma_lut_slope[i] > NR2D_UV_SIGMA_LUT_SLOPE_MAX) {
			ynr_err("ch_nr2d_uv_sigma_lut_slope is %d, should be [0-%d]", info->ch_nr2d_uv_sigma_lut_slope[i],
			 NR2D_UV_SIGMA_LUT_SLOPE_MAX);
			err_count++;
		}
	}
	if (info->ch_nr2d_uv_match_dist_thd > NR2D_UV_MATCH_DIST_THD_MAX) {
		ynr_err("ch_nr2d_uv_match_dist_thd is %d, should be [0-%d]", info->ch_nr2d_uv_match_dist_thd,
		 NR2D_UV_MATCH_DIST_THD_MAX);
		err_count++;
	}
	if (info->ch_nr2d_y_match_dist_thd > NR2D_Y_MATCH_DIST_THD_MAX) {
		ynr_err("ch_nr2d_y_match_dist_thd is %d, should be [0-%d]", info->ch_nr2d_y_match_dist_thd,
		 NR2D_Y_MATCH_DIST_THD_MAX);
		err_count++;
	}
	if (err_count != 0) {
		ynr_err("%s %d of ynr's json configuration parameters are illegal !", __func__, err_count);
		return -EINVAL;
	}

	return 0;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief 3d noise reduction information check
 * @param[in] data: Noise Reduction Configuration Parameters
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t ynr_nr3d_info_check(struct hobot_ynr_channel_config_data *data)
{
	int32_t i;
	struct hobot_3dnr_channel_dynamic_config_data *info;
	info = &data->channel_dynamic_config_3dnr_data;

	if (data->ch0_nr3d_en > NR3D_EN_MAX) {
		ynr_err("ch0_nr3d_en is %d, should be [0-%d]", data->ch0_nr3d_en, NR3D_EN_MAX);
		return -EINVAL;
	}
	if (info->ch_nr3d_pix_blk_en > NR3D_PIX_BLK_EN_MAX) {
		ynr_err("ch_nr3d_pix_blk_en is %d, should be [0-%d]", info->ch_nr3d_pix_blk_en, NR3D_PIX_BLK_EN_MAX);
		return -EINVAL;
	}
	if (info->ch_nr3d_blk_uvd_en > NR3D_BLK_UVD_EN_MAX) {
		ynr_err("ch_nr3d_blk_uvd_en is %d, should be [0-%d]", info->ch_nr3d_blk_uvd_en, NR3D_BLK_UVD_EN_MAX);
		return -EINVAL;
	}
	if (info->ch_nr3d_md_blk_strength > NR3D_MD_BLK_STRENGTH_MAX) {
		ynr_err("ch_nr3d_md_blk_strength is %d, should be [0-%d]", info->ch_nr3d_md_blk_strength,
				NR3D_MD_BLK_STRENGTH_MAX);
		return -EINVAL;
	}
	if (info->ch_nr3d_md_pix_strength > NR3D_MD_PIX_STRENGTH_MAX) {
		ynr_err("ch_nr3d_md_pix_strength is %d, should be [0-%d]", info->ch_nr3d_md_pix_strength,
				NR3D_MD_PIX_STRENGTH_MAX);
		return -EINVAL;
	}
	if (info->ch_nr3d_md_mode > NR3D_MD_MODE_MAX) {
		ynr_err("ch_nr3d_md_mode is %d, should be [0-%d]", info->ch_nr3d_md_mode,
				NR3D_MD_MODE_MAX);
		return -EINVAL;
	}
	if (info->ch_nr3d_mr_blend_wgt > NR3D_MR_BLEND_WGT_MAX) {
		ynr_err("ch_nr3d_mr_blend_wgt is %d, should be [0-%d]", info->ch_nr3d_mr_blend_wgt,
				NR3D_MR_BLEND_WGT_MAX);
		return -EINVAL;
	}
	if (info->ch_nr3d_mr_thd_h > NR3D_MR_THD_H_MAX) {
		ynr_err("ch_nr3d_mr_thd_h is %d, should be [0-%d]", info->ch_nr3d_mr_thd_h,
				NR3D_MR_THD_H_MAX);
		return -EINVAL;
	}
	if (info->ch_nr3d_mr_thd_l > NR3D_MR_THD_L_MAX) {
		ynr_err("ch_nr3d_mr_thd_l is %d, should be [0-%d]", info->ch_nr3d_mr_thd_l,
				NR3D_MR_THD_L_MAX);
		return -EINVAL;
	}
	for (i = 0; i < NR3D_MOTION_LUT_SLOPE_COUNT; i++) {
		if (info->ch_nr3d_motion_lut_slope[i] > NR3D_MOTION_LUT_SLOPE_MAX) {
			ynr_err("ch_nr3d_motion_lut_slope is %d, should be [0-%d]", info->ch_nr3d_motion_lut_slope[i],
					NR3D_MOTION_LUT_SLOPE_MAX);
			return -EINVAL;
		}
	}
	for (i = 0; i < NR2D_Y_SIGMA_LUT_THD_O_I_COUNT + 1; i++) {
		if (info->ch_nr3d_motion_lut_thd_o[i] > NR3D_MOTION_LUT_THD_O_MAX) {
			ynr_err("ch_nr3d_motion_lut_thd_o is %d, should be [0-%d]", info->ch_nr3d_motion_lut_thd_o[i],
					NR3D_MOTION_LUT_THD_O_MAX);
			return -EINVAL;
		}
		if (info->ch_nr3d_motion_lut_thd_i[i] > NR3D_MOTION_LUT_THD_I_MAX) {
			ynr_err("ch_nr3d_motion_lut_thd_i is %d, should be [0-%d]", info->ch_nr3d_motion_lut_thd_i[i],
					NR3D_MOTION_LUT_THD_I_MAX);
			return -EINVAL;
		}
	}

	return 0;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Update 2d denoising parameters
 * @param[in] enable: Enable switch
 * @param[in] *info: Noise Reduction Parameters
 * @param[in] *cfg: Noise reduction configuration
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void nr2d_sw_update(u32 enable, struct hobot_2dnr_channel_dynamic_config_data *info, struct nr2d_config *cfg)
{
	u32 *p;
	u32 i;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->en_ctrl.bites.enable = enable;
	p = info->ch_nr2d_y_sigma_lut_thd_o;
	for (i = 0u; i < 8u; i++) {
		cfg->lut_ctrl[i] = (p[0] << 24u) | (p[1] << 16u) | (p[2] << 8u) | p[3];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		p = p + 4;
	}
	p = info->ch_nr2d_y_sigma_lut_slope;
	for (i = 0u; i < 16u; i++) {
		cfg->lut_ctrl[i + 8u] = (p[0] << 16) | p[1];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		p = p + 2;
	}
	p = info->ch_nr2d_uv_sigma_lut_thd_o;
	for (i = 0u; i < 4u; i++) {
		cfg->lut_ctrl[i + 24u] = (p[0] << 24u) | (p[1] << 16u) | (p[2] << 8u) | p[3];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		p = p + 4;
	}
	p = info->ch_nr2d_uv_sigma_lut_slope;
	for (i = 0u; i < 8u; i++) {
		cfg->lut_ctrl[i + 28u] = (p[0] << 16u) | p[1];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		p = p + 2;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->dist_thd.bites.uv_match_dist_thd = info->ch_nr2d_uv_match_dist_thd;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->dist_thd.bites.y_match_dist_thd = info->ch_nr2d_y_match_dist_thd;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Update 3d denoising parameters
 * @param[in] enable: Enable switch
 * @param[in] *info: Noise Reduction Parameters
 * @param[in] *cfg: Noise reduction configuration
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void nr3d_sw_update(u32 enable, struct hobot_3dnr_channel_dynamic_config_data *info, struct nr3d_config *cfg)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->en_ctrl.bites.enable = enable;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->en_ctrl.bites.pix_blk_en = info->ch_nr3d_pix_blk_en;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->en_ctrl.bites.blk_uvd_en = info->ch_nr3d_blk_uvd_en;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->md_ctrl.bites.md_mode = info->ch_nr3d_md_mode;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->md_ctrl.bites.md_blk_strength = info->ch_nr3d_md_blk_strength;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->md_ctrl.bites.md_pix_strength = info->ch_nr3d_md_pix_strength;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->mr_ctrl.bites.mr_blend_wgt = info->ch_nr3d_mr_blend_wgt;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->mr_ctrl.bites.mr_thd_h = info->ch_nr3d_mr_thd_h;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cfg->mr_ctrl.bites.mr_thd_l = info->ch_nr3d_mr_thd_l;
	cfg->lut_ctrl[0] = (info->ch_nr3d_motion_lut_slope[0] << 16u) |
			(info->ch_nr3d_motion_lut_thd_o[0] << 8u) | (info->ch_nr3d_motion_lut_thd_i[0]);

	cfg->lut_ctrl[1] = (info->ch_nr3d_motion_lut_slope[1] << 16u) |
			(info->ch_nr3d_motion_lut_thd_o[1] << 8u) | (info->ch_nr3d_motion_lut_thd_i[1]);

	cfg->lut_ctrl[2] = (info->ch_nr3d_motion_lut_slope[2] << 16u) |
			(info->ch_nr3d_motion_lut_thd_o[2] << 8u) | (info->ch_nr3d_motion_lut_thd_i[2]);

	cfg->lut_ctrl[3] = (info->ch_nr3d_motion_lut_slope[3] << 16u) |
			(info->ch_nr3d_motion_lut_thd_o[3] << 8u) | (info->ch_nr3d_motion_lut_thd_i[3]);

	cfg->lut_ctrl[4] =
			(info->ch_nr3d_motion_lut_thd_o[4] << 8u) | (info->ch_nr3d_motion_lut_thd_i[4]);
}

/**
 * @NO{S09E01C01I}
 * @ASIL{B}
 * @brief Configure ynr's noise reduction parameters
 * @param[in] flow_id: flow id
 * @param[in] slave_mode: slave mode
 * @param[in] *data: Noise Reduction Parameters
 * @param[in] m_choose: Noise reduction configuration
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ynr_set_device_noise_reduction_parameter(u32 flow_id, u32 slave_mode,
										struct hobot_ynr_channel_config_data *data, u32 m_choose)
{
	int32_t ret = 0;
	u64 flags;
	struct hobot_ynr_dev *ynr = NULL;
	struct vio_node *vnode;
	struct hobot_ynr_subdev *subdev;
	struct ynr_config *ynr_cfg;
	struct ynr_init_attr *attr;
	uint32_t status;

	vnode = vio_get_vnode(flow_id, YNR_MODULE);
	if (vnode== NULL || data == NULL) {
		return -EINVAL;
	}
	ynr = get_ynr_private_dev(vnode->hw_id);
	//coverity[cert_exp34_c_violation:SUPPRESS]
	//coverity[NULL_RETURNS:SUPPRESS]
	subdev = &ynr->ref_subdev[vnode->ctx_id];
	ynr_cfg = subdev->ynr_cfg;
	attr = &ynr_cfg->attr;

	ret = ynr_nr2d_info_check(data);
	if (ret != 0 || ynr_nr3d_info_check(data) != 0)
			return ret;
	status = attr->nr2d_en | (attr->nr3d_en << 1);
	vio_e_barrier_irqs(subdev, flags);
	if (m_choose & (u32)YNR_2D_CHOOSE) {
		attr->nr2d_en = data->ch0_nr2d_en & (attr->nr_static_switch & (u32)YNR_2D_CHOOSE);
		nr2d_sw_update(attr->nr2d_en, &data->channel_dynamic_config_2dnr_data, &ynr_cfg->shd_cfg.nr2d_cfg);
	}
	if (m_choose & (u32)YNR_3D_CHOOSE) {
		subdev->next_nr3d_en = data->ch0_nr3d_en & ((attr->nr_static_switch & (u32)YNR_3D_CHOOSE) >> 1u);
		nr3d_sw_update(subdev->next_nr3d_en, &data->channel_dynamic_config_3dnr_data, &ynr_cfg->shd_cfg.nr3d_cfg);
	}

	m_choose = (u32)osal_atomic_read(&subdev->shd_updated) | m_choose;
	osal_atomic_set(&subdev->shd_updated, (int32_t)m_choose);
	vio_x_barrier_irqr(subdev, flags);

	if (status != (attr->nr2d_en | (subdev->next_nr3d_en << 1)))
		ynr_info("[C%d] nr2d_en %d, nr3d_en %d\n", subdev->ctx_id, data->ch0_nr2d_en, data->ch0_nr3d_en);

	show_channel_data(data);
	return ret;
}

/**
 * @NO{S09E01C01I}
 * @ASIL{B}
 * @brief Get the working status of ynr
 * @param[in] flow_id: flow id
 * @param[in] slave_mode: slave mode
 * @param[out] None
 * @retval "status": success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t ynr_get_status(uint32_t flow_id, uint32_t slave_mode)
{
	uint32_t status = (uint32_t)TO_IQ_YNR_ON;
	if (vio_get_vnode(flow_id, YNR_MODULE) == NULL)
		status = (uint32_t)TO_IQ_YNR_OFF;
	return status;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Display channel data parameters
 * @param[in] *data: Parameters to display
 * @param[out] None
 * @retval "status": success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static void show_channel_data(struct hobot_ynr_channel_config_data *data)
{
	uint32_t i;
	ynr_dbg("               ch0_nr2d_en:%u", data->ch0_nr2d_en);
	ynr_dbg("               ch0_nr3d_en:%u", data->ch0_nr3d_en);
	for (i = 0u; i < (uint32_t)NR2D_Y_SIGMA_LUT_THD_O_COUNT; i++)
		ynr_dbg(" ch_nr2d_y_sigma_lut_thd_o[%u]:%u", i,
			data->channel_dynamic_config_2dnr_data.ch_nr2d_y_sigma_lut_thd_o[i]);
	for (i = 0u; i < (uint32_t)NR2D_Y_SIGMA_LUT_SLOPE_COUNT; i++)
		ynr_dbg(" ch_nr2d_y_sigma_lut_slope[%u]:%u", i,
				data->channel_dynamic_config_2dnr_data.ch_nr2d_y_sigma_lut_slope[i]);
	for (i = 0u; i < (uint32_t)NR2D_UV_SIGMA_LUT_THD_O_COUNT; i++)
		ynr_dbg("ch_nr2d_uv_sigma_lut_thd_o[%u]:%u", i,
				data->channel_dynamic_config_2dnr_data.ch_nr2d_uv_sigma_lut_thd_o[i]);
	for (i = 0u; i < (uint32_t)NR2D_UV_SIGMA_LUT_SLOPE_COUNT; i++)
		ynr_dbg("ch_nr2d_uv_sigma_lut_slope[%u]:%u", i,
				data->channel_dynamic_config_2dnr_data.ch_nr2d_uv_sigma_lut_slope[i]);
	ynr_dbg(" ch_nr2d_uv_match_dist_thd:%u", data->channel_dynamic_config_2dnr_data.ch_nr2d_uv_match_dist_thd);
	ynr_dbg("  ch_nr2d_y_match_dist_thd:%u", data->channel_dynamic_config_2dnr_data.ch_nr2d_y_match_dist_thd);

	ynr_dbg("        ch_nr3d_pix_blk_en:%u", data->channel_dynamic_config_3dnr_data.ch_nr3d_pix_blk_en);
	ynr_dbg("        ch_nr3d_blk_uvd_en:%u", data->channel_dynamic_config_3dnr_data.ch_nr3d_blk_uvd_en);
	ynr_dbg("   ch_nr3d_md_blk_strength:%u", data->channel_dynamic_config_3dnr_data.ch_nr3d_md_blk_strength);
	ynr_dbg("   ch_nr3d_md_pix_strength:%u", data->channel_dynamic_config_3dnr_data.ch_nr3d_md_pix_strength);
	ynr_dbg("           ch_nr3d_md_mode:%u", data->channel_dynamic_config_3dnr_data.ch_nr3d_md_mode);
	ynr_dbg("      ch_nr3d_mr_blend_wgt:%u", data->channel_dynamic_config_3dnr_data.ch_nr3d_mr_blend_wgt);
	ynr_dbg("          ch_nr3d_mr_thd_h:%u", data->channel_dynamic_config_3dnr_data.ch_nr3d_mr_thd_h);
	ynr_dbg("          ch_nr3d_mr_thd_l:%u", data->channel_dynamic_config_3dnr_data.ch_nr3d_mr_thd_l);
	for (i = 0u; i < (uint32_t)NR3D_MOTION_LUT_SLOPE_COUNT; i++)
		ynr_dbg("  ch_nr3d_motion_lut_slope[%u]:%u", i,
				data->channel_dynamic_config_3dnr_data.ch_nr3d_motion_lut_slope[i]);
	for (i = 0u; i < (uint32_t)NR2D_Y_SIGMA_LUT_THD_O_I_COUNT; i++)
		ynr_dbg("  ch_nr3d_motion_lut_thd_o[%u]:%u", i,
				data->channel_dynamic_config_3dnr_data.ch_nr3d_motion_lut_thd_o[i]);
	for (i = 0u; i < (uint32_t)NR2D_Y_SIGMA_LUT_THD_O_I_COUNT; i++)
		ynr_dbg("  ch_nr3d_motion_lut_thd_i[%u]:%u", i,
				data->channel_dynamic_config_3dnr_data.ch_nr3d_motion_lut_thd_i[i]);
}

/**
 * @NO{S09E01C01I}
 * @ASIL{B}
 * @brief User-level configuration of noise reduction parameters
 * @param[in] *vctx: Video Context
 * @param[in] cmd: Operation Command
 * @param[in] arg: variable
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_ynr_video_s_ctrl(struct vio_video_ctx *vctx, uint32_t cmd, unsigned long arg)
{
	s32 ret;
	struct hobot_ynr_channel_config_data data = { 0 };

	switch (cmd) {
		case YNR_SET_PARAME:
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason  SYSSW_V_11.6_02
			if (osal_copy_from_app((void *)&data, (void __user *)arg,
						sizeof(struct hobot_ynr_channel_config_data))) {
				ynr_err("[C%d] %s Failed to get user data", vctx->ctx_id, __func__);
				return -EFAULT;
			}
			ret = ynr_set_device_noise_reduction_parameter(vctx->flow_id, 0u, &data, YNR_2D_CHOOSE | YNR_3D_CHOOSE);
			show_channel_data(&data);
			break;
	default:

		return -EFAULT;
	}
	return ret;
}