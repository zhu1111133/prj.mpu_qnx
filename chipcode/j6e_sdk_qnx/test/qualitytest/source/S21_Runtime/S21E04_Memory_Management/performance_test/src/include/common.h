#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "../../../../../../common/include/common_log.h"

extern uint64_t g_hbmem_size;
extern int32_t g_hbmem_pid;

#define P_OR_T_NUM 10
#define PID_NAME "hbmemPerTest"
#define TAG "HbmemOsPerformance"

//data base
typedef struct mult_proc_data_t_common{
    char base;
    hb_mem_common_buf_t buf;
}mult_proc_data_t_common;

/**
*@brief create fifo_src_dst
*@param [in]
*src  --fifo_src_dst
*dst  --fifo_src_dst
*@param [out] null
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void creat_fifo(int src,int dst);

/**
*@brief using fifo to transmit data
*@param [in]
*src  --fifo_src_dst
*dst  --fifo_src_dst
*wr   --write and read
*p    --data com_buf or graph_buf
*@param [out] null
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void op_fifo_common(int src, int dst, int wr, mult_proc_data_t_common *p);

/**
*@brief using fifo to transmit data
*@param [in]
*src  --fifo_src_dst
*dst  --fifo_src_dst
*wr   --write and read
*p    --hb_mem_graphic_buf_group_t date
*@param [out] null
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void op_fifo_graph_group(int src, int dst, int wr, hb_mem_graphic_buf_group_t * p);

/**
*@brief compare data import com_buf
*@param [in]
*in_buf    --data alloc hb_mem_common_buf_t
*out_buf   --data import hb_mem_common_buf_t
*@param [out] int 0
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void compare_import_common_buf(hb_mem_common_buf_t *in_buf,hb_mem_common_buf_t *out_buf);

/**
*@brief compare data import graph_buf
*@param [in]
*in_buf    --data alloc hb_mem_graphic_buf_t
*out_buf   --data import hb_mem_graphic_buf_t
*planes    --plane_cnt in_buf.plane_cnt
*@param [out] int 0
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void compare_import_graphic_buf(hb_mem_graphic_buf_t *in_buf,hb_mem_graphic_buf_t *out_buf, int32_t planes);

//common fill buf with random data base  //set addr data
void random_data_common(mult_proc_data_t_common * p);

//common compare date with data_base
int compare_data_common(mult_proc_data_t_common * p);

//calculate share_pool in and out alloc time
void share_pool_in_out_alloc_time(int64_t m_flags);

/**
*@brief get heap name
*@param [in]
*heap_mask  --heap mask
*@param [out] string
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
char * get_heap_name(int64_t heap_mask);


/**
*@brief cat heap node
*@param [in]
*heap_mask  --heap mask
*@param [out] int 0
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
int32_t do_sys_command(int64_t heap_mask);

