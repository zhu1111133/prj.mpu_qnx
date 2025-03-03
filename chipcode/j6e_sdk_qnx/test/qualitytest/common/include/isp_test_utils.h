#ifndef __ISP_TEST_UTILS_H__
#define __ISP_TEST_UTILS_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "common_log.h"
#include "md5.h"
#include "vio_log.h"

typedef struct test_yuv_mean_t {
	float luma_mean;
	float luma_mean_last;
	float rg_mean;
	float rg_mean_last;
	float bg_mean;
	float bg_mean_last;
} test_yuv_mean;

typedef struct YUVpixel_S {
	unsigned char y, u, v;
} YUVpixel;

typedef struct RGBpixel_S {
	unsigned char r, g, b;
} RGBpixel;

/**
 * @brief Check whether the running time has been reached
 * @param[in] end_time End of run time
 * @param[in] run_time Running time
 * @return 0 has arrived, 1 has not
 */
int check_end(time_t end_time, time_t run_time);

/**
 * @NO{S08E06C02}
 * @ASIL{B}
 * @brief crc16 check
 *
 * @param[in] uint8_t const *buffer: buffer data point
 * @param[in] size_t len: data len
 * @param[out] uint16_t crc: crc16 result
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint16_t crc16(uint16_t crc, uint8_t const *buffer, size_t len);

/**
 * @NO{S08E06C02}
 * @ASIL{B}
 * @brief crc16 byte check
 *
 * @param[in] const uint8_t data: one byte data
 * @param[out] uint16_t crc: crc16 result
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read crc16_table
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//static inline uint16_t crc16_byte(uint16_t crc, const uint8_t data);

/**
 * @brief Compare the difference between the two timestamps
 * @param[in] start start time
 * @param[in] end end time
 * @return time difference(ms)
 */
int time_cost_ms(struct timespec *start, struct timespec *end);

/**
 * @brief Calculate the average frame rate
 * @param[in] pipe_id pipe id
 * @param[in] frame_count frame count
 * @param[in] start start time
 */
int cal_frame_rate(uint32_t pipe_id, uint32_t frame_count,
		   struct timespec *start);

/**
 * @brief Store data to file
 * single cache，In the form of appending writes
 * @param[in] filename Storage file name
 * @param[in] srcBuf ae_info_t data
 * @param[in] size ae_info_t size
 * @return Result error code
 */
int32_t dumpAEToFile(char *filename, char *srcBuf, uint32_t size);

/**
 * @brief Store data to file
 * single cache，In the form of appending writes
 * @param[in] filename Storage file name
 * @param[in] srcBuf image data
 * @param[in] size image size
 * @return Result error code
 */
int32_t dumpCtxToFile(char *filename, char *srcBuf, uint32_t size);

/**
 * @brief Store data to file
 * single cache
 * @param[in] filename Storage file name
 * @param[in] srcBuf image data
 * @param[in] size image size
 * @return Result error code
 */
int dumpToFile(char *filename, char *srcBuf, unsigned int size);

/**
 * @brief Store yuv data to a file
 * @param[in] filename Storage file name
 * @param[in] srcBuf y image data
 * @param[in] srcBuf1 uv image data
 * @param[in] size image size
 * @param[in] size1 image size
 * @return Result error code
 */
int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1,
		     unsigned int size, unsigned int size1);

/**
 * @brief Store pym yuv data to a file
 * @param[in] filename Storage file name
 * @param[in] srcBuf y image data
 * @param[in] srcBuf1 uv image data
 * @param[in] size y image size
 * @param[in] size1 uv image size
 * @param[in] width image width
 * @param[in] height image height
 * @param[in] stride image line span
 * @return Result error code
 */
int PymDumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1,
			unsigned int size, unsigned int size1, int width,
			int height, int stride);

/**
 * @brief nv16 data is converted to nv12 data
 * @param[in] nv16_y y image data
 * @param[in] nv16_uv uv image data
 * @param[out] nv12_img nv12 image data
 * @param[in] w image width
 * @param[in] h image height
 * @return Result error code
 */
int pixel_format_nv16_to_nv12(char *nv16_y, char *nv16_uv, char *nv12_img,
			      int w, int h);

/**
 * @brief nv24 data is converted to nv12 data
 * @param[in] nv24_y y image data
 * @param[in] nv24_uv uv image data
 * @param[out] nv12_img nv12 image data
 * @param[in] w image width
 * @param[in] h image height
 * @return Result error code
 */
int pixel_format_nv24_to_nv12(char *nv24_y, char *nv24_uv, char *nv12_img,
			      int w, int h);

/**
 * @brief rgb data is converted to nv12 data
 * @param[in] rgb_image rgb image data
 * @param[out] nv12_img nv12 image data
 * @param[in] w image width
 * @param[in] h image height
 * @return Result error code
 */
int pixel_format_rgb_to_nv12(RGBpixel *rgb_image, char *nv12_img, int w, int h);

/**
 * @brief Average brightness
 * @param[in] img_buf y image data
 * @param[in] width image width
 * @param[in] height image height
 * @param[out] y_mean average brightness
 * @return Result error code
 */
void luma_calculate(char *img_buf, uint32_t width, uint32_t height,
		    float *y_mean);

/**
 * @brief Calculate r/g, b/g average
 * @param[in] img_bufy y image data
 * @param[in] img_bufuv uv image data
 * @param[in] width image width
 * @param[in] height image height
 * @param[out] rg_mean r/g average
 * @param[out] bg_mean b/g average
 * @param[out] rgb_img Debug is used to convert yuv output to RGB data
 * @return Result error code
 */
void chroma_calculate(char *img_bufy, char *img_bufuv, uint32_t width,
		      uint32_t height, float *rg_mean, float *bg_mean,
		      char *rgb_img);

void dumpToFileChunked(const char *filename, const char *data, uint32_t size);

#ifdef __cplusplus
}
#endif // __cplusplus
#endif // __ISP_TEST_UTILS_H__