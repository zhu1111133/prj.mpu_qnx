/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef MAIN_GDC_OPENCV_HPP
#define MAIN_GDC_OPENCV_HPP

#include <opencv2/opencv.hpp>
#include <iostream>
#include <getopt.h>
#include <vector>
#include <string>

#define OK  (0)
#define ERR (-1)

#define MAX_WIDTH (3840)
#define MAX_HEIGHT (2160)
#define MIN_WIDTH (100)
#define MIN_HEIGHT (100)

enum GDC_OPENCV_MODE {
	GDC_OPENCV_GENERATE_CONFIG = 0,
	GDC_FEEDBACK_COMPARE_WITH_OPENCV,
	GDC_FEEDBACK_COMPARE_WITH_OPENCV_ADV
};

extern int g_gdc_opencv_mode;
extern char g_yml_file[PATH_MAX];
extern char g_yuv_file[PATH_MAX];
extern char g_map_config_file[PATH_MAX];
extern int g_input_yuv_w;
extern int g_input_yuv_h;
extern int g_output_yuv_w;
extern int g_output_yuv_h;
extern int g_full_tile_enable;
extern int g_full_tile_x;
extern int g_full_tile_y;
extern int g_roi_x;
extern int g_roi_y;
extern int g_roi_w;
extern int g_roi_h;
extern double g_ssim_threshold;

extern int get_opts_for_opencv(int argc, char *argv[]);

int gdc_feedback_compare_with_opencv(std::string map_config_file, std::string yuv_file, int input_yuv_w, int input_yuv_h, int gdc_yuv_w, int gdc_yuv_h);
int gdc_opencv_generate_config(std::string yml_file_path, int cfg_w, int cfg_h, cv::Rect region);

cv::Mat remap_directly_from_config(std::string map_config_file, std::string yuv_file, int input_yuv_w, int input_yuv_h, int output_yuv_w, int output_yuv_h);
cv::Mat gdc_opencv_y_channel(std::string yuv_file_path, int input_yuv_w, int input_yuv_h, cv::Mat& mapx, cv::Mat& mapy, cv::Rect region, int output_yuv_w, int output_yuv_h);
cv::Mat read_gdc_out_yuv(int yuv_w, int yuv_h) ;
double calculate_SSIM(const cv::Mat& image1, const cv::Mat& image2);

#endif // MAIN_GDC_HPP
