#include <math.h>
#include <stdio.h>
#include "pr_comp.h"

#define BLOCK_M 11
#define BLOCK_N 11
static double ssim_data(uint32_t width, uint32_t height, uint32_t stride, uint32_t shift_x,
		uint32_t shift_y, uint8_t *pic_1, uint8_t *pic_2, uint32_t *pic_1_mean, uint32_t *pic_2_mean)
{
	uint32_t y = 0;
	uint32_t x = 0;

	const double c1 = 6.5025;
	const double c2 = 58.5225;

	double ssim = 0.0;

	uint32_t sum_x = 0;
	uint32_t sum_y = 0;

	double mean_x = 0;
	double mean_y = 0;

	double sig_x = 0.0;
	double sig_y = 0.0;

	double sig_xy = 0.0;

	if ((height < 10) || (width < 10) || (stride < width) || ((shift_x + width) > stride)) {
		printf(" %s, note: pic size is too small! shift %d, width %d, stride %d\n", __func__, shift_x, width, stride);
		return ssim;
	}

	for (y = shift_y; y < height + shift_y; y++) {
		for (x = shift_x; x < width + shift_x; x++) {
			if (x >= 1920 || y >= 1080) {
				printf("----------x = %d, y = %d \n", x, y);
			}
			sum_x += pic_1[y * stride + x];
			sum_y += pic_2[y * stride + x];
		}
	}
	mean_x = sum_x / (width * height);
	mean_y = sum_y / (width * height);
	*pic_1_mean = (uint32_t)(mean_x + 0.5555);
	*pic_2_mean = (uint32_t)(mean_y + 0.5555);
	// printf("mean_x %d, mean_y %d\n", (int)mean_x, (int)mean_y);

	for (y = shift_y; y < height + shift_y; y++) {
		for (x = shift_x; x < width + shift_x; x++) {
			if (x >= 1920 || y >= 1080) {
				printf("----------x = %d, y = %d \n", x, y);
			}
			sig_x += pow(((double)(pic_1[y * stride + x]) - mean_x), 2);
			sig_y += pow(((double)(pic_2[y * stride + x]) - mean_y), 2);
			sig_xy += abs(((double)(pic_1[y * stride + x]) - mean_x) * ((double)(pic_2[y * stride + x]) - mean_y));
		}
	}
	sig_x = sig_x / (width * height - 1);
	sig_y = sig_y / (width * height - 1);
	sig_xy = sig_xy / (width * height - 1);

	// printf("width %d, height %d, mean_x %lf, mean_y %lf, sig_x %lf, sig_y %lf, sig_xy %lf\n", width, height, mean_x, mean_y, sig_x, sig_y, sig_xy);

	ssim = ((2*mean_x*mean_y + c1) * (2*sig_xy + c2)) / ((mean_x * mean_x + mean_y * mean_y + c1) * (sig_x + sig_y + c2));

	return ssim;
}

static double ssim_data_rb(uint32_t width, uint32_t height, uint32_t stride, uint32_t shift_x,
		uint32_t shift_y, uint8_t *pic_1, uint8_t *pic_2)
{
	uint32_t y = 0;
	uint32_t x = 0;

	const double c1 = 6.5025;
	const double c2 = 58.5225;

	double ssim = 0.0;

	uint32_t sum_x = 0;
	uint32_t sum_y = 0;

	double mean_x = 0;
	double mean_y = 0;

	double sig_x = 0.0;
	double sig_y = 0.0;

	double sig_xy = 0.0;

	if ((height < 10) || (width < 10) || (stride < width) || ((shift_x + width) > stride)) {
		printf(" %s, note: pic size is too small! shift %d, width %d, stride %d\n", __func__, shift_x, width, stride);
		return ssim;
	}

	for (y = shift_y; y < height + shift_y; y++) {
		for (x = 0; x < width; x++) {
			sum_x += pic_1[y * stride + x * 2 + shift_x];
			sum_y += pic_2[y * stride + x * 2 + shift_x];
		}
	}
	mean_x = sum_x / (width * height);
	mean_y = sum_y / (width * height);

	for (y = shift_y; y < height + shift_y; y++) {
		for (x = 0; x < width; x++) {
			if (x * 2 + shift_x >= 1920) {
				printf("----------x = %d, y = %d \n", x, y);
			}
			sig_x += pow(((double)(pic_1[y * stride + x * 2 + shift_x]) - mean_x), 2);
			sig_y += pow(((double)(pic_2[y * stride + x * 2 + shift_x]) - mean_y), 2);
			sig_xy += abs(((double)(pic_1[y * stride + x * 2 + shift_x]) - mean_x) * ((double)(pic_2[y * stride + x * 2 + shift_x]) - mean_y));
		}
	}
	sig_x = sig_x / (width * height - 1);
	sig_y = sig_y / (width * height - 1);
	sig_xy = sig_xy / (width * height - 1);

	// printf("width %d, height %d, mean_x %lf, mean_y %lf, sig_x %lf, sig_y %lf, sig_xy %lf\n", width, height, mean_x, mean_y, sig_x, sig_y, sig_xy);

	ssim = ((2*mean_x*mean_y + c1) * (2*sig_xy + c2)) / ((mean_x * mean_x + mean_y * mean_y + c1) * (sig_x + sig_y + c2));

	return ssim;
}

// check y.
//                    mean        0 ,   10,  20,    30,   40,   50,   60,   70,   80,  90,   100,
const static float coeff[11] = {1.40, 1.35, 1.35, 1.30, 1.25, 1.25, 1.20, 1.10, 1.05, 1.00, 1.00,};
double ssim_pic(uint32_t width, uint32_t height, uint32_t stride, uint8_t *pic_1, uint8_t *pic_2)
{
	double ssim_out = 0.0;
	double ssim_max = 0.0;
	double ssim_min = 0.0;
	double ssim_ptr[3] = {0.0, 0.0, 0.0};
	uint32_t shift_x = 0;
	uint32_t shift_y = 0;

	uint32_t x = 0;
	uint32_t y = 0;
	uint32_t x_count = 30;
	uint32_t y_count = 30;
	uint32_t x_start = 30;
	uint32_t y_start = 30;
	uint32_t x_mean = 0;
	uint32_t x_temp = 0;
	uint32_t y_temp = 0;
	uint32_t x_temp_sum = 0;
	uint32_t y_temp_sum = 0;
	uint32_t y_mean = 0;
	uint32_t x_local = 0;
	uint32_t x_mean_temp = 0;
	uint32_t y_mean_temp = 0;
	uint32_t count_sum = 0;

	if ((width < 480) || (height < 240)) {
		printf(" %s, note: pic size should greater than 120x120\n", __func__);
		return 0;
	}

	uint32_t x_offset = (width - 60) / 30;
	uint32_t y_offset = (height - 60) / 90;

	// x_offset = (x_offset > 0) ? x_offset : 1;
	// y_offset = (y_offset > 0) ? y_offset : 1;

	uint32_t count = 0;

	ssim_ptr[0] = 0;
	x_start = 30;
	y_start = 30;
	count = 0;
	x_temp = 0;
	y_temp = 0;
	x_temp_sum = 0;
	y_temp_sum = 0;
	if (x_count && y_count) {
		for (y = 0; y < y_count; y++) {
			for (x = 0; x < x_count; x++) {
				shift_x = x_start + x * x_offset;
				shift_y = y_start + y * y_offset;
				if ((shift_y + 11 < height) && (shift_x + 11 < width)) {
					ssim_ptr[0] += ssim_data(11, 11, stride, shift_x, shift_y, pic_1, pic_2, &x_mean_temp, &y_mean_temp);
					x_mean += x_mean_temp;
					y_mean += y_mean_temp;
					x_temp_sum += x_mean_temp;
					y_temp_sum += y_mean_temp;
					count++;
				}
			}
		}
		if (count) {
			ssim_ptr[0] = ssim_ptr[0] / (count);
			count_sum += count;
			x_temp = x_temp_sum / count;
			y_temp = y_temp_sum / count;
		}
	}

	x_temp = x_temp > y_temp ? x_temp : y_temp;
	x_local = (uint32_t)((x_temp + 5) / 10);
	x_local = x_local < 10 ? x_local : 10;
	printf("ssim_ptf y %lf, %lf, mean x %d, y %d, x_local %d\n", ssim_ptr[0], ssim_ptr[0] * coeff[x_local], x_temp, y_temp, x_local);
	ssim_ptr[0] = ssim_ptr[0] * coeff[x_local];

	ssim_ptr[1] = 0;
	x_start = 30;
	y_start = 20 + (height / 3);
	count = 0;
	x_temp = 0;
	y_temp = 0;
	x_temp_sum = 0;
	y_temp_sum = 0;
	if (x_count && y_count) {
		for (y = 0; y < y_count; y++) {
			for (x = 0; x < x_count; x++) {
				shift_x = x_start + x * x_offset;
				shift_y = y_start + y * y_offset;
				if ((shift_y + 11 < height) && (shift_x + 11 < width)) {
					ssim_ptr[1] += ssim_data(11, 11, stride, shift_x, shift_y, pic_1, pic_2, &x_mean_temp, &y_mean_temp);
					x_mean += x_mean_temp;
					y_mean += y_mean_temp;
					x_temp_sum += x_mean_temp;
					y_temp_sum += y_mean_temp;
					count++;
				}
			}
		}
		if (count) {
			ssim_ptr[1] = ssim_ptr[1] / (count);
			count_sum += count;
			x_temp = x_temp_sum / count;
			y_temp = y_temp_sum / count;
		}
	}

	x_temp = x_temp > y_temp ? x_temp : y_temp;
	x_local = (uint32_t)((x_temp + 5) / 10);
	x_local = x_local < 10 ? x_local : 10;
	printf("ssim_ptf y %lf, %lf, mean x %d, y %d, x_local %d\n", ssim_ptr[1], ssim_ptr[1] * coeff[x_local], x_temp, y_temp, x_local);
	ssim_ptr[1] = ssim_ptr[1] * coeff[x_local];

	ssim_ptr[2] = 0;
	x_start = 30;
	y_start = 10 + (2 * height / 3);
	count = 0;
	x_temp = 0;
	y_temp = 0;
	x_temp_sum = 0;
	y_temp_sum = 0;
	if (x_count && y_count) {
		for (y = 0; y < y_count; y++) {
			for (x = 0; x < x_count; x++) {
				shift_x = x_start + x * x_offset;
				shift_y = y_start + y * y_offset;
				if ((shift_y + 11 < height) && (shift_x + 11 < width)) {
					ssim_ptr[2] += ssim_data(11, 11, stride, shift_x, shift_y, pic_1, pic_2, &x_mean_temp, &y_mean_temp);
					x_mean += x_mean_temp;
					y_mean += y_mean_temp;
					x_temp_sum += x_mean_temp;
					y_temp_sum += y_mean_temp;
					count++;
				}
			}
		}
		if (count) {
			ssim_ptr[2] = ssim_ptr[2] / (count);
			count_sum += count;
			x_temp = x_temp_sum / count;
			y_temp = y_temp_sum / count;
		}
	}
	if (count_sum) {
		x_mean = x_mean / count_sum;
		y_mean = y_mean / count_sum;
	}

	x_temp = x_temp > y_temp ? x_temp : y_temp;
	x_local = (uint32_t)((x_temp + 5) / 10);
	x_local = x_local < 10 ? x_local : 10;
	printf("ssim_ptf y %lf, %lf, mean x %d, y %d, x_local %d\n", ssim_ptr[2], ssim_ptr[2] * coeff[x_local], x_temp, y_temp, x_local);
	ssim_ptr[2] = ssim_ptr[2] * coeff[x_local];

	printf("ssim_ptf y %lf, %lf, %lf, mean x %d, y %d\n", ssim_ptr[0], ssim_ptr[1], ssim_ptr[2], x_mean, y_mean);

	x_mean = x_mean > y_mean ? x_mean : y_mean;
	x_mean = (uint32_t)((x_mean + 5) / 10);
	x_mean = x_mean < 10 ? x_mean : 10;

	ssim_min = ssim_ptr[0];
	ssim_min = ssim_min > ssim_ptr[1] ? ssim_ptr[1] : ssim_min;
	ssim_min = ssim_min > ssim_ptr[2] ? ssim_ptr[2] : ssim_min;

	ssim_max = ssim_ptr[0];
	ssim_max = ssim_max < ssim_ptr[1] ? ssim_ptr[1] : ssim_max;
	ssim_max = ssim_max < ssim_ptr[2] ? ssim_ptr[2] : ssim_max;

	if (ssim_max < (ssim_min + 0.06)) {
		ssim_out = (ssim_ptr[0] + ssim_ptr[1] + ssim_ptr[2]) / 3;
	} else {
		ssim_out = ssim_min;
	}

	printf("ssim_min  %lf, max %lf, out %lf, mean x %d\n", ssim_min, ssim_max, ssim_out, x_mean);

	return ssim_out;
}

// check r/b
double ssim_pic_rb(uint32_t width, uint32_t height, uint32_t stride, uint8_t *pic_1, uint8_t *pic_2)
{
	double ssim_out = 0.0;
	double ssim_ptr[2] = {0.0, 0.0};
	uint32_t shift_x = 0;
	uint32_t shift_y = 0;

	uint32_t x = 0;
	uint32_t y = 0;
	uint32_t x_count = 30;
	uint32_t y_count = 30;
	uint32_t x_start = 30;
	uint32_t y_start = 30;

	if ((width < 480) || (height < 240)) {
		printf(" %s, note: pic size should greater than 120x120\n", __func__);
		return 0;
	}

	uint32_t x_offset = (width - 60) / 90;
	uint32_t y_offset = (height - 60) / 180;

	// x_offset = (x_offset > 0) ? x_offset : 1;
	// y_offset = (y_offset > 0) ? y_offset : 1;

	uint32_t count = 0;

	// u
	ssim_ptr[0] = 0;
	x_start = width / 3;
	y_start = height / 6;
	if (x_count && y_count) {
		for (y = 0; y < y_count; y++) {
			for (x = 0; x < x_count; x++) {
				shift_x = x_start + x * x_offset;
				shift_y = y_start + y * y_offset;
				if (shift_x % 2 != 0) {
					shift_x = shift_x + 1;
				}
				if ((shift_y + 11 < height) && (shift_x + 11 < width)) {
					ssim_ptr[0] += ssim_data_rb(11, 11, stride, shift_x, shift_y, pic_1, pic_2);
					count++;
				}
			}
		}
		if (count) {
			ssim_ptr[0] = ssim_ptr[0] / (count);
		}
	}

	// v
	ssim_ptr[1] = 0;
	x_start = width / 3;
	y_start = height / 6;
	count = 0;
	if (x_count && y_count) {
		for (y = 0; y < y_count; y++) {
			for (x = 0; x < x_count; x++) {
				shift_x = x_start + x * x_offset;
				shift_y = y_start + y * y_offset;
				if (shift_x % 2 == 0) {
					shift_x = shift_x + 1;
				}
				if ((shift_y + 11 < height) && (shift_x + 11 < width)) {
					ssim_ptr[1] += ssim_data_rb(11, 11, stride, shift_x, shift_y, pic_1, pic_2);
					count++;
				}
			}
		}
		if (count) {
			ssim_ptr[1] = ssim_ptr[1] / (count);
		}
	}

	printf("ssim_ptf r & b %lf, %lf\n", ssim_ptr[0], ssim_ptr[1]);

	ssim_out = (ssim_ptr[0] + ssim_ptr[1]) / 2;
	ssim_out = ssim_out > ssim_ptr[0] ? ssim_ptr[0] : ssim_out;
	ssim_out = ssim_out > ssim_ptr[1] ? ssim_ptr[1] : ssim_out;

	return ssim_out;
}
