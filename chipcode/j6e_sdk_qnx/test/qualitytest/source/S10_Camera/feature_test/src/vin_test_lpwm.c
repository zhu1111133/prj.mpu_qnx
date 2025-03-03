#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>

#include "hb_vio_interface.h"
#include "gdc_json_parser.h"
#include "hb_mem_mgr.h"

#include "vio_log.h"
#include "vio_test_utilities.h"
#include "common_log.h"

void check_frame_info_usr_lpwm(image_info_t former_frame_info, image_info_t current_frame_info, int fps, int64_t time_tolerance, int check_mask){
    int frame_diff = current_frame_info.frame_id - former_frame_info.frame_id;
    int64_t expect_timestamp_diff = 1000 * 1000 * 1000 / fps;
    int64_t expect_tv_diff = 1000 * 1000 / fps;
    int64_t timestamp_diff = current_frame_info.time_stamp - former_frame_info.time_stamp;
    int64_t tv_diff = ((current_frame_info.tv.tv_sec - former_frame_info.tv.tv_sec) * 1000 * 1000) + 
                        (current_frame_info.tv.tv_usec - former_frame_info.tv.tv_usec);
    int64_t trig_tv_diff = ((current_frame_info.trig_tv.tv_sec - former_frame_info.trig_tv.tv_sec) * 1000 * 1000) + 
                           (current_frame_info.trig_tv.tv_usec - former_frame_info.trig_tv.tv_usec);
    int64_t max_ts_diff = expect_timestamp_diff + (time_tolerance * 1000);
    int64_t min_ts_diff = expect_timestamp_diff - (time_tolerance * 1000);
    int64_t max_tv_diff = expect_tv_diff + time_tolerance;
    int64_t min_tv_diff = expect_tv_diff - time_tolerance;
    if((frame_diff <= 0) && (check_mask & FRAME_DIFF_LE_ZERO)){
        test_vio_err("pipe %d frame diff = %d, current frame id is %d, former frame id is %d", \
            current_frame_info.pipeline_id, frame_diff, current_frame_info.frame_id, former_frame_info.frame_id);
    } else if ((frame_diff > 1) && (frame_diff <= 3) && (check_mask & FRAME_DROP)){
        g_frame_drop_cnt[current_frame_info.pipeline_id] += (frame_diff - 1);
        test_vio_info("pipe %d frame diff = %d, current frame id is %d, former frame id is %d", \
            current_frame_info.pipeline_id, frame_diff, current_frame_info.frame_id, former_frame_info.frame_id);
    } else if ((frame_diff > 3) && (check_mask & FRAME_DROP)){
        g_frame_drop_cnt[current_frame_info.pipeline_id] += (frame_diff - 1);
        test_vio_warn("pipe %d frame diff = %d, current frame id is %d, former frame id is %d", \
            current_frame_info.pipeline_id, frame_diff, current_frame_info.frame_id, former_frame_info.frame_id);
    }

    if ((timestamp_diff <= 0) && (check_mask & TS_DIFF_LE_ZERO)) {
        test_vio_err("pipe %d frame id %d and %d timestamp diff(%ld) <= 0", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, former_frame_info.frame_id, timestamp_diff);
    } else if ((check_mask & TS_JUMP) && ((timestamp_diff > max_ts_diff) || (timestamp_diff < min_ts_diff))){
        test_vio_warn("pipe %d frame id %d and %d timestamp diff = %ld, expect timestamp diff is %ld", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, 
            former_frame_info.frame_id, timestamp_diff, expect_timestamp_diff);
    }

    if ((tv_diff <= 0) && (check_mask & TV_DIFF_LE_ZERO)){
        test_vio_err("pipe %d frame id %d and %d tv diff(%ld) <= 0", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, former_frame_info.frame_id, tv_diff);
    } else if ((check_mask & TV_JUMP) && ((tv_diff > max_tv_diff) || (tv_diff < min_tv_diff))){
        test_vio_warn("pipe %d frame id %d and %d tv diff = %ld, expect tv diff is %ld", \
            current_frame_info.pipeline_id, current_frame_info.frame_id, 
            former_frame_info.frame_id, tv_diff, expect_tv_diff);
    }
    
    if (trig_tv_diff <= 0) {
        test_vio_err("pipe %d frame id %d and %d trig_tv diff(%ld) <= 0", 
            current_frame_info.pipeline_id, current_frame_info.frame_id, former_frame_info.frame_id, trig_tv_diff);
    }
    
    if ((check_mask & TV_JUMP) && ((trig_tv_diff > max_tv_diff) || (trig_tv_diff < min_tv_diff))) {
        test_vio_warn("pipe %d frame id %d and %d trig_tv diff = %ld, expect trig_tv diff is %ld", 
            current_frame_info.pipeline_id, current_frame_info.frame_id, 
            former_frame_info.frame_id, trig_tv_diff, expect_tv_diff);
    }

    if (tv_diff > 0 && trig_tv_diff > 0) {  //  0
        // diff tv_diff and trig_tv_diff 
        int64_t diff_difference = llabs(tv_diff - trig_tv_diff);
        int64_t max_allowed_diff = 33000;  // 33ms 

        if (diff_difference > max_allowed_diff) {
            test_vio_warn("pipe %d frame id %d and %d tv_diff (%ld) and trig_tv_diff (%ld) difference (%ld) exceeds allowed range", 
                current_frame_info.pipeline_id, current_frame_info.frame_id, 
                former_frame_info.frame_id, tv_diff, trig_tv_diff, diff_difference);
        }
    } else {
        test_vio_err("pipe %d frame id %d and %d invalid tv or trig_tv diff, tv_diff = %ld, trig_tv_diff = %ld", 
            current_frame_info.pipeline_id, current_frame_info.frame_id, 
            former_frame_info.frame_id, tv_diff, trig_tv_diff);
    }

}

