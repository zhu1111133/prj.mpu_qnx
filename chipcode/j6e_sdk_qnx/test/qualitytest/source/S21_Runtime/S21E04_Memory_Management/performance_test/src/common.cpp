#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "include/common.h"
#include "gtest/gtest.h"
#include <string.h>
#include "stdio.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

void creat_fifo(int src,int dst){
    char fifo_name[256];
    if (snprintf(fifo_name,sizeof(fifo_name),"fifo_%d_%d",src,dst) < 0){
        test_err(TAG,"err with snprintf fail ");
    }
    if(access(fifo_name, F_OK) == -1){
        if(0 != mkfifo(fifo_name, 0777)){
            test_err(TAG,"err with mkfifo %s error ",fifo_name);
        }
    }
}

//common write / read fifo_src_dst with information
void op_fifo_common(int src, int dst, int wr, mult_proc_data_t_common * p){
    //0 -- write 1--read
    char fifo_name[256];
    int fd;
    snprintf(fifo_name,sizeof(fifo_name),"fifo_%d_%d",src,dst);
    if(wr == 0)
    {
        while(1){
            fd = open(fifo_name,O_WRONLY);
            if(fd < 0 )
                usleep(1000);
            else
                break;
        }
        write(fd,p,sizeof(mult_proc_data_t_common));
    }
    else{
        while(1){
            fd = open(fifo_name,O_RDONLY);
            if(fd < 0 )
                usleep(1000);
            else
                break;
        }
        read(fd,p,sizeof(mult_proc_data_t_common));
    }
    close(fd);
    if(wr == 0){
        test_info(TAG,"info: pid[%d]write[%s] over",g_hbmem_pid,fifo_name);
    }
    else{
        test_info(TAG,"info: pid[%d]read[%s] over",g_hbmem_pid,fifo_name);
    }
}

//graph_group write / read fifo_src_dst with information
void op_fifo_graph_group(int src, int dst, int wr, hb_mem_graphic_buf_group_t * p){
    //0 -- write 1--read
    char fifo_name[256];
    int fd;
    snprintf(fifo_name,sizeof(fifo_name),"fifo_%d_%d",src,dst);
    if(wr == 0)
    {
        while(1){
            fd = open(fifo_name,O_WRONLY);
            if(fd < 0 )
                usleep(1000);
            else
                break;
        }
        write(fd,p,sizeof(hb_mem_graphic_buf_group_t));
    }
    else{
        while(1){
            fd = open(fifo_name,O_RDONLY);
            if(fd < 0 )
                usleep(1000);
            else
                break;
        }
        read(fd,p,sizeof(hb_mem_graphic_buf_group_t));
    }
    close(fd);
    if(wr == 0){
        test_info(TAG,"info: pid[%d]write[%s] over",g_hbmem_pid,fifo_name);
    }
    else{
        test_info(TAG,"info: pid[%d]read[%s] over",g_hbmem_pid,fifo_name);
    }
}

void compare_import_common_buf(hb_mem_common_buf_t *in_buf,hb_mem_common_buf_t *out_buf){
	ASSERT_NE(in_buf->fd, out_buf->fd); // It may be same in differe process
	ASSERT_EQ(in_buf->share_id, out_buf->share_id);
	ASSERT_EQ((in_buf->flags)&0xff, (out_buf->flags)&0xff);
	ASSERT_EQ(in_buf->size, out_buf->size);
	ASSERT_NE(in_buf->virt_addr, out_buf->virt_addr); // It may be same in differe process
	ASSERT_EQ(in_buf->phys_addr, out_buf->phys_addr);
	ASSERT_EQ(in_buf->offset, out_buf->offset);
}

void compare_import_graphic_buf(hb_mem_graphic_buf_t *in_buf,hb_mem_graphic_buf_t *out_buf, int32_t planes){
	int32_t i = 0;
	ASSERT_EQ(in_buf->plane_cnt, out_buf->plane_cnt);
	ASSERT_EQ(in_buf->format, out_buf->format);
	ASSERT_EQ(in_buf->width, out_buf->width);
	ASSERT_EQ(in_buf->height, out_buf->height);
	ASSERT_EQ(in_buf->stride, out_buf->stride);
	ASSERT_EQ(in_buf->vstride, out_buf->vstride);
	ASSERT_EQ(in_buf->is_contig, out_buf->is_contig);
	ASSERT_EQ(in_buf->flags, out_buf->flags);
	for (i = 0; i < planes; i++) {
		if (in_buf->is_contig != 0) {
			ASSERT_NE(in_buf->fd[0], out_buf->fd[0]);
			ASSERT_EQ(in_buf->share_id[0], out_buf->share_id[0]);
		} else {
			ASSERT_NE(in_buf->fd[i], out_buf->fd[i]);
			ASSERT_EQ(in_buf->share_id[i], out_buf->share_id[i]);
		}
		ASSERT_EQ(in_buf->size[i], out_buf->size[i]);
		ASSERT_NE(in_buf->virt_addr[i], out_buf->virt_addr[i]);
		ASSERT_EQ(in_buf->phys_addr[i], out_buf->phys_addr[i]);
		ASSERT_EQ(in_buf->offset[i], out_buf->offset[i]);
	}
}

//common fill buf with random data base  //set addr data
void random_data_common(mult_proc_data_t_common * p){
    srand(g_hbmem_pid);
    p->base = rand();
    test_info(TAG,"info: g_hbmem_pid [%d ]base date: %d",g_hbmem_pid,p->base);
    for(uint64_t i = 0; i < p->buf.size; i++){
        p->buf.virt_addr[i] = p->base + i;
    }
}

//common compare date with data_base
int compare_data_common(mult_proc_data_t_common * p){
    test_info(TAG,"info: g_hbmem_pid [%d ] compare_data : %d",g_hbmem_pid,p->base);
    for(uint64_t i = 0; i < p->buf.size; i++){
        if(p->buf.virt_addr[i] != ((p->base + i) & 0xff)){
            test_info(TAG,"info: g_hbmem_pid [%d ] compare_data failed : p->buf.virt_addr[%ld]",g_hbmem_pid,i);
            return -1;
        }
    }
    return 0;
}

//calculate share_pool in and out alloc time
void share_pool_in_out_alloc_time(int64_t m_flags){
    hb_mem_common_buf_t m_in_com_buf;
    hb_mem_common_buf_t m_out_com_buf;
    hb_mem_pool_t m_pool;
    struct timeval m_start;
    struct timeval m_end;
    float m_temp_0;
    float m_temp_1;
    int64_t m_in_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
    EXPECT_EQ(hb_mem_module_open(),0);
    gettimeofday(&m_start,NULL);
    EXPECT_EQ(hb_mem_alloc_com_buf(g_hbmem_size,m_in_flags | m_flags,&m_out_com_buf),0);
    gettimeofday(&m_end,NULL);
    m_temp_0 = m_end.tv_usec - m_start.tv_usec;
    test_info(TAG,"info: g_temp_0 share_pool out alloc size = %ld, time = %f us",m_out_com_buf.size,m_temp_0);
    EXPECT_EQ(do_sys_command(m_flags),0);
    EXPECT_EQ(hb_mem_free_buf(m_out_com_buf.fd),0);
    EXPECT_EQ(hb_mem_pool_create(g_hbmem_size, m_flags, &m_pool),0);
    gettimeofday(&m_start,NULL);
    EXPECT_EQ(hb_mem_pool_alloc_buf(m_pool.fd,g_hbmem_size,&m_in_com_buf),0);
    gettimeofday(&m_end,NULL);
    m_temp_1 = m_end.tv_usec - m_start.tv_usec;
    test_info(TAG,"info: g_temp_1 share_pool in alloc size = %ld, time = %f us",m_in_com_buf.size,m_temp_1);
    EXPECT_EQ(do_sys_command(m_flags),0);
    EXPECT_LE(m_temp_1,m_temp_0);
    EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_in_com_buf.virt_addr),0);
    EXPECT_EQ(hb_mem_pool_destroy(m_pool.fd),0);
    EXPECT_EQ(hb_mem_module_close(),0);
}

//heap check
char * get_heap_name(int64_t heap_mask){
    if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_DMA) {
        return (char *)"ion_cma";
    }
    else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_RESERVERD || heap_mask == HB_MEM_USAGE_PRIV_HEAP_RESERVED) {
        return (char *)"carveout";
    }
    else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_SRAM) {
        return (char *)"custom";
    }
    else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD || heap_mask == HB_MEM_USAGE_PRIV_HEAP_2_RESERVED) {
        return (char *)"cma_reserved";
    }
    else {
        return (char *)"ion_cma";
    }
}

//heap check
int32_t do_sys_command(int64_t heap_mask){
    int32_t ret;
    char sys_cmd[256];
    snprintf(sys_cmd, sizeof(sys_cmd),
    "cat /sys/kernel/debug/ion/heaps/%s | grep %s",
    get_heap_name(heap_mask), PID_NAME);
    test_info(TAG,"[%d:%d] Do system command %s", getpid(), gettid(), sys_cmd);
    ret = system(sys_cmd);
    test_info(TAG,"[%d:%d] Result %d", getpid(), gettid(), ret);
    return ret;
}
