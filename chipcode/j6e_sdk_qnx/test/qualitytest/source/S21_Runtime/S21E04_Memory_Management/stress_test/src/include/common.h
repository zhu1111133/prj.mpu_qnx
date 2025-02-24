#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "../../../../../../common/include/common_log.h"

extern int32_t g_hbmem_num;
extern char *g_hbmem_buf_flag;
extern int32_t g_hbmem_pid;
extern int32_t g_hbmem_get_way;

#define P_OR_T_NUM 10 //process num
#define PID_NAME "os_hbmem_alloc_test"
#define TAG "HbmemModule"
#define TEST_LEN 17 //process num
#define QUEUE_BUF_CNT 20 //thread num
#define QUEUE_SLOT_CNT 3000  //queue slot num
#define THREAD_ID_PROD 10  // producer thread_id
#define THREAD_ID_CONS 10  // consumer thread_id

//data base
typedef struct mult_proc_data_t_common{
    char base;
    hb_mem_common_buf_t buf;
}mult_proc_data_t_common;

//graphic_buf_process
typedef struct mult_proc_data_t_graphic{
    char base;
    hb_mem_graphic_buf_t buf;
}mult_proc_data_t_graphic;

//graphic_buf_group_process
typedef struct mult_proc_data_t_graphic_group{
    char base;
    hb_mem_graphic_buf_group_t buf;
}mult_proc_data_t_graphic_group;

//queue function 1
typedef struct MemList {
    hb_mem_buf_queue_t queue;
    int32_t slot_array[QUEUE_BUF_CNT];
    int64_t timeout = -1;
}MemList;

//queue function 2
typedef struct MemList1 {
    hb_mem_buf_queue_t queue;
    int32_t slot_array[QUEUE_SLOT_CNT];
    int64_t timeout = 0;
    int thread_start[10];
}MemList1;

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
void op_fifo_common(int src, int dst, int wr, void *p);

/**
*@brief compare data get com_buf
*@param [in]
*in_buf    --data alloc hb_mem_common_buf_t
*get_buf   --data get hb_mem_common_buf_t
*@param [out] int 0
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void compare_get_common_buf(hb_mem_common_buf_t *in_buf,hb_mem_common_buf_t *get_buf);


/**
*@brief compare data get graph_buf
*@param [in]
*in_buf    --data alloc hb_mem_graphic_buf_t
*get_buf   --data get hb_mem_graphic_buf_t
*planes    --plane_cnt in_buf.plane_cnt
*@param [out] int 0
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void compare_get_graphic_buf(hb_mem_graphic_buf_t *in_buf,hb_mem_graphic_buf_t *get_buf, int32_t planes);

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

/**
*@brief fill buf with random data base
*@param [in]
*p    --mult_proc_data_t_common data
*@param [out] int 0
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void random_data_common(mult_proc_data_t_common * p);

/**
*@brief fill buf with random data base
*@param [in]
*p    --mult_proc_data_t_graphic data
*@param [out] int 0
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void random_data_graphic(mult_proc_data_t_graphic * p);

/**
*@brief compare data base
*@param [in]
*p    --mult_proc_data_t_common data
*@param [out] int 0
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
int compare_data_common(mult_proc_data_t_common * p);

/**
*@brief compare data base
*@param [in]
*p    --mult_proc_data_t_graphic data
*@param [out] int 0
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
int compare_data_graphic(mult_proc_data_t_graphic * p);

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

/**
*@brief set buf.virt_addr
*@param [in]
*buf    --data hb_mem_common_buf_t
*value  --data to be set
*@param [out] null
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void common_set_buf_thread(hb_mem_common_buf_t *buf,uint8_t value);

/**
*@brief check pool get info
*@param [in]
*pool      --create pool
*pool_get  --get pool
*@param [out] int32_t 0
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
int32_t check_pool_get(hb_mem_pool_t * pool ,hb_mem_pool_t * pool_get);

/**
*@brief check share pool get info
*@param [in]
*pool      --create share pool
*pool_get  --get share pool
*@param [out] int32_t 0
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
int32_t check_share_pool_get(hb_mem_share_pool_t * pool, hb_mem_share_pool_t * pool_get);

/**
*@brief get time(us)
*@param [in] null
*@param [out] null
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
uint64_t get_time_us(void);

/**
*@brief fill buf with random data base
*@param [in]
*p    --mult_proc_data_t_graphic_group data
*@param [out] null
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void random_data_graphic_group(mult_proc_data_t_graphic_group * p);

/**
*@brief compare data graph_buf_group
*@param [in]
*p    --data alloc mult_proc_data_t_graphic_group
*@param [out] null
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
int compare_data_graphic_group(mult_proc_data_t_graphic_group * p);

/**
*@brief compare data import graph_buf_group
*@param [in]
*in_buf    --data alloc hb_mem_graphic_buf_group_t
*out_buf   --data import hb_mem_graphic_buf_group_t
*@param [out]
*@author kun.xu (kun.xu@horizon.cc)
*@date 2023-11-03
**/
void compare_import_graphic_buf_group(hb_mem_graphic_buf_group_t *in_buf,hb_mem_graphic_buf_group_t *out_buf);
