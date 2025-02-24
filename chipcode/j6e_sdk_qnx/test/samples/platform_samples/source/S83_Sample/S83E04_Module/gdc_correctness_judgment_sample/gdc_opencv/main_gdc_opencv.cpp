/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include "inc/main_gdc_opencv.hpp"
using namespace cv;
using namespace std; 

int g_gdc_opencv_mode = 0;
char g_yml_file[PATH_MAX] = "no input yml file";
char g_yuv_file[PATH_MAX] = "no input yuv file";
char g_map_config_file[PATH_MAX] = "custom_config_0_0.txt";
int g_input_yuv_w = 0;
int g_input_yuv_h = 0;
int g_output_yuv_w = 0;
int g_output_yuv_h = 0;
int g_full_tile_enable = 1;
int g_full_tile_x = 50;
int g_full_tile_y = 50;
int g_roi_x = 0;
int g_roi_y = 0;
int g_roi_w = 0;
int g_roi_h = 0;
double g_ssim_threshold = 0.85;

double calculate_SSIM(const cv::Mat& img1, const cv::Mat& img2) {
    if (img1.size() != img2.size()) {
        std::cerr << "[ERROR] gdc_opencv: Compared two images do not match in size, please check！" << std::endl;
        return ERR;
    }

    const double C1 = 6.5025, C2 = 58.5225;
    cv::Mat Pic1, Pic2;
    cv::Mat mu1, mu2;
    cv::Mat sigma1_square, sigma2_square, sigma1_sigma2;
    cv::Mat ssim_map;

    // Calculate SSIM
    img1.convertTo(Pic1, CV_32F);      // convert to CV_32F
    img2.convertTo(Pic2, CV_32F);

    cv::Mat Pic2_square = Pic2.mul(Pic2);       // y^2
    cv::Mat Pic1_square = Pic1.mul(Pic1);       // x^2
    cv::Mat Pic1_Pic2 = Pic1.mul(Pic2);         // x*y
    
    cv::GaussianBlur(Pic1, mu1, cv::Size(11, 11), 1.5);  // u_x
    cv::GaussianBlur(Pic2, mu2, cv::Size(11, 11), 1.5);  // u_y

    cv::Mat mu1_square = mu1.mul(mu1);     // u_x^2
    cv::Mat mu2_square = mu2.mul(mu2);     // u_y^2
    cv::Mat mu1_mu2 = mu1.mul(mu2);        // u_y * u_x

    cv::GaussianBlur(Pic1_square, sigma1_square, cv::Size(11, 11), 1.5);  // Gauss Blur
    sigma1_square -= mu1_square;

    cv::GaussianBlur(Pic2_square, sigma2_square, cv::Size(11, 11), 1.5);  // Gauss Blur
    sigma2_square -= mu2_square;

    cv::GaussianBlur(Pic1_Pic2, sigma1_sigma2, cv::Size(11, 11), 1.5);    // Gauss Blur
    sigma1_sigma2 -= mu1_mu2;

    cv::Mat temp1, temp2, temp3;
    temp1 = 2 * mu1_mu2 + C1;
    temp2 = 2 * sigma1_sigma2 + C2;
    temp3 = temp1.mul(temp2);

    temp1 = mu1_square + mu2_square + C1;
    temp2 = sigma1_square + sigma2_square + C2;
    temp1 = temp1.mul(temp2);

    cv::divide(temp3, temp1, ssim_map);

    // Only compare Y channel
    double mean_ssim = cv::mean(ssim_map)[0];
    return mean_ssim;
}

cv::Mat read_gdc_out_yuv(int yuv_w, int yuv_h) 
{
    cv::Mat errorMat;
    cv::Mat img_gdc_out(yuv_h, yuv_w, CV_8UC1);

    // Open YUV file
    std::string gdc_yuv_file = "gdc_out_" + std::to_string(yuv_w) + "x" + std::to_string(yuv_h) + "_0.yuv";
    FILE *file = fopen(gdc_yuv_file.c_str(), "rb");
    if (file == nullptr) {
        std::cerr << "[ERROR] gdc_opencv: YUV file: " << gdc_yuv_file << " not found" << "\n";
        return errorMat;
    }
    // Extract Y channel
    fread(img_gdc_out.data, 1, yuv_h * yuv_w, file);
    fclose(file);
    cv::imwrite("gdc_out.jpg", img_gdc_out); 
    
    return img_gdc_out;
}

cv::Mat gdc_opencv_y_channel(std::string yuv_file_path, int input_yuv_w, int input_yuv_h, cv::Mat& mapx, cv::Mat& mapy, cv::Rect region, int output_yuv_w, int output_yuv_h)
{
    cv::Mat errorMat; //err return
    cv::Mat img_opencv(input_yuv_h, input_yuv_w, CV_8UC1);
    cv::Mat img_rectified;
    cv::Rect crop_region(0, 0, region.width, region.height);

    // Open YUV file
    FILE *file = fopen(yuv_file_path.c_str(), "rb");
    if (file == nullptr) {
        std::cerr << "[ERROR] gdc_opencv: YUV file not found at path " << yuv_file_path << "'\n";
        return errorMat;
    }
    // Extract Y channel
    fread(img_opencv.data, 1, input_yuv_h * input_yuv_w, file);
    fclose(file);

    // OpenCV remap
    cv::remap(img_opencv, img_rectified, mapx, mapy, cv::INTER_LINEAR);

    // Output crop or resize image
    if (img_rectified(crop_region).rows > output_yuv_h && img_rectified(crop_region).cols > output_yuv_w) {
        std::cout << "[INFO] gdc_opencv: Start resizing " << yuv_file_path << " to " << output_yuv_w << "x" << output_yuv_h << std::endl;
        cv::Size target_size(output_yuv_w, output_yuv_h);
        cv::Mat img_resized;
        cv::resize(img_rectified(crop_region), img_resized, target_size);
        cv::imwrite("gdc_opencv.jpg", img_resized);
        return img_resized;
    }
    cv::imwrite("gdc_opencv.jpg", img_rectified(crop_region));
    return img_rectified(crop_region);
}

cv::Mat remap_directly_from_config(std::string map_config_file, std::string yuv_file, int input_yuv_w, int input_yuv_h, int output_yuv_w, int output_yuv_h)
{
    cv::Mat errorMat;  //err return
    std::ifstream configFile(map_config_file);
    if (!configFile.is_open()) {
        std::cerr << "[ERROR] gdc_opencv: Config file not found at path " << map_config_file << "'\n";
        return errorMat;
    }
    // cfg params
    int full_tile_enable;
    int full_tile_x, full_tile_y;
    int file_cfg_h, file_cfg_w;
    float center_y_float, center_x_float;
    std::vector<std::vector<float>> mapx_values;
    std::vector<std::vector<float>> mapy_values;
    float value_x, value_y;
    char delimiter;
    std::string line;

    // Parse custom_config file
    std::cout << "[INFO] gdc_opencv: Parsing custom map config file: " << map_config_file << ", please wait..." << std::endl;
    
    configFile >> full_tile_enable;
    configFile >> full_tile_x >> full_tile_y;
    configFile >> file_cfg_h >> file_cfg_w;
    configFile >> center_y_float >> center_x_float;
    std::cout << "[INFO] gdc_opencv: Mapping config size is: " << file_cfg_w << "x" << file_cfg_h << std::endl;

    // Parse mapx、mapy
    while (std::getline(configFile, line)) {
        std::istringstream iss(line);
        std::vector<float> mapx_row;
        std::vector<float> mapy_row;

        while (iss >> value_y >> delimiter >> value_x) {
            mapx_row.push_back(value_x);
            mapy_row.push_back(value_y);
        }

        if (!mapx_row.empty()) {
            mapx_values.push_back(mapx_row);
            mapy_values.push_back(mapy_row);
        }
    }

    int cfg_points_h = mapy_values.size();
    int cfg_points_w = (cfg_points_h > 0) ? mapx_values[0].size() : 0;
    if (cfg_points_h != file_cfg_h || cfg_points_w != file_cfg_w)
        std::cout << "[WARN] gdc_opencv: The actual number of calibration points in " << map_config_file << " is " << cfg_points_h << " in the vertical direction, and " 
                  << cfg_points_w << " in the horizontal direction, which is different from its third line, please check!" << std::endl;

    cv::Mat mapx(cfg_points_h, cfg_points_w, CV_32FC1);
    cv::Mat mapy(cfg_points_h, cfg_points_w, CV_32FC1);

    for (int i = 0; i < cfg_points_h; ++i) {
        for (int j = 0; j < cfg_points_w; ++j) {
            mapx.at<float>(i, j) = mapx_values[i][j];
            mapy.at<float>(i, j) = mapy_values[i][j];
        }
    }
    configFile.close();

    // OpenCV remap
    std::cout << "[INFO] gdc_opencv: Start remapping " << g_yuv_file << std::endl;
    // Crop when output is needed because calibration points size is set to width + 1 and height + 1
    cv::Rect output_region(0, 0, cfg_points_w - 1, cfg_points_h - 1);
    cv::Mat img_yuv_opencv = gdc_opencv_y_channel(yuv_file, input_yuv_w, input_yuv_h, mapx, mapy, output_region, output_yuv_w, output_yuv_h);

    return img_yuv_opencv;
}

int gdc_feedback_compare_with_opencv(std::string map_config_file, std::string yuv_file, int input_yuv_w, int input_yuv_h, int gdc_yuv_w, int gdc_yuv_h) {
    int ret = OK;
    cv::Mat gdc_opencv_mat;
    cv::Mat gdc_out_mat;
    double ssim_value = 0;

    // gdc_opencv output img
    gdc_opencv_mat = remap_directly_from_config(map_config_file, yuv_file, input_yuv_w, input_yuv_h, gdc_yuv_w, gdc_yuv_h);
    if (gdc_opencv_mat.empty()) {
        std::cerr << "[ERROR] gdc_opencv: Remap encountered an error, please check input args!!!" << std::endl;
        return ERR;
    } 
    else
        std::cout << "[INFO] gdc_opencv: gdc_opencv remap success" << std::endl;
    
    // gdc_feedback output img
    gdc_out_mat = read_gdc_out_yuv(gdc_yuv_w, gdc_yuv_h);
    if (gdc_opencv_mat.empty()) {
        std::cerr << "[ERROR] gdc_opencv: Read yuv encountered an error, please check input args!!!" << std::endl;
        return ERR;
    }
    
    // Calculate SSIM and print
    ssim_value = calculate_SSIM(gdc_opencv_mat, gdc_out_mat); 
    if (ssim_value < g_ssim_threshold)
        std::cout << "[WARN]: The output image of GDC is different from that obtained by OpenCV, please pay attention!" << std::endl;

    std::cout << "[INFO] Correctness judgment is done, SSIM value is: \033[33m" << ssim_value << "\033[0m" << std::endl;

    return ret;
}

int gdc_opencv_generate_config(std::string yml_file_path, int img_w, int img_h, cv::Rect region)
{
    int ret = OK;
    cv::Mat cameraMatrix_l, distCoeffs_l, cameraMatrix_r, distCoeffs_r, R, T, R1, R2, P1, P2, Q;
    cv::Mat mapx, mapy;
    cv::Rect cfg_region(region.x, region.y, region.width + 1, region.height + 1);

    FILE *file_yml = fopen(yml_file_path.c_str(), "rb");
    if (file_yml == nullptr) {
        std::cerr << "[ERROR] gdc_opencv: YAML file not found at path " << yml_file_path << "'\n";
        return ERR;
    }
    fclose(file_yml);

    // Read and parse yml file
    cv::FileStorage fs(yml_file_path, cv::FileStorage::READ);
    
    fs["K1"] >> cameraMatrix_l;
    fs["D1"] >> distCoeffs_l;
    fs["K2"] >> cameraMatrix_r;
    fs["D2"] >> distCoeffs_r;
    fs["R"] >> R;
    fs["T"] >> T;
    fs["R1"] >> R1;
    fs["R2"] >> R2;
    fs["P1"] >> P1;
    fs["P2"] >> P2;
    fs["Q"] >> Q;
    fs.release();
    
    // Calculate distortion rectify map
    cv::initUndistortRectifyMap(cameraMatrix_l, distCoeffs_l, R1, P1, cv::Size(img_w + 1, img_h + 1), CV_32FC1, mapx, mapy);

    // Support crop
    cv::Mat mapx_cropped = mapx(cfg_region);
    cv::Mat mapy_cropped = mapy(cfg_region);

    std::cout << "[INFO] gdc_opencv: Generating the custom config file, please wait..." << std::endl;
    std::ofstream customConfigFile(g_map_config_file);
    customConfigFile << g_full_tile_enable << "\n";
    customConfigFile << g_full_tile_x << " " << g_full_tile_y << "\n";
    customConfigFile << cfg_region.height << " " << cfg_region.width << "\n";
    customConfigFile << std::fixed << std::setprecision(1) << (cfg_region.height - 1) / 2.0f << " " << (cfg_region.width - 1) / 2.0f << "\n";
    for (int i = 0; i < cfg_region.height; i += 1) {
        for (int j = 0; j < cfg_region.width; j += 1) {
            customConfigFile << std::fixed << std::setprecision(3) << mapy_cropped.at<float>(i, j) << ":" << mapx_cropped.at<float>(i, j) << " ";
        }
        customConfigFile << "\n";
    }

    std::cout << "[INFO] gdc_opencv: Successfully generate: " << g_map_config_file << std::endl;

    // Directly remap if input yuv file is given
    if (strcmp(g_yuv_file, "no input yuv file")) {
        cv::Mat img_yuv_opencv = gdc_opencv_y_channel(g_yuv_file, img_w, img_h, mapx_cropped, mapy_cropped, region, g_output_yuv_w, g_output_yuv_h);
        if (img_yuv_opencv.empty()) {
            std::cerr << "[ERROR] gdc_opencv: Remap encountered an error, please check input args!!!" << std::endl;
            return ERR;
        } 
        else 
            std::cout << "[INFO] gdc_opencv: gdc_opencv remap success" << std::endl;
    } 
    else 
        std::cout << "[INFO] gdc_opencv: YUV file not find in input args, you can directly generate img after gdc by " << g_map_config_file << " now.\n";

    return ret;
}

int main(int argc, char *argv[])
{
    int ret = OK;
    ret = get_opts_for_opencv(argc, argv);
    if (ret != OK) {
        std::cerr << "[ERROR] gdc_opencv: Get opts err!\n";
        return ERR;
    }

    switch (g_gdc_opencv_mode) {
        case GDC_OPENCV_GENERATE_CONFIG: {
            if (strcmp(g_yml_file, "no input yml file") == 0 || g_input_yuv_w == 0 || g_input_yuv_h == 0) {
                std::cerr << "[ERROR] gdc_opencv: Input args is insufficient or incorrect, please check!!!\n";
                return ERR;
            }
            cv::Rect cfg_size(g_roi_x, g_roi_y, g_roi_w, g_roi_h); 
			ret = gdc_opencv_generate_config(g_yml_file, g_input_yuv_w, g_input_yuv_h, cfg_size);
            if (ret != OK) {
                std::cerr << "[ERROR] gdc_opencv: gdc_opencv_generate_config is failed\n";
                return ERR;
            }
            break;
        }
        case GDC_FEEDBACK_COMPARE_WITH_OPENCV: {
            if (strcmp(g_yuv_file, "no input yuv file") == 0 || g_input_yuv_w == 0 || g_input_yuv_h == 0) {
                std::cerr << "[ERROR] gdc_opencv: Input args is insufficient or incorrect, please check!!!\n";
                return ERR;
            }
            if (g_input_yuv_w <= 480 || g_input_yuv_h <= 240)
                std::cout << "[WARN] Image size is small and SSIM may not be accurate. Please make your own judgment according to final output images\n";
            
            ret = gdc_feedback_compare_with_opencv(g_map_config_file, g_yuv_file, g_input_yuv_w, g_input_yuv_h, g_output_yuv_w, g_output_yuv_h);
            if (ret != OK) {
                std::cerr << "[ERROR] gdc_opencv: gdc_compare_with_opencv is failed\n";
                return ERR;
            }
            break;
        }
        case GDC_FEEDBACK_COMPARE_WITH_OPENCV_ADV: {
            if (strcmp(g_yuv_file, "no input yuv file") == 0 || g_input_yuv_w == 0 || g_input_yuv_h == 0) {
                std::cerr << "[ERROR] gdc_opencv: Input args is insufficient or incorrect, please check!!!\n";
                return ERR;
            }
            if (g_input_yuv_w <= 480 || g_input_yuv_h <= 240)
                std::cout << "[WARN] Image size is small and SSIM may not be accurate. Please make your own judgment according to final output images\n";
            
            std::string check_file_name = "gdc_out_" + std::to_string(g_output_yuv_w) + "x" + std::to_string(g_output_yuv_h) + "_0.yuv";
            FILE *check_file = fopen(check_file_name.c_str(), "rb");
            if (check_file == nullptr) {
                std::cerr << "[ERROR] gdc_opencv: Compared gdc YUV file: " << check_file_name << " not found!!!"
                             " Please generate it by gdc first, or check your gdc config, especially the outputRes,"
                             " which is expected to be: " << std::to_string(g_output_yuv_w) << "x" << std::to_string(g_output_yuv_h) <<"\n";
                return ERR;
            }
            fclose(check_file);
            
            ret = gdc_feedback_compare_with_opencv(g_map_config_file, g_yuv_file, g_input_yuv_w, g_input_yuv_h, g_output_yuv_w, g_output_yuv_h);
            if (ret != OK) {
                std::cerr << "[ERROR] gdc_opencv: gdc_compare_with_opencv is failed\n";
                return ERR;
            }
		    break;
        }
		default:
            std::cerr << "[ERROR] gdc_opencv: Unsupported mode=" << g_gdc_opencv_mode << ", please check!!!\n";
			ret = ERR;
		break;
    }
    
    return ret;
}
