#ifndef __FRAME_INFO_STATE_CHECK__
#define __FRAME_INFO_STATE_CHECK__

#include "hb_vpm_data_info.h"
#include "hb_vpm_common.h"
#include "log.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define FRAME_ID_MEASURE_MAX 10
#define FRAME_TIME_MEASURE_MAX 7

#define FRAME_FIRST_RUN 0X1234
#define FRAME_ALREADY_RUN 0X5678

#define FRAME_GAP_0 10 //ms
#define FRAME_GAP_1 35 //ms
#define FRAME_GAP_2 60 //ms
#define FRAME_GAP_3 80 //ms
#define FRAME_GAP_4 100 //ms
#define FRAME_GAP_5 120 //ms

#define NORMAL_FRAME_GAP_INDEX 1

typedef enum { FRAME_MEASURE_ONLY_MODE = 1, FRAME_ASSERT_MODE = 2 } FRAME_CHECK_MODE;

typedef struct vpm_frame_state_s {
	int32_t first_run;
	uint32_t frame_drop_count[FRAME_ID_MEASURE_MAX];
	//[0] gap = 0, same frame id between pre get //abnormal
	//[1] gap = 1, normal case
	//[2] gap = 2, drop 1 frame //abnormal
	//[3] gap = 3, drop 2 frame //abnormal
	//[4] gap = 4, drop 3 frame //abnormal
	//[5] gap = 5, drop 4 frame //abnormal
	//...						//abnormal
	//[199] gap = 199, drop 198 frame //abnormal
	uint32_t frame_gap[FRAME_TIME_MEASURE_MAX]; //ms, set from user to measure, not used now
	uint32_t frame_abnormal_gap;
	uint32_t frame_sw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX];
	uint32_t frame_hw_timestamp_gap_count[FRAME_TIME_MEASURE_MAX];
} vpm_frame_state;

void vpm_frame_check_init();
int32_t vpm_frame_info_check(uint32_t pipe_id, const image_info_t *frame_info, VIO_DATA_TYPE_E data_type,
			     FRAME_CHECK_MODE mode);
void vpm_frame_check_show(uint32_t pipe, int32_t pipe_mask);
uint32_t vpm_frame_info_case_judge(uint32_t pipe, int32_t pipe_mask);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
