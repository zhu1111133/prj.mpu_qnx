/**
 * Copyright 2023 <Copyright hobot>
 * @brief Test isp check tuning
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

#include "test_isp_check_tuning.h"
#include "hb_mem_mgr.h"
#include "test_isp_src.h"
#include "isp_test_utils.h"

//static pthread_mutex_t isp_hbmems_lock = PTHREAD_MUTEX_INITIALIZER;

#define CRC_NEXT(crc, byte, crc_lut) (crc_lut[((byte) ^ ((crc) >> 8)) & 0xff] ^ ((crc) << 8))

static const uint16_t ccitt_lut[0x100] = {
	0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50A5, 0x60C6, 0x70E7, 0x8108, 0x9129, 0xA14A, 0xB16B, 0xC18C,
	0xD1AD, 0xE1CE, 0xF1EF, 0x1231, 0x0210, 0x3273, 0x2252, 0x52B5, 0x4294, 0x72F7, 0x62D6, 0x9339, 0x8318,
	0xB37B, 0xA35A, 0xD3BD, 0xC39C, 0xF3FF, 0xE3DE, 0x2462, 0x3443, 0x0420, 0x1401, 0x64E6, 0x74C7, 0x44A4,
	0x5485, 0xA56A, 0xB54B, 0x8528, 0x9509, 0xE5EE, 0xF5CF, 0xC5AC, 0xD58D, 0x3653, 0x2672, 0x1611, 0x0630,
	0x76D7, 0x66F6, 0x5695, 0x46B4, 0xB75B, 0xA77A, 0x9719, 0x8738, 0xF7DF, 0xE7FE, 0xD79D, 0xC7BC, 0x48C4,
	0x58E5, 0x6886, 0x78A7, 0x0840, 0x1861, 0x2802, 0x3823, 0xC9CC, 0xD9ED, 0xE98E, 0xF9AF, 0x8948, 0x9969,
	0xA90A, 0xB92B, 0x5AF5, 0x4AD4, 0x7AB7, 0x6A96, 0x1A71, 0x0A50, 0x3A33, 0x2A12, 0xDBFD, 0xCBDC, 0xFBBF,
	0xEB9E, 0x9B79, 0x8B58, 0xBB3B, 0xAB1A, 0x6CA6, 0x7C87, 0x4CE4, 0x5CC5, 0x2C22, 0x3C03, 0x0C60, 0x1C41,
	0xEDAE, 0xFD8F, 0xCDEC, 0xDDCD, 0xAD2A, 0xBD0B, 0x8D68, 0x9D49, 0x7E97, 0x6EB6, 0x5ED5, 0x4EF4, 0x3E13,
	0x2E32, 0x1E51, 0x0E70, 0xFF9F, 0xEFBE, 0xDFDD, 0xCFFC, 0xBF1B, 0xAF3A, 0x9F59, 0x8F78, 0x9188, 0x81A9,
	0xB1CA, 0xA1EB, 0xD10C, 0xC12D, 0xF14E, 0xE16F, 0x1080, 0x00A1, 0x30C2, 0x20E3, 0x5004, 0x4025, 0x7046,
	0x6067, 0x83B9, 0x9398, 0xA3FB, 0xB3DA, 0xC33D, 0xD31C, 0xE37F, 0xF35E, 0x02B1, 0x1290, 0x22F3, 0x32D2,
	0x4235, 0x5214, 0x6277, 0x7256, 0xB5EA, 0xA5CB, 0x95A8, 0x8589, 0xF56E, 0xE54F, 0xD52C, 0xC50D, 0x34E2,
	0x24C3, 0x14A0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405, 0xA7DB, 0xB7FA, 0x8799, 0x97B8, 0xE75F, 0xF77E,
	0xC71D, 0xD73C, 0x26D3, 0x36F2, 0x0691, 0x16B0, 0x6657, 0x7676, 0x4615, 0x5634, 0xD94C, 0xC96D, 0xF90E,
	0xE92F, 0x99C8, 0x89E9, 0xB98A, 0xA9AB, 0x5844, 0x4865, 0x7806, 0x6827, 0x18C0, 0x08E1, 0x3882, 0x28A3,
	0xCB7D, 0xDB5C, 0xEB3F, 0xFB1E, 0x8BF9, 0x9BD8, 0xABBB, 0xBB9A, 0x4A75, 0x5A54, 0x6A37, 0x7A16, 0x0AF1,
	0x1AD0, 0x2AB3, 0x3A92, 0xFD2E, 0xED0F, 0xDD6C, 0xCD4D, 0xBDAA, 0xAD8B, 0x9DE8, 0x8DC9, 0x7C26, 0x6C07,
	0x5C64, 0x4C45, 0x3CA2, 0x2C83, 0x1CE0, 0x0CC1, 0xEF1F, 0xFF3E, 0xCF5D, 0xDF7C, 0xAF9B, 0xBFBA, 0x8FD9,
	0x9FF8, 0x6E17, 0x7E36, 0x4E55, 0x5E74, 0x2E93, 0x3EB2, 0x0ED1, 0x1EF0
};


uint16_t acrc_ccitt_byte(const uint16_t seed, const unsigned char byte)
{
	return CRC_NEXT(seed, byte, ccitt_lut);
}

const float ae_table_up[15][15] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
	  1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
	  1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
	  1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
	  1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
	  1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
	  1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
	  1.0f, 1.0f, 1.0f, 1.0f },
	{ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	  0.0f, 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	  0.0f, 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	  0.0f, 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	  0.0f, 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	  0.0f, 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	  0.0f, 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	  0.0f, 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	  0.0f, 0.0f, 0.0f, 0.0f }
};

void dbg_ae_info(uint32_t pipe_id, ae_info_t *ae_info)
{
	if(g_vio_ctx.ae_awb_debug == 1){
		test_vio_info("pipe_id(%d) ae_info.cur_lux %u.\n", pipe_id,
				ae_info->cur_lux);
		test_vio_info("pipe_id(%d) ae_info.ae_exposure %u.\n", pipe_id,
				ae_info->ae_exposure);
		test_vio_info("pipe_id(%d) ae_info.again %u.\n", pipe_id,
				ae_info->again);
		test_vio_info("pipe_id(%d) ae_info.dgain %u.\n", pipe_id,
				ae_info->dgain);
		test_vio_info("pipe_id(%d) ae_info.ispgain %u.\n", pipe_id,
				ae_info->ispgain);
		test_vio_info("pipe_id(%d) ae_info.sys_exposure %u.\n", pipe_id,
				ae_info->sys_exposure);
		test_vio_info("pipe_id(%d) ae_info.status_info_exp_log2 %u.\n",
			pipe_id, ae_info->status_info_exp_log2);
	}
	return;
}

void dbg_awb_info(uint32_t pipe_id, awb_info_t *awb_info)
{
	if(g_vio_ctx.ae_awb_debug == 1){
		test_vio_info("pipe_id(%d) awb_info.rgain = %u.\n", pipe_id,
			awb_info->rgain);
		test_vio_info("pipe_id(%d) awb_info.bgain = %u.\n", pipe_id,
			awb_info->bgain);
		test_vio_info("pipe_id(%d) awb_info.cct = %u.\n", pipe_id,
			awb_info->cct);
	}
	return;
}

void dbg_ae_stat(uint32_t pipe_id, isp_statistics_t *ae_statistics)
{
	if(g_vio_ctx.ae_awb_debug == 1){
		test_vio_info("pipe_id(%d) ae_stat.frame_id = %d\n", pipe_id,
				ae_statistics->frame_id);
		test_vio_info("pipe_id(%d) ae_stat.timestamp = %#lx\n", pipe_id,
				ae_statistics->timestamp);
		test_vio_info("pipe_id(%d) ae_stat.buf_idx = %d\n", pipe_id,
				ae_statistics->buf_idx);
		test_vio_info("pipe_id(%d) ae_stat.len = %d\n", pipe_id,
				ae_statistics->len);

		//for (int32_t i = 0; i < ae_statistics->len; i += 4) {
		for (int32_t i = 0; i < HISTOGRAM_BUFFER_SIZE_BYTES; i += 4) {
			test_alog_info(
				"pipe_id(%d) AeStat get[%p]:%#x\n", pipe_id,
				(uint32_t *)((uint64_t)ae_statistics->data + i),
				*(uint32_t *)((uint64_t)ae_statistics->data + i));
		}
	}
	return;
}

void dbg_awb_stat(uint32_t pipe_id, isp_statistics_t *awb_statistics)
{
	if(g_vio_ctx.ae_awb_debug == 1){
		test_vio_info("pipe_id(%d) awb_stat.frame_id = %d\n", pipe_id,
				awb_statistics->frame_id);
		test_vio_info("pipe_id(%d) awb_stat.timestamp = %#lx\n", pipe_id,
				awb_statistics->timestamp);
		test_vio_info("pipe_id(%d) awb_stat.buf_idx = %d\n", pipe_id,
				awb_statistics->buf_idx);
		test_vio_info("pipe_id(%d) awb_stat.len = %d\n", pipe_id,
				awb_statistics->len);

		//for (int32_t i = 0; i < awb_statistics->len; i += 4) {
		for (int32_t i = 0; i < AWB_BUFFER_SIZE_BYTES; i += 4) {
			test_alog_info(
				"pipe_id(%d) AwbStat get[%p]:%#x\n", pipe_id,
				(uint32_t *)((uint64_t)awb_statistics->data + i),
				*(uint32_t *)((uint64_t)awb_statistics->data + i));
		}
	}
	return;
}

void dbg_cmd_api(uint32_t pipe_id, isp_cmd_api_t *cmd_api)
{
	if(g_vio_ctx.ae_awb_debug == 1){
		test_vio_info("pipe_id(%d) cmd_api.set_dir: %d\n", pipe_id,
				cmd_api->dir);
		test_vio_info("pipe_id(%d) cmd_api.cmd_type: %d\n", pipe_id,
				cmd_api->cmd_type);
		test_vio_info("pipe_id(%d) cmd_api.cmd: 0x%08X\n", pipe_id,
				cmd_api->cmd);
		test_vio_info("pipe_id(%d) cmd_api.set_value: %#x\n", pipe_id,
				cmd_api->set_value);
	}

	return;
}

void dbg_buf_info(uint32_t pipe_id, hb_vio_buffer_t *buf)
{
	if(g_vio_ctx.ae_awb_debug == 1){
		test_alog_info("pipe_id(%d) buf.img_info.img_format = %d\n", pipe_id,
				buf->img_info.img_format);
		test_alog_info("pipe_id(%d) buf.img_info.planeCount = %d\n", pipe_id,
				buf->img_info.planeCount);
		test_alog_info(
			"pipe_id(%d) buf.img_addr(width, height) = (%d, %d)\n", pipe_id,
			buf->img_addr.width, buf->img_addr.height);
		test_alog_info("pipe_id(%d) buf.img_addr.stride_size = %d\n",
				pipe_id, buf->img_addr.stride_size);
		test_alog_info("pipe_id(%d) buf.img_info.pipe_id = %d\n", pipe_id,
				buf->img_info.pipeline_id);
		test_alog_info("pipe_id(%d) buf.img_info.buf_index = %d\n", pipe_id,
				buf->img_info.buf_index);
		test_vio_info("pipe_id(%d) buf.img_info.frame_id = %d\n", pipe_id,
				buf->img_info.frame_id);
		test_vio_info("pipe_id(%d) buf.img_info.time_stamp = 0x%lx\n",
				pipe_id, buf->img_info.time_stamp);
	}

	return;
}

void dbg_pym_info(uint32_t pipe_id, pym_buffer_v3_t *pym_buf)
{
	if(g_vio_ctx.ae_awb_debug == 1){
		test_vio_info("pipe_id(%d) pym_buf.pym_img_info.frame_id = %d\n",
				pipe_id, pym_buf->pym_img_info.frame_id);
		test_vio_info("pipe_id(%d) pym_buf.pym_img_info.time_stamp = %lu\n",
				pipe_id, pym_buf->pym_img_info.time_stamp);
		test_vio_info("pipe_id(%d) pym_buf.pym_img_info.img_format = %d\n",
				pipe_id, pym_buf->pym_img_info.img_format);
		for (int32_t i = 0; i < (int32_t)(pym_buf->pym_img_info.planeCount); i++) {
			test_vio_info("pipe_id(%d) img_info.size[%d] = %d\n", pipe_id,
					i, pym_buf->pym_img_info.size[i]);
		}
		test_vio_info("pipe_id(%d) pym_buf.pym_img_info.buf_index = %d\n",
				pipe_id, pym_buf->pym_img_info.buf_index);
		test_alog_info("pipe_id(%d) pym_buf.pym_img_info.pipeline_id = %d\n",
			  pipe_id, pym_buf->pym_img_info.pipeline_id);
	}

	return;
}

void dbg_isp_info(uint32_t pipe_id, isp_info_t *isp_info)
{
	if(g_vio_ctx.ae_awb_debug == 1){
		test_vio_info("pipe_id(%d) isp_info.frame_id = %d\n", pipe_id,
				isp_info->frame_id);
		test_vio_info("pipe_id(%d) isp_info.timestamp = 0x%lx\n", pipe_id,
				isp_info->timestamp);

		test_alog_info("pipe_id(%d) isp_info.ptx.frame_id = %d\n", pipe_id,
				isp_info->isp_context.frame_id);
		test_alog_info("pipe_id(%d) isp_info.ptx.timestamp = 0x%lx\n",
				pipe_id, isp_info->isp_context.timestamp);

		// isp_info.ae_info
		test_alog_info("pipe_id(%d) isp_info.ae_info.ae_exposure = %d\n",
				pipe_id, isp_info->ae_info.ae_exposure);
		test_alog_info("pipe_id(%d) isp_info.ae_info.again = %d\n", pipe_id,
				isp_info->ae_info.again);
		test_alog_info("pipe_id(%d) isp_info.ae_info.dgain = %d\n", pipe_id,
				isp_info->ae_info.dgain);
		test_alog_info("pipe_id(%d) isp_info.ae_info.ispgain = %d\n",
				pipe_id, isp_info->ae_info.ispgain);
		test_alog_info("pipe_id(%d) isp_info.ae_info.sys_exposure = %d\n",
				pipe_id, isp_info->ae_info.sys_exposure);
		test_alog_info(
			"pipe_id(%d) isp_info.ae_info.status_info_exp_log2 = %d\n",
			pipe_id, isp_info->ae_info.status_info_exp_log2);
		test_alog_info("pipe_id(%d) isp_info.ae_info.cur_lux = %d\n",
				pipe_id, isp_info->ae_info.cur_lux);
		// isp_info.awb_info
		test_alog_info("pipe_id(%d) isp_info.awb_info.rgain = %d\n", pipe_id,
				isp_info->awb_info.rgain);
		test_alog_info("pipe_id(%d) isp_info.awb_info.bgain = %d\n", pipe_id,
				isp_info->awb_info.bgain);
		test_alog_info("pipe_id(%d) isp_info.awb_info.cct = %d\n", pipe_id,
			  isp_info->awb_info.cct);
	}

	return;
}

int32_t cmp_ae_info(ae_info_t *ae_src, ae_info_t *ae_dst)
{
	int32_t ret = 0;
	if (ae_src->again != ae_dst->again || ae_src->dgain != ae_dst->dgain ||
	    ae_src->ispgain != ae_dst->ispgain) // ae_src->sys_exposure != ae_dst->sys_exposure
	{
		test_vio_err("ae_src->again=%d != ae_dst->again=%d || ae_src->dgain=%d != ae_dst->dgain=%d || ae_src->ispgain=%d != ae_dst->ispgain=%d  .\n", ae_src->again,ae_dst->again,ae_src->dgain,ae_dst->dgain,ae_src->ispgain,ae_dst->ispgain);
		ret = -1;
	}
	if (ae_src->again > 255 || ae_src->dgain > 255 ||
	    ae_src->ispgain > 255 || ae_src->sys_exposure > 0x7FFFFFF) {
		test_vio_err("ae_src->again=%d > 255 || ae_src->dgain=%d > 255 || ae_src->ispgain=%d > 255 || ae_src->sys_exposure=%d > 0x7FFFFFF  .\n", ae_src->again,ae_src->dgain,ae_src->ispgain,ae_src->sys_exposure);
		ret = -1;
	}
	return ret;
}

int32_t cmp_awb_info(awb_info_t *awb_src, awb_info_t *awb_dst)
{
	int32_t ret = 0;
	if (awb_src->rgain != awb_dst->rgain ||
	    awb_src->bgain != awb_dst->bgain || awb_src->cct != awb_dst->cct) {
		ret = -1;
	}
	if (awb_src->rgain > 65535 || awb_src->bgain > 65535 ||
	    awb_src->cct > 65535) {
		ret = -1;
	}
	return ret;
}

//#ifdef CHECK_INFO
static uint32_t hist_sum(uint32_t *stats, uint32_t *f_stats)
{
	uint32_t full_sum = 0;
	uint32_t i = 0;
	for (i = 0; i < 1024; i++) {
		full_sum += stats[i];
		f_stats[i] = full_sum;
	}

	return full_sum;
}

static uint32_t hist_mean(uint32_t *stats)
{
	uint32_t full_mean = 0;
	uint32_t full_sum = 0;
	uint32_t i = 0;
	for (i = 0; i < 1024; i++) {
		full_mean += stats[i] * (i + 1);
		full_sum += stats[i];
	}
	if (full_sum) {
		full_mean = full_mean / full_sum;
	}

	return full_mean;
}

/*static uint32_t hist_get_index(uint32_t *stats, uint32_t cutoff,
			       uint32_t *f_stats)
{
	uint32_t index = 0;
	uint32_t chist = 0;
	uint32_t i;
	for (i = 0; i < 1024; i++) {
		chist += f_stats[i];
		if (cutoff <= chist) {
			index = i;
			break;
		}
	}
	return index;
}*/

static uint32_t histogram_decode_bin(const uint16_t bin)
{
	const size_t   shift = BF_GET(bin, 12, 4);
	const uint32_t data = BF_GET(bin, 0, 12);
	return shift ? (data | 0x1000) << (shift - 1) : data;
}
//#endif


statistics_info_t g_statistics[MAX_PIPE];

int32_t check_ae_statistics(uint32_t pipe_id, void *ae_ptr, const char *func_mode)
{
   uint32_t full_sum = 0;
    uint32_t full_mean = 0;
    uint32_t f_stats[1024];
    ae_stats_info_t ae_s;

    statistics_info_t *stats = &g_statistics[pipe_id];

    uint32_t *p = (uint32_t *)ae_ptr;
    if (g_vio_ctx.ae_awb_debug == 1) {
        if (p != NULL) {
            for (uint32_t i = 0; i < 512; i++) {
                ae_s.stats[i * 2] = histogram_decode_bin(BF_GET(p[i], 0, 16));
                ae_s.stats[i * 2 + 1] = histogram_decode_bin(BF_GET(p[i], 16, 16));
            }
        } else {
            test_vio_err("ae_ptr is NULL in check_ae_statistics.\n");
        }

        full_sum = hist_sum(ae_s.stats, f_stats);
        full_mean = hist_mean(ae_s.stats);
        if (g_vio_ctx.check_frame_loops > 20) {
            if (!stats->is_first_call) {
                int32_t full_sum_diff = (int32_t)full_sum - (int32_t)stats->last_full_sum;
                int32_t full_mean_diff = (int32_t)full_mean - (int32_t)stats->last_full_mean;

                if (abs(full_sum_diff) > 100000) {
                    test_vio_err("pipe_id(%d) g_vio_ctx.check_frame_loops = %d error func_mode %s full_sum err current value =%d, Previous value =%d, difference value =%d\n", pipe_id, g_vio_ctx.check_frame_loops, func_mode, full_sum, stats->last_full_sum, full_sum_diff);
                }
                if (abs(full_mean_diff) > 5) {
                    test_vio_err("pipe_id(%d) g_vio_ctx.check_frame_loops = %d error func_mode %s full_mean err current value =%d, Previous value =%d, difference value =%d\n", pipe_id, g_vio_ctx.check_frame_loops, func_mode, full_mean, stats->last_full_mean, full_mean_diff);
                }
            }
        }

        stats->last_full_sum = full_sum;
        stats->last_full_mean = full_mean;
        stats->is_first_call = false;

        test_alog_info("pipe_id(%d) func_mode %s full_sum=%d\n", pipe_id, func_mode, full_sum);
        test_alog_info("pipe_id(%d) func_mode %s full_mean=%d\n", pipe_id, func_mode, full_mean);
    }
    return 0;
}


static uint16_t ae_get_crc(uint32_t pipe_id,void *data) {
    if (data == NULL) {
        test_vio_err("Error: data is NULL in ae_get_crc\n");
        return 0;
    }

    uint16_t crc16 = 0xffff;
    size_t i;
    for (i = 0; i < (HISTOGRAM_BUFFER_WRODS - 1); ++i) {
        const uint32_t elem = ((uint32_t *)data)[i];
        crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 24, 8));
        crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 16, 8));
        crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 8, 8));
        crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 0, 8));
    }
	//test_vio_info("ae_statistics:crc16:%#x, data:%p, i:%ld\n", crc16, data, i);

    return crc16;
}


static uint16_t awb_get_crc(uint32_t pipe_id,void *data)
{
	if (data == NULL) {
        test_vio_err("Error: data is NULL in ae_get_crc\n");
        return 0;
    }
	uint16_t crc16 = 0xffff;
	size_t i;
	for (i = 0; i < (AWB_STATS_SIZE + AWB_STATS_META_SIZE - 1); ++i) {
		const uint32_t elem = ((uint32_t *)data)[i];
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 24, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 16, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 8, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 0, 8));
	}
	return crc16;
}


int32_t check_awb_statistics(uint32_t pipe_id, void *awb_ptr, const char *func_mode)
{
    int32_t i = 0;
    uint32_t rg_mean = 0;
    uint32_t bg_mean = 0;
    uint32_t count = 0;
    awb_stats_info_t awb_s;

    statistics_info_t *stats = &g_statistics[pipe_id];

    uint32_t *p = (uint32_t *)awb_ptr;
    if (g_vio_ctx.ae_awb_debug == 1) {
        if (p != NULL) {
            for (i = 0; i < 225; i++) {
                awb_s.stats[i].u16Rg = ((p[i * 2] & 0xfff));
                awb_s.stats[i].u16Bg = (((p[i * 2] >> 16) & 0xfff));
                awb_s.stats[i].u32Sum = p[i * 2 + 1];
            }
        } else {
            test_vio_err("awb_ptr is NULL in check_awb_statistics.\n");
        }

        for (i = 0; i < 225; i++) {
            if (awb_s.stats[i].u32Sum) {
                rg_mean += awb_s.stats[i].u16Rg;
                bg_mean += awb_s.stats[i].u16Bg;
                count = count + 1;
            }
        }

        if (count) {
            rg_mean = rg_mean / count;
            bg_mean = bg_mean / count;
        }

        if (g_vio_ctx.check_frame_loops > 20) {
            if (!stats->is_first_call) {
                int32_t rg_mean_diff = (int32_t)rg_mean - (int32_t)stats->last_rg_mean;
                int32_t bg_mean_diff = (int32_t)bg_mean - (int32_t)stats->last_bg_mean;

                if (abs(rg_mean_diff) > 100) {
                    test_vio_err("pipe_id(%d) error func_mode %s rg_mean err current value =%d, Previous value =%d, difference value =%d\n", pipe_id, func_mode, rg_mean, stats->last_rg_mean, rg_mean_diff);
                }
                if (abs(bg_mean_diff) > 100) {
                    test_vio_err("pipe_id(%d) error func_mode %s bg_mean err current value =%d, Previous value =%d, difference value =%d\n", pipe_id, func_mode, bg_mean, stats->last_bg_mean, bg_mean_diff);
                }
            }
        }

        stats->last_rg_mean = rg_mean;
        stats->last_bg_mean = bg_mean;
        stats->is_first_call = false;

        test_alog_info("pipe_id(%d) func_mode %s rg_mean=%d\n", pipe_id, func_mode, rg_mean);
        test_alog_info("pipe_id(%d) func_mode %s bg_mean=%d\n", pipe_id, func_mode, bg_mean);
    }
    return 0;
}


int32_t check_context_info(isp_context_t *ctx_src, uint32_t pipe_id)
{
	if (ctx_src->timestamp == 0) {
		test_vio_err("pipe_id(%d) ctx_src timestamp=0\n", pipe_id);
	}
	test_vio_info("pipe_id(%d) ctx_src.timestamp = 0x%lx\n", pipe_id,
			ctx_src->timestamp);

	return 0;
}


void check_context_info_2a(uint32_t pipe_id, isp_info_t *my_isp_info , isp_context_info_t *isp_context_info) {

    if (my_isp_info->isp_context.ptr == NULL) {
        test_vio_err("ISP context pointer is NULL.\n");
        return;
    }
    test_alog_info("CRC value: %x\n", my_isp_info->isp_context.crc16);
    if (my_isp_info->isp_context.crc16 != crc16(0xffff, (const uint8_t*)my_isp_info->isp_context.ptr, LEN_ADDR_ISP)) {
        test_vio_err("CRC check failed for ISP context.\n");
        return;
    }
    if (my_isp_info->isp_context.frame_id < 0) {
        test_vio_err("Invalid frame ID in ISP context.\n");
        return;
    }
    test_alog_info("Frame ID: %d\n", my_isp_info->isp_context.frame_id);
    if (my_isp_info->isp_context.len != LEN_ADDR_ISP) {
        test_vio_err("Invalid length in ISP context.\n");
        return;
    }
    test_alog_info("Length: %d\n", my_isp_info->isp_context.len);
	test_alog_info("Timestamp: 0x%lx\n", my_isp_info->isp_context.timestamp);
    /*if (my_isp_info->isp_context.timestamp <= 0) {
        test_vio_err("Invalid timestamp in ISP context.\n");
        return;
    }*/

    test_alog_info("All checks passed for ISP context.\n");
	return;
}

int32_t check_ae_info(ae_info_t *ae_src)
{
	int32_t ret = 0;
		if (ae_src->again > 255 || ae_src->dgain > 255 ||
			ae_src->ispgain > 255 || ae_src->sys_exposure > 0x7FFFFFFF) {
			test_vio_err("again=%u dgain=%u ispgain=%u sys_exposure=%u\n",
					ae_src->again, ae_src->dgain, ae_src->ispgain,
					ae_src->sys_exposure);
			ret = -1;
		}
		if (g_vio_ctx.pipeline & BIT(g_vio_ctx.isp_cur_lux)) {
			if (ae_src->ae_exposure < 1 || ae_src->status_info_exp_log2 < 1 ||
				ae_src->cur_lux < 1) {
				test_vio_err(
					"ae_exposure=%u status_info_exp_log2=%u cur_lux=%u\n",
					ae_src->ae_exposure, ae_src->status_info_exp_log2,
					ae_src->cur_lux);
				ret = -1;
			}
		}
	return ret;
}

int32_t check_awb_info(awb_info_t *awb_src)
{
	int32_t ret = 0;
	if (awb_src->rgain > 4095 || awb_src->bgain > 4095 ||
	    awb_src->cct > 65535) {
		test_vio_err("rgain=%u bgain=%u cct=%u\n", awb_src->rgain,
			      awb_src->bgain, awb_src->cct);
		ret = -1;
	}
	return ret;
}

void check_awb_statistics_mp(uint32_t pipe_id, isp_statistics_t *awb_statistics) {
	unsigned int last_counter = 0;

    if (awb_statistics->data == NULL) {
        test_vio_err("awb_statistics data is NULL\n");
        return;
    }
	if(g_vio_ctx.ae_awb_debug == 1){
		test_alog_info("awb_statistics.len=%d,awb_statistics.frame_id=%d,awb_statistics=%d\n",
		(uint32_t )(awb_statistics->len),(uint32_t)(awb_statistics->frame_id),(uint32_t)(awb_statistics->timestamp));
		for (uint32_t i = 0; i < awb_statistics->len; i += 4) {
			test_alog_info("AwbStat get[%p]:%#x\n", (uint32_t *)((uint64_t)awb_statistics->data + i),
						*(uint32_t *)((uint64_t)awb_statistics->data + i));
		}
	}

    uint16_t calc_crc16 = awb_get_crc(pipe_id,awb_statistics->data);
    uint32_t crc_hw = ((uint32_t *)awb_statistics->data)[AWB_STATS_SIZE + AWB_STATS_META_SIZE - 1];
    uint32_t counter = ((uint32_t *)awb_statistics->data)[AWB_STATS_SIZE + AWB_STATS_META_SIZE - 2];

	if(g_vio_ctx.ae_awb_debug == 1){
    	test_alog_info("awb_statistics:counter: %#x, calc_crc16:%#x, crc_hw:%#x\n", counter, calc_crc16, crc_hw);
	}
	if(calc_crc16 != crc_hw){
		test_vio_err("awb_statistics:counter: calc_crc16%#x != crc_hw%#x\n",calc_crc16, crc_hw);
	}

	if (counter > last_counter) { 
		if(g_vio_ctx.ae_awb_debug == 1){ 
        	test_vio_info("awb_statistics:counter: Counter is incrementing +++: %#x -> %#x\n", last_counter, counter);  
		}
    } else if (counter < last_counter) {  
        test_vio_err("awb_statistics:counter: Counter is decrementing ---: %#x -> %#x\n", last_counter, counter);  
    } else {  
        test_vio_err("awb_statistics:counter: Counter did not change fail : %#x\n", counter);  
    }

	last_counter = counter;
	
}

void check_awb_statistics_2a(uint32_t pipe_id, isp_info_t *awb_ptr_s) {
	unsigned int last_counter = 0;
    if (awb_ptr_s->awb_ptr == NULL) {
        test_alog_info("awb_statistics data is NULL\n");
        return;
    }

    uint16_t calc_crc16 = awb_get_crc(pipe_id,awb_ptr_s->awb_ptr);
    uint32_t crc_hw = ((uint32_t *)awb_ptr_s->awb_ptr)[AWB_STATS_SIZE + AWB_STATS_META_SIZE - 1];
    uint32_t counter = ((uint32_t *)awb_ptr_s->awb_ptr)[AWB_STATS_SIZE + AWB_STATS_META_SIZE - 2];

	if(g_vio_ctx.ae_awb_debug == 1){
    	test_alog_info("awb_statistics:counter: %#x, calc_crc16:%#x, crc_hw:%#x\n", counter, calc_crc16, crc_hw);
	}
	if(calc_crc16 != crc_hw){
		test_vio_err("awb_statistics:counter:calc_crc16%#x != crc_hw%#x\n",calc_crc16, crc_hw);
	}

	if (counter > last_counter) {  
		if(g_vio_ctx.ae_awb_debug == 1){
        	test_vio_info("awb_statistics:counter: Counter is incrementing +++: %#x -> %#x\n", last_counter, counter);  
		}
    } else if (counter < last_counter) {  
        test_vio_err("awb_statistics:counter: Counter is decrementing ---: %#x -> %#x\n", last_counter, counter);  
    } else {  
        test_vio_err("awb_statistics:counter: Counter did not change fail : %#x\n", counter);  
    }

	last_counter = counter;
	
}

void check_ae_statistics_mp(uint32_t pipe_id, isp_statistics_t *ae_statistics) {
	unsigned int last_counter = 0;
    if (ae_statistics->data == NULL) {
        test_alog_info("ae_statistics data is NULL\n");
        return;
    }
	if(g_vio_ctx.ae_awb_debug == 1){
	test_alog_info("ae_statistics.len=%d,ae_statistics.frame_id=%d,ae_statistics=%d\n",
	(uint32_t)(ae_statistics->len),(uint32_t)(ae_statistics->frame_id),(uint32_t)(ae_statistics->timestamp));
		for (uint32_t i = 0; i < ae_statistics->len; i += 4) {
			test_alog_info("gtest+++..AeStat get[%p]:%#x\n", (uint32_t *)((uint64_t)ae_statistics->data + i),
						*(uint32_t *)((uint64_t)ae_statistics->data + i));
		}
		test_alog_info("ae_statistics->timestamp = 0x%lx\n", ae_statistics->timestamp);
	}

    uint16_t calc_crc16 = ae_get_crc(pipe_id,ae_statistics->data);
    uint32_t crc_hw = ((uint32_t *)ae_statistics->data)[HISTOGRAM_BUFFER_WRODS - 1];
    uint32_t counter = ((uint32_t *)ae_statistics->data)[HISTOGRAM_BUFFER_WRODS - 2];

	if(g_vio_ctx.ae_awb_debug == 1){
    	test_alog_info("ae_statistics:counter: %#x, calc_crc16:%#x, crc_hw:%#x\n", counter, calc_crc16, crc_hw);
	}
	if(calc_crc16 != crc_hw){
		test_vio_err("ae_statistics:counter: calc_crc16%#x != crc_hw%#x\n",calc_crc16, crc_hw);
	}

	if (counter > last_counter) {  
		if(g_vio_ctx.ae_awb_debug == 1){
        	test_vio_info("ae_statistics:counter: Counter is incrementing +++: %#x -> %#x\n", last_counter, counter);  
		}
    } else if (counter < last_counter) {  
        test_vio_err("ae_statistics:counter: Counter is decrementing ---: %#x -> %#x\n", last_counter, counter);  
    } else {  
        test_vio_err("ae_statistics:counter: Counter did not change fail : %#x\n", counter);  
    }

	last_counter = counter;
	

}

void check_ae_statistics_2a(uint32_t pipe_id, isp_info_t *ae_ptr_s) {
	unsigned int last_counter = 0;
    if (ae_ptr_s->ae_ptr == NULL) {
        test_alog_info("ae_statistics data is NULL\n");
        return;
    }

    uint16_t calc_crc16 = ae_get_crc(pipe_id,ae_ptr_s->ae_ptr);
    uint32_t crc_hw = ((uint32_t *)ae_ptr_s->ae_ptr)[HISTOGRAM_BUFFER_WRODS - 1];
    uint32_t counter = ((uint32_t *)ae_ptr_s->ae_ptr)[HISTOGRAM_BUFFER_WRODS - 2];

	if(g_vio_ctx.ae_awb_debug == 1){
    	test_alog_info("ae_statistics:counter: %#x, calc_crc16:%#x, crc_hw:%#x\n", counter, calc_crc16, crc_hw);
	}
	if(calc_crc16 != crc_hw){
		test_vio_err("ae_statistics:counter: calc_crc16%#x != crc_hw%#x\n",calc_crc16, crc_hw);
	}

	if (counter > last_counter) {  
		if(g_vio_ctx.ae_awb_debug == 1){
        	test_vio_info("ae_statistics:counter: Counter is incrementing +++: %#x -> %#x\n", last_counter, counter);  
		}
	} else if (counter < last_counter) {  
        test_vio_err("ae_statistics:counter: Counter is decrementing ---: %#x -> %#x\n", last_counter, counter);  
    } else {  
        test_vio_err("ae_statistics:counter: Counter did not change fail : %#x\n", counter);  
    }

	last_counter = counter;	

}

int32_t check_ae5bin(uint32_t pipe_id, isp_ae5bin_stats_t *ae5bin_stats)
{
	int32_t		       ret = 0;
	isp_hist_thresh_info_t szz_isp_hist_thresh_info = {0};
	isp_zone_info_t	       szz_zoneinfo = {0};
	uint32_t	       Psum[5];
	uint16_t	       BIN[5];
	uint16_t	      *p2;
	int		       tmp_x, tmp_y;
	uint64_t	       sssum = 0;

	//hb_isp_get_zone_info(pipe_id, ISP_AE_5BIN, &szz_zoneinfo);
	//hb_isp_get_hist_thresh_info(pipe_id, &szz_isp_hist_thresh_info);

	Psum[0] = 0;
	Psum[1] = (szz_isp_hist_thresh_info.hist_12 -
		   szz_isp_hist_thresh_info.hist_01) /
			  2 +
		  szz_isp_hist_thresh_info.hist_01;
	Psum[2] = (szz_isp_hist_thresh_info.hist_34 -
		   szz_isp_hist_thresh_info.hist_12) /
			  2 +
		  szz_isp_hist_thresh_info.hist_12;
	Psum[3] = (szz_isp_hist_thresh_info.hist_45 -
		   szz_isp_hist_thresh_info.hist_34) /
			  2 +
		  szz_isp_hist_thresh_info.hist_34;
	Psum[4] = (4095 - szz_isp_hist_thresh_info.hist_45) / 2 +
		  szz_isp_hist_thresh_info.hist_45;

	p2 = (uint16_t *)(ae5bin_stats->ae_5bin_ptr);

	for (int a = 0; a < (int)szz_zoneinfo.v; a++) {
		for (int b = 0; b < szz_zoneinfo.h; b++) {
			tmp_x = a * 15 / szz_zoneinfo.v; // x/15
			tmp_y = b * 15 / szz_zoneinfo.h; // y/15
			BIN[0] = p2[0 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[1] = p2[1 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[3] = p2[2 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[4] = p2[3 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[2] = 65535 - BIN[0] - BIN[1] - BIN[3] - BIN[4];
			sssum += (BIN[0] * Psum[0] + BIN[1] * Psum[1] +
				  BIN[2] * Psum[2] + BIN[3] * Psum[3] +
				  BIN[4] * Psum[4]) *
				 ae_table_up[tmp_x][tmp_y];
			test_alog_info(" %f  |", ae_table_up[tmp_x][tmp_y]);
			test_alog_info("%d %d %d %d %d |\n", BIN[0], BIN[1],
					  BIN[2], BIN[3], BIN[4]);
		}
		if (g_vio_ctx.ae_5bin_weight == 1) {
			test_debug("ISP_TEST", "pipe_id(%d) ae5bin %lu.\n",
				   pipe_id, sssum);
		} else if (g_vio_ctx.ae_5bin_weight == 2) {
			if (sssum < 1 && pipe_id > 10) {
				test_vio_err("pipe_id(%d) ae5bin sssum=%lu.\n",
					      pipe_id, sssum);
			}
			test_alog_info("pipe_id(%d) ae5bin %lu.\n", pipe_id,
					  sssum);
		}
	}

	return ret;
}

static uint16_t ae5bin_get_crc(void *data, isp_zone_info_t szz_zoneinfo)
{
	uint16_t crc16 = 0xffff;
	int32_t i;

	//size bytest :(15*15*2 + 2 gloable + 1 counter + 1 crc )*4
	//-1:exclusive the hw crc
	for (i = 0; i < (((int32_t)(szz_zoneinfo.h*szz_zoneinfo.v))*2 + 2 + 1 + 1 - 1); ++i) {
		const uint32_t elem = ((uint32_t *)data)[i];
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 24, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 16, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 8, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 0, 8));
	}

	return crc16;
}

int32_t check_ae5bin_mp(uint32_t pipe_id, isp_ae5bin_stats_t *ae5bin_stats_test)
{
	uint32_t crc_hw;
	uint16_t calc_crc16; 
	uint32_t counter;
	uint32_t i;
	//isp_ae5bin_stats_t isp_ae5bin_stats = {0};
	//isp_hist_thresh_info_t szz_isp_hist_thresh_info = {0};
	//isp_zone_info_t szz_zoneinfo = {0};
	//isp_ae5bin_stats.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
	//unsigned int last_counter = 0;

	//int32_t		       ret = 0;
	isp_hist_thresh_info_t szz_isp_hist_thresh_info;
	isp_zone_info_t	       szz_zoneinfo;
	uint32_t	       Psum[5];
	uint16_t	       BIN[5];
	uint16_t	      *p2;
	int		       tmp_x, tmp_y;
	uint64_t	       sssum = 0;
	unsigned int last_counter = 0;

	hb_isp_get_zone_info(pipe_id, ISP_AE_5BIN, &szz_zoneinfo);
	hb_isp_get_hist_thresh_info(pipe_id, &szz_isp_hist_thresh_info);

	Psum[0] = 0;
	Psum[1] = (szz_isp_hist_thresh_info.hist_12 -
		   szz_isp_hist_thresh_info.hist_01) /
			  2 +
		  szz_isp_hist_thresh_info.hist_01;
	Psum[2] = (szz_isp_hist_thresh_info.hist_34 -
		   szz_isp_hist_thresh_info.hist_12) /
			  2 +
		  szz_isp_hist_thresh_info.hist_12;
	Psum[3] = (szz_isp_hist_thresh_info.hist_45 -
		   szz_isp_hist_thresh_info.hist_34) /
			  2 +
		  szz_isp_hist_thresh_info.hist_34;
	Psum[4] = (4095 - szz_isp_hist_thresh_info.hist_45) / 2 +
		  szz_isp_hist_thresh_info.hist_45;

	p2 = (uint16_t *)(ae5bin_stats_test->ae_5bin_ptr);

	for (int a = 0; a < (int)szz_zoneinfo.v; a++) {
		for (int b = 0; b < szz_zoneinfo.h; b++) {
			tmp_x = a * 15 / szz_zoneinfo.v; // x/15
			tmp_y = b * 15 / szz_zoneinfo.h; // y/15
			BIN[0] = p2[0 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[1] = p2[1 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[3] = p2[2 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[4] = p2[3 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[2] = 65535 - BIN[0] - BIN[1] - BIN[3] - BIN[4];
			sssum += (BIN[0] * Psum[0] + BIN[1] * Psum[1] +
				  BIN[2] * Psum[2] + BIN[3] * Psum[3] +
				  BIN[4] * Psum[4]) *
				 ae_table_up[tmp_x][tmp_y];
			test_alog_info(" %f  |", ae_table_up[tmp_x][tmp_y]);
			test_alog_info("%d %d %d %d %d |\n", BIN[0], BIN[1],
					  BIN[2], BIN[3], BIN[4]);
		}
		if (g_vio_ctx.ae_5bin_weight == 1) {
			test_debug("ISP_TEST", "pipe_id(%d) ae5bin %lu.\n",
				   pipe_id, sssum);
		} else if (g_vio_ctx.ae_5bin_weight == 2) {
			if (sssum < 1 && pipe_id > 10) {
				test_vio_err("pipe_id(%d) ae5bin sssum=%lu.\n",
					      pipe_id, sssum);
			}
			test_alog_info("pipe_id(%d) ae5bin %lu.\n", pipe_id,
					  sssum);
		}
	}
	if(g_vio_ctx.ae_awb_debug == 1){
		test_vio_info("szz_zoneinfo.h = %#x, szz_zoneinfo.v=%#x", szz_zoneinfo.h,szz_zoneinfo.v);
		test_vio_info("ae5bin_stats_test.len=%d,ae5bin_stats_test.frame_id=%d,ae5bin_stats_test_timestamp=%d\n",
		(uint32_t)(ae5bin_stats_test->len),(uint32_t)(ae5bin_stats_test->frame_id),(uint32_t)(ae5bin_stats_test->timestamp));
	}
	for (i = 0; i < ISP_AE_5BIN_LEN; i += 4) {
		test_vio_info("ae5bin_stats_test get[%d][%p]:%#x\n", i, (uint32_t *)((uint64_t)ae5bin_stats_test->ae_5bin_ptr + i),
		       *(uint32_t *)((uint64_t)ae5bin_stats_test->ae_5bin_ptr + i));
	}
	counter = ((uint32_t *)ae5bin_stats_test->ae_5bin_ptr)[(szz_zoneinfo.h*szz_zoneinfo.v)*2 + 2]; //counter offset:v*h*2 + 2
	crc_hw = ((uint32_t *)ae5bin_stats_test->ae_5bin_ptr)[(szz_zoneinfo.h*szz_zoneinfo.v)*2 + 2 + 1]; //hw_crc offset:v*h*2 + 2 + 1 counter

	calc_crc16 = ae5bin_get_crc(ae5bin_stats_test->ae_5bin_ptr, szz_zoneinfo);

	if(g_vio_ctx.ae_awb_debug == 1){
		test_vio_info("ae5bin_stats_test_mp.counter: %#x, crc_hw:%#x, calc_crc16 = %#x\n", counter, crc_hw, calc_crc16);
	}
	if(calc_crc16 != crc_hw){
		test_vio_err("ae5bin_stats_test_mp.counter:calc_crc16%#x != crc_hw%#x\n",calc_crc16, crc_hw);
	}

	if (counter > last_counter) { 
		if(g_vio_ctx.ae_awb_debug == 1){ 
        	test_vio_info("ae5bin_stats_test:counter: Counter is incrementing +++: %#x -> %#x\n", last_counter, counter);  
		}
    } else if (counter < last_counter) {  
        test_vio_err("ae5bin_stats_test:counter: Counter is decrementing ---: %#x -> %#x\n", last_counter, counter);  
    } else {  
        test_vio_err("ae5bin_stats_test:counter: Counter did not change fail : %#x\n", counter);  
    }

	last_counter = counter;

	return 0;
}

void check_ae5bin_2a(uint32_t pipe_id, isp_info_t *ae_5bin_s) {

	unsigned int last_counter = 0;
	//int32_t		       ret = 0;
	isp_hist_thresh_info_t szz_isp_hist_thresh_info;
	isp_zone_info_t	       szz_zoneinfo;
	uint32_t	       Psum[5];
	uint16_t	       BIN[5];
	uint16_t	      *p2;
	int		       tmp_x, tmp_y;
	uint64_t	sssum = 0;

	hb_isp_get_zone_info(pipe_id, ISP_AE_5BIN, &szz_zoneinfo);
	hb_isp_get_hist_thresh_info(pipe_id, &szz_isp_hist_thresh_info);

    if (ae_5bin_s->ae_5bin_ptr == NULL) {
        test_alog_info("ae_5bin_ptr data is NULL\n");
        return;
    }

	Psum[0] = 0;
	Psum[1] = (szz_isp_hist_thresh_info.hist_12 -
		   szz_isp_hist_thresh_info.hist_01) /
			  2 +
		  szz_isp_hist_thresh_info.hist_01;
	Psum[2] = (szz_isp_hist_thresh_info.hist_34 -
		   szz_isp_hist_thresh_info.hist_12) /
			  2 +
		  szz_isp_hist_thresh_info.hist_12;
	Psum[3] = (szz_isp_hist_thresh_info.hist_45 -
		   szz_isp_hist_thresh_info.hist_34) /
			  2 +
		  szz_isp_hist_thresh_info.hist_34;
	Psum[4] = (4095 - szz_isp_hist_thresh_info.hist_45) / 2 +
		  szz_isp_hist_thresh_info.hist_45;

	p2 = (uint16_t *)(ae_5bin_s->ae_5bin_ptr);

	for (int a = 0; a < (int)szz_zoneinfo.v; a++) {
		for (int b = 0; b < szz_zoneinfo.h; b++) {
			tmp_x = a * 15 / szz_zoneinfo.v; // x/15
			tmp_y = b * 15 / szz_zoneinfo.h; // y/15
			BIN[0] = p2[0 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[1] = p2[1 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[3] = p2[2 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[4] = p2[3 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[2] = 65535 - BIN[0] - BIN[1] - BIN[3] - BIN[4];
			sssum += (BIN[0] * Psum[0] + BIN[1] * Psum[1] +
				  BIN[2] * Psum[2] + BIN[3] * Psum[3] +
				  BIN[4] * Psum[4]) *
				 ae_table_up[tmp_x][tmp_y];
			test_alog_info(" %f  |", ae_table_up[tmp_x][tmp_y]);
			test_alog_info("%d %d %d %d %d |\n", BIN[0], BIN[1],
					  BIN[2], BIN[3], BIN[4]);
		}
		if (g_vio_ctx.ae_5bin_weight == 1) {
			test_debug("ISP_TEST", "pipe_id(%d) ae5bin %lu.\n",
				   pipe_id, sssum);
		} else if (g_vio_ctx.ae_5bin_weight == 2) {
			if (sssum < 1 && pipe_id > 10) {
				test_alog_err("pipe_id(%d) ae5bin sssum=%lu.\n",
					      pipe_id, sssum);
			}
			test_alog_info("pipe_id(%d) ae5bin %lu.\n", pipe_id,
					  sssum);
		}
	}

    uint16_t calc_crc16 = ae5bin_get_crc(ae_5bin_s->ae_5bin_ptr,szz_zoneinfo);
    uint32_t crc_hw = ((uint32_t *)ae_5bin_s->ae_5bin_ptr)[(szz_zoneinfo.h*szz_zoneinfo.v)*2 + 2 + 1]; //hw_crc offset:v*h*2 + 2 + 1 counter
    uint32_t counter = ((uint32_t *)ae_5bin_s->ae_5bin_ptr)[(szz_zoneinfo.h*szz_zoneinfo.v)*2 + 2]; //counter offset:v*h*2 + 2
	if(g_vio_ctx.ae_awb_debug == 1){
    	test_alog_info("ae_5bin_ptr_2a:counter: %#x, calc_crc16:%#x, crc_hw:%#x\n", counter, calc_crc16, crc_hw);
	}
	if(calc_crc16 != crc_hw){
		test_vio_err("ae_5bin_ptr_2a:counter: calc_crc16%#x != crc_hw%#x\n",calc_crc16, crc_hw);
	}

	if (counter > last_counter) {  
		if(g_vio_ctx.ae_awb_debug == 1){
        	test_vio_info("ae_5bin_ptr:counter: Counter is incrementing +++: %#x -> %#x\n", last_counter, counter);  
		}
    } else if (counter < last_counter) {  
        test_vio_err("ae_5bin_ptr:counter: Counter is decrementing ---: %#x -> %#x\n", last_counter, counter);  
    } else {  
        test_vio_err("ae_5bin_ptr:counter: Counter did not change fail : %#x\n", counter);  
    }

	last_counter = counter;

}

int32_t check_frameid(uint32_t pipe_id, uint32_t frame_id,
		      uint32_t previous_frame_id, uint32_t *frame_drop_counter)
{
	int32_t frameid_diff = 0;

	frameid_diff = frame_id - previous_frame_id;
	if (frameid_diff < 1) {
		test_vio_err(
			"pipe_id(%d) frame_id = %d,the duplicate frameid is %d\n",
			pipe_id, frame_id, frameid_diff);
	} else if (frameid_diff > 1 && !g_vio_ctx.image_compare &&
		   !g_vio_ctx.dynamic_param) {
		// Press drop 1, 2, 3... Grouping frames, counting the number of frames lost for each type
		if (frameid_diff <= 30) {
			frame_drop_counter[frameid_diff] += 1;
			test_vio_err(
				"pipe_id(%d) frame_id = %d,lost frame %d, lost frame number %d.\n",
				pipe_id, frame_id, frameid_diff,
				frame_drop_counter[frameid_diff]);
		} else {
			test_vio_err(
				"pipe_id(%d) frame_id = %d,lost frame %d.\n",
				pipe_id, frame_id, frameid_diff);
		}
	}

	return frameid_diff;
}

void check_time_stamp(uint32_t pipe_id, uint64_t time_stamp,
		      uint64_t previous_time_stamp, uint32_t frame_id)
{
	float stamp_diff = 0.00;

	if (!g_vio_ctx.isp_stability) {
		stamp_diff =
			(float)(time_stamp / 1000 - previous_time_stamp / 1000);
		if (stamp_diff >= 1000000.00) {
			test_vio_err(
				"The time difference exceeds 1 s, pipe_id(%d) frame_id(%d), %f(us)\n",
				pipe_id, frame_id, stamp_diff);
		}
		// 33(ms) Processing one frame
		if (stamp_diff > 33500.00) {
			test_vio_info(
				"The time difference exceeds 33 ms, pipe_id(%d) frame_id(%d) previous_stamp"
				"%#lx stamp_diff %f(us) .\n",
				pipe_id, frame_id, time_stamp, stamp_diff);
		}
	} else {
		/*Check stamp*/
		if (time_stamp - previous_time_stamp <= 0) {
			test_vio_err(
				"Timestamp exception, pipe_id(%d) frame_id(%d) previous_stamp"
				"%#lx new_time_stamp %#lx .\n",
				pipe_id, frame_id, time_stamp, time_stamp);
		}
	}

	return;
}

void dbg_check_tuning_all(uint32_t pipe_id, ae_info_t *ae_info,
			  awb_info_t *awb_info, isp_statistics_t *ae_statistics,
			  isp_statistics_t   *awb_statistics,
			  isp_ae5bin_stats_t *ae5bin_stats,
			  isp_info_t	     *my_isp_info )
{
	int32_t ret = 0;
	isp_context_info_t isp_context_info;
	//test_alog_info("dbg_check_tuning_all\n");
	
	if (g_vio_ctx.tuning_2a & 0x01) {

	if (my_isp_info == NULL || my_isp_info->ae_ptr == NULL) {
    	test_vio_err("Failed to get AE statistics pointer for pipe_id(%d) fail\n", pipe_id);
	}
		// isp_info
		dbg_isp_info(pipe_id, my_isp_info);
		check_ae_statistics(pipe_id, my_isp_info->ae_ptr,
			    "get_isp_info_statistics");
		check_ae_statistics_2a(pipe_id, my_isp_info);
		check_awb_statistics(pipe_id, my_isp_info->awb_ptr,
			     "get_isp_info_statistics");
		check_awb_statistics_2a(pipe_id, my_isp_info);
		check_ae_info(&my_isp_info->ae_info);
		check_awb_info(&my_isp_info->awb_info);
		isp_context_info.isp_context.frame_id = my_isp_info->isp_context.frame_id;
		check_context_info_2a(pipe_id,my_isp_info,&isp_context_info);
		check_ae5bin_2a(pipe_id, my_isp_info);
	}

	if (g_vio_ctx.tuning_2a & 0x02) {
        // awb_statistics
		dbg_awb_stat(pipe_id, awb_statistics);
		check_awb_statistics(pipe_id, awb_statistics->data,
			     "get_awb_statistics");
        check_awb_statistics_mp(pipe_id, awb_statistics);

    }
    if (g_vio_ctx.tuning_2a & 0x04) {
        // ae_statistics
		dbg_ae_stat(pipe_id, ae_statistics);
		check_ae_statistics(pipe_id, ae_statistics->data,
		 "get_ae_statistics");
        check_ae_statistics_mp(pipe_id, ae_statistics);
    }
	if (g_vio_ctx.tuning_2a & 0x08) {
		// ae_info
		dbg_ae_info(pipe_id, ae_info);
		check_ae_info(ae_info);
	}
	if (g_vio_ctx.tuning_2a & 0x10) {
		// awb_info
		dbg_awb_info(pipe_id, awb_info);
		check_awb_info(awb_info);
	}
	if (g_vio_ctx.tuning_2a & 0x20) {
		// ae5bin
		if (g_vio_ctx.ae_5bin_weight) {
			ret = check_ae5bin_mp(pipe_id, ae5bin_stats);
			if (ret) {
				test_vio_err("pipe_id(%d) check_ae5bin_mp ret = %d !\n",
						pipe_id, ret);
			}
			//ret = check_ae5bin(pipe_id, ae5bin_stats);
			//if (ret) {
				//test_vio_err("pipe_id(%d) check_ae5bin ret = %d !\n",
						//pipe_id, ret);
			//}
		}
	}
}
