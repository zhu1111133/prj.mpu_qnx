/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEM_TEST_COMMON_H
#define HB_MEM_TEST_COMMON_H

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <sys/syscall.h>
#define gettid() syscall(SYS_gettid)

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#define MAX_FILE_PATH 256
#define MD5_SIZE      16
#define MAX_HEAP_NUM 7
#define MAX_HW_NUM 17
#define MAX_INIT_FLAG_NUM	4
#define MAX_CACHE_FLAG_NUM	2
#define MAX_READ_FLAG_NUM	2
#define MAX_WRITE_FLAG_NUM	2
#define MAX_FORMAT_NUM		30
#define HB_MEM_GRAPH_BUF_WH_TYPE_NUM	8
#define MAX_POOL_FLAG_NUM	4
#define MAX_HW_NAME_NUM		36
#define ION_TYPE_LEN		32

extern int32_t mGlobalUserWidth;
extern int32_t mGlobalUserHeight;
extern int32_t mGlobalTestTime;
extern int32_t mGlobalLog;
extern int32_t mGlobalThreadNum;
extern int32_t mGlobalMainProcess;
extern int32_t mGlobalLoopNum;
extern int64_t mGlobalTestSize;

//data base
typedef struct mult_proc_data_t_common {
	char value;
	hb_mem_common_buf_t buf;
} mult_proc_data_t_common;

//graphic_buf_process
typedef struct mult_proc_data_t_graphic {
	char value;
	hb_mem_graphic_buf_t buf;
} mult_proc_data_t_graphic;

typedef struct mult_proc_data_t_graphic_group {
	char value;
	hb_mem_graphic_buf_group_t buf;
} mult_proc_data_t_graphic_group;

const char * get_heap_name(int64_t heap_mask);

int32_t do_resize_command(char *name, uint32_t size);

int32_t do_sys_command(int64_t heap_mask);

int32_t get_rgb_info(int32_t w, int32_t h, int32_t format,
			int32_t stride, int32_t vstride,
			int32_t *planes, size_t *size);

int32_t get_ycbcr_info(int32_t w, int32_t h, int32_t format,
			int32_t stride, int32_t vstride,
			int32_t *planes, size_t *luma_size, size_t *chroma_size,
			size_t * total_size);
int32_t get_raw_info(int32_t w, int32_t h, int32_t format,
			int32_t stride, int32_t vstride,
			int32_t *planes, size_t *size);

uint64_t get_time_us(void);

void compare_import_common_buf(hb_mem_common_buf_t *in_buf,
		hb_mem_common_buf_t *out_buf);

void compare_get_common_buf(hb_mem_common_buf_t *in_buf,
		hb_mem_common_buf_t *out_buf);

void compare_import_graphic_buf(hb_mem_graphic_buf_t *in_buf,
		hb_mem_graphic_buf_t *out_buf, int32_t planes);

void compare_get_graphic_buf(hb_mem_graphic_buf_t *in_buf,
		hb_mem_graphic_buf_t *out_buf, int32_t planes);

void assert_mem_pool_info(hb_mem_pool_t * mem_pool, uint64_t size, int64_t flags);

void assert_mem_pool_com_info(hb_mem_pool_t * mem_pool, hb_mem_common_buf_t * com_buf);

void assert_mem_pool_buf_com_info(hb_mem_common_buf_t * pool_com_buf,
		hb_mem_common_buf_t * com_buf, uint64_t size);

void assert_mem_pool_get_info(hb_mem_pool_t * mem_pool, hb_mem_pool_t * out_mem_pool);

void assert_mem_share_pool_info(hb_mem_share_pool_t * mem_pool, uint32_t num, uint64_t size, int64_t flags);

int32_t do_check_hw_memory_sys_commond(int64_t heap_mask, int64_t hw_flag);
void check_graph_buf_change_com_buf(hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf, int32_t flags);
void check_com_buf_change_graph_buf(hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf, int32_t flags);
void compare_import_graphic_buf_group(hb_mem_graphic_buf_group_t *in_buf, hb_mem_graphic_buf_group_t *out_buf);
void compare_get_graphic_buf_group(hb_mem_graphic_buf_group_t *in_buf, hb_mem_graphic_buf_group_t *out_buf);

void creat_fifo(int32_t src, int32_t dst);
void op_fifo_common(int32_t src, int32_t dst, int32_t wr, mult_proc_data_t_common *common_data);
void op_fifo_graphic(int32_t src, int32_t dst, int32_t wr, mult_proc_data_t_graphic *graphic_data);
void op_fifo_graphic_group(int32_t src, int32_t dst, int32_t wr, mult_proc_data_t_graphic_group *graphic_data);

extern int64_t avail_heap_flag[MAX_HEAP_NUM];
extern int64_t avail_hw_flag[MAX_HW_NUM];
extern int32_t graph_buf_w[HB_MEM_GRAPH_BUF_WH_TYPE_NUM];
extern int32_t graph_buf_h[HB_MEM_GRAPH_BUF_WH_TYPE_NUM];
extern int64_t avalid_initial_flag[MAX_INIT_FLAG_NUM];
extern int64_t avalid_cache_flag[MAX_CACHE_FLAG_NUM];
extern int64_t avalid_read_flag[MAX_READ_FLAG_NUM];
extern int64_t avalid_write_flag[MAX_WRITE_FLAG_NUM];
extern int64_t avalid_pool_flag[MAX_POOL_FLAG_NUM];

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEM_TEST_COMMON_H */
