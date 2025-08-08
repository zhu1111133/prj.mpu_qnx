/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include "inc/main_gdc_opencv.hpp"

using namespace std; 

static void print_opts(const char *prog)
{
    printf("\n***************show help of gdc_opencv***************\n");
    printf("Usage: %s \n", prog);
    puts("  -m --gdc_opencv_mode        gdc_opencv_mode\n"
         "       0: GDC_OPENCV_GENERATE_CONFIG,            OpenCV use input ymlfile to generate custom GDC mapping config\n"
         "       1: GDC_FEEDBACK_COMPARE_WITH_OPENCV       OpenCV compare output img with GDC\n"
         "       2: GDC_FEEDBACK_COMPARE_WITH_OPENCV_ADV   add support for image downsizing or cropping based on Mode 1\n"
         "  -y --input_yuv_img_file     input yuv420sp file\n"
         "  -I --input_yuv_img_size     input yuv img size, eg., -I 1920x1080\n"
         "  -l --yml_file_path          input camera parameter yaml file, only supported in Mode 0\n"
         "  -c --mapping_config_file    custom GDC mapping config, target output config.txt file for Mode 0, input config.txt file for Mode 1 and 2\n"
         "  -O --output_yuv_img_size    GDC output buf size, mandatory for Mode 2, eg., -O 1920x1080\n"
         "  -r --config_crop_roi        ROI to crop custom GDC mapping config, cv::Rect roi(x, y, w, h), only supported in Mode 0, eg., -r 0,0,960,540\n"
         "  -f --full_tile_calc         1: enable or 2: disable full tile calculation in pixels, only supported in Mode 0, default is 1\n"
         "  -k --pixels_to_skip         specifie the number of pixels to skip, only supported in Mode 0, default is 50,50, eg., -k 50,50\n"
         "  -t --ssim_threshold         judgment is inconsistent when ssim is below than threshold, only supported in Mode 1 and 2, default is 0.85\n"
         "Example: \n"
         "   ./gdc_opencv -m 0 -l calib_near.yml -I 1920x1080 -c custom_config_0_0.txt\n"
         "   ./gdc_opencv -m 0 -l calib_near.yml -I 1920x1080 -r 500,500,960,540 -c custom_config_0_1.txt -y 1920x1080.yuv\n"
         "   ./gdc_opencv -m 1 -c custom_config_0_0.txt -y 1920x1080.yuv -I 1920x1080\n"
         "   ./gdc_opencv -m 2 -c custom_config_0_0.txt -y 1920x1080.yuv -I 1920x1080 -O 960x540\n");
         printf("********************show help end********************\n");
    exit(1);
}

char gdc_opencv_mode_name[][50] = {
    "GDC_OPENCV_GENERATE_CONFIG", "GDC_FEEDBACK_COMPARE_WITH_OPENCV", "GDC_FEEDBACK_COMPARE_WITH_OPENCV_ADV", 
};

static void show_opts()
{
    printf("\n***************show gdc_opencv input args******************\n");
    if (g_gdc_opencv_mode > 2)
        printf("gdc_opencv_mode      = %s\n", "Unsupported");
    else
        printf("gdc_opencv_mode      = %s\n", gdc_opencv_mode_name[g_gdc_opencv_mode]);
    printf("input_yuv_img_path   = %s\n", g_yuv_file);
    printf("input_yuv_img_size   = %dx%d\n", g_input_yuv_w, g_input_yuv_h);
    printf("output_yuv_img_size  = %dx%d\n", g_output_yuv_w, g_output_yuv_h);
    if (g_gdc_opencv_mode == GDC_FEEDBACK_COMPARE_WITH_OPENCV \
        || g_gdc_opencv_mode == GDC_FEEDBACK_COMPARE_WITH_OPENCV_ADV) {
        printf("input_config_path    = %s\n", g_map_config_file);
        if (g_ssim_threshold != 0.85)
            printf("ssim_threshold       = %f\n", g_ssim_threshold);
    } 
    else if (g_gdc_opencv_mode == GDC_OPENCV_GENERATE_CONFIG) {
        printf("output_config_path   = %s\n", g_map_config_file);
        printf("full_tile_calc       = %s\n", g_full_tile_enable?"enable":"disable");
        if (g_full_tile_enable == 1)
            printf("pixels_to_skip       = %d  %d\n", g_full_tile_x, g_full_tile_y);
        printf("config_crop_roi      = %d,%d,%d,%d\n", g_roi_x, g_roi_y, g_roi_w, g_roi_h);
        printf("yml_file_file        = %s\n", g_yml_file);
    }
    printf("*************show gdc_opencv input args end****************\n");
}

static int get_x_y_size(char *size_string, int *x_size, int *y_size)
{
    if (size_string == NULL) {
        printf("[ERROR] gdc_opencv: Get size err! please check:%s\n", size_string);
        return ERR;
    }

    int result = sscanf(size_string, "%dx%d", x_size, y_size);
    if (result != 2) {
        int result = sscanf(size_string, "%d,%d", x_size, y_size);
        if (result != 2) {
            printf("[ERROR] gdc_opencv: Get size err! please check:%s\n", size_string);
            return ERR;
        }
    }
    return 0;
}

static int get_x_y_w_h_size(char *size_string, int *x_size, int *y_size, int *w_size, int *h_size)
{
    if (size_string == NULL) {
        printf("[ERROR] gdc_opencv: Get size err! please check:%s\n", size_string);
        return ERR;
    }

    int result = sscanf(size_string, "%d,%d,%d,%d", x_size, y_size, w_size, h_size);
    if (result != 4) {
        printf("[ERROR] gdc_opencv: Get size err! please check:%s\n", size_string);
        return ERR;
    }
    return 0;
}

int get_opts_for_opencv(int argc, char *argv[])
{
    int ret = OK;

    if (argc < 2) {
        print_opts(argv[0]);
        return ERR;
    }
    
    while (1) {
        static const char short_options[] =
        "y:I:m:l:r:c:O:f:k:t:";
        static const struct option long_options[] = {
            {"input_yuv_img_file",  1, 0, 'y'},
            {"input_yuv_img_size",  1, 0, 'I'},
            {"gdc_opencv_mode",     1, 0, 'm'},
            {"yml_file_path",       1, 0, 'l'},
            {"config_crop_roi",     1, 0, 'r'},
            {"mapping_config_file", 1, 0, 'c'},
            {"output_yuv_img_size", 1, 0, 'O'},
            {"full_tile_calc_en",   1, 0, 'f'},
            {"pixels_to_skip",      1, 0, 'k'},
            {"ssim_threshold",      1, 0, 't'},
            {NULL, 0, 0, 0},
        };

        int cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
        if (cmd_ret == -1) {
            break;
        }

        switch (cmd_ret) {
        case 'y':
            realpath(optarg, g_yuv_file);
            //printf("yuv_config_file = %s\n", g_yuv_file);
            break;
        case 'I':
            ret = get_x_y_size(optarg, &g_input_yuv_w, &g_input_yuv_h);
            if (ret < 0) {
                return ERR;
            }
            // printf("input_yuv_size: x = %d, y = %d\n", g_input_yuv_w, g_input_yuv_h);
            break;
        case 'm':
            g_gdc_opencv_mode = atoi(optarg);
            //printf("gdc_mode = %d\n", g_gdc_opencv_mode);
            break;
        case 'l':
            realpath(optarg, g_yml_file);
            //printf("yml_config_file = %s\n", g_yml_file);
            break;
        case 'r':
            ret = get_x_y_w_h_size(optarg, &g_roi_x, &g_roi_y, &g_roi_w, &g_roi_h);
            if (ret < 0) {
                return ERR;
            }
            //printf("config_crop_roi: x = %d, y = %d, w = %d, h = %d\n", g_roi_x, g_roi_y, g_roi_w, g_roi_h);
            break;
        case 'c':
            realpath(optarg, g_map_config_file);
            //printf("mapping_config_file = %s\n", g_map_config_file);
            break;
        case 'O':
            ret = get_x_y_size(optarg, &g_output_yuv_w, &g_output_yuv_h);
            if (ret < 0) {
                return ERR;
            }
            //printf("input_yuv_size: x = %d, y = %d\n", g_input_yuv_w, g_input_yuv_h);
            break;
        case 'f':
            g_full_tile_enable = atoi(optarg);
            //printf("gdc_mode = %d\n", g_full_tile_enable);
            break;
        case 'k':
            ret = get_x_y_size(optarg, &g_full_tile_x, &g_full_tile_y);
            if (ret < 0) {
                return ERR;
            }
            //printf("input_yuv_size: x = %d, y = %d\n", g_full_tile_x, g_full_tile_y);
            break;
        case 't':
            g_ssim_threshold = atof(optarg);
            //printf("ssim_threshold = %d\n", g_ssim_threshold);
            break;
        default:
            print_opts(argv[0]);
            break;
        }
    }

    if (!g_output_yuv_w && !g_output_yuv_h) {
        //用户为指定输出尺寸时，默认与输入尺寸保持一致
        g_output_yuv_w = g_input_yuv_w, g_output_yuv_h = g_input_yuv_h;
    }

    if (!g_roi_x && !g_roi_y && !g_roi_w && !g_roi_h){
        //用户未主动设置crop时，map表按g_cfg_size完整输出
        g_roi_x = 0, g_roi_y = 0, g_roi_w = g_input_yuv_w, g_roi_h = g_input_yuv_h;
    }

    if(g_output_yuv_h > MAX_HEIGHT || g_output_yuv_w > MAX_WIDTH || g_input_yuv_h > MAX_HEIGHT || g_input_yuv_w > MAX_WIDTH) {
        printf("[ERROR] gdc_opencv: Over maximum resolution 3840x2160, please check!\n");
        return ERR;
    }

    if(g_output_yuv_h < MIN_HEIGHT || g_output_yuv_w < MIN_WIDTH || g_input_yuv_h < MIN_HEIGHT || g_input_yuv_w < MIN_WIDTH) {
        printf("[ERROR] gdc_opencv: Less than minimum resolution 100x100, please check!\n");
        return ERR;
    }

    if(g_output_yuv_h%2 || g_output_yuv_w%2 || g_input_yuv_h%2 || g_input_yuv_w%2) {
        printf("[ERROR] gdc_opencv: Odd resolution is unsupported, please check!\n");
        return ERR;
    }

    show_opts();

    return ret;
}
