/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <fcntl.h>
#include <unistd.h>
#include <getopt.h>
#include <dirent.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <limits.h>

#include "gdc_json_parser.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hbn_vpf_data_info.h"
#include "hb_mem_mgr.h"

#define RUN_OK  (0)
#define RUN_ERR (-1)

#define gdc_print_err(format, ...) printf("[ERR] gdc: " format, ##__VA_ARGS__)
#define gdc_print_info(format, ...) printf("[INFO] gdc: " format, ##__VA_ARGS__)
#define gdc_print_dbg(format, ...) printf("[DBG] gdc: " format, ##__VA_ARGS__)

char g_cam_config[PATH_MAX] = "no input cam json";    // cam config_file
char g_vpm_config[PATH_MAX] = "no input vpm json";
char g_gdc_config[PATH_MAX] = "no input gdc json";
char g_yuv_file[PATH_MAX] = "no input yuv file";
int g_cam_index = 0;          // cam index --> mipi host/dev
int g_gdc_mode = 0;           // gdc_mode: 0-from file 1-from cam
int g_gdc_default_pipe = 0;
int g_yuv_x_size = 0;
int g_yuv_y_size = 0;
int g_out_x_size = 0;
int g_out_y_size = 0;
int g_gdc_show = 0;
int g_gdc_save = 0;
int g_loop_count = 0;
static int g_gdc_process_status = 1;
int g_gdc_degree = 0;

static void get_exit_signal(int signal);
static int get_opts_for_gdc(int argc, char *argv[]);
static int gdc_gdcfeedback_sample(void);

int main(int argc, char *argv[])
{
    int ret = EXIT_SUCCESS;

    signal(SIGINT, get_exit_signal);

    // get opts
    ret = get_opts_for_gdc(argc, argv);
    if (ret < 0) {
        gdc_print_err("get opts err!\n");
        return EXIT_FAILURE;
    }

    ret = gdc_gdcfeedback_sample();
    if (ret < 0) {
        gdc_print_err("gdc test err!test mode = %d, ret = %d\n", g_gdc_mode, ret);
        return EXIT_FAILURE;
    }

    return ret;
}

static void get_exit_signal(int signal)
{
    if (signal == SIGINT) {
        gdc_print_info("\nCtrl+C Exit gdc test...\n");
        g_gdc_process_status = 0;
    }
}

static void print_opts(const char *prog)
{
    printf("\n**********************show help**********************\n");
    printf("Usage: %s \n", prog);
    puts("  -v --vpm_config_file          vpm.json\n"
         "  -g --gdc_config_file          gdc.json\n"
         "  -p --cam_default_pipe         configure the default pipeline id\n"
         "  -y --input_yuv_img_file       input yuv420sp file\n"
         "  -l --loop_count               loop count for every pipe running\n"
         "  -s --save_to_yuvfile          0: off, 1: save 1 yuv file\n"
         "  -d --degree_config            degree of rotation\n"
         "Example: \n"
         "   ./gdc_sample -v vpm.json -g gdc.json -y 1080p.yuv -p 0 -l 10 -s 1 -d 0\n");
         printf("********************show help end********************\n");
    exit(EXIT_FAILURE);
}

int get_opts_for_gdc(int argc, char *argv[])
{
    int ret = RUN_OK;

    if (argc < 2) {
        print_opts(argv[0]);
        return RUN_ERR;
    }

    while (true) {
        static const char short_options[] =
        "v:g:y:p:l:s:d:";
        static const struct option long_options[] = {
            {"vpm_config_file",     1, 0, 'v'},
            {"gdc_config_file",     1, 0, 'g'},
            {"input_yuv_img_file",  1, 0, 'y'},
            {"cam_default_pipe",    1, 0, 'p'},
            {"loop_count",          1, 0, 'l'},
            {"save_to_yuvfile",     1, 0, 's'},
            {"degree_config",     1, 0, 'd'},
            {NULL, 0, 0, 0},
        };

        int cmd_ret;
        cmd_ret =
            getopt_long(argc, argv, short_options, long_options, NULL);
        if (cmd_ret == -1) {
            break;
        }

        switch (cmd_ret) {
        case 'v':
            realpath(optarg, g_vpm_config);
            // printf("vpm_config_file = %s\n", g_vpm_config);
            break;
        case 'g':
            realpath(optarg, g_gdc_config);
            // printf("gdc_config_file = %s\n", g_gdc_config);
            break;
        case 'y':
            realpath(optarg, g_yuv_file);
            // printf("yuv_file = %s\n", g_yuv_file);
            break;
        case 'p':
            g_gdc_default_pipe = atoi(optarg);
            // printf("cam_default_pipe = %d\n", g_gdc_default_pipe);
            break;
        case 'l':
            g_loop_count = atoi(optarg);
            // printf("g_loop_count = %d\n", g_loop_count);
            break;
        case 's':
            g_gdc_save = atoi(optarg);
            // printf("save_to_yuvfile = %d\n", g_gdc_save);
            break;
        case 'd':
            g_gdc_degree = atoi(optarg);
            // printf("save_to_yuvfile = %d\n", g_gdc_save);
            break;
        default:
            print_opts(argv[0]);
            break;
        }
    }

    return ret;
}

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1,
                     unsigned int size, unsigned int size1)
{
    int ret = RUN_OK;
    FILE *yuvFd = NULL;
    char *buffer = NULL;

    yuvFd = fopen(filename, "w+");

    if (yuvFd == NULL) {
        gdc_print_err("open(%s) fail", filename);
        return RUN_ERR;
    }

    buffer = (char *)malloc(size + size1);  // NOLINT
    if (buffer == NULL) {
        gdc_print_err("ERR:malloc file");
        ret = RUN_ERR;
        goto clean;
    }

    memcpy(buffer, srcBuf, size);
    memcpy(buffer + size, srcBuf1, size1);

    if (fwrite(buffer, 1, size + size1, yuvFd) <= 0u) {
        gdc_print_err("fwrite less than 0.\n");
        ret = RUN_ERR;
        goto clean;
    }

    if (fflush(yuvFd)) {
        gdc_print_err("fflush failed for %s\n", filename);
        ret = RUN_ERR;
        goto clean;
    }

    gdc_print_dbg("filedump(%s, size(%d) is successed\n", filename, size);

clean:
    if (yuvFd)
        fclose(yuvFd);
    if (buffer)
        free(buffer);

    return ret;
}

int read_yuv420_file(const char *filename, char *addr0, char *addr1, uint32_t y_size, bool y_2_byties)
{
    int ret = RUN_OK;
    uint32_t uv_size = y_size / 2;
    char *buffer = NULL;
    FILE *file_fd = NULL;

    if (filename == NULL || addr0 == NULL || y_size == 0) {
        gdc_print_err("ERR(%s):null param.\n", __func__);
        return RUN_ERR;
    }

    if (y_2_byties) {
        uv_size /= 2;
    }

    file_fd = fopen(filename, "r");
    if (file_fd == NULL) {
        gdc_print_err("ERR(%s):open(%s) fail\n", __func__, filename);
        ret = RUN_ERR;
        goto clean;
    }

    buffer = (char *)malloc(y_size + uv_size);
    if (buffer == NULL) {
        gdc_print_err("ERR:malloc file");
        ret = RUN_ERR;
        goto clean;
    }

    if (fread(buffer, 1, y_size, file_fd) != y_size) {
        gdc_print_err("read bin(%s) to addr fail\n", filename);
        ret = RUN_ERR;
        goto clean;
    }

    if (fread(buffer + y_size, sizeof(char), uv_size, file_fd) != uv_size) {
        gdc_print_err("read bin(%s) to addr fail\n", filename);
        ret = RUN_ERR;
        goto clean;
    }

    memcpy(addr0, buffer, y_size);
    memcpy(addr1, buffer + y_size, uv_size);

    if (fflush(file_fd)) {
        gdc_print_err("read bin(%s) to addr fail\n", filename);
        ret = RUN_ERR;
        goto clean;
    }

    gdc_print_dbg("(%s):file read(%s), y_size(%d), uv_size(%d)\n", __func__, filename, y_size, uv_size);

clean:
    if (file_fd)
        fclose(file_fd);
    if (buffer)
        free(buffer);

    return ret;
}

int gdc_dst_show_and_save(hb_vio_buffer_t* src_buf, hb_vio_buffer_t* dst_buf, int loop_cnt)
{
    int ret = RUN_OK;
    char file_name[100] = {0};

    if (loop_cnt <= g_gdc_save) {
        snprintf(file_name, sizeof(file_name),
                "./gdc_out_%dx%d_%d.yuv",
                dst_buf->img_addr.stride_size,
                dst_buf->img_addr.height, loop_cnt);
        ret = dumpToFile2plane(file_name,
                               dst_buf->img_addr.addr[0],
                               dst_buf->img_addr.addr[1],
                               dst_buf->img_info.size[0],
                               dst_buf->img_info.size[1]);
        if (ret != RUN_OK) {
            gdc_print_err("dumpToFile2plane failed with returned value: %d\n", ret);
            return RUN_ERR;
        }

        if (dst_buf->img_info.img_format != HB_YUV420SP) {
            char* y8bit_mem = NULL;
            uint32_t y8bti_size = dst_buf->img_info.size[0] / 2;

            y8bit_mem = malloc(y8bti_size);
            if (y8bit_mem == NULL) {
                gdc_print_err("malloc failed to alloc buffer %d\n", y8bti_size);
                return RUN_ERR;
            }

            for (int i = 0; i < y8bti_size; ++i) {
                // y8bit_mem[i] = dst_buf->img_addr.addr[0][2 * i + 1];
                y8bit_mem[i] = (char)(((uint16_t *)(dst_buf->img_addr.addr[0]))[i] >> 8);
            }

            memset(file_name, 0, 100);
            snprintf(file_name, sizeof(file_name),
                    "./gdc_out_%dx%d_y8bit_%d.yuv",
                    dst_buf->img_addr.stride_size / 2,
                    dst_buf->img_addr.height, loop_cnt);
            ret = dumpToFile2plane(file_name,
                                   y8bit_mem,
                                   dst_buf->img_addr.addr[1],
                                   y8bti_size,
                                   dst_buf->img_info.size[1]);

            free(y8bit_mem);
        }
    }

    return ret;
}

static int gdc_cfg_bin_gen(const char *layout_file, char* config_file, void **cfg_buf, uint64_t *config_size)
{
    int ret = RUN_OK;
    window_t* windows = NULL;
    uint32_t  wnd_num = 0;
    int32_t json_sz = 0;
    char* json = NULL;
    FILE* file = NULL;
    param_t gdc_param = {0};
    vio_buf_info_t gdc_buf_info = {0};
    uint32_t stride_multiplier = 1u;

    if (layout_file == NULL || config_file == NULL || cfg_buf == NULL || config_size == NULL) {
        gdc_print_err("Invalid parameter: layout_file(%p), config_file(%p), cfg_buf(%p), config_size(%p),\n",
                      layout_file, config_file, cfg_buf, config_size);
        return RUN_ERR;
    }

    file = fopen(layout_file, "r");
    if (!file) {
        gdc_print_err("Can't open gdc layout file %s\n", layout_file);
        return RUN_ERR;
    }

    ret = fseek(file, 0, SEEK_END);
    if (ret != 0) {
        gdc_print_err("fseek failed with return value %d\n", ret);
        ret = RUN_ERR;
        goto clean;
    }

    json_sz = ftell(file);
    if (json_sz < 0) {
        gdc_print_err("ftell failed with return value %d\n", json_sz);
        ret = RUN_ERR;
        goto clean;
    }

    json = (char*)calloc(sizeof(char),json_sz + 1);
    if (json == NULL) {
        gdc_print_err("No enough space for %d\n", json_sz);
        ret = RUN_ERR;
        goto clean;
    }

    rewind(file);

    if (json_sz != fread(json, sizeof(char), json_sz, file)) {
        ret = RUN_ERR;
        goto clean;
    }

    fclose(file);
    file = NULL;

    if (gdc_parse_json(json, &gdc_param, &windows, &wnd_num)) {
        gdc_print_err("ERROR: Can't process json\n");
        ret = RUN_ERR;
        goto clean;
    }

    if(gdc_param.format == FMT_UNKNOWN) {
        gdc_print_err("Can't process json: unknown frame format.\n");
        ret = RUN_ERR;
        goto clean;
    }

    if(wnd_num == 0) {
        gdc_print_err("Warning: no windows are specified.\n");
        ret = RUN_ERR;
        goto clean;
    }

    ret = hb_vio_get_param(g_gdc_default_pipe, HB_VIO_GDC_BUF_INFO, (void *)(&gdc_buf_info));
    if (ret != 0) {
        gdc_print_err("hb_vio_get_param failed with returned value: %d.\n", ret);
        ret = RUN_ERR;
        goto clean;
    }

    if (gdc_buf_info.ibuf.buf_num > 0 && gdc_buf_info.ibuf.buf[0].format != MEM_PIX_FMT_NV12) {
        stride_multiplier = 2u;
    }

    if (gdc_buf_info.ibuf.buf_num < 1 || gdc_buf_info.obuf.buf_num < 1 ||
        gdc_buf_info.ibuf.buf[0].stride < gdc_param.in.w * stride_multiplier || gdc_buf_info.ibuf.buf[0].vstride < gdc_param.in.h ||
        gdc_buf_info.obuf.buf[0].stride < gdc_param.out.w * stride_multiplier || gdc_buf_info.obuf.buf[0].vstride < gdc_param.out.h) {
        gdc_print_err("buffer size is less than gdcbin required size, "
		      "ibuf size: %dx%d, buf_num: %d; obuf size: %dx%d, buf_num: %d; "
		      "gdcbin ibuf size: %dx%d, obuf size: %dx%d.",
		      gdc_buf_info.ibuf.buf[0].stride, gdc_buf_info.ibuf.buf[0].vstride, gdc_buf_info.ibuf.buf_num,
		      gdc_buf_info.obuf.buf[0].stride, gdc_buf_info.obuf.buf[0].vstride, gdc_buf_info.obuf.buf_num,
		      gdc_param.in.w, gdc_param.in.h,
		      gdc_param.out.w, gdc_param.out.h);
        ret = RUN_ERR;
        goto clean;
    }

    ret = hb_vio_gen_gdc_cfg(&gdc_param,
                            windows,
                            wnd_num,
                            cfg_buf,
                            config_size);
    if (ret != 0) {
        gdc_print_err("hb_vio_gen_gdc_cfg failed with returned value %d.\n", ret);
        ret = RUN_ERR;
        goto clean;
    }

    file = fopen(config_file, "wb");
    if (file == NULL) {
        gdc_print_err("fopen %s file failed.\n", config_file);
        ret = RUN_ERR;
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
    int ret = RUN_OK;
    uint32_t *cfg_buf = NULL;
    uint64_t config_size = 0;

    ret = gdc_cfg_bin_gen(layout_file, (char *)"./gdc.bin", (void **)&cfg_buf, &config_size);
    if (ret != 0 || cfg_buf == NULL) {
        gdc_print_err("gdc_cfg_bin_gen failed with return value %d, config buffer address %p.\n", ret, cfg_buf);
        return RUN_ERR;
    }

    gdc_print_info("pipe(%u) cfg_buf(%p) size(%lu)\n", pipe_id, cfg_buf, config_size);

    ret = hb_vio_set_gdc_cfg(pipe_id, cfg_buf, config_size);
    if (ret < 0) {
        gdc_print_err("gdc cfg bin set failed.\n");
        ret = RUN_ERR;
    }

    hb_vio_free_gdc_cfg(cfg_buf);

    gdc_print_info("pipe(%u)gdc bin update done.File %s size %lu\n", pipe_id, layout_file, config_size);

    return ret;
}

int gdc_gdcfeedback_sample(void)
{
    int ret = RUN_OK;
    int loop_cnt = 0;
    hb_vio_buffer_t src_buf = {0};
    hb_vio_buffer_t dst_buf = {0};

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
        return RUN_ERR;
    }

    /* 3. start gdc process */
    while(loop_cnt < g_loop_count) {
        // get src buf form vpm
        loop_cnt++;
        ret = hb_vio_get_data(g_gdc_default_pipe, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
        if (ret < 0) {
                gdc_print_err("vio get gdc_buffer fail,pipeline=%d\n", g_gdc_default_pipe);
                usleep(300 * 1000);
                continue;
        }
        // push yuv data to src_buf
        if (g_gdc_save > 0) {
            read_yuv420_file(g_yuv_file,
                            src_buf.img_addr.addr[0],
                            src_buf.img_addr.addr[1],
                            src_buf.img_info.size[0],
                            src_buf.img_info.img_format != HB_YUV420SP);
            hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[0], src_buf.img_info.size[0]);
            hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[1], src_buf.img_info.size[1]);
        }

        // run gdc
        ret = hb_vio_run_gdc(g_gdc_default_pipe, &src_buf, &dst_buf, g_gdc_degree);
        if (ret < 0) {
                gdc_print_err("hb_vio_run_gdc error! ret = %d\n", ret);
                return RUN_ERR;
        }

        // show or save buf
        if (g_gdc_save > 0) {
            hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[0], dst_buf.img_info.size[0]);
            hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[1], dst_buf.img_info.size[1]);
            gdc_dst_show_and_save(&src_buf, &dst_buf, loop_cnt);
        }
        // free buffer
        hb_vio_free_gdcbuf(g_gdc_default_pipe, &src_buf);
        hb_vio_free_gdcbuf(g_gdc_default_pipe, &dst_buf);
    }

err1:
    // free buf
    ret = hb_vio_deinit();
    if (ret < 0) {
        gdc_print_err("hb_vin_deinit err\n");
        return RUN_ERR;
    }

    return ret;
}

