#ifndef __STITCH_TEST_UTILITIES_H__
#define __STITCH_TEST_UTILITIES_H__

#ifdef __cplusplus
extern "C" {
#endif

#define LUT_NUMBER 4
#define THREAD_NAME_STR_SIZE 128
#define MAX_VIDEOSTITCH_OUTPUT_WIDTH 1920
#define MAX_VIDEOSTITCH_OUTPUT_HEIGHT 1080

#define ROI_W 2000
#define ROI_H 2000

typedef enum {
	BLEND_CONFIG_ID_TOP,
	BLEND_CONFIG_ID_RIGHT,
	BLEND_CONFIG_ID_BOTTOM,
	BLEND_CONFIG_ID_ALL,
	BLEND_CONFIG_ID_MAX
} videostitch_blend_config_id;

typedef enum lut_id_s { LUT_ID_ONE, LUT_ID_TWO, LUT_ID_MAX } lut_id_t;

typedef enum {
	// BLEND_MODE_ID_ONE_PIC_ONE_TIME,
	// BLEND_MODE_ID_TWO_PIC_ONE_TIME,
	BLEND_MODE_ID_TWO_PIC_THREE_TIME,
	BLEND_MODE_ID_FOUR_PIC_ONE_TIME,
	BLEND_MODE_ID_MAX
} videostitch_blend_mode_id;

typedef struct inter_lut_table_s {
	int fd;
	int size;
	uint64_t paddr;
	char *vaddr;
	char *lut_parameter;
} inter_lut_table_t;

typedef struct videostitch_lut_table_s {
	inter_lut_table_t alpha_lut_table[LUT_ID_MAX];
	inter_lut_table_t beta_lut_table[LUT_ID_MAX];
} videostitch_lut_table_t;

typedef struct videostitch_lut_table_info_s {
	videostitch_lut_table_t lut_table[BLEND_MODE_ID_MAX];
} videostitch_lut_table_info_t;

typedef struct test_roi_cfg_s {
	uint32_t index;
	uint32_t src0_idx;
	uint32_t src0_x;
	uint32_t src0_y;
	uint32_t src1_idx;
	uint32_t src1_x;
	uint32_t src1_y;
	uint32_t xpos;
	uint32_t ypos;
	uint32_t w;
	uint32_t h;
	uint32_t mode;
	uint32_t direct;
	uint32_t uven;
	uint32_t alpha_offset;
	uint32_t beta_offset;
	uint32_t margin;
	uint32_t margin_inv;
	uint32_t config_flag0;
	uint32_t src0_gain_y;
	uint32_t src1_gain_y;
	uint32_t config_flag1;
	uint32_t src0_gain_u;
	uint32_t src1_gain_u;
	uint32_t config_flag2;
	uint32_t src0_gain_v;
	uint32_t src1_gain_v;
	char alpha_path[100];
	char beta_path[100];
} test_roi_cfg_t;

typedef struct videostitch_cfg_s {
	char name[100];
	int buf_num;
	char src_pic_path[4][100];
	int src_w[4];
	int src_h[4];
	char dst_pic_path[100];
	int dst_w;
	int dst_h;
	int roinum;
	char alpha_path[100];
	char beta_path[100];
	int alpha_lutsize;
	int beta_lutsize;
	int total_roi_size;
	test_roi_cfg_t cfg_roi[64];
	int blend_mode;
	int enable;
	int inited;
} videostitch_cfg_t;

typedef struct videostitch_runtime_param_s {
	char src_pic_path[4][100];
	char alpha_path[100];
	char beta_path[100];
	int blend_mode;
	int buf_num;
	int src_w[4];
	int src_h[4];
	int dst_w;
	int dst_h;
	int newest_lut_id;
	int effect_lut_id;
} videostitch_runtime_param_t;

typedef struct videostitch_entity_s {
	videostitch_runtime_param_t runtime_param;
	videostitch_cfg_t cfg[BLEND_CONFIG_ID_MAX];
	// videostitch_configuration_packet_t configuration_packet[BLEND_CONFIG_ID_MAX];
	videostitch_lut_table_info_t lut_table_info;
	pthread_mutex_t stitch_mutex;
} videostitch_entity_t;

#define test_api_info(format, ...) printf("\n%s[%d] [TESTCASE] info: " format "\n", __func__, __LINE__, ##__VA_ARGS__)
#define test_api_func_case(format, ...) \
	printf("\n%s[%d] [TESTCASE] func case: " format "\n", __func__, __LINE__, ##__VA_ARGS__)
#define test_api_bad_case(format, ...) \
	printf("\n%s[%d] [TESTCASE] bad case: " format "\n", __func__, __LINE__, ##__VA_ARGS__)

// extern void* g_config_buffer;

uint32_t load_file_2_buff(const char *path, char *filebuff, int size);

int videostitch_set_blend_mode(int blend_mode, videostitch_entity_t *handle);

//function

buffer_offset_t videostitch_calc_buf_size(void);

int videostitch_create_lut_table(videostitch_entity_t *handle);

int videostitch_destroy_lut_table(videostitch_entity_t *handle);

videostitch_entity_t *videostitch_entity_create(char *json_path_configs[BLEND_CONFIG_ID_MAX]);

void videostitch_entity_destroy(videostitch_entity_t *entity);

int videostitch_entity_init(char *json_path_configs[BLEND_CONFIG_ID_MAX], videostitch_entity_t *entity);

int videostitch_entity_deinit(videostitch_entity_t *entity);

int videostitch_set_lut_id(lut_id_t index, videostitch_entity_t *entity);

int videostitch_get_lut_table_info(videostitch_lut_table_info_t *lut_table_info, videostitch_entity_t *entity);

void printf_json_roi_info(videostitch_entity_t *entity);

#ifdef __cplusplus
}
#endif
#endif
