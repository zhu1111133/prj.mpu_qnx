/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <getopt.h>
#include "inc/main_gdc_feedback.h"

#define G_DEBUG_MODE_SIZE 50
#define G_GDC_MODE_SIZE 50

static void print_opts(const char *prog)
{
    printf("\n**************show help of gdc_feedback**************\n");
    printf("Usage: %s \n", prog);
    puts("  -v --vpm_config_file          vpm.json\n"
         "  -g --gdc_config_file          gdc.json\n"
         "  -y --input_yuv_img_file       input yuv420sp file\n"
         "  -I --input_yuv_img_size       yuv img size, eg., 1920x1080\n"
         "  -s --save_to_yuvfile          0: off, 1: save 1 yuv file\n"
         "  -h                            help\n"
         "Example: \n"
         "   ./gdc_feedback -v vpm.json -g gdc.json -y 1080p.yuv -I 1920x1080 -h -s 1\n");
         printf("********************show help end********************\n");
    exit(1);
}

static void show_opts()
{
    printf("\n****************show gdc_feedback input args***************\n");
    printf("vpm_config_file      = %s\n", g_vpm_config);
    printf("gdc_config_file      = %s\n", g_gdc_config);
    printf("yuv_img_file         = %s\n", g_yuv_file);
    printf("input_yuv_img_size   = %dx%d\n", g_yuv_x_size, g_yuv_y_size);
    printf("save_to_yuvfile      = %s\n", g_gdc_save?"on":"off");
    printf("**************show gdc_feedback input args end*************\n\n");
}

static int get_x_y_size(char *size_string, int *x_size, int *y_size)
{
    if (size_string == NULL) {
        vio_err("get img size err! please check:%s\n", size_string);
        return ERR;
    }

    int result = sscanf(size_string, "%dx%d", x_size, y_size);
    if (result != 2) {
        vio_err("get img size err! please check:%s\n", size_string);
        return ERR;
    }
    return 0;
}

int get_opts_for_gdc(int argc, char *argv[])
{
    int ret = OK;

    if (argc < 2) {
        print_opts(argv[0]);
        return ERR;
    }

    while (1) {
        static const char short_options[] =
        "v:g:y:I:hs:";
        static const struct option long_options[] = {
            {"vpm_config_file",     1, 0, 'v'},
            {"gdc_config_file",     1, 0, 'g'},
            {"input_yuv_img_file",  1, 0, 'y'},
            {"input_yuv_img_size",  1, 0, 'I'},
            {"save_to_yuvfile",     1, 0, 's'},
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
        case 'I':
            ret = get_x_y_size(optarg, &g_yuv_x_size, &g_yuv_y_size);
            if (ret < 0) {
                return ERR;
            }
            // printf("yuv img size: x = %d, y = %d\n", g_yuv_x_size, g_yuv_y_size);
            break;
        case 's':
            g_gdc_save = atoi(optarg);
            // printf("save_to_yuvfile = %d\n", g_gdc_save);
            break;
        default:
            print_opts(argv[0]);
            break;
        }
    }

    show_opts();

    return ret;
}
