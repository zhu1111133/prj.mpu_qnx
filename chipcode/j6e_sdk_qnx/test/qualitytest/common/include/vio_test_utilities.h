#ifndef __VIO_TEST_UTILITIES_H__
#define __VIO_TEST_UTILITIES_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdarg.h>
#include <time.h>

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "gdc_json_parser.h"
#include "hb_mem_mgr.h"

#ifndef BIT
#define BIT(n)  (1UL << (n))
#endif

#define MAX_PIPE 24

typedef struct vio_test_context_s {
    char* vpm_cfg_file;               // -v, --vpm_cfg
    char* cam_cfg_file;               // -c, --cam_cfg
    uint32_t cam_index;               // -i, --cam_index
    uint32_t vio_pipe_mask;           // -m, --vio_pipe_mask
    uint32_t cam_port_mask;           // -n, --cam_port_mask
    uint32_t need_dump;               // -d, --need_dump
    uint32_t hbplayer_show;           // -p, --hbplayer
    uint32_t get_data_loops;          // -g, --get_data_loops
    uint32_t run_time;                // -t, --run_time
    uint32_t data_type_mask;          // -u, --data_type_mask
} vio_test_context_t;

typedef enum time_calculate_unit {
    SECOND = 0,
    MILLISECOND,
    MICROSECOND,
    NANOSECOND,
    MAX_TIME_CALCULATE_UNIT
} time_calculate_unit_e;

typedef enum calc_fps_flag {
    MIDDLE_FRAME = 0,
    FIRST_FRAME,
    LAST_FRAME
} calc_fps_flag_e;

// check all: 63
// all LE_ZERO: 21
typedef enum info_check_item {
    FRAME_DIFF_LE_ZERO    = 1 << 0,
    FRAME_DROP            = 1 << 1,
    TS_DIFF_LE_ZERO       = 1 << 2,
    TS_JUMP               = 1 << 3,
    TV_DIFF_LE_ZERO       = 1 << 4,
    TV_JUMP               = 1 << 5,
    FRAME_DELAY           = 1 << 6
} info_check_e;



extern const char* const vio_buf_name[HB_VIO_DATA_TYPE_MAX+1];
extern int g_frame_drop_cnt[MAX_PIPE];

int gdc_cfg_bin_gen(char* layout_file, char* config_file, void** cfg_buf, uint64_t* config_size);
int gdc_cfg_bin_update(uint32_t pipe_id, char* layout_file, int is_gdc_opt);
int read_yuv420_file(const char* filename, char* addr0, char* addr1, uint32_t y_size);
char* read_file_to_buf(const char* file_name);
void dump_vio_buf(VIO_DATA_TYPE_E type , int pid, hb_vio_buffer_t* buf);
int PymDumpToFile2plane(char* filename, char* srcBuf, char* srcBuf1, unsigned int size, unsigned int size1, int width, int height, int stride);
void dump_pym_v3(pym_buffer_v3_t pym_buf, int index, int pid);
int64_t time_cost(struct timespec time1, struct timespec time2, time_calculate_unit_e unit);
int vio_cam_setup(vio_test_context_t ctx, int setup_api_mask);
int vio_cam_teardown(vio_test_context_t ctx, int teardown_api_mask);
void check_frame_info(image_info_t former_frame_info, image_info_t current_frame_info, int fps, int64_t time_tolerance);
void check_frame_info_usr(image_info_t former_frame_info, image_info_t current_frame_info, int fps, int64_t time_tolerance, int check_mask);
void print_frame_info(VIO_DATA_TYPE_E data_type, void* buf);
int fillback_pym(int pipeline_id, char* srcBuf, char* srcBuf1, pym_buffer_v3_t* output_buf);
int fillback_gdc(int pipeline_id, char* srcBuf, char* srcBuf1, int rotate, hb_vio_buffer_t* output_buf);
int32_t alloc_com_buffer(hb_mem_common_buf_t *buf, uint32_t size, uint32_t cached);
int32_t alloc_graphic_buffer(hb_mem_graphic_buf_t *buf, uint32_t width, uint32_t height, uint32_t cached, int32_t format);
int32_t dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, uint32_t size, uint32_t size1);
void trans_vio_cam_type(VIO_DATA_TYPE_E vio_type, CAM_DATA_TYPE_E* cam_type);
void free_vio_buf(VIO_DATA_TYPE_E type , hb_vio_buffer_t* buf);
void calc_fps(int pipe_id, calc_fps_flag_e flag, int expect_fps);
uint32_t load_file_2_buff(const char *path, char *filebuff, int32_t size);

#ifdef __cplusplus
}
#endif
#endif
