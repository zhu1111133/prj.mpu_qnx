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

#include "isp_test_utils.h"

int check_end(time_t end_time, time_t run_time)
{
	struct timespec now_time;
	clock_gettime(CLOCK_MONOTONIC, &now_time);
	return !(now_time.tv_sec > end_time && run_time > 0);
}

int time_cost_ms(struct timespec *start, struct timespec *end)
{
	int time_ms = -1;
	time_ms = (end->tv_sec - start->tv_sec) * 1000 +
		  (end->tv_nsec - start->tv_nsec) / 1000000;
	return time_ms;
}

int cal_frame_rate(uint32_t pipe_id, uint32_t frame_count,
		   struct timespec *start)
{
	struct timespec end = { 0 };
	int32_t		time_cost = 0;
	float		frame_fps = 0.00;

	clock_gettime(CLOCK_MONOTONIC, &end);
	time_cost = time_cost_ms(start, &end);
	frame_fps = (float)frame_count / ((float)time_cost / 1000);
	test_vio_info(
		"pipe_id(%d) running time=%d(ms) frames=%d average frame rate=%.2f\n",
		pipe_id, time_cost, frame_count, frame_fps);

		return 0;
}

int32_t dumpAEToFile(char *filename, char *srcBuf, uint32_t size)
{
	// for dump ae
	FILE *aeFd = NULL;
	aeFd = fopen(filename, "w+");

	if (aeFd == NULL) {
		test_vio_err("ERRopen(%s) fail", filename);
		return -1;
	}

	fwrite(srcBuf, 1, size, aeFd);

	fflush(aeFd);

	if (aeFd)
		fclose(aeFd);

	return 0;
}

int32_t dumpCtxToFile(char *filename, char *srcBuf, uint32_t size)
{
	// for dump context
	FILE *yuvFd = NULL;
	char *buffer = NULL;
	yuvFd = fopen(filename, "ab+");

	if (yuvFd == NULL) {
		test_vio_err("ERRopen(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size);

	if (buffer == NULL) {
		test_vio_err("ERR:malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);

	fflush(stdout);

	fwrite(buffer, 1, size, yuvFd);

	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer) {
		free(buffer);
		buffer = NULL;
	}

	return 0;
}

int dumpToFile(char *filename, char *srcBuf, unsigned int size)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");
	if (yuvFd == NULL) {
		test_vio_err("open(%s) fail\n", filename);
		return -1;
	}

	buffer = (char *)malloc(size);

	if (buffer == NULL) {
		test_vio_err("ERR:malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);

	fflush(stdout);

	fwrite(buffer, 1, size, yuvFd);

	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer) {
		free(buffer);
		buffer = NULL;
	}

	return 0;
}


int pixel_format_nv16_to_nv12(char *nv16_y, char *nv16_uv, char *nv12_img,
			      int w, int h)
{
	char *nv12_u = NULL;
	char *nv12_v = NULL;
	char *nv16_u = NULL;
	char *nv16_v = NULL;
	int   i, j;

	if (!nv16_y || !nv16_uv || !nv12_img || ((w * h) <= 0)) {
		test_vio_err("ERROR: %s input args invalid!\n", __func__);
		return -1;
	}

	nv12_u = nv12_img + w * h;
	nv12_v = nv12_u + 1;
	nv16_u = nv16_uv;
	nv16_v = nv16_u + 1;

	/* copy y dates directly */
	memcpy(nv12_img, nv16_y, w * h);

	for (i = 0; i < (h / 2); i++) {
		for (j = 0; j < (w / 2); j++) {
			nv16_v = nv16_u + 1;
			nv12_v = nv12_u + 1;
			*nv12_u = *nv16_u;
			*nv12_v = *nv16_v;

			nv12_u += 2;
			nv16_u += 2;
		}
		nv16_u = nv16_u + w;
	}
	return 0;
}

int pixel_format_nv24_to_nv12(char *nv24_y, char *nv24_uv, char *nv12_img,
			      int w, int h)
{
	char *nv12_u = NULL;
	char *nv12_v = NULL;
	char *nv24_u = NULL;
	char *nv24_v = NULL;
	int   i, j;

	if (!nv24_y || !nv24_uv || !nv12_img || ((w * h) <= 0)) {
		test_vio_err("ERROR: %s input args invalid!\n", __func__);
		return -1;
	}

	nv12_u = nv12_img + w * h;
	nv12_v = nv12_u + 1;
	nv24_u = nv24_uv;
	nv24_v = nv24_u + 1;

	/* copy y dates directly */
	memcpy(nv12_img, nv24_y, w * h);

	for (i = 0; i < (h / 2); i++) {
		for (j = 0; j < (w / 2); j++) {
			nv24_v = nv24_u + 1;
			nv12_v = nv12_u + 1;

			*nv12_u = *nv24_u;
			*nv12_v = *nv24_v;

			nv12_u += 2;
			nv24_u += 4;
		}
		nv24_u = nv24_u + w * 2;
	}

	return 0;
}

int pixel_format_rgb_to_nv12(RGBpixel *rgb_image, char *nv12_img, int width,
			     int height)
{
	int	  i, j;
	YUVpixel *yuv_image;
	RGBpixel *rgb_pixel;
	YUVpixel *yuv_pixel;
	char	 *y_plane, *uv_plane;

	/*
     *[r g b] [r g b] [r g b] [r g b]
     *[r g b] [r g b] [r g b] [r g b]
     *[r g b] [r g b] [r g b] [r g b]
     *[r g b] [r g b] [r g b] [r g b]
     */
	/*
     *[y u v] [y u v] [y u v] [y u v]
     *[y u v] [y u v] [y u v] [y u v]
     *[y u v] [y u v] [y u v] [y u v]
     *[y u v] [y u v] [y u v] [y u v]
     */

	if (!rgb_image || !nv12_img || (width <= 0) || (height <= 0)) {
		test_vio_err("ERROR: %s input args invalid!\n", __func__);
		return -1;
	}

	yuv_image = (YUVpixel *)malloc(width * height * sizeof(YUVpixel));
	// rgb to yuv444 packed format
	// Blocks with width x height,Each block has 1 r, 1 g, and 1 b
	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j++) {
			rgb_pixel = rgb_image + i * width + j;
			yuv_pixel = yuv_image + i * width + j;

			yuv_pixel->y = (unsigned char)(0.299 * rgb_pixel->r +
						       0.587 * rgb_pixel->g +
						       0.114 * rgb_pixel->b);
			yuv_pixel->u =
				(unsigned char)(-0.169 * rgb_pixel->r -
						0.331 * rgb_pixel->g +
						0.5 * rgb_pixel->b + 128);
			yuv_pixel->v =
				(unsigned char)(0.5 * rgb_pixel->r -
						0.419 * rgb_pixel->g -
						0.081 * rgb_pixel->b + 128);
		}
	}

	// yuv444 packed to nv12 format
	y_plane = nv12_img;
	uv_plane = nv12_img + width * height;
	// Copy y component
	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j++) {
			y_plane[i * width + j] = yuv_image[i * width + j].y;
		}
	}

	/*
     *[y00 u00 v00] [y01 u01 v01] [y02 u02 v02] [y03 u03 v03]
     *[y10 u10 v10] [y11 u11 v11] [y12 u12 v12] [y13 u13 v13]
     *[y20 u20 v20] [y21 u21 v21] [y22 u22 v22] [y23 u23 v23]
     *[y30 u30 v30] [y31 u31 v31] [y32 u32 v32] [y33 u33 v33]
     */
	/*
     *cb00=(u00+u01+u10+u11)/4, cr00=(v00+v01+v10+v11)/4
     *cb01=(u02+u03+u12+u13)/4, cr01=(v02+v03+v12+v13)/4
     *cb10=(u20+u21+u30+u31)/4, cr10=(v20+v21+v30+v31)/4
     *cb11=(u22+u23+u32+u33)/4, cr11=(v22+v23+v32+v33)/4
     *[cb00 cr00] [cb01 cr01]
     *[cb10 cr10] [cb11 cr11]
     */
	// The uv components were sampled in 2x2 blocks on average
	for (i = 0; i < height; i += 2) {
		for (j = 0; j < width; j += 2) {
			yuv_pixel = yuv_image + i * width + j;
			// u
			*uv_plane++ = (unsigned char)((yuv_pixel[0].u +
						       yuv_pixel[1].u +
						       yuv_pixel[width].u +
						       yuv_pixel[width + 1].u) /
						      4);
			// v
			*uv_plane++ = (unsigned char)((yuv_pixel[0].v +
						       yuv_pixel[1].v +
						       yuv_pixel[width].v +
						       yuv_pixel[width + 1].v) /
						      4);
			;
		}
	}

	free(yuv_image);
	yuv_image = NULL;

	return 0;
}

void luma_calculate(char *img_buf, uint32_t width, uint32_t height,
		    float *y_mean)
{
	int32_t	 y_sum = 0;
	uint32_t y_size = width * height;

	if (img_buf == NULL || y_mean == NULL) {
		test_vio_err("img_buf is NULL\n");
		return;
	}

	for (uint32_t i = 0; i < y_size; i++) // y w*h
	{
		y_sum += img_buf[i];
	}
	*y_mean = (float)(y_sum / y_size) / 255;

	return;
}

// RGB taking value interval [0,255]
void taking_value_interval(int32_t *rgb, int32_t vmin, int32_t vmax)
{
	if (rgb == NULL) {
		test_vio_err("rgb is NULL\n");
		return;
	}

	*rgb = (*rgb < vmin) ? vmin : *rgb;
	*rgb = (*rgb > vmax) ? vmax : *rgb;

	return;
}

void chroma_calculate(char *img_bufy, char *img_bufuv, uint32_t width,
		      uint32_t height, float *rg_mean, float *bg_mean,
		      char *rgb_img)
{
	int32_t	 i, j;
	int32_t	 index = 0, uv_index = 0;
	int32_t	 y, u, v, r, g, b;
	uint32_t r_sum = 0, g_sum = 0, b_sum = 0;
	float	 r_mean, g_mean, b_mean;

	if (img_bufy == NULL || img_bufuv == NULL || rg_mean == NULL ||
	    bg_mean == NULL) {
		test_vio_err("img_bufy is NULL\n");
		return;
	}

	/*
     *Y00    Y01    Y02    Y03
     *Y10    Y11    Y12    Y13
     *Y20    Y21    Y22    Y23
     *Y30    Y31    Y32    Y33
     *Cb00   Cr00   Cb01   Cr01
     *Cb10   Cr10   Cb11   Cr11
     */
	for (i = 0; i < (int32_t)(height); i++) {
		for (j = 0; j < (int32_t)(width); j++) {
			index = i * width + j; // Traversal y
			// 4 y's with a set of UVs, Y00 Y01 Y10 Y11 & Cb00 Cr00
			uv_index = i / 2 * width + j - j % 2;
			y = img_bufy[index];
			u = img_bufuv[uv_index];
			v = img_bufuv[uv_index + 1];
			r = 1.164 * (y - 16) + 1.596 * (v - 128); //[BT601]
			g = 1.164 * (y - 16) - 0.813 * (v - 128) -
			    0.391 * (u - 128);
			b = 1.164 * (y - 16) + 2.018 * (u - 128);
			taking_value_interval(&r, 0, 255); // RGB [0,255]
			taking_value_interval(&g, 0, 255);
			taking_value_interval(&b, 0, 255);
			r_sum += r;
			g_sum += g;
			b_sum += b;
			// rgb debug, The user allocates 3x memory
			if (rgb_img != NULL) {
				rgb_img[index * 3 + 0] = r;
				rgb_img[index * 3 + 1] = g;
				rgb_img[index * 3 + 2] = b;
			}
		}
	}
	r_mean = (float)(r_sum / (index + 1));
	g_mean = (float)(g_sum / (index + 1));
	b_mean = (float)(b_sum / (index + 1));
	test_vio_info("r g b mean %f %f %f\n", r_mean, g_mean, b_mean);
	if (g_mean == 0.00) {
		*rg_mean = 0.00;
		*bg_mean = 0.00;
	} else {
		*rg_mean = r_mean / g_mean;
		*bg_mean = b_mean / g_mean;
	}

	return;
}

/**
* Purpose: store crc16_table value
* Value: fixed string value
* Range: hbn_api_isp.c
* Attention: NA
*/
uint16_t const crc16_table[256] = {
	0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241, 0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1,
	0xC481, 0x0440, 0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40, 0x0A00, 0xCAC1, 0xCB81, 0x0B40,
	0xC901, 0x09C0, 0x0880, 0xC841, 0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40, 0x1E00, 0xDEC1,
	0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41, 0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641,
	0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040, 0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1,
	0xF281, 0x3240, 0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441, 0x3C00, 0xFCC1, 0xFD81, 0x3D40,
	0xFF01, 0x3FC0, 0x3E80, 0xFE41, 0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840, 0x2800, 0xE8C1,
	0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41, 0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
	0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640, 0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0,
	0x2080, 0xE041, 0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240, 0x6600, 0xA6C1, 0xA781, 0x6740,
	0xA501, 0x65C0, 0x6480, 0xA441, 0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41, 0xAA01, 0x6AC0,
	0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840, 0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
	0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40, 0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1,
	0xB681, 0x7640, 0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041, 0x5000, 0x90C1, 0x9181, 0x5140,
	0x9301, 0x53C0, 0x5280, 0x9241, 0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440, 0x9C01, 0x5CC0,
	0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40, 0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
	0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40, 0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0,
	0x4C80, 0x8C41, 0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641, 0x8201, 0x42C0, 0x4380, 0x8341,
	0x4100, 0x81C1, 0x8081, 0x4040
};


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
inline uint16_t crc16_byte(uint16_t crc, const uint8_t data)
{
	const uint16_t shirt_8 = 8;
	const uint8_t max_data = 0xff;
	return (crc >> shirt_8) ^ crc16_table[(crc ^ data) & max_data];
}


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
uint16_t crc16(uint16_t crc, uint8_t const *buffer, size_t len)
{
	while (len--)
		crc = crc16_byte(crc, *buffer++);
	return crc;
}
