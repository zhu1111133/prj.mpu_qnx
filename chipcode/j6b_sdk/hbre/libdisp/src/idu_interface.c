/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
* @file hbn_display.c
*
* @NO{S12E02C04U}
* @ASIL{B}
*/
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <hb_mem_mgr.h>
#include <hbn_error.h>
#include <hbn_vpf_interface.h>
#include <hbn_idu_vnode.h>
#include "hbn_idu_cfg.h"
#include "hbn_vpf_interface.h"
#ifdef HOBOT_MCU_CAMSYS
#include "camsys_common.h"
#else
#include "log_utils.h"
#endif
#include "idu_interface.h"

#define MAX_BACKLIGHT_LEVEL (10u)
#define MAX_YUV_SIZE (3840U * 2160U * 32U)
#define MAX_FRAME_WH (3840U * 2160U)
#define MAX_6BIT_WIDTH_SIZE (63u)
#define MAX_8BIT_WIDTH_SIZE (255u)
#define MAX_OFF_BRIGHT_VAL (0x7fu)
#define MIN_OFF_BRIGHT_VAL (0xffffff80u)
#define MAX_OV_MODE (3u)
#define MAX_TIMING_PAR (0xfffu)
#define TIMING_HBP_DEFAULT (1000u)
#define TIMING_HFP_DEFAULT (1000u)
#define TIMING_HS_DEFAULT (5u)
#define TIMING_VBP_DEFAULT (36u)
#define TIMING_VFP_DEFAULT (4u)
#define TIMING_VS_DEFAULT (5u)
#define MAX_CONTRAST_VALUE (63u)
#define MAX_THETA_ABS (180u)

#define MAX_DISP_CAPTURE_FRAME 6U
#define MAX_DISP_SOURCE_FRAME 6U
#define MAX_DISP_CAPTURE_FULL 0x3fu
#define IDU_PIPELINE_MAGIC_NUM 0x5a5a00

typedef struct disp_handle_s {
	int32_t		   idu_id;
	hbn_vflow_handle_t idu_vflow_fd;
	hbn_vflow_handle_t idu_vnode_fd; //disp vnode handle
	disp_cfg_t	   disp_cfg;
	pthread_mutex_t	   mutex;
	struct hbn_vnode_image_s capture_imgs[MAX_DISP_CAPTURE_FRAME];
	uint32_t cap_index;
	uint32_t src_index[IDU_ICHN_NUM];
} display_handle_t;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static struct disp_handle_s *disp_handle[MAX_DISP_NUM] = { NULL };
#else
static struct disp_handle_s *disp_handle[MAX_DISP_NUM] = { NULL, NULL };
#endif
static int32_t hbmem_format_for_layer_check(uint32_t format, uint32_t layer);
/* Unit interface */

static void hb_disp_init_error_handle(char **cfg, cJSON **json_root)
{
	if (cfg != NULL && *cfg != NULL) {
#ifndef HOBOT_MCU_CAMSYS
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(*cfg);
		*cfg = NULL;
#endif
	}
	if (json_root != NULL && *json_root != NULL) {
		cJSON_Delete(*json_root);
		*json_root = NULL;
	}
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Initialize display device global struct
 *
 * @param [in] disp_id display device id
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static int32_t init_dev(uint32_t disp_id)
{
	struct disp_timing_s *timing;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	disp_handle[disp_id] = malloc(sizeof(struct disp_handle_s));
	if (disp_handle[disp_id] == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to malloc disp_handle\n", disp_id);
		return -HB_DISP_NOT_INIT;
	}
	(void)memset((void *)disp_handle[disp_id], 0,
		     sizeof(struct disp_handle_s));

	timing = &disp_handle[disp_id]->disp_cfg.output_cfg.timing;

	timing->hbp = TIMING_HBP_DEFAULT;
	timing->hfp = TIMING_HFP_DEFAULT;
	timing->hs = TIMING_HS_DEFAULT;
	timing->vbp = TIMING_VBP_DEFAULT;
	timing->vfp = TIMING_VFP_DEFAULT;
	timing->vs = TIMING_VS_DEFAULT;
	timing->vfp_cnt = 0;

	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief De-initialize display device global struct
 *
 * @param [in] disp_id display device id
 *
 * @retval NA
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static void uninit_dev(uint32_t disp_id)
{
	if (disp_handle[disp_id] != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(disp_handle[disp_id]);
		disp_handle[disp_id] = NULL;
	}
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Check display init parameters vailed
 *
 * @param [in] disp_id display device id
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static int32_t hb_disp_init_dev_cfg_checkpar(uint32_t disp_id)
{
	int32_t ret;

	if (disp_id >= MAX_DISP_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Invalid display module id(%d >= %d)\n", disp_id, MAX_DISP_NUM);
		return -HB_DISP_INVALID_DISP_ID;
	}

	if (disp_handle[disp_id] != NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Struct disp_handle already existed\n", disp_id);
		return -HB_DISP_ALREADY_INIT;
	}

	ret = init_dev(disp_id);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to init dev (ret = %d)\n", disp_id, ret);
		return ret;
	}

	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Read json file
 *
 * @param [in] path json file path
 * @param [out] buff json file buffer
 *
 * @retval json file buffer size
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static size_t disp_get_cfg_file(const char *path, char **buff)
{
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	FILE	   *file;
	struct stat statbuf;
	size_t	    ret = 0;

	file = fopen(path, "r");
	if (NULL == file) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Failed to open %s\n", path);
		return 0;
	}

	if (stat(path, &statbuf) != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Failed to get file information\n");
		fclose(file);
		return 0;
	}

	if (0 == statbuf.st_size) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Read file size error\n");
		fclose(file);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	*buff = (char *)malloc((size_t)statbuf.st_size + 1u); /* PRQA S 2707 */
	if (NULL == *buff) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Failed to malloc file buffer\n");
		fclose(file);
		return 0;
	}

	memset((void *)*buff, (int32_t)0, (size_t)statbuf.st_size + 1u);
	ret = fread(*buff, (size_t)statbuf.st_size, (size_t)1, file);
	if (ret != 1U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Failed to read json (ret = %lu)\n", ret);
		fclose(file);
		return 0;
	}
	fclose(file);

	return (size_t)statbuf.st_size;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Read and check json config file
 *
 * @param [in] cfg_file json file
 * @param [out] cfg config buffer
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static int32_t hb_disp_init_dev_cfg_handle_cfgfile_check(const char *cfg_file,
							 char	   **cfg)
{
#ifdef HOBOT_MCU_CAMSYS
	*cfg = cfg_file;
#else
	const char *config_file;
	size_t	    cfg_size;

	if (cfg_file == NULL) {
		config_file = DEFAULT_CFG_PATH;
	} else {
		config_file = cfg_file;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("config file = %s\n", config_file);
	cfg_size = disp_get_cfg_file(config_file, cfg);
	if ((cfg_size == 0u) || (NULL == *cfg)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Failed to open config file %s\n", config_file);
		hb_disp_init_error_handle(cfg, (cJSON **)NULL);
		uninit_dev(0);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		uninit_dev(1);
#endif
		return -HB_DISP_OPEN_CFG_FILE_FAIL;
	}
#endif

	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Read and check json config file
 *
 * @param [in] disp_id display device id
 * @param [in] cfg_file config file
 * @param [out] cfg disp config
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static int32_t hb_disp_init_dev_cfg_handle_cfgfile(
	uint32_t disp_id, const char *cfg_file, disp_cfg_t *cfg)
{
	char  *dispcfg = NULL;
	cJSON *root;
	int    ret = HB_DISP_SUCCESS;

	ret = hb_disp_init_dev_cfg_handle_cfgfile_check(cfg_file, &dispcfg);
	if (ret != HB_DISP_SUCCESS)
		return ret; /* hb_disp_init_dev_cfg_handle_cfgfile_check already output fail message*/

	do {
		root = cJSON_Parse(dispcfg);
		if (NULL == root) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("[idu%d] Failed to get json root.\n", disp_id);
			ret = -HB_DISP_OPEN_CFG_FILE_FAIL;
			break;
		}
		cfg->disp_id = disp_id;
		ret = disp_parser_configfile_id(root, disp_id, cfg);
		if (ret != HB_DISP_SUCCESS) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("[idu%d] Failed to parse configuration file:%s [ret=%d]\n", disp_id, cfg_file, ret);
			ret = -HB_DISP_PARSER_CFG_FILE_FAIL;
			break;
		}
	} while (0);

	if (ret != HB_DISP_SUCCESS) {
		uninit_dev(disp_id);
	}

	hb_disp_init_error_handle(&dispcfg, &root);

	return ret;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Set pixel clock rate
 *
 * @param [in] clk_rate pixel clock rate
 * @param [in] disp_id display device id
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t hb_disp_set_pixel_clk(uint64_t clk_rate, uint32_t disp_id)
{
	int32_t	 ret = 0;
	disp_timing_t *timing;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };

	if (disp_handle[disp_id] == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Struct disp_handle not init\n", disp_id);
		return -HB_DISP_NOT_INIT;
	}
	timing = &disp_handle[disp_id]->disp_cfg.output_cfg.timing;
	disp_attr_ex.timing_cfg.hbp = timing->hbp;
	disp_attr_ex.timing_cfg.hfp = timing->hfp;
	disp_attr_ex.timing_cfg.hs = timing->hs;
	disp_attr_ex.timing_cfg.vbp = timing->vbp;
	disp_attr_ex.timing_cfg.vfp = timing->vfp;
	disp_attr_ex.timing_cfg.vs = timing->vs;
	disp_attr_ex.timing_cfg.pix_rate = (uint32_t)clk_rate;
	disp_attr_ex.type = DISP_DYNAMIC_TIMING;
	ret = hbn_vnode_set_attr_ex(disp_handle[disp_id]->idu_vnode_fd,
				    &disp_attr_ex);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to set pixel clk = %lld (ret = %d)\n", disp_id, clk_rate, ret);
		return -HB_DISP_SET_TIMING_FAIL;
	}

	return ret;
}

static int32_t hb_disp_init_channel_cfg_id(uint32_t idu_id)
{
	channel_base_cfg_t *chnl_cfg;
	hbn_vflow_handle_t  idu_vnode_fd;
	int32_t		    ret, i;

	if (idu_id >= MAX_DISP_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Invalid display module id(%d >= %d)\n", idu_id, MAX_DISP_NUM);
		return -HB_DISP_INVALID_DISP_ID;
	}

	idu_vnode_fd = disp_handle[idu_id]->idu_vnode_fd;

	for (i = 0; i < (int32_t)IDU_ICHN_NUM; i++) {
		chnl_cfg = &disp_handle[idu_id]->disp_cfg.channel_base_cfg[i];
		ret = (hobot_status)hbn_vnode_set_ichn_attr(idu_vnode_fd, (uint32_t)i, chnl_cfg);
		if (HBN_STATUS_SUCESS != ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("[idu%d] Failed to set channel%d attribute(ret = %d)\n", idu_id, i, ret);
			return -HB_DISP_INIT_LAYER_CFG_FAIL;
		}
	}

	return HB_DISP_SUCCESS;
}

#define DISP_PIX_CLK_DEFAULT ((uint64_t)153600000)
#define DISP_IPI_CLK_DEFAULT ((uint64_t)153600000)

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Initialize display timing config
 *
 * @param [in] disp_id display device id
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
__attribute__((unused)) static int32_t hb_disp_init_timing_cfg(uint32_t disp_id)
{
	uint64_t pixel_clk = DISP_PIX_CLK_DEFAULT;

	if (hb_disp_set_pixel_clk(pixel_clk, disp_id) != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] hb_disp_set_pixel_clk error\n", disp_id);
		return -HB_DISP_SET_PIX_CLK_FAIL;
	}

	if (hb_disp_set_timing_id(
		    &disp_handle[disp_id]->disp_cfg.output_cfg.timing,
		    disp_id) != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] hb_disp_set_timing error!\n", disp_id);
		return -HB_DISP_SET_TIMING_FAIL;
	}

	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Check display timeing parameters
 *
 * @param [in] user_timing timing parameters struct
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t hb_disp_check_timing_par(struct disp_timing_s *user_timing)
{
	if (user_timing->hbp > MAX_TIMING_PAR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Invalid hbp (%d > %d).\n", user_timing->hbp, MAX_TIMING_PAR);
		return -HB_DISP_FAILED;
	}
	if (user_timing->hfp > MAX_TIMING_PAR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Invalid hfp (%d > %d).\n", user_timing->hfp, MAX_TIMING_PAR);
		return -HB_DISP_FAILED;
	}
	if (user_timing->hs > MAX_TIMING_PAR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Invalid hs (%d > %d).\n", user_timing->hs, MAX_TIMING_PAR);
		return -HB_DISP_FAILED;
	}
	if (user_timing->vbp > MAX_TIMING_PAR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Invalid vbp (%d > %d).\n", user_timing->vbp, MAX_TIMING_PAR);
		return -HB_DISP_FAILED;
	}
	if (user_timing->vfp > MAX_TIMING_PAR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Invalid vfp (%d > %d).\n", user_timing->vfp, MAX_TIMING_PAR);
		return -HB_DISP_FAILED;
	}
	if (user_timing->vs > MAX_TIMING_PAR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Invalid vs (%d > %d).\n", user_timing->vs, MAX_TIMING_PAR);
		return -HB_DISP_FAILED;
	}

	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Calculate one frame time
 *
 * @param [in] disp_id display device id
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static int32_t calculate_one_frame_time(uint32_t disp_id)
{
	uint64_t	      pixel_num;
	uint32_t	      one_frame_time;
	struct output_cfg_s  *output_cfg;
	struct disp_timing_s *timing;
	double		      pixel_clk = 0.;

	if (disp_id >= (sizeof(disp_handle) / sizeof(disp_handle[0]))) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Invalid display module id(%d >= %d)\n", disp_id, MAX_DISP_NUM);
		return -HB_DISP_INVALID_DISP_ID;
	}
	if (disp_handle[disp_id] == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Struct disp_handle not init.\n", disp_id);
		return -HB_DISP_NOT_INIT;
	}
	output_cfg = &disp_handle[disp_id]->disp_cfg.output_cfg;
	timing = &output_cfg->timing;
	pixel_clk = (double)timing->pix_rate * 1000.;
	pixel_num = ((uint64_t)timing->hbp + (uint64_t)timing->hfp + (uint64_t)timing->hs +
		     (uint64_t)output_cfg->width) *
		    ((uint64_t)timing->vbp + (uint64_t)timing->vfp + (uint64_t)timing->vs +
		     (uint64_t)output_cfg->height);
	one_frame_time = (uint32_t)((uint64_t)pixel_clk / pixel_num);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("[idu%d] fps = %d.\n", disp_id, one_frame_time);

	return HB_DISP_SUCCESS;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t hb_disp_check_output_ppcon1_enable(output_cfg_t *cfg)
{
	ppcon1_cfg_t *ppcon1 = &cfg->ppcon1;

	if (ppcon1->dithering_en > 1U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon1 dithering_en error (%d > 1)\n", ppcon1->dithering_en);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if (ppcon1->gamma_en > 1U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon1 gamma_en error (%d > 1)\n", ppcon1->gamma_en);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if (ppcon1->hue_en > 1U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon1 hue_en error (%d > 1)\n", ppcon1->hue_en);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if (ppcon1->sat_en > 1U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon1 sat_en error (%d > 1)\n", ppcon1->sat_en);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if (ppcon1->con_en > 1U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon1 con_en error (%d > 1)\n", ppcon1->con_en);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if (ppcon1->bright_en > 1U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon1 bright_en error (%d > 1)\n", ppcon1->bright_en);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Check output parameter config
 *
 * @param [in] cfg output config struct
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static int32_t hb_disp_check_output_ppcon1_par(output_cfg_t *cfg)
{

	if (hb_disp_check_output_ppcon1_enable(cfg)) {
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	if (cfg->ppcon1.dithering_flag > 1U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon1 dithering_flag error (%d > 1)\n", cfg->ppcon1.dithering_flag);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if (cfg->ppcon1.theta_sign > 1U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon1 theta_sign error (%d > 1)\n", cfg->ppcon1.theta_sign);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if (cfg->ppcon1.contrast > (uint32_t)MAX_CONTRAST_VALUE) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon1 contrast error (%d > %d)\n", cfg->ppcon1.contrast, MAX_CONTRAST_VALUE);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Check output parameter config
 *
 * @param [in] cfg output config struct
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t hb_disp_check_output_ppcon2_par(output_cfg_t *cfg)
{
	if (cfg->ppcon2.theta_abs > MAX_THETA_ABS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon2 theta abs error (%d > %d)\n", cfg->ppcon2.theta_abs, MAX_THETA_ABS);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if (cfg->ppcon2.saturation > MAX_8BIT_WIDTH_SIZE) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon2 saturation error (%d > %d)\n", cfg->ppcon2.saturation, MAX_8BIT_WIDTH_SIZE);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if (cfg->ppcon2.off_contrast > MAX_8BIT_WIDTH_SIZE) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon2 off_contrast error (%d > %d)\n", cfg->ppcon2.off_contrast, MAX_8BIT_WIDTH_SIZE);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if (cfg->ppcon2.off_bright > MAX_OFF_BRIGHT_VAL &&
	    cfg->ppcon2.off_bright < MIN_OFF_BRIGHT_VAL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config ppcon2 off_bright error (%d > %d && %d < %d)\n", cfg->ppcon2.off_bright,
						 MAX_8BIT_WIDTH_SIZE, cfg->ppcon2.off_bright, MIN_OFF_BRIGHT_VAL);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Check output parameter config
 *
 * @param [in] cfg output config struct
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static int32_t hb_disp_check_output_par(output_cfg_t *cfg)
{
#ifdef CONFIG_HOBOT_CHIP_J5
	if (cfg->out_sel != OCHN_MIPI_CSI_DEV) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Error output mode, exit.\n");
		return -HB_DISP_FAILED;
	}
#elif CONFIG_HOBOT_CHIP_J6X
	if (cfg->out_sel >= (uint32_t)OCHN_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config output select error (%d > %d)\n", cfg->out_sel, OCHN_NUM);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
#endif

	if (cfg->width > MAX_OUTPUT_WIDTH || cfg->height > MAX_OUTPUT_HEIGHT) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Config panel width/height out of limit (%dx%x > %dx%d)\n",
			 cfg->width, cfg->height, MAX_OUTPUT_WIDTH, MAX_OUTPUT_HEIGHT);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	if (hb_disp_check_output_ppcon1_par(cfg) != HB_DISP_SUCCESS)
		return -HB_DISP_INVALID_PAR_RANGE;

	if (hb_disp_check_output_ppcon2_par(cfg) != HB_DISP_SUCCESS)
		return -HB_DISP_INVALID_PAR_RANGE;

	if (hb_disp_check_timing_par(&cfg->timing) != HB_DISP_SUCCESS)
		return -HB_DISP_INVALID_PAR_RANGE;

	return HB_DISP_SUCCESS;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t hb_disp_check_upscaling_range(const upscaling_cfg_t *cfg)
{
	if (cfg->src_height > MAX_INPUT_HEIGHT ||  cfg->src_width > MAX_INPUT_WIDTH ) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Upscale src width/height out of limit (%dx%d > %dx%d)\n", cfg->src_width, cfg->src_height, MAX_INPUT_WIDTH, MAX_INPUT_HEIGHT);
		return -HB_DISP_FAILED;
	}

	if (cfg->tgt_height > MAX_OUTPUT_HEIGHT || cfg->tgt_width > MAX_OUTPUT_WIDTH) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Upscale tgt width/height out of limit (%dx%d > %dx%d)\n", cfg->tgt_width, cfg->tgt_height, MAX_INPUT_WIDTH, MAX_INPUT_HEIGHT);
		return -HB_DISP_FAILED;
	}

	if (cfg->src_height == 0U ||  cfg->src_width == 0U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Upscale src width/height is zero\n");
		return -HB_DISP_FAILED;
	}

	if (cfg->tgt_height == 0U || cfg->tgt_width == 0U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Channel tgt width/height is zero\n");
		return -HB_DISP_FAILED;
	}

	return HB_DISP_SUCCESS;
}

static int32_t hb_disp_check_layer_no(uint32_t no)
{
	if (no >= (uint32_t)IDU_ICHN_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Invalied layer number (%d >= %d)", no, IDU_ICHN_NUM);
		return -HB_DISP_INVALID_CHN_NO;
	}

	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Check output upscale parameter config
 *
 * @param [in] cfg output config struct
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t hb_disp_check_upscaling_par(const upscaling_cfg_t *cfg)
{
	if (hb_disp_check_upscaling_range(cfg))
		return -HB_DISP_INVALID_PAR_RANGE;

	if ((cfg->src_width * cfg->src_height) > MAX_FRAME_WH) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Upscale src video size out of hardware limit (%d > %d)\n", cfg->src_width * cfg->src_height, MAX_FRAME_WH);
		return -HB_DISP_FAILED;
	}

	if ((cfg->tgt_width * cfg->tgt_height) > MAX_FRAME_WH) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Upscale tgt video size out of hardware limit (%d > %d)\n", cfg->tgt_width * cfg->tgt_height, MAX_FRAME_WH);
		return -HB_DISP_FAILED;
	}

	if ((cfg->tgt_width < cfg->src_width) || (cfg->tgt_height < cfg->src_height)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Upscale tgt video size smaller than src size (%dx%d < %dx%d)\n", cfg->tgt_width, cfg->tgt_height,
								cfg->src_width, cfg->src_height);
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((cfg->tgt_width % 2U) || (cfg->src_width % 2U) || (cfg->tgt_height %2U) || (cfg->src_height % 2U)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Upscale parameters is odd (%dx%d -> %dx%d)\n", cfg->tgt_width, cfg->tgt_height,
								cfg->src_width, cfg->src_height);
		return -HB_DISP_FAILED;
	}
	if (hb_disp_check_layer_no(cfg->layer_no))
		return -HB_DISP_INVALID_CHN_NO;

	if (cfg->enable > 1U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d enable value %d error (%d > 1)", cfg->layer_no, cfg->enable, cfg->enable);
		return -HB_DISP_FAILED;
	}

	return HB_DISP_SUCCESS;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t hb_disp_check_channel_base_size(uint32_t chn, channel_base_cfg_t *cfg)
{
	if (cfg->width > MAX_FRAME_WIDTH || cfg->height > MAX_FRAME_HEIGHT) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d frame width/height out of range (%dx%d > %dx%d)\n", chn, cfg->width, cfg->height,
								 MAX_FRAME_WIDTH, MAX_FRAME_HEIGHT);
		return -HB_DISP_FAILED;
	}

	if (cfg->xposition > MAX_OUTPUT_HEIGHT || cfg->yposition > MAX_OUTPUT_HEIGHT) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d display position x/y out of range (%dx%d > %dx%d)\n", chn, cfg->xposition, cfg->yposition,
								 MAX_OUTPUT_HEIGHT, MAX_OUTPUT_HEIGHT);
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((cfg->width % 2U) || (cfg->height % 2U) || (cfg->xposition %2U) || (cfg->yposition % 2U)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Channerl%d base parameters is odd (%dx%d | %d,%d)\n", chn, cfg->width, cfg->height,
								cfg->xposition, cfg->yposition);
		return -HB_DISP_FAILED;
	}

	return HB_DISP_SUCCESS;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t hb_disp_check_channel_crop_size(uint32_t chn, channel_base_cfg_t *cfg)
{
	if (cfg->crop_width > MAX_INPUT_WIDTH || cfg->crop_height > MAX_INPUT_HEIGHT ) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d crop width/height out of range (%dx%d > %dx%d)\n", chn, cfg->crop_width, cfg->crop_height,
								 MAX_INPUT_WIDTH, MAX_INPUT_HEIGHT);
		return -HB_DISP_FAILED;
	}

	if (cfg->crop_width + cfg->crop_x > cfg->width) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d crop region out of input range (crop_w + crop_x > input_w) => (%d > %d)\n",
					chn, cfg->crop_width + cfg->crop_x, cfg->width);
		return -HB_DISP_FAILED;
	}

	if (cfg->crop_height > cfg->height || cfg->crop_width > cfg->width) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d crop size out of frmae size(%dx%d > %dx%d)\n", chn, cfg->crop_width, cfg->crop_height, cfg->width, cfg->height);
		return -HB_DISP_FAILED;
	}

	if (cfg->crop_height + cfg->crop_y > cfg->height) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d crop region out of input range (crop_h + crop_x > input_w) => (%d > %d)\n",
					chn, cfg->crop_height + cfg->crop_y, cfg->height);
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((cfg->crop_width % 2U) || (cfg->crop_height % 2U) ||
	    (cfg->crop_x %2U) || (cfg->crop_y % 2U)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Channerl%d crop parameters is odd (%dx%d | %d,%d)\n", chn, cfg->crop_width, cfg->crop_height,
								cfg->crop_x, cfg->crop_y);
		return -HB_DISP_FAILED;
	}

	return HB_DISP_SUCCESS;
}

static int32_t hb_disp_check_channel_alpha(uint32_t chn, channel_base_cfg_t *cfg)
{
	if (cfg->alpha > MAX_8BIT_WIDTH_SIZE) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d alpha value error (%d > %d)\n", chn, cfg->alpha, MAX_8BIT_WIDTH_SIZE);
		return -HB_DISP_FAILED;
	}

	if (cfg->alpha_sel > 1U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d alpha sel error (%d > 1)\n", chn, cfg->alpha_sel);
		return -HB_DISP_FAILED;
	}

	if (cfg->alpha_en > 1U) {
		cfg->alpha_en = 1U;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d alpha en error (%d > 1)\n", chn, cfg->alpha_en);
		return -HB_DISP_FAILED;
	}

	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Check channel parameter config
 *
 * @param [in] cfg output config struct
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static int32_t hb_disp_check_channel_par(uint32_t chn, channel_base_cfg_t *cfg)
{
	int32_t ret = 0;

	ret = hb_disp_check_channel_base_size(chn, cfg);
	if (ret)
		return ret;

	ret = hb_disp_check_channel_crop_size(chn, cfg);
	if (ret)
		return ret;

	ret = hb_disp_check_channel_alpha(chn, cfg);
	if (ret)
		return ret;

	if (cfg->pri >= (uint32_t)DISP_PRI_MAX) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d channel priority error (%d >= %d)\n", chn, cfg->pri, DISP_PRI_MAX);
		return -HB_DISP_FAILED;
	}

	if (cfg->ov_mode > MAX_OV_MODE) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d overlay mode error (%d > %d)\n", chn, cfg->ov_mode, MAX_OV_MODE);
		return -HB_DISP_FAILED;
	}

	ret = hbmem_format_for_layer_check(cfg->format, chn);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer%d format error (L:%d -> F:%d)\n", chn, chn, cfg->format);
		return -HB_DISP_FAILED;
	}

	return HB_DISP_SUCCESS;
}

static uint32_t hbmem_format_to_bpp(int32_t format)
{
	uint32_t bpp;

	switch (format) {
		case (int32_t)MEM_PIX_FMT_RGB24:
			bpp = 24U;
			break;
		case (int32_t)MEM_PIX_FMT_ARGB:
		case (int32_t)MEM_PIX_FMT_RGBA:
			bpp = 32U;
			break;
		case (int32_t)MEM_PIX_FMT_RGB565:
		case (int32_t)MEM_PIX_FMT_NV16:
		case (int32_t)MEM_PIX_FMT_NV61:
		case (int32_t)MEM_PIX_FMT_YUV422P:
		case (int32_t)MEM_PIX_FMT_UYVY422:
		case (int32_t)MEM_PIX_FMT_VYUY422:
		case (int32_t)MEM_PIX_FMT_YUYV422:
		case (int32_t)MEM_PIX_FMT_YVYU422:
			bpp = 16U;
			break;
		case (int32_t)MEM_PIX_FMT_YUV420P:
		case (int32_t)MEM_PIX_FMT_NV21:
		case (int32_t)MEM_PIX_FMT_NV12:
			bpp = 12U;
			break;
		case (int32_t)MEM_PIX_FMT_RAW8:
			bpp = 8U;
			break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		case (int32_t)MEM_PIX_FMT_NV12_10_8_8:
		case (int32_t)MEM_PIX_FMT_NV12_12_8_8:
			bpp = 20U;
			break;
		case (int32_t)MEM_PIX_FMT_NV16_10_8_8:
		case (int32_t)MEM_PIX_FMT_NV16_12_8_8:
			bpp = 24U;
			break;
#endif
		default:
			bpp = 0U;
			break;
	}

	return bpp;
}

static int32_t hbmem_format_for_layer_check(uint32_t format, uint32_t layer)
{
	int32_t is_rgb = -HB_DISP_FAILED;
	int32_t ret = -HB_DISP_FAILED;

	switch (format) {
		case (int32_t)MEM_PIX_FMT_RGB24:
		case (int32_t)MEM_PIX_FMT_ARGB:
		case (int32_t)MEM_PIX_FMT_RGBA:
		case (int32_t)MEM_PIX_FMT_RGB565:
		case (int32_t)MEM_PIX_FMT_RAW8:
			is_rgb = 1;
			break;
		case (int32_t)MEM_PIX_FMT_NV16:
		case (int32_t)MEM_PIX_FMT_NV61:
		case (int32_t)MEM_PIX_FMT_YUV422P:
		case (int32_t)MEM_PIX_FMT_UYVY422:
		case (int32_t)MEM_PIX_FMT_VYUY422:
		case (int32_t)MEM_PIX_FMT_YUYV422:
		case (int32_t)MEM_PIX_FMT_YVYU422:
		case (int32_t)MEM_PIX_FMT_YUV420P:
		case (int32_t)MEM_PIX_FMT_NV21:
		case (int32_t)MEM_PIX_FMT_NV12:
			is_rgb = 0;
			break;
		default:
			is_rgb = -HB_DISP_FAILED;
			break;
	}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (is_rgb == 1) {
		ret = -HB_DISP_FAILED;
	}
	if (is_rgb == 0 && (layer == (uint32_t)IDU_ICHN1)) {
		ret = HB_DISP_SUCCESS;
	}
#else
	if (is_rgb == 1 && (layer == (uint32_t)IDU_ICHN3 || layer == (uint32_t)IDU_ICHN4)) {
		ret = HB_DISP_SUCCESS;
	}

	if (is_rgb == 0 &&
	 (layer == (uint32_t)IDU_ICHN1 || layer == (uint32_t)IDU_ICHN2 || layer == (uint32_t)IDU_ICHN5 || layer == (uint32_t)IDU_ICHN6)) {
		ret = HB_DISP_SUCCESS;
	}
#endif

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t hb_disp_init_dev(uint32_t disp_id, disp_cfg_t *disp_cfg)
{
	int32_t ret;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	hbn_buf_alloc_attr_t alloc_attr;
#endif
	vnode_entity_t *vnode = NULL;

	/* init disp config, Only assign struct when different */
	if (&disp_handle[disp_id]->disp_cfg != disp_cfg) {
		disp_handle[disp_id]->disp_cfg = *disp_cfg;
	}

	disp_handle[disp_id]->idu_vflow_fd = IDU_PIPELINE_MAGIC_NUM;
	ret = hbn_vflow_create(&disp_handle[disp_id]->idu_vflow_fd);
	if (HBN_STATUS_SUCESS != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to create vflow(ret = %d)", disp_id, ret);
		uninit_dev(disp_id);
		return -HB_DISP_OPEN_DEVICE_FAIL;
	}

	ret = hbn_vnode_open(HB_IDU, disp_id, -1,
			     &disp_handle[disp_id]->idu_vnode_fd);
	if (HBN_STATUS_SUCESS != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to open flow%d vnode(ret = %d)", disp_id, 0, ret);
		hbn_vflow_destroy(disp_handle[disp_id]->idu_vflow_fd);
		uninit_dev(disp_id);
		return -HB_DISP_OPEN_DEVICE_FAIL;
	}

	ret = hbn_vflow_add_vnode(disp_handle[disp_id]->idu_vflow_fd,
				  disp_handle[disp_id]->idu_vnode_fd);
	if (HBN_STATUS_SUCESS != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to add vnode to vflow %ld (ret = %d)", disp_id, disp_handle[disp_id]->idu_vflow_fd,
			 ret);
		hbn_vnode_close(disp_handle[disp_id]->idu_vnode_fd);
		hbn_vflow_destroy(disp_handle[disp_id]->idu_vflow_fd);
		uninit_dev(disp_id);
		return -HB_DISP_OPEN_DEVICE_FAIL;
	}

	vnode = magic_fd_trans_vnode(disp_handle[disp_id]->idu_vnode_fd);
	if (vnode == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to get vnode entity", disp_id);

		return -HB_DISP_OPEN_DEVICE_FAIL;
	}
	vnode->priv_data = &disp_handle[disp_id]->disp_cfg;

	ret = hbn_vnode_set_attr(disp_handle[disp_id]->idu_vnode_fd,
				 &disp_handle[disp_id]->disp_cfg);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to set vnode attr(ret = %d)", disp_id, ret);
		hbn_vflow_destroy(disp_handle[disp_id]->idu_vflow_fd);
		uninit_dev(disp_id);
		return ret;
	}

	ret = hb_disp_init_channel_cfg_id(disp_id);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to init channel cfg (ret = %d)\n", disp_id, ret);
		hbn_vflow_destroy(disp_handle[disp_id]->idu_vflow_fd);
		uninit_dev(disp_id);
		return ret;
	}

	ret = hb_disp_check_output_par(&disp_handle[disp_id]->disp_cfg.output_cfg);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check output config error (ret = %d)\n", disp_id, ret);
		hbn_vflow_destroy(disp_handle[disp_id]->idu_vflow_fd);
		uninit_dev(disp_id);
		return ret;
	}

	ret = hbn_vnode_set_ochn_attr(
		disp_handle[disp_id]->idu_vnode_fd,
		disp_handle[disp_id]->disp_cfg.output_cfg.out_sel,
		&disp_handle[disp_id]->disp_cfg.output_cfg);
	if (HBN_STATUS_SUCESS != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to set output%d attribute (ret = %d)\n",
			 disp_id,
			 disp_handle[disp_id]->disp_cfg.output_cfg.out_sel,
			 ret);
		hbn_vflow_destroy(disp_handle[disp_id]->idu_vflow_fd);
		uninit_dev(disp_id);
		return -HB_DISP_SET_OUT_CFG_FAIL;
	}

	if (disp_handle[disp_id]->disp_cfg.board_info.type == SERDES) {
		ret = hbn_disp_board_init(&disp_handle[disp_id]->disp_cfg.board_info);
		if (ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("[idu%d] Failed to init serdes (ret = %d)\n", disp_id, ret);
			return -HB_DISP_FAILED;
		}
	} else if (disp_cfg->board_info.type == TXSER) {
		ret = hbn_disp_txser_init(&disp_handle[disp_id]->disp_cfg);
		if (ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("[idu%d] Failed to init serdes (ret = %d)\n", disp_cfg->disp_id, ret);
			return -HB_DISP_FAILED;
		}
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_dbg("[idu%d] init hdmi board\n", disp_id);
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (disp_handle[disp_id]->disp_cfg.output_cfg.wb_cfg.enable) {
		ret = hbn_vnode_set_ochn_attr(
		disp_handle[disp_id]->idu_vnode_fd,
		(uint32_t)OCHN_WRITEBACK,
		&disp_handle[disp_id]->disp_cfg.output_cfg);
		if (HBN_STATUS_SUCESS != ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("[idu%d] Failed to set output%d attribute(ret = %d)\n",
				disp_id,
				(uint32_t)OCHN_WRITEBACK,
				ret);
			hbn_vflow_destroy(disp_handle[disp_id]->idu_vflow_fd);
			uninit_dev(disp_id);
			return -HB_DISP_SET_OUT_CFG_FAIL;
		}

		memset(&alloc_attr, 0, sizeof(hbn_buf_alloc_attr_t));
		alloc_attr.buffers_num = MAX_DISP_CAPTURE_FRAME;
		alloc_attr.is_contig = 1;
		alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN | (uint64_t)HB_MEM_USAGE_CACHED
				| (uint64_t)HB_MEM_USAGE_HW_DISPLAY | (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED | (uint64_t)HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF);
		ret = hbn_vnode_set_ochn_buf_attr(disp_handle[disp_id]->idu_vnode_fd, (uint32_t)OCHN_WRITEBACK, &alloc_attr);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("[idu%d] Failed to set ochn%d buffer[ret = %d]\n",
				disp_id,
				OCHN_WRITEBACK,
				ret);
			hbn_vflow_destroy(disp_handle[disp_id]->idu_vflow_fd);
			uninit_dev(disp_id);
			return -HB_DISP_SET_OUT_CFG_FAIL;
		}
	}
#endif

	ret = calculate_one_frame_time(disp_id);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Calculate one frame time fail (ret = %d)\n", disp_id, ret);
		uninit_dev(disp_id);
		return ret;
	}

	return HB_DISP_SUCCESS;
}

/* Hobot Display API */

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_init_dev_cfg(uint32_t disp_id, const char *cfg_file)
{
	int ret;
	disp_cfg_t *disp_cfg = NULL;

	ret = hb_disp_init_dev_cfg_checkpar(disp_id);
	if (ret != HB_DISP_SUCCESS)
		return ret; /* hb_disp_init_dev_cfg_checkpar already output fail message*/

	disp_cfg = &disp_handle[disp_id]->disp_cfg;

	ret = hb_disp_init_dev_cfg_handle_cfgfile(disp_id, cfg_file, disp_cfg);
	if (ret != HB_DISP_SUCCESS) {
		uninit_dev(disp_id);
		return ret; /* hb_disp_init_dev_cfg_handle_cfgfile already output fail message*/
	}

	ret = hb_disp_init_dev(disp_id, disp_cfg);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_init_cfg(const char *cfg_file)
{
	int	    i;
	int	    ret_disp[MAX_DISP_NUM] = { HB_DISP_SUCCESS };
	int	    disp_init_done_num = 0;

	for (i = 0; i < (int)MAX_DISP_NUM; i++) {
		ret_disp[i] = hb_disp_init_dev_cfg((uint32_t)i, cfg_file);
		if (ret_disp[i] != HB_DISP_SUCCESS)
			continue;
		disp_init_done_num++;
	}

	for (i = 0; i < (int)MAX_DISP_NUM; i++) {
		if (ret_disp[i] != HB_DISP_SUCCESS) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("Failed to init idu%d\n", i);
		}
	}

	if (disp_init_done_num != 0) {
		return HB_DISP_SUCCESS;
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("None disp device init done\n");
		return -HB_DISP_INIT_DEV_FAIL;
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_close(void)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_close_id(0);
}

static int32_t hb_disp_precheck_common(uint32_t disp_id)
{
	if (disp_id >= MAX_DISP_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Invalid display module id(%d >= %d)\n", disp_id, MAX_DISP_NUM);
		return -HB_DISP_INVALID_DISP_ID;
	}

	if (disp_handle[disp_id] == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Struct disp_handle not init.\n", disp_id);
		return -HB_DISP_NOT_INIT;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_close_id(uint32_t disp_id)
{
	int32_t ret = 0;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (disp_handle[disp_id]->idu_vflow_fd != 0) {
		hbn_vflow_destroy(disp_handle[disp_id]->idu_vflow_fd);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_warn("[idu%d] Vflow already closed\n", disp_id);
	}

	uninit_dev(disp_id);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("[idu%d] close done\n", disp_id);

	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_start(void)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_start_id(0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_start_id(uint32_t disp_id)
{
	int32_t ret;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	ret = hbn_vnode_start(disp_handle[disp_id]->idu_vnode_fd);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Failed to start idu%d [%d]\n", disp_id, ret);
		return -HB_DISP_START_FAIL;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_log("idu%d start done\n", disp_id);

	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_stop(void)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_stop_id(0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_stop_id(uint32_t disp_id)
{
	int32_t	 ret;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	ret = hbn_vnode_stop(disp_handle[disp_id]->idu_vnode_fd);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("idu%d stop fail[%d]\n", disp_id, ret);
		return -HB_DISP_STOP_FAIL;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_log("idu%d stop done\n", disp_id);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_layer_on(uint32_t layer_number)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_layer_on_id(layer_number, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
HB_API int32_t hb_disp_layer_on_id(uint32_t layer_number, uint32_t disp_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("Unsupport dynamic layer on\n");
#else
	int32_t			  ret;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };
	uint32_t ichn_id = layer_number;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (layer_number >= (uint32_t)IDU_ICHN_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Layer number error (%d >= %d)\n", disp_id, layer_number, IDU_ICHN_NUM);
		return -HB_DISP_INVALID_CHN_NO;
	}

	disp_attr_ex.disp_id = disp_id;
	disp_attr_ex.type = DISP_DYNAMIC_LAYERCTRL;
	disp_attr_ex.layer_ctrl.layer_no = layer_number;
	disp_attr_ex.layer_ctrl.enable = 1;
	ret = hbn_vnode_set_ichn_attr_ex(disp_handle[disp_id]->idu_vnode_fd, ichn_id,
				    &disp_attr_ex);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to set layer%d on (ret = %d)\n", disp_id, layer_number, ret);
		return -HB_DISP_LAYER_ON_FAIL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("[idu%d] Layer%d is on!\n", disp_id, layer_number);

	disp_handle[disp_id]->disp_cfg.channel_base_cfg[layer_number].enable = 1;
#endif
	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_layer_off(uint32_t layer_number)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_layer_off_id(layer_number, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
HB_API int32_t hb_disp_layer_off_id(uint32_t layer_number, uint32_t disp_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("Unsupport dynamic layer off\n");
#else
	int32_t			  ret;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };
	uint32_t ichn_id = layer_number;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (layer_number >= (uint32_t)IDU_ICHN_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Layer number error (%d >= %d)\n", disp_id, layer_number, IDU_ICHN_NUM);
		return -HB_DISP_INVALID_CHN_NO;
	}

	disp_attr_ex.disp_id = disp_id;
	disp_attr_ex.type = DISP_DYNAMIC_LAYERCTRL;
	disp_attr_ex.layer_ctrl.layer_no = layer_number;
	disp_attr_ex.layer_ctrl.enable = 0;
	ret = hbn_vnode_set_ichn_attr_ex(disp_handle[disp_id]->idu_vnode_fd, ichn_id,
				    &disp_attr_ex);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to set layer%d off (ret = %d)\n", disp_id, layer_number, ret);
		return -HB_DISP_LAYER_ON_FAIL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("[idu%d] Layer%d is off!\n", disp_id, layer_number);

	disp_handle[disp_id]->disp_cfg.channel_base_cfg[layer_number].enable = 0;
#endif
	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_set_video_bufaddr(uint32_t layer_no, void *addr_y,
					 void *addr_c)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_set_video_bufaddr_id(0, layer_no, addr_y, addr_c);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
HB_API int32_t hb_disp_set_video_bufaddr_id(uint32_t disp_id, uint32_t layer_no,
					    void *addr_y, void *addr_c)
{
	int32_t			ret;
	uint32_t		buf_index;
	hbn_vnode_image_t	v_frame;
	struct channel_base_cfg_s *channel_cfg;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (layer_no >= (uint32_t)IDU_ICHN_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Layer number error (%d >= %d)\n", disp_id, layer_no, IDU_ICHN_NUM);
		return -HB_DISP_INVALID_CHN_NO;
	}

	if (addr_y == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Error source video address(addr_y = NULL)\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	memset(&v_frame, 0, sizeof(v_frame));
	channel_cfg =
		&disp_handle[disp_id]->disp_cfg.channel_base_cfg[layer_no];

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	ret = hb_mem_get_graph_buf_with_vaddr((uint64_t)addr_y,
					      &v_frame.buffer);
	if (0 != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to get graph buffer by %p, (ret = %d)\n", disp_id, addr_y, ret);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if (v_frame.buffer.format != (int32_t)channel_cfg->format) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input buffer format %d not match layer format %d\n", disp_id,
			 v_frame.buffer.format, channel_cfg->format);
		return  -HB_DISP_INVALID_PAR_RANGE;
	}

	if (v_frame.buffer.width < (int32_t)channel_cfg->crop_width || v_frame.buffer.height < (int32_t)channel_cfg->crop_height) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input buffer size %dx%d not match layer crop size %dx%d\n", disp_id,
			 v_frame.buffer.width, v_frame.buffer.height,
			channel_cfg->crop_width, channel_cfg->crop_height);
		return  -HB_DISP_INVALID_PAR_RANGE;
	}

	buf_index = disp_handle[disp_id]->src_index[layer_no];
	v_frame.info.bufferindex = (int32_t)buf_index % (int32_t)MAX_DISP_SOURCE_FRAME;
	ret = hbn_vnode_sendframe_async(disp_handle[disp_id]->idu_vnode_fd,
					layer_no, &v_frame);
	if (HBN_STATUS_SUCESS != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to send frame%d ion_id%d to layer%d\n", disp_id, buf_index, v_frame.buffer.share_id[0], layer_no);
		return -HB_DISP_SET_DISP_ADDR_FAIL;
	}
	disp_handle[disp_id]->src_index[layer_no] = buf_index + 1U;

	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_set_layer_cfg(uint32_t layer_no, uint32_t width,
				     uint32_t height, uint32_t x_pos,
				     uint32_t y_pos)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_set_layer_cfg_id(layer_no, width, height, x_pos, y_pos,
					0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
HB_API int32_t hb_disp_set_layer_cfg_id(uint32_t layer_no, uint32_t width,
					uint32_t height, uint32_t x_pos,
					uint32_t y_pos, uint32_t disp_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("Unsupport dynamic set layer cfg\n");
#else
	int32_t			   ret;
	struct disp_dynamic_cfg_s  disp_attr_ex = { 0 };
	struct channel_base_cfg_s *chn_cfg;
	uint32_t ichn_id = layer_no;

	if (layer_no >= (uint32_t)IDU_ICHN_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Layer number error (%d >= %d)\n", disp_id, layer_no, IDU_ICHN_NUM);
		return -HB_DISP_INVALID_CHN_NO;
	}

	if ((width > MAX_FRAME_WIDTH) || (height > MAX_FRAME_HEIGHT) ||
	    (x_pos > MAX_INPUT_WIDTH) || (y_pos > MAX_INPUT_HEIGHT) ||
	    (width * height > MAX_FRAME_WH)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d]invalid input parameters\n", disp_id);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	disp_attr_ex.disp_id = disp_id;
	disp_attr_ex.type = DISP_DYNAMIC_LAYERCFG;
	disp_attr_ex.layer_ctrl.layer_no = layer_no;
	disp_attr_ex.layer_ctrl.width = width;
	disp_attr_ex.layer_ctrl.height = height;
	disp_attr_ex.layer_ctrl.pos_x = x_pos;
	disp_attr_ex.layer_ctrl.pos_y = y_pos;
	ret = hbn_vnode_set_ichn_attr_ex(disp_handle[disp_id]->idu_vnode_fd, ichn_id,
				    &disp_attr_ex);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to config layer%d (ret = %d)\n", disp_id, layer_no, ret);
		return -HB_DISP_SET_CHN_CFG_FAIL;
	}

	chn_cfg = &disp_handle[disp_id]->disp_cfg.channel_base_cfg[layer_no];
	chn_cfg->width = width;
	chn_cfg->height = height;
	chn_cfg->xposition = x_pos;
	chn_cfg->yposition = y_pos;
#endif
	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_set_timing(struct disp_timing_s *user_timing)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_set_timing_id(user_timing, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
HB_API int32_t hb_disp_set_timing_id(struct disp_timing_s *user_timing,
				     uint32_t		   disp_id)
{
	int32_t			  ret;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };
	vpf_ext_ctrl_t ext_ctrl;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (user_timing == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input timing pointer is null\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	if (hb_disp_check_timing_par(user_timing) != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Invalid timing parameters\n", disp_id);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	disp_attr_ex.timing_cfg = *user_timing;
	ext_ctrl.id = (uint32_t)DISPLAY_EXT_SET_TIMING_CFG;
	ext_ctrl.arg = &disp_attr_ex;
#ifdef __QNX__
	ext_ctrl.data_size = (int32_t)sizeof(struct disp_dynamic_cfg_s);
#endif
	ret = hbn_vnode_set_ctrl(disp_handle[disp_id]->idu_vnode_fd, &ext_ctrl);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to set user timing (ret = %d)\n", disp_id, ret);
		return -HB_DISP_SET_TIMING_FAIL;
	}

	(void)memcpy(&disp_handle[disp_id]->disp_cfg.output_cfg.timing, user_timing, sizeof(disp_timing_t));

	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_gamma_cfg(float32_t *gamma_val)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_get_gamma_cfg_id(gamma_val, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_gamma_cfg_id(float32_t *gamma_val, uint32_t disp_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("Unsupport gamma cfg\n");
#else
	int32_t ret = 0;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (gamma_val == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input pointer is null\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	*gamma_val =
		disp_handle[disp_id]->disp_cfg.output_cfg.ppcon2.gamma_value;
#endif
	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_set_gamma_cfg(float32_t gamma_user)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_set_gamma_cfg_id(gamma_user, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
HB_API int32_t hb_disp_set_gamma_cfg_id(float32_t gamma_user, uint32_t disp_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("Unsupport gamma cfg\n");
#else
	int32_t	     ret;
	output_cfg_t cfg;
	vpf_ext_ctrl_t ext_ctrl;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (gamma_user < 0.) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Invalid gamma value %f\n", disp_id, gamma_user);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	ret = hb_disp_get_output_cfg_id(&cfg, disp_id);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to get output config (ret = %d)\n", disp_id, ret);
		return -HB_DISP_GET_OUT_CFG_FAIL;
	}

	ret = hb_disp_cal_gamma_regval(gamma_user, &cfg.gamma_cfg);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] calculate gamma table failed (ret = %d)\n", disp_id, ret);
		return -HB_DISP_SET_GAMMA_CFG_FAIL;
	}

	cfg.ppcon1.gamma_en = 1;
	cfg.ppcon2.gamma_value = gamma_user;
	ext_ctrl.id = (uint32_t)DISPLAY_EXT_SET_GAMMA_CFG;
	ext_ctrl.arg = &cfg;
#ifdef __QNX__
	ext_ctrl.data_size = (int32_t)sizeof(output_cfg_t);
#endif
	ret = hbn_vnode_set_ctrl(disp_handle[disp_id]->idu_vnode_fd, &ext_ctrl);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to init gamma config (ret = %d)\n", disp_id, ret);
	}

	disp_handle[disp_id]->disp_cfg.output_cfg.ppcon1.gamma_en = 1;
	disp_handle[disp_id]->disp_cfg.output_cfg.ppcon2.gamma_value = gamma_user;
#endif
	return ret;
}
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_set_output_dynamic_cfg_id(output_dynamic_cfg_t *dynamic_cfg, uint32_t disp_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("Unsupport dynamic output cfg\n");
#else
	int32_t ret;
	vpf_ext_ctrl_t ext_ctrl;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (NULL == dynamic_cfg) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Struct dynamic_cfg is null!\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	ext_ctrl.id = (uint32_t)DISPLAY_EXT_SET_OUTPUT_DYNAMIC_CFG;
	ext_ctrl.arg = dynamic_cfg;
#ifdef __QNX__
	ext_ctrl.data_size = (int32_t)sizeof(output_dynamic_cfg_t);
#endif
	ret = hbn_vnode_set_ctrl(disp_handle[disp_id]->idu_vnode_fd, &ext_ctrl);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to config dynamic output (ret = %d)\n", disp_id, ret);
		return -HB_DISP_SET_OUT_CFG_FAIL;
	}
#endif
	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_output_cfg(output_cfg_t *cfg)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_get_output_cfg_id(cfg, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_output_cfg_id(output_cfg_t *cfg, uint32_t disp_id)
{
	int32_t ret = 0;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (NULL == cfg) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Struct output_cfg is null!\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	(void)memcpy((void *)cfg,
		     (const void *)&disp_handle[disp_id]->disp_cfg.output_cfg,
		     sizeof(output_cfg_t));

	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_set_output_cfg(output_cfg_t *cfg)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_set_output_cfg_id(cfg, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
HB_API int32_t hb_disp_set_output_cfg_id(output_cfg_t *cfg, uint32_t disp_id)
{
	int32_t			  ret;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };
	vpf_ext_ctrl_t ext_ctrl;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (NULL == cfg) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Struct output_cfg is null\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	if (hb_disp_check_output_par(cfg) != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Invalid output cfg parameters\n", disp_id);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	if (cfg->ppcon1.gamma_en) {
		ret = hb_disp_cal_gamma_regval(cfg->ppcon2.gamma_value, &cfg->gamma_cfg);
		if (ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("[idu%d] Calculate gamma table failed (ret = %d)\n", disp_id, ret);
			return -HB_DISP_SET_GAMMA_CFG_FAIL;
		}
	}

	disp_attr_ex.output_cfg = *cfg;
	ext_ctrl.id = (uint32_t)DISPLAY_EXT_SET_OUTPUT_CFG;
	ext_ctrl.arg = &disp_attr_ex;
#ifdef __QNX__
	ext_ctrl.data_size = (int32_t)sizeof(struct disp_dynamic_cfg_s);
#endif
	ret = hbn_vnode_set_ctrl(disp_handle[disp_id]->idu_vnode_fd, &ext_ctrl);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to config ochn%d (ret = %d)\n", disp_id,
			 cfg->out_sel, ret);
		return -HB_DISP_SET_OUT_CFG_FAIL;
	}
	(void)memcpy(&disp_handle[disp_id]->disp_cfg.output_cfg, cfg,
		     sizeof(output_cfg_t));

	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_upscaling_cfg(upscaling_cfg_t *cfg) //TODO:scale cfg
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_get_upscaling_cfg_id(cfg, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
HB_API int32_t hb_disp_get_upscaling_cfg_id(upscaling_cfg_t *cfg,
					    uint32_t	     disp_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("Unsupport upscale cfg\n");
#else
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };
	int32_t ret = 0;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (NULL == cfg) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input cfg pointer is null\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	disp_attr_ex.type = DISP_DYNAMIC_UPSCALE;
	disp_attr_ex.upscale_cfg.layer_no = cfg->layer_no;
	ret = hbn_vnode_get_attr_ex(disp_handle[disp_id]->idu_vnode_fd, &disp_attr_ex);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Get upscale attr failed (ret = %d).\n", disp_id, ret);
		return -HB_DISP_FAILED;
	}
	(void)memcpy((void *)cfg,
		     (const void *)&disp_attr_ex.upscale_cfg,
		     sizeof(upscaling_cfg_t));
#endif
	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_set_upscaling_cfg(const upscaling_cfg_t *cfg)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_set_upscaling_cfg_id(cfg, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
HB_API int32_t hb_disp_set_upscaling_cfg_id(const upscaling_cfg_t *cfg,
					    uint32_t		   disp_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("Unsupport upscale cfg\n");
#else
	int32_t			  ret;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };
	struct channel_base_cfg_s *chn_cfg;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (NULL == cfg) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input cfg pointer is null\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	if (hb_disp_check_upscaling_par(cfg) != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Invalid upscaling parameters\n", disp_id);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	chn_cfg = &disp_handle[disp_id]->disp_cfg.channel_base_cfg[cfg->layer_no];

	if (cfg->src_width > chn_cfg->width || cfg->src_height > chn_cfg->height) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Invalid upscaling parameters(src_w x src_h > frame_w x frame_h) => (%dx%d > %dx%d)\n",
						 disp_id, cfg->src_width, cfg->src_height, chn_cfg->width, chn_cfg->height);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	(void)memcpy((void *)&disp_attr_ex.upscale_cfg, (const void *)cfg,
		     sizeof(upscaling_cfg_t));
	disp_attr_ex.type = DISP_DYNAMIC_UPSCALE;
	ret = hbn_vnode_set_attr_ex(disp_handle[disp_id]->idu_vnode_fd,
				    &disp_attr_ex);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to config disp upsacle (ret = %d)\n", disp_id, ret);
		return -HB_DISP_SET_UPSCALE_CFG_FAIL;
	}

#ifdef CONFIG_HOBOT_CHIP_J6X
	chn_cfg->dst_width = cfg->tgt_width;
	chn_cfg->dst_height = cfg->tgt_height;
	chn_cfg->crop_width = cfg->src_width;
	chn_cfg->crop_height = cfg->src_height;
#endif
#endif
	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_channel_cfg(uint32_t chn, channel_base_cfg_t *cfg)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_get_channel_cfg_id(chn, cfg, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_channel_cfg_id(uint32_t chn, channel_base_cfg_t *cfg,
					  uint32_t disp_id)
{
	int32_t ret = 0;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (NULL == cfg) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input cfg pointer is null\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	if (chn >= (uint32_t)IDU_ICHN_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Layer number error (%d >= %d)\n", disp_id, chn, IDU_ICHN_NUM);
		return -HB_DISP_INVALID_CHN_NO;
	}

	(void)memcpy((void *)cfg,
		     (const void *)&disp_handle[disp_id]
			     ->disp_cfg.channel_base_cfg[chn],
		     sizeof(channel_base_cfg_t));

	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_set_channel_cfg(uint32_t chn, channel_base_cfg_t *cfg)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_set_channel_cfg_id(chn, cfg, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
HB_API int32_t hb_disp_set_channel_cfg_id(uint32_t chn, channel_base_cfg_t *cfg,
					  uint32_t disp_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("Unsupport dyname set channel cfg\n");
#else
	int32_t			  ret;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (NULL == cfg) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input cfg pointer is null\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	if (chn >= (uint32_t)IDU_ICHN_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Layer number error (%d >= %d)\n", disp_id, chn, IDU_ICHN_NUM);
		return -HB_DISP_INVALID_CHN_NO;
	}

	disp_attr_ex.disp_id = disp_id;
	disp_attr_ex.type = DISP_DYNAMIC_CHANNEL;
	(void)memcpy(&disp_attr_ex.channel_cfg, cfg, sizeof(struct channel_base_cfg_s));
	disp_attr_ex.channel_cfg.channel = chn;
	if (hb_disp_check_channel_par(chn, &disp_attr_ex.channel_cfg) != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Invalid channel cfg parameters\n", disp_id);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	ret = hbn_vnode_set_ichn_attr_ex(disp_handle[disp_id]->idu_vnode_fd, chn,
				    &disp_attr_ex);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to config channel%d (ret = %d)\n", disp_id, chn, ret);
		return -HB_DISP_SET_CHN_CFG_FAIL;
	}
	(void)memcpy(&disp_handle[disp_id]->disp_cfg.channel_base_cfg[chn],
		     cfg, sizeof(channel_base_cfg_t));
	disp_handle[disp_id]->disp_cfg.channel_base_cfg[chn].channel = chn;
#endif
	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_out_upscale(uint32_t src_w, uint32_t src_h,
				   uint32_t tag_w, uint32_t tag_h)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
HB_API int32_t hb_disp_out_upscale_id(uint32_t src_w, uint32_t src_h,
				      uint32_t tag_w, uint32_t tag_h,
				      uint32_t disp_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("Unsupport upscale cfg\n");
#else
	int32_t			  ret, i;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };
	struct channel_base_cfg_s *chn_cfg;
	struct channel_base_cfg_s chn_check_cfg = { 0 };;
	struct output_cfg_s output_cfg = { 0 };;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if ((tag_w > MAX_OUTPUT_WIDTH) || (tag_h > MAX_OUTPUT_HEIGHT) ||
	    (src_w > MAX_INPUT_WIDTH) || (src_h > MAX_INPUT_HEIGHT)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input parameters are invalid src(%dx%d) tgt(%dx%d)\n", disp_id,
			src_w, src_h, tag_w, tag_h);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	if ((tag_w < src_w) || (tag_h < src_h)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Src WxH < tgt WxH => (%dx%d < %dx%d)\n", disp_id, src_w, src_h, tag_w, tag_h);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	ret = hb_disp_get_output_cfg_id(&output_cfg, disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("failed to get idu%d output config for check[%d]", disp_id, ret);
		return -HB_DISP_GET_OUT_CFG_FAIL;
	}

	if (output_cfg.width < tag_w || output_cfg.height < tag_h) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Output WxH < tgt WxH => (%dx%d < %dx%d)\n", disp_id, output_cfg.width, output_cfg.height, tag_w, tag_h);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	disp_attr_ex.disp_id = disp_id;
	disp_attr_ex.type = DISP_DYNAMIC_UPSCALE;
	for (i = 0; i < (int32_t)IDU_ICHN_NUM; i++) {
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		if (i == (int32_t)IDU_ICHN3 || i == (int32_t)IDU_ICHN4) { // skip rgb channel
			continue;
		}
#endif
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = hb_disp_get_channel_cfg_id(i, &chn_check_cfg, disp_id);
		if (ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("failed to get idu%d channel%d config for check[%d]", disp_id, i, ret);
			return -HB_DISP_GET_OUT_CFG_FAIL;
		}
		if (chn_check_cfg.width < src_w || chn_check_cfg.height < src_h) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("[idu%d] channel%d Input WxH < src WxH => (%dx%d < %dx%d)\n", disp_id, i, chn_check_cfg.width, chn_check_cfg.height, tag_w, tag_h);
			return -HB_DISP_INVALID_PAR_RANGE;
		}

		memset(&disp_attr_ex.upscale_cfg, 0,
		       sizeof(disp_attr_ex.upscale_cfg));
		disp_attr_ex.upscale_cfg.enable = 1;
		disp_attr_ex.upscale_cfg.layer_no = (uint32_t)i;
		disp_attr_ex.upscale_cfg.src_width = src_w;
		disp_attr_ex.upscale_cfg.src_height = src_h;
		disp_attr_ex.upscale_cfg.tgt_width = tag_w;
		disp_attr_ex.upscale_cfg.tgt_height = tag_h;
		ret = hbn_vnode_set_attr_ex(disp_handle[disp_id]->idu_vnode_fd,
					    &disp_attr_ex);
		if (ret != HB_DISP_SUCCESS) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			disp_err("[idu%d] Failed to init layer%d scale config (ret = %d)\n", disp_id, i, ret);
			ret = -HB_DISP_SET_UPSCALE_CFG_FAIL;
		}
	}

	for (i = 0; i < (int32_t)IDU_ICHN_NUM; i++) {
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		if (i == (int32_t)IDU_ICHN3 || i == (int32_t)IDU_ICHN4) { // skip rgb channel
			continue;
		}
#endif
		chn_cfg = &disp_handle[disp_id]->disp_cfg.channel_base_cfg[i];
		chn_cfg->crop_width = src_w;
		chn_cfg->crop_height = src_h;
		chn_cfg->dst_width = tag_w;
		chn_cfg->dst_height = tag_h;
	}
#endif
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_display_done(void)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("No device ID is specified, default idu0\n");

	return hb_disp_get_display_done_id(0);
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_disp_done_sync_id(uint32_t disp_id, uint64_t rel_seq)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_ctrl;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	ext_ctrl.id = (uint32_t)DISPLAY_EXT_GET_WAIT_VSYNC;
	ext_ctrl.arg = (void *)&rel_seq;
#ifdef __QNX__
	ext_ctrl.data_size = (int32_t)sizeof(rel_seq);
#endif
	ret = hbn_vnode_get_ctrl(disp_handle[disp_id]->idu_vnode_fd, &ext_ctrl);
	if (0 != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to get display done sync (ret = %d)\n", disp_id, ret);
		return -HB_DISP_GET_DISP_DONE_FAIL;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_display_done_id(uint32_t disp_id)
{
	int32_t	disp_done = 0;
	int32_t ret;
	vpf_ext_ctrl_t ext_ctrl;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	ext_ctrl.id = (uint32_t)DISPLAY_EXT_GET_DONE_FLAG;
	ext_ctrl.arg = (void *)&disp_done;
#ifdef __QNX__
	ext_ctrl.data_size = (int32_t)sizeof(disp_done);
#endif
	ret = hbn_vnode_get_ctrl(disp_handle[disp_id]->idu_vnode_fd, &ext_ctrl);
	if (0 != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to get display done flag (ret = %d)\n", disp_id, ret);
		return -HB_DISP_GET_DISP_DONE_FAIL;
	}

	return (int32_t)disp_done;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
HB_API int32_t hb_disp_get_capture_buf_id(uint32_t disp_id, uint32_t timeout, struct hb_mem_graphic_buf_t *out_buf)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	int32_t ret;
	uint32_t i;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	uint32_t k;
#endif

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (NULL == out_buf) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input out_buf pointer is null\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	for (i = 0; i < MAX_DISP_CAPTURE_FRAME; i++) {
		if (disp_handle[disp_id]->cap_index & ((uint32_t)1U << i))
			continue;
		break;
	}

	if (MAX_DISP_CAPTURE_FRAME == i) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Capture fifo is full, please release capture buffer\n", disp_id);
		return -HB_DISP_GET_FRAME_FAIL;
	}

	ret = hbn_vnode_getframe(disp_handle[disp_id]->idu_vnode_fd,
				 (uint32_t)OCHN_WRITEBACK, timeout,
				 &disp_handle[disp_id]->capture_imgs[i]);
	if (0 != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to get capture frame (ret = %d)\n", disp_id, ret);
		return -HB_DISP_GET_FRAME_FAIL;
	}

	disp_handle[disp_id]->cap_index |= (uint32_t)1U << i;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (k = 0; k < disp_handle[disp_id]->capture_imgs[i].buffer.plane_cnt; k++) {
		if (disp_handle[disp_id]->capture_imgs[i].buffer.size[k] != 0u) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			hb_mem_invalidate_buf_with_vaddr((uint64_t)disp_handle[disp_id]->capture_imgs[i].buffer.virt_addr[k],
				 disp_handle[disp_id]->capture_imgs[i].buffer.size[k]);
		}
	}
#endif

	memcpy(out_buf, &disp_handle[disp_id]->capture_imgs[i].buffer, sizeof(struct hb_mem_graphic_buf_t));
#endif
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_release_capture_buf_id(uint32_t disp_id, struct hb_mem_graphic_buf_t *out_buf)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	int32_t ret;
	uint32_t i, j, match;
	struct hbn_vnode_image_s *img;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (NULL == out_buf) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input out_buf pointer is null\n", disp_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	for (i = 0; i < MAX_DISP_CAPTURE_FRAME; i++) {
		if ((disp_handle[disp_id]->cap_index & ((uint32_t)1U << i)) == 0U)
			continue;
		match = 0;
		img = &disp_handle[disp_id]->capture_imgs[i];
		for (j = 0; j < (uint32_t)img->buffer.plane_cnt; j ++ ) {
			if (img->buffer.phys_addr[j] != out_buf->phys_addr[j]) {
				continue;
			}
			match = 1;
			break;
		}

		if (match)
			break;
	}

	if (MAX_DISP_CAPTURE_FRAME == i) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] No match capture buffer, please check release buffer\n", disp_id);
		return -HB_DISP_FAILED;
	}

	ret = hbn_vnode_releaseframe(disp_handle[disp_id]->idu_vnode_fd,
				(uint32_t)OCHN_WRITEBACK,
				&disp_handle[disp_id]->capture_imgs[i]);
	if (0 != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to release capture frame (ret = %d)\n", disp_id, ret);
		return -HB_DISP_PUT_FRAME_FAIL;
	}
	disp_handle[disp_id]->cap_index &= ~((uint32_t)1U << i);
#endif
	return 0;
}
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_disp_get_video_display_done(uint32_t layer)
{
	return hb_disp_get_video_display_done_id(layer, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_video_display_done_id(uint32_t layer, uint32_t idu_id)
{
	if (layer >= (uint32_t)IDU_ICHN_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Layer number error (%d >= %d)\n", idu_id, layer, IDU_ICHN_NUM);
		return -HB_DISP_INVALID_CHN_NO;
	}

	return hb_disp_get_display_done_id(idu_id);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_check_video_bufaddr_valid(size_t	  graphic_size,
						 uint32_t disp_layer_no)
{
	size_t			   channel_buf_size;
	uint32_t		   bpp;
	uint32_t		   disp_id, i;
	struct channel_base_cfg_s *channel_cfg;

	if (disp_layer_no >= (uint32_t)IDU_ICHN_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Layer number error (%d >= %d)\n", disp_layer_no, IDU_ICHN_NUM);
		return -HB_DISP_INVALID_CHN_NO;
	}
	if ((uint32_t)graphic_size > MAX_YUV_SIZE) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Input graphic size is too large (%lld > %d)\n", graphic_size, MAX_YUV_SIZE);
		return -HB_DISP_INVALID_PAR_RANGE;
	}
	for (i = 0; i < sizeof(disp_handle) / sizeof(disp_handle[0]); i++) {
		if (disp_handle[i] != NULL) {
			disp_id = i;
			break;
		}
	}
	if (i == sizeof(disp_handle) / sizeof(disp_handle[0])) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("disp not init, exit.\n");
		return -HB_DISP_NOT_INIT;
	}

	channel_cfg =
		&disp_handle[disp_id]->disp_cfg.channel_base_cfg[disp_layer_no];
	channel_buf_size = (size_t)channel_cfg->width * channel_cfg->height;
	bpp = hbmem_format_to_bpp((int32_t)channel_cfg->format);
	if (0u == bpp) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("error get channel format!\n");
		return -HB_DISP_INVALID_CHN_FMT;
	}
	channel_buf_size = ((size_t)channel_buf_size * bpp);
	if (channel_buf_size > graphic_size) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Graphic is unmatch with display layer.\n");
		return -HB_DISP_CHN_SIZE_LARGE_THAN_IMAGE_SIZE;
	}
	if (channel_buf_size < graphic_size) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("Graphic is larger than display channel\n");
		return -HB_DISP_CHN_SIZE_SMALL_THAN_IMAGE_SIZE;
	}

	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
HB_API int32_t hb_disp_check_video_bufaddr_valid_id(size_t   graphic_size,
						    uint32_t disp_layer_no,
						    uint32_t disp_id)
{
	size_t			   channel_buf_size;
	uint32_t		   bpp;
	struct channel_base_cfg_s *channel_cfg;
	int32_t ret = 0;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	if (disp_layer_no >= (uint32_t)IDU_ICHN_NUM) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Layer number error (%d >= %d)\n", disp_id, disp_layer_no, IDU_ICHN_NUM);
		return -HB_DISP_INVALID_CHN_NO;
	}
	if ((uint32_t)graphic_size > MAX_YUV_SIZE) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Input graphic size is too large (%lld > %d)\n", disp_id, graphic_size, MAX_YUV_SIZE);
		return -HB_DISP_INVALID_PAR_RANGE;
	}

	channel_cfg =
		&disp_handle[disp_id]->disp_cfg.channel_base_cfg[disp_layer_no];
	channel_buf_size = (size_t)channel_cfg->width * channel_cfg->height;
	bpp = hbmem_format_to_bpp((int32_t)channel_cfg->format);
	if (0u == bpp) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to get layer%d format %d info\n", disp_id, disp_layer_no, channel_cfg->format);
		return -HB_DISP_INVALID_CHN_FMT;
	}
	channel_buf_size = (size_t)(channel_buf_size * bpp);
	if (channel_buf_size > graphic_size) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Graphic is unmatch with display layer (%lld < %lld)\n", disp_id, graphic_size, channel_buf_size);
		return -HB_DISP_CHN_SIZE_LARGE_THAN_IMAGE_SIZE;
	}
	if (channel_buf_size < graphic_size) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Graphic is larger than display channel (%lld > %lld)\n", disp_id, graphic_size, channel_buf_size);
		return -HB_DISP_CHN_SIZE_SMALL_THAN_IMAGE_SIZE;
	}

	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_set_disp_oneshot_trigger_id(uint32_t disp_id)
{
	int32_t ret;
	vpf_ext_ctrl_t ext_ctrl;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	ext_ctrl.id = (uint32_t)DISPLAY_EXT_SET_ONESHOT_TRIG;
#ifdef __QNX__
	ext_ctrl.data_size = 0;
#endif
	ret = hbn_vnode_set_ctrl(disp_handle[disp_id]->idu_vnode_fd, &ext_ctrl);
	if (0 != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to trigger display one shot (ret = %d).\n", disp_id, ret);
		return -HB_DISP_ONESHOT_TRIG_FAIL;
	}

	return ret;
}
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
HB_API int32_t hb_disp_get_display_capture_crc_id(uint32_t disp_id, uint32_t *crc)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("Unsupport capture crc\n");
#else
	int32_t ret;
	vpf_ext_ctrl_t ext_ctrl;

	ret = hb_disp_precheck_common(disp_id);
	if (ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Check disp_id failed (ret = %d)\n", disp_id, ret);
		return ret;
	}

	ext_ctrl.id = (uint32_t)DISPLAY_EXT_GET_CAPTURE_CRC;
	ext_ctrl.arg = (void *)crc;
#ifdef __QNX__
	ext_ctrl.data_size = (int32_t)sizeof(crc);
#endif
	ret = hbn_vnode_get_ctrl(disp_handle[disp_id]->idu_vnode_fd, &ext_ctrl);
	if (0 != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		disp_err("[idu%d] Failed to get display crc (ret = %d)\n", disp_id, ret);
		return -HB_DISP_GET_DISP_DONE_FAIL;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_dbg("[idu%d] get crc  0x%x\n", disp_id, *crc);
#endif
	return 0;
}
