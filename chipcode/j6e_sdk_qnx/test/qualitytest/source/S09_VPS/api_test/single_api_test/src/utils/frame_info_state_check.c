#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>

#include "frame_info_state_check.h"
#include "common_utils.h"
#include "vpm_test.h"
#define vio_test_pr_fmt(fmt) "[VIO TEST UTIL CHECK]:[%s][%d]" fmt, __func__, __LINE__

vpm_frame_state g_pipe_frame_state[HB_VIO_PIPELINE_MAX][HB_VIO_DATA_TYPE_MAX];
image_info_t g_pre_pipe_frame_info[HB_VIO_PIPELINE_MAX][HB_VIO_DATA_TYPE_MAX];

void vpm_frame_check_init(void)
{
	for (uint32_t i = 0; i < HB_VIO_PIPELINE_MAX; i++) {
		for (uint32_t j = 0; j < HB_VIO_DATA_TYPE_MAX; j++) {
			memset(&g_pipe_frame_state[i][j], 0, sizeof(vpm_frame_state));
			memset(&g_pre_pipe_frame_info[i][j], 0, sizeof(image_info_t));
			g_pipe_frame_state[i][j].first_run = FRAME_FIRST_RUN;
		}
	}
	vio_gtest_dbg("All vpm_frame_check_init done.\n");
}

int32_t vpm_frame_info_check(uint32_t pipe_id, const image_info_t *frame_info, VIO_DATA_TYPE_E data_type,
			     FRAME_CHECK_MODE mode)
{
	int32_t ret = 0;
	int32_t frame_id_gap = 0;
	int64_t frame_sw_time_gap = 0;
	int64_t frame_hw_time_gap = 0;

	image_info_t *pre_frame_info = NULL;

	if (pipe_id >= HB_VIO_PIPELINE_MAX) {
		vio_gtest_dbg("invaild pipe id %u set >= Max %u \n", pipe_id, HB_VIO_PIPELINE_MAX);
		return -1;
	}

	if (frame_info == NULL) {
		vio_gtest_dbg("pipe %u null frame info.\n", pipe_id);
		return -1;
	}

	if (data_type != HB_VIO_ISP_YUV_DATA && data_type != HB_VIO_ISP_RAW_DATA && data_type != HB_VIO_PYM_DATA_V3) {
		vio_gtest_dbg("pipe %u data type %d info check not support.\n", pipe_id, data_type);
		return -1;
	}

	if (FRAME_FIRST_RUN == g_pipe_frame_state[pipe_id][data_type].first_run) {
		memcpy(&g_pre_pipe_frame_info[pipe_id][data_type], frame_info, sizeof(image_info_t));
		vio_gtest_dbg("Pipe %u data type %d first run in frame info, mode %d\n", pipe_id, data_type, mode);
		g_pipe_frame_state[pipe_id][data_type].first_run = FRAME_ALREADY_RUN;
		return 0;
	}

	pre_frame_info = &g_pre_pipe_frame_info[pipe_id][data_type];

	frame_id_gap = frame_info->frame_id - pre_frame_info->frame_id;

	int64_t frame_sw_time_pre = (pre_frame_info->tv.tv_sec * 1000) + (pre_frame_info->tv.tv_usec / 1000);
	int64_t frame_sw_time_now = (frame_info->tv.tv_sec * 1000) + (frame_info->tv.tv_usec / 1000);

	frame_sw_time_gap = frame_sw_time_now - frame_sw_time_pre;

	//vio_gtest_dbg("pipe %u data type %d hw timestamp %llx. second %llx us %llx \n", pipe_id, data_type, pre_frame_info->time_stamp, (pre_frame_info->time_stamp >> 16), (pre_frame_info->time_stamp << 48));

	//time_stamp 0~15 32us per value;  16 ~ 63 second per value
	uint64_t frame_hw_time_pre = pre_frame_info->time_stamp / 1000 / 1000; // ms
	uint64_t frame_hw_time_now = frame_info->time_stamp / 1000 / 1000; //ms

	frame_hw_time_gap = frame_hw_time_now - frame_hw_time_pre;

	if (frame_id_gap >= FRAME_ID_MEASURE_MAX) {
		vio_gtest_err("Pipe %u data type %d mode %d invaild frame index gap %d. frame now %d - pre %d\n",
			      pipe_id, data_type, mode, frame_id_gap, frame_info->frame_id, pre_frame_info->frame_id);

		//ave the count of meausre id gap > = MAx or < 0 s in last value
		frame_id_gap = FRAME_ID_MEASURE_MAX - 1;
	} else if (frame_id_gap <= 0) {
		vio_gtest_err(
			"Pipe %u data type %d mode %d frame index not increase, gap = %d. frame now %d - pre %d\n",
			pipe_id, data_type, mode, frame_id_gap, frame_info->frame_id, pre_frame_info->frame_id);

		frame_id_gap = FRAME_ID_MEASURE_MAX - 1;
	} else if (frame_id_gap != 1) {
		vio_gtest_warn("Pipe %u data type %d mode %d  have dropped %d frames. frame now %d - pre %d\n", pipe_id,
			       data_type, mode, frame_id_gap - 1, frame_info->frame_id, pre_frame_info->frame_id);
	}

	g_pipe_frame_state[pipe_id][data_type].frame_drop_count[frame_id_gap]++;

	if (frame_sw_time_gap <= 0) { //异常的sw timestamp gap, 时间戳未增加
		g_pipe_frame_state[pipe_id][data_type].frame_sw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 1]++;
	} else if (frame_sw_time_gap >= FRAME_GAP_5) { //>= 120ms software time stamp check
		g_pipe_frame_state[pipe_id][data_type].frame_sw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 2]++;
	} else if (frame_sw_time_gap >= FRAME_GAP_4 && frame_sw_time_gap < FRAME_GAP_5) { //[100, 120)ms
		g_pipe_frame_state[pipe_id][data_type].frame_sw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 3]++;
	} else if (frame_sw_time_gap >= FRAME_GAP_3 && frame_sw_time_gap < FRAME_GAP_4) { //[80, 100)ms
		g_pipe_frame_state[pipe_id][data_type].frame_sw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 4]++;
	} else if (frame_sw_time_gap >= FRAME_GAP_2 && frame_sw_time_gap < FRAME_GAP_3) { //[60, 80)ms
		g_pipe_frame_state[pipe_id][data_type].frame_sw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 5]++;
	} else if (frame_sw_time_gap >= FRAME_GAP_1 && frame_sw_time_gap < FRAME_GAP_2) { //[35, 60)ms
		g_pipe_frame_state[pipe_id][data_type].frame_sw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 6]++;
	} else if (frame_sw_time_gap >= FRAME_GAP_0 && frame_sw_time_gap < FRAME_GAP_1) { //[10, 35)ms
		g_pipe_frame_state[pipe_id][data_type].frame_sw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 7]++;
	}

	if (frame_hw_time_gap <= 0) { //异常的hw timestamp gap, 时间戳未增加
		g_pipe_frame_state[pipe_id][data_type].frame_hw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 1]++;
	} else if (frame_hw_time_gap >= FRAME_GAP_5) { //hardware time stamp check
		g_pipe_frame_state[pipe_id][data_type].frame_hw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 2]++;
	} else if (frame_hw_time_gap >= FRAME_GAP_4 && frame_hw_time_gap < FRAME_GAP_5) { //[100, 120)ms
		g_pipe_frame_state[pipe_id][data_type].frame_hw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 3]++;
	} else if (frame_hw_time_gap >= FRAME_GAP_3 && frame_hw_time_gap < FRAME_GAP_4) { //[80, 100)ms
		g_pipe_frame_state[pipe_id][data_type].frame_hw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 4]++;
	} else if (frame_hw_time_gap >= FRAME_GAP_2 && frame_hw_time_gap < FRAME_GAP_3) { //[60, 80)ms
		g_pipe_frame_state[pipe_id][data_type].frame_hw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 5]++;
	} else if (frame_hw_time_gap >= FRAME_GAP_1 && frame_hw_time_gap < FRAME_GAP_2) { //[35, 60)ms
		g_pipe_frame_state[pipe_id][data_type].frame_hw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 6]++;
	} else if (frame_hw_time_gap >= FRAME_GAP_0 && frame_hw_time_gap < FRAME_GAP_1) { //[10, 35)ms
		g_pipe_frame_state[pipe_id][data_type].frame_hw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 7]++;
	}

	if (frame_sw_time_gap < FRAME_GAP_0 || frame_sw_time_gap > FRAME_GAP_5 || frame_id_gap != 1) {
		vio_gtest_dbg("Pipe %u data type %d mode %d frame CHECK:id gap %d.frame now %d pre %d <=or=> \
						Sw time gap %lld ms in(< 10ms || > 120ms) sw_time_now %lld sw_time_pre %lld\n",
			      pipe_id, data_type, mode, frame_id_gap, frame_info->frame_id, pre_frame_info->frame_id,
			      frame_sw_time_gap, frame_sw_time_now, frame_sw_time_pre);

		if (FRAME_ASSERT_MODE == mode) {
			vio_gtest_dbg("Pipe %u data type %d Assert invaild frame info in assert mode.\n", pipe_id,
				      data_type);
			ret = -1;
		} else {
			vio_gtest_dbg("Pipe %u data type %d invaild frame info in measure mode. return\n", pipe_id,
				      data_type);
			ret = 0;
		}
	}

	if (frame_hw_time_gap < FRAME_GAP_0 || frame_hw_time_gap > FRAME_GAP_5 || frame_id_gap != 1) {
		vio_gtest_dbg("Pipe %u data type %d mode %d frame CHECK:id gap %d.frame now %d pre %d <=or=> \
						Sw time gap %lld ms in(< 10ms || > 120ms) sw_time_now %lld sw_time_pre %lld\n",
			      pipe_id, data_type, mode, frame_id_gap, frame_info->frame_id, pre_frame_info->frame_id,
			      frame_hw_time_gap, frame_sw_time_now, frame_sw_time_pre);

		if (FRAME_ASSERT_MODE == mode) {
			vio_gtest_dbg("Pipe %u data type %d Assert invaild frame info in assert mode.\n", pipe_id,
				      data_type);
			ret = -1;
		} else {
			vio_gtest_dbg("Pipe %u data type %d invaild frame info in measure mode. return\n", pipe_id,
				      data_type);
			ret = 0;
		}
	}

	if (frame_sw_time_gap <= 0 || frame_hw_time_gap <= 0) {
		vio_gtest_err("Pipe %u data type %d mode %d timestamp not increase, sw time gap %ld, hw time gap %ld\n",
			      pipe_id, data_type, mode, frame_sw_time_gap, frame_hw_time_gap);
		vio_gtest_info(
			"Pipe %u cur: frame id %d, tv %lld, timestamp %lld; pre: frame id %d, tv %lld, timestamp %lld\n",
			pipe_id, frame_info->frame_id, frame_sw_time_now, frame_hw_time_now, pre_frame_info->frame_id,
			frame_sw_time_pre, frame_hw_time_pre);
		ret = -1;
	}
	memcpy(&g_pre_pipe_frame_info[pipe_id][data_type], frame_info, sizeof(image_info_t)); //keep this frame as pre
	return ret;
}

void vpm_frame_check_show(uint32_t pipe, int32_t pipe_mask)
{
	for (uint32_t pipe_id = 0; pipe_id < HB_VIO_PIPELINE_MAX; pipe_id++) {
		if (pipe_mask) {
			if (((pipe_mask >> pipe_id) & 0x0001) == 0)
				continue;
		} else if (pipe_id != pipe) {
			continue;
		}
		vio_gtest_dbg(" =========Pipe %u vpm_frame_check_show type %d. =========\n", pipe_id, data_type);
		for (int32_t type = 0; type < (int32_t)HB_VIO_DATA_TYPE_MAX; type++) {
			if (type == data_type) {
				vio_gtest_dbg(
					"Frame type %d SW Time gap(0) [10, 35)ms gap(1) [35, 60)ms gap(2) [60, 80)ms \
								gap(3) [80, 100)ms gap(4) [100, 120)ms gap(5) [120, ~)ms gap(6) (~, 0]ms\n",
					data_type);
				for (uint32_t j = 0; j < FRAME_TIME_MEASURE_MAX; j++) {
					vio_gtest_dbg(
						"Pipe%u vpm_frame_check type %d:: frame time gap(%d) total count: %u\n",
						pipe_id, data_type, j,
						g_pipe_frame_state[pipe_id][type].frame_sw_timestamp_gap_count[j]);
				}
				vio_gtest_dbg(
					"Frame type %d HW Time gap(0) [10, 35)ms gap(1) [35, 60)ms gap(2) [60, 80)ms \
								gap(3) [80, 100)ms gap(4) [100, 120)ms gap(5) [120, ~)ms gap(6) (~, 0]ms\n",
					data_type);
				for (uint32_t j = 0; j < FRAME_TIME_MEASURE_MAX; j++) {
					vio_gtest_dbg(
						"Pipe%u vpm_frame_check type %d:: frame time gap(%d) total count: %u\n",
						pipe_id, data_type, j,
						g_pipe_frame_state[pipe_id][type].frame_hw_timestamp_gap_count[j]);
				}
				vio_gtest_dbg(
					"Frame type %d id gap(0) same id gap(1) now - pre = 1 gap(2) now - pre = 2 \
								... gap(last) now- pre (>= 10 && < 0) ......\n",
					data_type);
				for (uint32_t i = 0; i < FRAME_ID_MEASURE_MAX; i++) {
					vio_gtest_dbg(
						"Pipe%u vpm_frame_check type %d:: frame id gap(%d) total count: %u\n",
						pipe_id, data_type, i,
						g_pipe_frame_state[pipe_id][type].frame_drop_count[i]);
					if (i != NORMAL_FRAME_GAP_INDEX) {
						g_pipe_frame_state[pipe_id][type].frame_abnormal_gap +=
							g_pipe_frame_state[pipe_id][type].frame_drop_count[i];
					}
				}
				//统计软件时间戳异常
				g_pipe_frame_state[pipe_id][type].frame_abnormal_gap +=
					g_pipe_frame_state[pipe_id][type]
						.frame_sw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 1];
				vio_gtest_dbg(
					"Pipe%u vpm_frame_check type %d:: not increase sw timestamps total count: %u\n",
					pipe_id, data_type,
					g_pipe_frame_state[pipe_id][type]
						.frame_sw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 1]);
				//统计硬件时间戳异常
				g_pipe_frame_state[pipe_id][type].frame_abnormal_gap +=
					g_pipe_frame_state[pipe_id][type]
						.frame_hw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 1];
				vio_gtest_dbg(
					"Pipe%u vpm_frame_check type %d:: not increase hw timestamps total count: %u\n",
					pipe_id, data_type,
					g_pipe_frame_state[pipe_id][type]
						.frame_hw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX - 1]);

				vio_gtest_dbg("Pipe%u vpm_frame_check type %d:: frame abnormal gap total count: %u\n",
					      pipe_id, data_type, g_pipe_frame_state[pipe_id][type].frame_abnormal_gap);
			}
		}
		vio_gtest_dbg(" =========Pipe %u vpm_frame_check_show done. =========\n", pipe_id);
	}
}

uint32_t vpm_frame_info_case_judge(uint32_t pipe, int32_t pipe_mask)
{
	uint32_t pipes_all_abnormal_gap = 0;

	for (uint32_t pipe_id = 0; pipe_id < HB_VIO_PIPELINE_MAX; pipe_id++) {
		if (pipe_mask) {
			if (((pipe_mask >> pipe_id) & 0x0001) == 0)
				continue;
		} else if (pipe_id != pipe) {
			continue;
		}
		for (int32_t type = 0; type < (int32_t)HB_VIO_DATA_TYPE_MAX; type++) {
			if (type == data_type) {
				pipes_all_abnormal_gap += g_pipe_frame_state[pipe_id][type].frame_abnormal_gap;
			}
		}
	}
	vio_gtest_dbg("Pipe%u or mask %d vpm_frame_check all pipe frame abnormal gap count: %u\n", pipe, pipe_mask,
		      pipes_all_abnormal_gap);
	return pipes_all_abnormal_gap;
}
