#include "hb_isp_internal.h"
#include "hb_tool_server.h"
#include "tuning_tool.h"
#include "calib_info.h"
#include "hbn_metadata_api.h"

#ifdef ENABLE_HBPLAYER
#define CALIBRATION_STATIC_WB 0x00000014

typedef struct metadata_info_s {
	uint32_t meta_size;
	uint64_t timestamps;
	uint32_t frame_id;
	uint32_t ae_exposure;
	uint32_t ldr_gain_log2;
	uint32_t m1;
	uint32_t exposure_time;
	uint32_t again;
	uint32_t dgain;
	uint32_t ispgain;
	uint32_t awb_red_gain;
	uint32_t awb_blue_gain;
	uint32_t temperature_detected;
	uint32_t strength_target;
	uint32_t dark_enh;
	uint32_t digital_gain;
	uint32_t contrast;
	uint32_t gamma_gain;
	uint32_t gamma_offset;
} metadata_info_t;

#define BIT(n) \
	(1UL << (n))

static unsigned long BITFIELD(const size_t x)
{
	return (x >= sizeof(unsigned long) * 8) ? (unsigned long)-1 : (BIT(x)) - 1;
}

#define BF_GET(y, start, len) \
	    (((y) >> (start)) & BITFIELD(len))

#define BF_PREP(x, start, len) \
	    (((x)&BITFIELD(len)) << (start))

uint16_t g_a_wb[4] = { 256, 256, 256, 256 };
uint16_t g_a_rg[15] = { 164, 179, 206, 232, 256, 286, 312, 339, 366, 393, 419, 446, 473, 499, 545 };
uint16_t g_a_bg[15] = { 124, 144, 161, 177, 194, 210, 227, 244, 256, 277, 294, 310, 327, 343, 374 };
uint16_t g_a_mesh[15 * 15] = {
	0,   0,	  0,  0, 0, 0, 0, 0, 1, 6,  12,	 21,  37,  60,	131, 0,	  0,  0, 0, 0, 0, 0, 1, 20, 130, 180, 230, 256,
	256, 256, 0,  0, 0, 0, 0, 0, 1, 20, 141, 256, 256, 256, 256, 191, 90, 0, 0, 0, 0, 0, 1, 18, 128, 256, 256, 163,
	101, 56,  28, 6, 0, 0, 0, 0, 1, 20, 126, 256, 256, 92,	17,  7,	  2,  1, 0, 0, 0, 0, 2, 15, 256, 256, 256, 116,
	12,  0,	  0,  0, 0, 0, 0, 0, 2, 22, 108, 256, 256, 132, 16,  1,	  0,  0, 0, 0, 0, 0, 2, 28, 137, 256, 256, 148,
	20,  1,	  0,  0, 0, 0, 0, 0, 1, 9,  107, 256, 256, 215, 47,  3,	  0,  0, 0, 0, 0, 0, 0, 2,  34,	 256, 256, 206,
	34,  2,	  0,  0, 0, 0, 0, 0, 0, 0,  4,	 54,  256, 198, 48,  3,	  0,  0, 0, 0, 0, 0, 0, 0,  0,	 8,   82,  256,
	96,  6,	  0,  0, 0, 0, 0, 0, 0, 0,  0,	 0,   17,  256, 256, 40,  0,  0, 0, 0, 0, 0, 0, 0,  0,	 0,   0,   63,
	256, 238, 14, 0, 0, 0, 0, 0, 0, 0,  0,	 0,   0,   0,	178, 256, 15, 0, 0, 0, 0, 0, 0, 0,  0,	 0,   0,   0,
	0
};
uint16_t g_warming_ls[3] = { 256, 256, 256};
uint16_t g_warming_cct[4] = { 7500, 6000, 4700, 2800};

static int32_t send_isp_calib_to_pc(tool_event_t *ev, uint8_t pipe, uint32_t id)
{
	int32_t ret = -1;
	uint32_t cmd_data = id;
	uint32_t width = 0;
	uint32_t rows = 0;
	uint32_t cols = 0;
	struct calibration_check_s *calib_info = NULL;
	cmd_header_new_t info = {0};
	static uint32_t data[4096 * 8];

	calib_info = get_calib_info(cmd_data);
	if (calib_info != NULL) {
		ret = hb_isp_get_command_param(pipe, 3, 29, &cmd_data);
		if (ret == 0) {
			width = ((cmd_data >> 30) & 0x3) + 1;
			rows = (cmd_data >> 15) & 0x7fff;
			cols = (cmd_data >> 0) & 0x7fff;
			if (width * cols * width != 0) {
				ret = hb_isp_get_calibration_param(pipe, calib_info->name, width, rows * cols, (void*)data);
			} else {
				ret = -1;
			}
		}
	}
	if (ret == 0) {
		info.type = ISP_INFO_DATA;
		info.len = rows * cols * width;
		info.format = ACT_SOFTWARE_CALIB;
		info.metadata.calib_rw.id = calib_info->id;
		info.metadata.calib_rw.width = width;
		info.metadata.calib_rw.type = 0;
		info.metadata.calib_rw.rows = rows;
		info.metadata.calib_rw.cols = cols;
		ret = hb_tool_used_define_pic(ev, &info, &data, info.len);
	}

	return ret;
}

void send_isp_calibration_info(tool_event_t *ev, uint8_t pipe)
{
	if (pipe >= 16) {
		tuning_log("pipe %d is max than 16\n", pipe);
		return;
	}

	if (ev == NULL) {
		tuning_log("tool_event is NULL");
		return;
	}

	// 0x00, "CALIBRATION_LIGHT_SRC"
	send_isp_calib_to_pc(ev, pipe, 0x00);

	// {0x08, "CALIBRATION_CT_RG_POS_CALC", 2, 1, 0, },
	send_isp_calib_to_pc(ev, pipe, 0x08);

	// {0x09, "CALIBRATION_CT_BG_POS_CALC", 2, 1, 0, },
	send_isp_calib_to_pc(ev, pipe, 0x09);

	// {0x7b, "CALIBRATION_AE_CONTROL", 4, 1, 9, },
	send_isp_calib_to_pc(ev, pipe, 0x7b);

	// {0xcb, "CALIBRATION_AE_CONTROL_UPDATE", 4, 1, 22, },
	send_isp_calib_to_pc(ev, pipe, 0xcb);
}

extern int32_t hb_isp_get_calibration_param(uint32_t pipeline_id, const char *name, uint32_t param_type,
					    uint32_t param_size, void *ptr);

void get_warming_calibration(uint8_t pipe, int32_t awb_warming[3])
{
	int32_t ret;
	uint16_t awb_warming_cct[4] = {0};
	uint16_t awb_warming_ls_a[3] = {0};
	uint16_t awb_warming_ls_d50[3] = {0};
	uint16_t awb_warming_ls_d75[3] = {0};
	uint32_t temperature = 0;
	int32_t awb_warming_A[3] = {0};
	int32_t awb_warming_D75[3] = {0};
	int32_t awb_warming_D50[3] = {0};

	ret = hb_isp_get_calibration_param(pipe, "CALIBRATION_AWB_WARMING_LS_A", 2, 3, awb_warming_ls_a);
	if (ret != 0) {
		memcpy(awb_warming_ls_a, g_warming_ls, sizeof(g_warming_ls));
	} else {
		// tuning_log("A:%d %d %d", awb_warming_ls_a[0],
		// 		awb_warming_ls_a[1], awb_warming_ls_a[2]);
	}

	ret = hb_isp_get_calibration_param(pipe, "CALIBRATION_AWB_WARMING_LS_D50", 2, 3, awb_warming_ls_d50);
	if (ret != 0) {
		memcpy(awb_warming_ls_d50, g_warming_ls, sizeof(g_warming_ls));
	} else {
		// tuning_log("D50:%d %d %d", awb_warming_ls_d50[0],
		// 		awb_warming_ls_d50[1], awb_warming_ls_d50[2]);
	}

	ret = hb_isp_get_calibration_param(pipe, "CALIBRATION_AWB_WARMING_LS_D75", 2, 3, awb_warming_ls_d75);
	if (ret != 0) {
		memcpy(awb_warming_ls_d75, g_warming_ls, sizeof(g_warming_ls));
	} else {
		// tuning_log("D75:%d %d %d", awb_warming_ls_d75[0],
		// 		awb_warming_ls_d75[1], awb_warming_ls_d75[2]);
	}

	ret = hb_isp_get_calibration_param(pipe, "CALIBRATION_AWB_WARMING_CCT", 2, 4, awb_warming_cct);
	if (ret != 0) {
		memcpy(awb_warming_cct, g_warming_cct, sizeof(g_warming_cct));
	} else {
		// tuning_log("warming_cct:%d %d %d", awb_warming_cct[0],
		// 		awb_warming_cct[1], awb_warming_cct[2]);
	}

	ret = hb_isp_get_command_param(pipe, 3, 73, &temperature);
	if (ret != 0) {
		temperature = 5000;
	}
	//================================================caculate==========================================
	awb_warming_D50[0] = awb_warming_ls_d50[0] << 8;
	awb_warming_D50[1] = awb_warming_ls_d50[1] << 8;
	awb_warming_D50[2] = awb_warming_ls_d50[2] << 8;
	awb_warming_D75[0] = awb_warming_ls_d75[0] << 8;
	awb_warming_D75[1] = awb_warming_ls_d75[1] << 8;
	awb_warming_D75[2] = awb_warming_ls_d75[2] << 8;
	awb_warming_A[0] = awb_warming_ls_a[0] << 8;
	awb_warming_A[1] = awb_warming_ls_a[1] << 8;
	awb_warming_A[2] = awb_warming_ls_a[2] << 8;

	int32_t m = 0;
	if (temperature >= awb_warming_cct[0]) {
		awb_warming[0] = awb_warming_D75[0] >> 8;
		awb_warming[1] = awb_warming_D75[1] >> 8;
		awb_warming[2] = awb_warming_D75[2] >> 8;
	} else if ((temperature < awb_warming_cct[0]) && (temperature > awb_warming_cct[1])) {
		// High temp

		// RED
		m = (awb_warming_D50[0] - awb_warming_D75[0]) /
		    ((awb_warming_cct[1] - awb_warming_cct[0]) ?: 1);
		if (m == 0) {
			awb_warming[0] = awb_warming_D50[0] >> 8;
		} else {
			awb_warming[0] =
				(m * (temperature - awb_warming_cct[0]) + awb_warming_D75[0]) >> 8;
		}
		// GREEN
		m = (awb_warming_D50[1] - awb_warming_D75[1]) /
		    ((awb_warming_cct[1] - awb_warming_cct[0]) ?: 1);
		if (m == 0) {
			awb_warming[1] = awb_warming_D50[1] >> 8;
		} else {
			awb_warming[1] =
				(m * (temperature - awb_warming_cct[0]) + awb_warming_D75[1]) >> 8;
		}
		// BLUE
		m = (awb_warming_D50[2] - awb_warming_D75[2]) /
		    ((awb_warming_cct[1] - awb_warming_cct[0]) ?: 1);
		if (m == 0) {
			awb_warming[2] = awb_warming_D50[2] >> 8;
		} else {
			awb_warming[2] =
				(m * (temperature - awb_warming_cct[0]) + awb_warming_D75[2]) >> 8;
		}
	} else if ((temperature <= awb_warming_cct[1]) && (temperature >= awb_warming_cct[2])) {
		awb_warming[0] = awb_warming_D50[0] >> 8;
		awb_warming[1] = awb_warming_D50[1] >> 8;
		awb_warming[2] = awb_warming_D50[2] >> 8;
	} else if ((temperature < awb_warming_cct[2]) && (temperature > awb_warming_cct[3])) {
		// Low temp

		// RED
		m = (awb_warming_A[0] - awb_warming_D50[0]) /
		    ((awb_warming_cct[3] - awb_warming_cct[2]) ?: 1);
		if (m == 0) {
			awb_warming[0] = awb_warming_D50[0] >> 8;
		} else {
			awb_warming[0] =
				(m * (temperature - awb_warming_cct[3]) + awb_warming_A[0]) >> 8;
		}
		// GREEN
		m = (awb_warming_A[1] - awb_warming_D50[1]) /
		    ((awb_warming_cct[3] - awb_warming_cct[2]) ?: 1);
		if (m == 0) {
			awb_warming[1] = awb_warming_D50[1] >> 8;
		} else {
			awb_warming[1] =
				(m * (temperature - awb_warming_cct[3]) + awb_warming_A[1]) >> 8;
		}
		// BLUE
		m = (awb_warming_A[2] - awb_warming_D50[2]) /
		    ((awb_warming_cct[3] - awb_warming_cct[2]) ?: 1);
		if (m == 0) {
			awb_warming[2] = awb_warming_D50[2] >> 8;
		} else {
			awb_warming[2] =
				(m * (temperature - awb_warming_cct[3]) + awb_warming_A[2]) >> 8;
		}
	} else if (temperature <= awb_warming_cct[3]) {
		awb_warming[0] = awb_warming_A[0] >> 8;
		awb_warming[1] = awb_warming_A[1] >> 8;
		awb_warming[2] = awb_warming_A[2] >> 8;
	} else {
		// Mid temp
		awb_warming[0] = awb_warming_D50[0] >> 8;
		awb_warming[1] = awb_warming_D50[1] >> 8;
		awb_warming[2] = awb_warming_D50[2] >> 8;
	}

	if ((awb_warming[1] == 0) || (awb_warming[0] == 0) ||
	    (awb_warming[2] == 0)) {
		awb_warming[0] = 256;
		awb_warming[1] = 256;
		awb_warming[2] = 256;
	}
	// tuning_log("warming_final:%d %d %d", awb_warming[0], awb_warming[1], awb_warming[2]);
}

int32_t send_awb_stats_info(tool_event_t *ev, uint8_t pipe)
{
	int32_t ret = 0;
	int32_t ret1 = 0;
	uint32_t i = 0;
	uint32_t *p = NULL;
	awb_stats_info awb_s = { 0 };
	cmd_header_new_t info = { 0 };
	uint32_t rgain;
	uint32_t bgain;
	uint32_t rg_coeff = 256; //real_rgain/static_wb
	uint32_t bg_coeff = 256; //real_bgain/static_wb
	static uint32_t awb_count[16] = {0};
	int32_t awb_warming[3];

	if (pipe >= 16) {
		tuning_log("pipe %d is max than 16\n", pipe);
		return -1;
	}

	if (ev == NULL) {
		tuning_log("tool_event is NULL");
		return -1;
	}

	awb_count[pipe]++;
	if ((awb_count[pipe] % 30) != 0) {
		return 0;
	}

	isp_statistics_t awb_info;
	ret = hb_isp_get_awb_statistics(pipe, &awb_info, 100);
	if (ret == 0) {
		ret1 = hb_isp_get_calibration_param(pipe, "CALIBRATION_RG_POS", 2, 15, awb_s.pos.awb_rg_pos);
		if (ret1 != 0) {
			memcpy(awb_s.pos.awb_rg_pos, g_a_rg, sizeof(awb_s.pos.awb_rg_pos));
		}
		ret1 = hb_isp_get_calibration_param(pipe, "CALIBRATION_BG_POS", 2, 15, awb_s.pos.awb_bg_pos);
		if (ret1 != 0) {
			memcpy(awb_s.pos.awb_bg_pos, g_a_bg, sizeof(awb_s.pos.awb_bg_pos));
		}
		ret1 = hb_isp_get_calibration_param(pipe, "CALIBRATION_MESH_RGBG_WEIGHT", 2, 15 * 15,
						    awb_s.weight.mesh_rgbg_weight);
		if (ret1 != 0) {
			memcpy(awb_s.weight.mesh_rgbg_weight, g_a_mesh, sizeof(awb_s.weight.mesh_rgbg_weight));
		}
		ret1 = hb_isp_get_calibration_param(pipe, "CALIBRATION_STATIC_WB", 2, 4, awb_s.wb_info);
		if (ret1 != 0) {
			memcpy(awb_s.wb_info, g_a_wb, sizeof(awb_s.wb_info));
		}
		get_warming_calibration(pipe, awb_warming);
		ret1 = hb_isp_get_command_param(pipe, 3, 128, &rgain);
		if (ret1 != 0) {
			awb_s.avg_rg = 256;
		} else {
			rg_coeff = rgain * 256 / awb_s.wb_info[0];
			rg_coeff = rg_coeff * awb_warming[1] / awb_warming[0];
			awb_s.avg_rg = 65535 / rg_coeff;
		}
		ret1 = hb_isp_get_command_param(pipe, 3, 129, &bgain);
		if (ret1 != 0) {
			awb_s.avg_bg = 256;
		} else {
			bg_coeff = bgain * 256 / awb_s.wb_info[3];
			bg_coeff = bg_coeff * awb_warming[1] / awb_warming[2];
			awb_s.avg_bg = 65535 / bg_coeff;
		}
	} else {
		tuning_log("ret = %d", ret);
		return ret;
	}

	if (ret == 0) {
		p = awb_info.data;
		for (i = 0; i < (225 > ((awb_info.len - 16) / 8) ? ((awb_info.len - 16) / 8) : 225); i++) {
			uint32_t data = p[i * 2];
			uint16_t irg = BF_GET(data, 0, 16);
			uint16_t ibg = BF_GET(data, 16, 16);

			irg = (irg * (rg_coeff)) >> 8;
			ibg = (ibg * (bg_coeff)) >> 8;

			irg = (irg == 0) ? 1 : irg;
			ibg = (ibg == 0) ? 1 : ibg;

			awb_s.stats[i].rg = 65535 / irg;
			awb_s.stats[i].bg = 65535 / ibg;
			awb_s.stats[i].sum = p[i * 2 + 1];
		}
		awb_s.zone.horiz = 15;
		awb_s.zone.vert = 15;
	}
	hb_isp_release_awb_statistics(pipe, &awb_info);

	info.type = STATS_AWB_DATA;
	info.len = sizeof(awb_s);
	ret = hb_tool_used_define_pic(ev, &info, &awb_s, info.len);
	return ret;
}

static uint32_t histogram_decode_bin(const uint16_t bin)
{
	const size_t shift = BF_GET(bin, 12, 4);
	const uint32_t data = BF_GET(bin, 0, 12);

	return shift ? (data | 0x1000) << (shift - 1) : data;
}

int32_t send_ae_stats_info(tool_event_t *ev, uint8_t pipe)
{
	int ret = 0;
	uint32_t i = 0;
	uint32_t *p = NULL;
	cmd_header_new_t info = { 0 };
	ae_1024bin_stats_info ae_s = { 0 };
	static uint32_t ae_count[16] = {0};

	if (pipe >= 16) {
		tuning_log("pipe %d is max than 16\n", pipe);
		return -1;
	}

	if (ev == NULL) {
		tuning_log("tool_event is NULL");
		return -1;
	}

	ae_count[pipe]++;
	if ((ae_count[pipe] % 30) != 0) {
		return 0;
	}

	isp_statistics_t ae_info;

	ret = hb_isp_get_ae_statistics(pipe, &ae_info, 100);
	if ((ret == 0) && (ae_info.len > 1024 * 2)) {
		p = ae_info.data;
		for (i = 0; i < 1023; i += 2) {
			uint32_t data = p[i >> 1];
			ae_s.stats[i] = histogram_decode_bin(BF_GET(data, 0, 16));
			ae_s.stats[i + 1] = histogram_decode_bin(BF_GET(data, 16, 16));
		}
	} else {
		tuning_log("ret = %d", ret);
		return ret;
	}
	hb_isp_release_ae_statistics(pipe, &ae_info);

	info.type = STATS_AEfull_DATA;
	info.len = sizeof(ae_s);
	ret = hb_tool_used_define_pic(ev, &info, &ae_s, info.len);

	send_isp_calibration_info(ev, pipe);
	return ret;
}

void send_meta_info(tool_event_t *ev, uint8_t pipe, void *metadata, uint64_t timestamps, uint32_t frame_id)
{
	int32_t ret = 0;
	struct isp_item_ae_param_s ae_param;
	struct isp_item_awb_param_s awb_param;
	struct isp_item_iridix_param_s iridix_param;
	struct isp_item_gamma_param_s gamma_param;
	struct isp_item_sensor_param_s sensor_param;
	cmd_header_new_t info = { 0 };
	static metadata_info_t metadata_s[16][50] = {0};
	static uint32_t id[16] = {0};

	if (pipe >= 16) {
		tuning_log("pipe %d is max than 16\n", pipe);
		return;
	}

	if (metadata == NULL) {
		return;
	}

	metadata_s[pipe][id[pipe]].meta_size = sizeof(metadata_info_t);
	metadata_s[pipe][id[pipe]].timestamps = timestamps;
	metadata_s[pipe][id[pipe]].frame_id = frame_id;

	ret = hbn_isp_get_algo_ae_param(metadata, &ae_param);
	if (ret == 0) {
		metadata_s[pipe][id[pipe]].ae_exposure = ae_param.ae_exposure;
		metadata_s[pipe][id[pipe]].ldr_gain_log2 = ae_param.ldr_gain_log2;
		metadata_s[pipe][id[pipe]].m1 = ae_param.m1;
	}

	ret = hbn_isp_get_algo_awb_param(metadata, &awb_param);
	if (ret == 0) {
		metadata_s[pipe][id[pipe]].awb_red_gain = awb_param.awb_red_gain;
		metadata_s[pipe][id[pipe]].awb_blue_gain = awb_param.awb_blue_gain;
		metadata_s[pipe][id[pipe]].temperature_detected = awb_param.temperature_detected;
	}
	ret = hbn_isp_get_algo_iridix_param(metadata, &iridix_param);
	if (ret == 0) {
		metadata_s[pipe][id[pipe]].strength_target = iridix_param.strength_target;
		metadata_s[pipe][id[pipe]].dark_enh = iridix_param.dark_enh;
		metadata_s[pipe][id[pipe]].digital_gain = iridix_param.digital_gain;
		metadata_s[pipe][id[pipe]].contrast = iridix_param.contrast;
	}
	ret = hbn_isp_get_algo_gamma_param(metadata, &gamma_param);
	if (ret == 0) {
		metadata_s[pipe][id[pipe]].gamma_gain = gamma_param.gamma_gain;
		metadata_s[pipe][id[pipe]].gamma_offset = gamma_param.gamma_offset;
	}
	ret = hbn_isp_get_sensor_param(metadata, &sensor_param);
	if (ret == 0) {
		metadata_s[pipe][id[pipe]].exposure_time = sensor_param.ae_exposure;
		metadata_s[pipe][id[pipe]].again = sensor_param.again;
		metadata_s[pipe][id[pipe]].dgain = sensor_param.dgain;
		metadata_s[pipe][id[pipe]].ispgain = sensor_param.ispgain;
	}

	id[pipe]++;
	if (id[pipe] >= 30) {
		info.type = METADATA_INFO;
		info.len = sizeof(struct metadata_info_s) * 30u;
		ret = hb_tool_used_define_pic(ev, &info, &metadata_s[pipe][0u], info.len);
		id[pipe] = 0;
	}
}

#endif
