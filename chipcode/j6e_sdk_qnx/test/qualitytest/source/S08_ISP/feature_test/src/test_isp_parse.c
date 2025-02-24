/**
 * Copyright 2023 <Copyright hobot>
 * @brief Parse the isp json file
 * @date 28/11/2023
 * @author v-yuan.liu
 */

#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#include "test_isp_parse.h"

int32_t parse_calib_josn_file(vio_test_common_context_t *vio_ctx, calib_parameter_t *calib_parame) {
    FILE *fp = NULL;
    cJSON *json = NULL;
    cJSON *first_item = NULL;
    cJSON *second_item = NULL;
    cJSON *arrayItem = NULL;
    char *json_str = NULL;
    int32_t size = 0;
    char config_index[20];
    char value_index[20];
    int32_t value_num = 0;

    if ((fp = fopen(vio_ctx->tuning_cfg_file, "r")) == NULL) {
        test_vio_err("json_file is null.\n");
        return -1;
    }

    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    if (size == 0) {
        test_vio_err("json_file size(0)\n");
        fclose(fp);
        return -1;
    }

    json_str = (char *)malloc(size + 1);
    if (json_str == NULL) {
        test_vio_err("Failed to allocate memory for json_str\n");
        fclose(fp);
        return -1;
    }

    fread(json_str, 1, size, fp);
    fclose(fp);
    json_str[size] = '\0'; // Ensure null-terminated string

    json = cJSON_Parse(json_str);
    if (json == NULL) {
        test_vio_err("Failed to parse json_str\n");
        free(json_str);
        return -1;
    }

    snprintf(config_index, sizeof(config_index), "config_%d", vio_ctx->tuning_index);
    snprintf(value_index, sizeof(value_index), "value_%d", vio_ctx->tuning_val_index);

    first_item = cJSON_GetObjectItem(json, config_index);
    if (first_item == NULL) {
        test_vio_err("config_index %d is null.\n", vio_ctx->tuning_index);
        goto FREE_MEM;
    }

    memset(calib_parame, 0x00, sizeof(calib_parameter_t));

    second_item = cJSON_GetObjectItem(first_item, "name");
    if (second_item == NULL) {
        test_vio_err("config_index %d name is null.\n", vio_ctx->tuning_index);
        goto FREE_MEM;
    }
    snprintf(calib_parame->name, sizeof(calib_parame->name), "%s", second_item->valuestring);

    second_item = cJSON_GetObjectItem(first_item, "width");
    if (second_item == NULL) {
        test_vio_err("config_index %d width is null.\n", vio_ctx->tuning_index);
        goto FREE_MEM;
    }
    calib_parame->width = second_item->valueint;

    second_item = cJSON_GetObjectItem(first_item, "rows");
    if (second_item == NULL) {
        test_vio_err("config_index %d rows is null.\n", vio_ctx->tuning_index);
        goto FREE_MEM;
    }
    calib_parame->rows = second_item->valueint;

    second_item = cJSON_GetObjectItem(first_item, "cols");
    if (second_item == NULL) {
        test_vio_err("config_index %d cols is null.\n", vio_ctx->tuning_index);
        goto FREE_MEM;
    }
    calib_parame->cols = second_item->valueint;

    second_item = cJSON_GetObjectItem(first_item, value_index);
    if (second_item == NULL) {
        test_vio_err("config_index %d value_index %s is null.\n", vio_ctx->tuning_index, value_index);
        goto FREE_MEM;
    }

    value_num = calib_parame->rows * calib_parame->cols;

    switch (calib_parame->width) {
        case 1:
            calib_parame->value_u8 = (uint8_t *)malloc(value_num * sizeof(uint8_t));
            if (calib_parame->value_u8 == NULL) {
                test_vio_err("Failed to allocate memory for value_u8\n");
                goto FREE_MEM;
            }
            for (int32_t j = 0; j < value_num; j++) {
                arrayItem = cJSON_GetArrayItem(second_item, j);
                calib_parame->value_u8[j] = arrayItem->valueint;
            }
            break;
        case 2:
            calib_parame->value_u16 = (uint16_t *)malloc(value_num * sizeof(uint16_t));
            if (calib_parame->value_u16 == NULL) {
                test_vio_err("Failed to allocate memory for value_u16\n");
                goto FREE_MEM;
            }
            for (int32_t j = 0; j < value_num; j++) {
                arrayItem = cJSON_GetArrayItem(second_item, j);
                calib_parame->value_u16[j] = arrayItem->valueint;
            }
            break;
        case 4:
            calib_parame->value_u32 = (uint32_t *)malloc(value_num * sizeof(uint32_t));
            if (calib_parame->value_u32 == NULL) {
                test_vio_err("Failed to allocate memory for value_u32\n");
                goto FREE_MEM;
            }
            for (int32_t j = 0; j < value_num; j++) {
                arrayItem = cJSON_GetArrayItem(second_item, j);
                calib_parame->value_u32[j] = arrayItem->valueint;
            }
            break;
        default:
            test_vio_err("Invalid width %d\n", calib_parame->width);
            goto FREE_MEM;
    }

    test_vio_info("calib_cfg name: %s\n", calib_parame->name);
    test_vio_info("calib_cfg width: %d\n", calib_parame->width);
    test_vio_info("calib_cfg rows: %d\n", calib_parame->rows);
    test_vio_info("calib_cfg cols: %d\n", calib_parame->cols);

FREE_MEM:
    if (json_str) {
        free(json_str);
    }
    if (json) {
        cJSON_Delete(json);
    }

    return 0;
}


int32_t parse_command_josn_file(vio_test_common_context_t  *vio_ctx,
				command_parameter_t *command_parame)
{
	FILE   *fp = NULL;
	cJSON  *json;
	cJSON  *first_item;
	cJSON  *second_item;
	char   *json_str;
	int32_t size;
	char	config_index[10];
	char	value_index[10];

	if (NULL != (fp = fopen(vio_ctx->tuning_cfg_file, "r"))) {
		fseek(fp, 0, SEEK_END);
		size = ftell(fp);
		fseek(fp, 0, SEEK_SET);
		if (size == 0) {
			test_vio_err("josn_file size(0) \n");
			fclose(fp);
			return -1;
		}
		json_str = (char *)malloc(size * sizeof(char) + 1);
		fread(json_str, 1, size, fp);
	} else {
		test_vio_err("json_file is null.\n");
		return -1;
	}
	json = cJSON_Parse(json_str);

	snprintf(config_index, sizeof(char) * 10, "%s_%d", "config",
		 vio_ctx->tuning_index);
	snprintf(value_index, sizeof(char) * 10, "%s_%d", "value",
		 vio_ctx->tuning_val_index);

	first_item = cJSON_GetObjectItem(json, config_index);
	if (first_item == NULL) {
		test_vio_err("config_index %d is null.\n",
			      vio_ctx->tuning_index);
		goto FREE_MEM;
	}
	memset(command_parame, 0x00, sizeof(command_parameter_t));
	second_item = cJSON_GetObjectItem(first_item, "command");
	if (second_item == NULL) {
		test_vio_err("config_index %d command is null.\n",
			      vio_ctx->tuning_index);
		goto FREE_MEM;
	}
	command_parame->command = second_item->valueint;

	second_item = cJSON_GetObjectItem(first_item, "section");
	if (second_item == NULL) {
		test_vio_err("config_index %d section is null.\n",
			      vio_ctx->tuning_index);
		goto FREE_MEM;
	}
	command_parame->section = second_item->valueint;

	second_item = cJSON_GetObjectItem(first_item, value_index);
	if (second_item == NULL) {
		test_vio_err("config_index %d value_index %s is null.\n",
			      vio_ctx->tuning_index, value_index);
		goto FREE_MEM;
	}
	command_parame->value = second_item->valueint;

	test_vio_info("command_cfg command: %d\n", command_parame->command);
	test_vio_info("command_cfg section: %d\n", command_parame->section);
	test_vio_info("command_cfg value: %d\n", command_parame->value);

FREE_MEM:
	if (fp)
		fclose(fp);
	if (json_str) {
		free(json_str);
		json_str = NULL;
	}
	if (json)
		cJSON_Delete(json);

	return 0;
}

int32_t parse_hard_josn_file(vio_test_common_context_t *vio_ctx, hardware_parameter_t *hardware_parame) {
    FILE *fp = NULL;
    cJSON *json = NULL;
    cJSON *first_item = NULL;
    cJSON *second_item = NULL;
    char *json_str = NULL;
    int32_t size;
    char config_index[10];
    char value_index[10];
    int array_size;

    // Initialize json variable to NULL
    json = NULL;

    if (NULL != (fp = fopen(vio_ctx->tuning_cfg_file, "r"))) {
        fseek(fp, 0, SEEK_END);
        size = ftell(fp);
        fseek(fp, 0, SEEK_SET);
        if (size == 0) {
            test_vio_err("json_file size(0) \n");
            fclose(fp);
            return -1;
        }
        json_str = (char *)malloc(size * sizeof(char) + 1);
        if (json_str == NULL) {
            test_vio_err("Memory allocation failed for json_str.\n");
            fclose(fp);
            return -1;
        }
        fread(json_str, 1, size, fp);
        json_str[size] = '\0'; // Null-terminate the JSON string
    } else {
        test_vio_err("json_file is null.\n");
        return -1;
    }

    json = cJSON_Parse(json_str);
    if (json == NULL) {
        test_vio_err("Failed to parse JSON.\n");
        goto FREE_MEM;
    }

    snprintf(config_index, sizeof(config_index), "config_%d", vio_ctx->tuning_index);
    snprintf(value_index, sizeof(value_index), "value_%d", vio_ctx->tuning_val_index);

    first_item = cJSON_GetObjectItem(json, config_index);
    if (first_item == NULL) {
        test_vio_err("config_index %d is null.\n", vio_ctx->tuning_index);
        goto FREE_MEM;
    }

    second_item = cJSON_GetObjectItem(first_item, "name");
    if (second_item == NULL) {
        test_vio_err("config_index %d name is null.\n", vio_ctx->tuning_index);
        goto FREE_MEM;
    }
    snprintf(hardware_parame->name, sizeof(hardware_parame->name), "%s", second_item->valuestring);

    second_item = cJSON_GetObjectItem(first_item, "rows");
    if (second_item == NULL) {
        test_vio_err("config_index %d rows is null.\n", vio_ctx->tuning_index);
        goto FREE_MEM;
    }
    hardware_parame->rows = second_item->valueint;

    second_item = cJSON_GetObjectItem(first_item, value_index);
    if (second_item == NULL) {
        test_vio_err("value_index %d is null.\n", vio_ctx->tuning_val_index);
        goto FREE_MEM;
    }

    array_size = cJSON_GetArraySize(second_item);
    test_vio_info("Array size in JSON: %d\n", array_size);

    if (hardware_parame->rows == 1) {
        cJSON *arrayItem = cJSON_GetArrayItem(second_item, 0);
        if (arrayItem == NULL) {
            test_vio_err("Array item 0 is null.\n");
            goto FREE_MEM;
        }
        hardware_parame->value = arrayItem->valueint;
        test_vio_info("value: %u\n", hardware_parame->value);
    } else {
        hardware_parame->value_s = (uint32_t *)malloc(hardware_parame->rows * sizeof(uint32_t));
        if (hardware_parame->value_s == NULL) {
            test_vio_err("Memory allocation failed for value_s.\n");
            goto FREE_MEM;
        }
        for (int32_t j = 0; j < (int32_t)hardware_parame->rows; j++) {
            cJSON *arrayItem = cJSON_GetArrayItem(second_item, j);
            if (arrayItem == NULL) {
                test_vio_err("Array item %d is null.\n", j);
                goto FREE_MEM;
            }
            hardware_parame->value_s[j] = arrayItem->valueint;
            test_vio_info("value_s[%d]: %u\n", j, hardware_parame->value_s[j]);
        }
    }

    test_vio_info("hardware_cfg name: %s\n", hardware_parame->name);

FREE_MEM:
     // Check if resources need to be freed
        if (fp)
            fclose(fp);
        if (json_str) {
            free(json_str);
            json_str = NULL;
        }
    
    if (json)
        cJSON_Delete(json);

    return 0;
}




int32_t parse_isp_json(vio_test_common_context_t *vio_ctx,
		       test_isp_tuning_t  *tuning_ctx)
{
	cJSON  *json;
	cJSON  *first_item;
	cJSON  *second_item;
	cJSON  *item;
	FILE   *fp = NULL;
	char   *json_str;
	int32_t size;
	char	config_index[10];

	if (NULL != (fp = fopen(vio_ctx->isp_cfg_file, "r"))) {
		fseek(fp, 0, SEEK_END);
		size = ftell(fp);
		fseek(fp, 0, SEEK_SET);
		if (size == 0) {
			test_vio_err("isp_josn size(0) \n");
			fclose(fp);
			return -1;
		}
		json_str = (char *)malloc(size * sizeof(char) + 1);
		fread(json_str, 1, size, fp);
	} else {
		test_vio_err("isp_cfg json_file is null.\n");
		return -1;
	}
	json = cJSON_Parse(json_str);

	snprintf(config_index, sizeof(char) * 10, "%s_%d", "config",
		 vio_ctx->isp_index);

	first_item = cJSON_GetObjectItem(json, config_index);
	if (first_item == NULL) {
		test_vio_err("config_index %d is null.\n", vio_ctx->isp_index);
		goto FREE_MEM;
	}
	// module_ctrl
	memset(&tuning_ctx->unModCtrl, 0x00, sizeof(isp_module_ctrl_u));
	second_item = cJSON_GetObjectItem(first_item, "module_ctrl");
	if (second_item != NULL) {
		tuning_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key =
		strtol(second_item->valuestring, NULL, 16);
		tuning_ctx->unModCtrl.isp_module_ctrl_reg2.u32Key =
		strtol(second_item->valuestring, NULL, 16);
	}else{
		test_vio_warn("config_index %d module_ctrl is null.\n",
			      vio_ctx->isp_index);
	}
	// cmd_api
	second_item = cJSON_GetObjectItem(first_item, "cmd_api");
	if (second_item == NULL) {
		test_vio_warn("config_index %d cmd_api is null.\n",
			      vio_ctx->isp_index);
	}
	item = cJSON_GetObjectItem(second_item, "cmd_dir");
	if (item != NULL) {
		tuning_ctx->cmd_api.dir = (isp_cmd_dir_e)item->valueint;
	}else{
		test_vio_warn("config_index %d cmd_dir is null.\n",
			      vio_ctx->isp_index);
	}
	item = cJSON_GetObjectItem(second_item, "cmd_type");
	if (item != NULL) {
		tuning_ctx->cmd_api.cmd_type = (isp_cmd_type_e)item->valueint;
	}else{
		test_vio_warn("config_index %d cmd_type is null.\n",
			      vio_ctx->isp_index);
	}
	item = cJSON_GetObjectItem(second_item, "cmd");
	if (item != NULL) {
		tuning_ctx->cmd_api.cmd =
		(isp_cmd_e)strtol(item->valuestring, NULL, 16);
	}else{
		test_vio_warn("config_index %d cmd is null.\n",
			      vio_ctx->isp_index);
	}
	item = cJSON_GetObjectItem(second_item, "set_value");
	if (item != NULL) {
		tuning_ctx->cmd_api.set_value = strtol(item->valuestring, NULL, 16);
	}else{
		test_vio_warn("config_index %d set_value is null.\n",
			      vio_ctx->isp_index);
	}

	// set_ae_info
	second_item = cJSON_GetObjectItem(first_item, "set_ae_info");
	if (second_item == NULL) {
		test_vio_warn("config_index %d second_item is null.\n",
			      vio_ctx->isp_index);
	}
	item = cJSON_GetObjectItem(second_item, "ae_exposure");
	if (item != NULL) {
		tuning_ctx->ae_info.ae_exposure = item->valueint;
	}else{
		test_vio_warn("config_index %d ae_exposure is null.\n",
			      vio_ctx->isp_index);
	}
	
	item = cJSON_GetObjectItem(second_item, "again");
	if (item != NULL) {
		tuning_ctx->ae_info.again = item->valueint;
	}else{
		test_vio_warn("config_index %d again is null.\n",
			      vio_ctx->isp_index);
	}
	
	item = cJSON_GetObjectItem(second_item, "dgain");
	if (item != NULL) {
		tuning_ctx->ae_info.dgain = item->valueint;
	}else{
		test_vio_warn("config_index %d dgain is null.\n",
			      vio_ctx->isp_index);
	}
	item = cJSON_GetObjectItem(second_item, "ispgain");
	if (item != NULL) {
		tuning_ctx->ae_info.ispgain = item->valueint;
	}else{
		test_vio_warn("config_index %d ispgain is null.\n",
			      vio_ctx->isp_index);
	}
	item = cJSON_GetObjectItem(second_item, "sys_exposure");
	if (item != NULL) {
		tuning_ctx->ae_info.sys_exposure = item->valueint;

	}else{
		test_vio_warn("config_index %d sys_exposure is null.\n",
			      vio_ctx->isp_index);
	}
	// set_awb_info
	second_item = cJSON_GetObjectItem(first_item, "set_awb_info");
	if (second_item == NULL) {
		test_vio_warn("config_index %d set_awb_info is null.\n",
			      vio_ctx->isp_index);
	}
	item = cJSON_GetObjectItem(second_item, "rgain");
	if (item != NULL) {
		tuning_ctx->awb_info.rgain = item->valueint;
	}else{
		test_vio_warn("config_index %d rgain is null.\n",
			      vio_ctx->isp_index);
	}
	item = cJSON_GetObjectItem(second_item, "bgain");
	if (item != NULL) {
		tuning_ctx->awb_info.bgain = item->valueint;
	}else{
		test_vio_warn("config_index %d bgain is null.\n",
			      vio_ctx->isp_index);

	}
	item = cJSON_GetObjectItem(second_item, "cct");
	if (item != NULL) {
		tuning_ctx->awb_info.cct = item->valueint;
	}else{
		test_vio_warn("config_index %d cct is null.\n",
			      vio_ctx->isp_index);

	}
	// hist_thresh_info
	second_item = cJSON_GetObjectItem(first_item, "hist_thresh");
	if (second_item == NULL) {
		test_vio_warn("config_index %d hist_thresh is null.\n",
			      vio_ctx->isp_index);
	}
	item = cJSON_GetObjectItem(second_item, "hist_01");
	if (item != NULL) {
		tuning_ctx->hist_thresh_info.hist_01 = item->valueint;
	}else{
		test_vio_warn("config_index %d hist_01 is null.\n",
			      vio_ctx->isp_index);

	}
	item = cJSON_GetObjectItem(second_item, "hist_12");
	if (item != NULL) {
		tuning_ctx->hist_thresh_info.hist_12 = item->valueint;
	}else{
		test_vio_warn("config_index %d hist_12 is null.\n",
			      vio_ctx->isp_index);

	}
	item = cJSON_GetObjectItem(second_item, "hist_34");
	if (item != NULL) {
		tuning_ctx->hist_thresh_info.hist_34 = item->valueint;
	}else{
		test_vio_warn("config_index %d hist_34 is null.\n",
			      vio_ctx->isp_index);
	}
	item = cJSON_GetObjectItem(second_item, "hist_45");
	if (item != NULL) {
		tuning_ctx->hist_thresh_info.hist_45 = item->valueint;
	}else{
		test_vio_warn("config_index %d hist_45 is null.\n",
			      vio_ctx->isp_index);
	}
	// debug print
	test_vio_info("unModCtrl.isp_module_ctrl_reg1.u32Key: %#x \
	unModCtrl.isp_module_ctrl_reg2.u32Key: %#x\n",
			tuning_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key, \
			tuning_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key);
	dbg_cmd_api(0, &tuning_ctx->cmd_api);
	dbg_ae_info(0, &tuning_ctx->ae_info);
	dbg_awb_info(0, &tuning_ctx->awb_info);
	test_vio_info("hist_01: %d\n", tuning_ctx->hist_thresh_info.hist_01);
	test_vio_info("hist_12: %d\n", tuning_ctx->hist_thresh_info.hist_12);
	test_vio_info("hist_34: %d\n", tuning_ctx->hist_thresh_info.hist_34);
	test_vio_info("hist_45: %d\n", tuning_ctx->hist_thresh_info.hist_45);

FREE_MEM:
	if (fp)
		fclose(fp);
	if (json_str) {
		free(json_str);
		json_str = NULL;
	}
	if (json)
		cJSON_Delete(json);

	return 0;
}

int32_t parse_vps_json(vio_test_common_context_t *vio_ctx, test_isp_context_t *isp_ctx)
{
	FILE   *fp = NULL;
	cJSON  *json;
	char   *json_str;
	int32_t size;
	int32_t j = 0;
	int32_t i = 0;
	cJSON  *arrayItem;
	cJSON  *first_item;
	//cJSON  *second_item;

	if (NULL != (fp = fopen(vio_ctx->vpm_cfg_file, "r"))) {
		fseek(fp, 0, SEEK_END);
		size = ftell(fp);
		fseek(fp, 0, SEEK_SET);
		if (size == 0) {
			test_vio_err("vps_josn size(0) \n");
			fclose(fp);
			return -1;
		}
		json_str = (char *)malloc(size * sizeof(char) + 1);
		fread(json_str, 1, size, fp);
	} else {
		test_vio_err("vps_cfg json_file is null.\n");
		return -1;
	}
	json = cJSON_Parse(json_str);
	// j = cJSON_GetArraySize(json);

	for (i = 0; i < (int32_t)(FIRMWARE_CONTEXT_NUMBER); i++) {
		memset(&isp_ctx[i], 0x00, sizeof(test_isp_context_t));
		if (vio_ctx->vio_pipe_mask & BIT(i)) {
			// for pipe discontinuity scenarios
			arrayItem = cJSON_GetArrayItem(json, j);
			if (arrayItem == NULL) {
				test_vio_err("pipe_id(%d) cfg is null.\n", i);
				goto FREE_MEM;
			}
			first_item =
				cJSON_GetObjectItem(arrayItem, "isp_node0");
			// optional
			if (first_item) {
				cJSON *item = cJSON_GetObjectItem(
					first_item, "isp_stream_output");
				isp_ctx[i].stream_output_format =
					item->valueint;
				item = cJSON_GetObjectItem(
					first_item, "isp_dma_output_format");
				isp_ctx[i].dma_output_format = item->valueint;
				test_vio_info(
					"isp_ctx[%d].isp_stream_output = %d\n",
					i, isp_ctx[i].stream_output_format);
				test_vio_info(
					"isp_ctx[%d].dma_output_format = %d\n",
					i, isp_ctx[i].dma_output_format);
			}
			first_item =
				cJSON_GetObjectItem(arrayItem, "pym_node0");
			// optional
			if (first_item) {
				cJSON *second_item = cJSON_GetObjectItem(
					first_item, "common");
				cJSON *item = cJSON_GetObjectItem(second_item,
								  "pym_mode");
				isp_ctx[i].pym_mode = item->valueint;
				test_vio_info("isp_ctx[%d].pym_mode = %d\n",
						i, isp_ctx[i].pym_mode);
			}
			j++;
		}
	}

FREE_MEM:
	if (fp)
		fclose(fp);
	if (json_str) {
		free(json_str);
		json_str = NULL;
	}
	if (json)
		cJSON_Delete(json);

	return 0;
}