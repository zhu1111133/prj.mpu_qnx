/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include "inc/main_gdc_feedback.h"
#include "inc/gdc_json_parser.h"

char g_vpm_config[PATH_MAX] = "no input vpm json";
char g_gdc_config[PATH_MAX] = "no input gdc json";
char g_yuv_file[PATH_MAX] = "no input yuv file";

int g_gdc_default_pipe = 0;
int g_yuv_x_size = 0;
int g_yuv_y_size = 0;
int g_gdc_show = 0;
int g_gdc_save = 0;
static int g_gdc_process_status = 1;

static void get_exit_signal(int signal) {
    if (signal == SIGINT) {
        gdc_print_info("\nCtrl+C Exit gdc test...\n");
        g_gdc_process_status = 0;
    }
}

static int gdc_cfg_bin_gen(const char *layout_file, char* config_file, void **cfg_buf, uint64_t *config_size)
{
    int ret = 0;
    window_t* windows = NULL;
    uint32_t  wnd_num = 0;
    int32_t json_sz = 0;
    char* json = NULL;
    FILE* file = NULL;
    param_t gdc_param = {0};

    if (layout_file == NULL || config_file == NULL || cfg_buf == NULL || config_size == NULL) {
        gdc_print_err("Invalid parameter: layout_file(%p), config_file(%p), cfg_buf(%p), config_size(%p),\n",
                      layout_file, config_file, cfg_buf, config_size);
        return -1;
    }

    file = fopen(layout_file, "r");
    if (!file) {
        gdc_print_err("Can't open gdc layout file %s\n", layout_file);
        return -1;
    }

    ret = fseek(file, 0, SEEK_END);
    if (ret != 0) {
        gdc_print_err("fseek failed with return value %d\n", ret);
        ret = -1;
        goto clean;
    }

    json_sz = ftell(file);
    if (json_sz < 0) {
        gdc_print_err("ftell failed with return value %d\n", json_sz);
        ret = -1;
        goto clean;
    }

    json = (char*)calloc(sizeof(char),json_sz + 1);
    if (json == NULL) {
        gdc_print_err("No enough space for %d\n", json_sz);
        ret = -1;
        goto clean;
    }

    rewind(file);

    if (json_sz != fread(json, sizeof(char), json_sz, file)) {
        ret = -1;
        goto clean;
    }

    fclose(file);
    file = NULL;

    if (gdc_parse_json(json, &gdc_param, &windows, &wnd_num)) {
        gdc_print_err("ERROR: Can't process json\n");
        ret = -1;
        goto clean;
    }

    if(gdc_param.format == FMT_UNKNOWN) {
        gdc_print_err("Can't process json: unknown frame format.\n");
        ret = -1;
        goto clean;
    }

    if(wnd_num == 0) {
        gdc_print_err("Warning: no windows are specified.\n");
        ret = -1;
        goto clean;
    }

    ret = hb_vio_gen_gdc_cfg(&gdc_param,
                            windows,
                            wnd_num,
                            cfg_buf,
                            config_size);
    if (ret != 0) {
        gdc_print_err("hb_vio_gen_gdc_cfg failed with returned value %d.\n", ret);
        ret = -1;
        goto clean;
    }

    file = fopen(config_file, "wb");
    if (file == NULL) {
        gdc_print_err("fopen %s file failed.\n", config_file);
        ret = -1;
        goto clean;
    }

    fwrite(*cfg_buf, sizeof(char), *config_size, file);

    gdc_print_info("gdc gen cfg_buf %p, size %lu \n", *cfg_buf, *config_size);

clean:
    if (file)
        fclose(file);
    if (json)
        free(json);
    if (windows)
        gdc_parse_json_clean(&windows, wnd_num);

    return ret;
}

static int gdc_cfg_bin_update(uint32_t pipe_id, const char *layout_file)
{
	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	ret = gdc_cfg_bin_gen(layout_file, (char *)"./gdc.bin", (void **)&cfg_buf, &config_size);  // NOLINT

	if (ret == 0) {
		gdc_print_info("pipe(%u) cfg_buf(%p) size(%lu)\n",
					pipe_id, cfg_buf, config_size);
		ret = hb_vio_set_gdc_cfg(pipe_id, cfg_buf, config_size);
		if (cfg_buf) {
			hb_vio_free_gdc_cfg(cfg_buf);
			gdc_print_info("free config_buf %p size(%lu). \n", cfg_buf, config_size);
			cfg_buf = NULL;
		}
		if (ret < 0) {
			gdc_print_err("gdc cfg bin set failed.\n");
			return -1;
		}
	} else {
		gdc_print_err("gdc cfg bin gen failed.\n");
		return -1;
	}
	gdc_print_info("pipe(%u)gdc bin update done.File %s size %lu\n", pipe_id, layout_file, config_size);
	hb_vio_free_gdc_cfg(cfg_buf);
	return ret;
}

int gdc_correction_judgement_gdcfeedback_sample(void)
{
	int ret = OK;
    hb_vio_buffer_t src_buf = {0};
	hb_vio_buffer_t dst_gdc_buf = {0};

	/* 1. init vps */
	ret = hb_vio_init(g_vpm_config);
	if (ret < 0) {
		gdc_print_err("hb_vio_init err\n");
		goto err1;
	}
	ret = hb_vio_start_pipeline(g_gdc_default_pipe);
	if (ret < 0) {
		gdc_print_err("vpm start %d err!, ret = %d\n", g_gdc_default_pipe, ret);
		goto err1;
	}

	/* 2. init gdc and set gdc */
	ret = gdc_cfg_bin_update(g_gdc_default_pipe, g_gdc_config);
	if (ret < 0) {
		gdc_print_err("gdc_cfg_bin_update err\n");
		return -1;
	}

	/* 3. start gdc process */
	do {
		// get src buf from vpm
		ret = hb_vio_get_data(g_gdc_default_pipe, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
		if (ret < 0) {
			gdc_print_err("vio get gdc_buffer fail,pipeline=%d\n", g_gdc_default_pipe);
			usleep(300 * 1000);
			continue;
		}
		// push yuv data to src_buf
		int img_size = g_yuv_x_size * g_yuv_y_size;
		read_yuv420_file(g_yuv_file,
				src_buf.img_addr.addr[0],
				src_buf.img_addr.addr[1],
				img_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[0], src_buf.img_info.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[1], src_buf.img_info.size[1]);

		// run gdc
		ret = hb_vio_run_gdc(g_gdc_default_pipe, &src_buf, &dst_gdc_buf, 0);
		if (ret < 0) {
			gdc_print_err("hb_vio_run_gdc error! ret = %d\n", ret);
			return -1;
		}

		// show or save buf
		gdc_dst_show_and_save(&src_buf, &dst_gdc_buf);

		// free buffer
		hb_vio_free_gdcbuf(g_gdc_default_pipe, &src_buf);
		hb_vio_free_gdcbuf(g_gdc_default_pipe, &dst_gdc_buf);
		usleep(100);
	} while(g_gdc_process_status == 1 && g_gdc_show ==1);

err1:
	// free buf
	ret = hb_vio_deinit();
	if (ret < 0) {
		gdc_print_err("hb_vin_deinit err\n");
		return ERR;
	}

	return ret;
}

int main(int argc, char *argv[])
{
    int ret = 0, size = 0, i = 0, index = 0;

	signal(SIGINT, get_exit_signal);

	// get opts
    ret = get_opts_for_gdc(argc, argv);
    if (ret < 0) {
        gdc_print_err("get opts err!\n");
        return ERR;
    }
	
	ret = gdc_correction_judgement_gdcfeedback_sample();
	if (ret < 0) {
		gdc_print_err("gdc_feedback execution error occurred!, ret = %d\n", ret);
		return ERR;
	}

    return ret;
}

