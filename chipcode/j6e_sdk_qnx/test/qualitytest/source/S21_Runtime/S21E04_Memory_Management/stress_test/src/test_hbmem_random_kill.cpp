/**
 * @file test_hbmem_random_kill.cpp
 * @author kun.xu (kun.xu@horizon.cc)
 * @brief hbmem share os verify
 * @date 2023-11-03
 * @copyright Copyright (c) 2023
 */

#include "gtest/gtest.h"
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <unistd.h>
#include <fcntl.h>
#include <hbmem.h>
#include <sys/syscall.h>
#include <string.h>
#include "include/common.h"

namespace hbmem{
    namespace hbmem_random_kill_test{
        class ClassHbmemRandomKillTest: public :: testing::Test{
        protected:
            ClassHbmemRandomKillTest(){
            }
            ~ClassHbmemRandomKillTest(){
            }
        };

        static uint64_t g_size = 1024 * 1024 * 20;
        static int32_t g_width = 1920;
        static int32_t g_height = 1080;
        static uint8_t g_vaddr_date = 0x22;
        static int64_t g_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
        static int32_t g_format = MEM_PIX_FMT_YUV420P;
        static uint64_t g_unique_id;
        static hb_mem_share_pool_t g_share_pool;
        static int32_t g_share_consume_cnt;
        static int32_t g_group_width[HB_MEM_MAXIMUM_GRAPH_BUF] = {1920,1920,1920,1920,1920,1920,1920,1920};
		static int32_t g_group_height[HB_MEM_MAXIMUM_GRAPH_BUF] = {1080,1080,1080,1080,1080,1080,1080,1080};
		static int32_t g_group_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {g_format,g_format,g_format,g_format,g_format,g_format,g_format,g_format};
		static int64_t g_group_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {g_flags,g_flags,g_flags,g_flags,g_flags,g_flags,g_flags,g_flags};
		static int32_t g_group_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
		static int32_t g_group_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
        static uint32_t g_bitmap = 255;

        //alloc whole process
        TEST_F(ClassHbmemRandomKillTest,alloc_whole_process){
            uint32_t m_major, m_minor, m_patch;
            uint64_t m_phys_addr,m_start,m_size;
            int64_t m_flags;
            int32_t m_valid;
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_get_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_graphic_buf_t m_get_graph_buf;
            for(int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_module_open(),0);
                EXPECT_EQ(hb_mem_get_version(&m_major,&m_minor,&m_patch),0);
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                    EXPECT_EQ(hb_mem_get_com_buf(m_com_buf.fd,&m_get_com_buf),0);
                    compare_get_common_buf(&m_com_buf,&m_get_com_buf);
                    memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
                    EXPECT_EQ(hb_mem_flush_buf(m_com_buf.fd,m_com_buf.offset,m_com_buf.size),0);
                    EXPECT_EQ(hb_mem_invalidate_buf(m_com_buf.fd,m_com_buf.offset,m_com_buf.size),0);
                    EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)m_com_buf.virt_addr,m_com_buf.size,&m_valid),0);
                    EXPECT_EQ(m_valid,1);
                    EXPECT_EQ(hb_mem_get_phys_addr((uint64_t)m_com_buf.virt_addr,&m_phys_addr),0);
                    EXPECT_EQ(hb_mem_get_buf_info((uint64_t)m_com_buf.virt_addr,&m_start,&m_size,&m_flags),0);
                    EXPECT_EQ((uint64_t)m_com_buf.virt_addr,m_start);
                    EXPECT_EQ(m_com_buf.size,m_size);
                    EXPECT_EQ(m_com_buf.flags,m_flags);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf), 0);
                    for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                        EXPECT_EQ(hb_mem_get_graph_buf(m_graph_buf.fd[m_i],&m_get_graph_buf),0);
                        compare_get_graphic_buf(&m_graph_buf,&m_get_graph_buf,m_graph_buf.plane_cnt);
                        memset(m_graph_buf.virt_addr[m_i],g_vaddr_date,m_graph_buf.size[m_i]);
                        EXPECT_EQ(hb_mem_flush_buf(m_graph_buf.fd[m_i],m_graph_buf.offset[m_i],m_graph_buf.size[m_i]),0);
                        EXPECT_EQ(hb_mem_invalidate_buf(m_graph_buf.fd[m_i],m_graph_buf.offset[m_i],m_graph_buf.size[m_i]),0);
                        EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)m_graph_buf.virt_addr[m_i],m_graph_buf.size[m_i],&m_valid),0);
                        EXPECT_EQ(m_valid,1);
                        EXPECT_EQ(hb_mem_get_phys_addr((uint64_t)m_graph_buf.virt_addr[m_i],&m_phys_addr),0);
                        EXPECT_EQ(hb_mem_get_buf_info((uint64_t)m_graph_buf.virt_addr[m_i],&m_start,&m_size,&m_flags),0);
                        EXPECT_EQ((uint64_t)m_graph_buf.virt_addr[m_i],m_start);
                        EXPECT_EQ(m_graph_buf.size[m_i],m_size);
                        EXPECT_EQ(m_graph_buf.flags,m_flags);
                    }
                    EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
                }
                EXPECT_EQ(hb_mem_module_close(),0);
            }
        }

        //share_pool_whole_process
        TEST_F(ClassHbmemRandomKillTest,share_pool_whole_process){
            for(int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                hb_mem_share_pool_t m_get_local_pool;
                hb_mem_common_buf_t m_com_buf[P_OR_T_NUM];
                EXPECT_EQ(hb_mem_module_open(),0);
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_get_info(g_share_pool.fd,&m_get_local_pool),0);
                check_share_pool_get(&g_share_pool,&m_get_local_pool);
                for(int32_t m_j = 0; m_j < P_OR_T_NUM; m_j++){
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf[m_j]),0);
                    memset(m_com_buf[m_j].virt_addr,g_vaddr_date,m_com_buf[m_j].size);
                    EXPECT_EQ(m_com_buf[m_j].virt_addr[0],g_vaddr_date);
                }
                EXPECT_EQ(hb_mem_share_pool_get_info(g_share_pool.fd,&m_get_local_pool),0);
                check_share_pool_get(&g_share_pool,&m_get_local_pool);
                for(int32_t m_j = 0; m_j < P_OR_T_NUM; m_j++){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf[m_j].virt_addr),0);
                }
                EXPECT_EQ(hb_mem_share_pool_get_info(g_share_pool.fd,&m_get_local_pool),0);
                check_share_pool_get(&g_share_pool,&m_get_local_pool);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                hb_mem_module_close();
            }
        }

        //pool_whole_process
        TEST_F(ClassHbmemRandomKillTest,pool_whole_process){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_pool_t m_pool;
            hb_mem_pool_t m_get_pool;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&m_pool),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_pool_get_info(m_pool.fd,&m_get_pool),0);
                check_pool_get(&m_pool,&m_get_pool);
                EXPECT_EQ(hb_mem_pool_alloc_buf(m_pool.fd,g_size,&m_com_buf),0);
                memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
                EXPECT_EQ(m_com_buf.virt_addr[0],g_vaddr_date);
                EXPECT_EQ(hb_mem_pool_get_info(m_pool.fd,&m_get_pool),0);
                check_pool_get(&m_pool,&m_get_pool);
                EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_pool_get_info(m_pool.fd,&m_get_pool),0);
                check_pool_get(&m_pool,&m_get_pool);
            }
            EXPECT_EQ(hb_mem_pool_destroy(m_pool.fd),0);
            hb_mem_module_close();
        }

        static void* thread_queue_loop1(void *arg){
            MemList1 *m_att_list = (MemList1*)arg;
            int m_ret = m_att_list->queue.count;
            m_ret = m_ret / THREAD_ID_CONS;
            hb_mem_common_buf_t m_com_out_buf[m_ret];
            hb_mem_graphic_buf_t m_graph_out_buf[m_ret];
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_request_buf(&m_att_list->queue, &m_att_list->slot_array[i], &m_com_out_buf[i], m_att_list->timeout), 0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_request_buf(&m_att_list->queue, &m_att_list->slot_array[i], &m_graph_out_buf[i], m_att_list->timeout), 0);
                }
            }
            return NULL;
        }

        static void* thread_queue_loop2(void *arg){
            MemList1 *m_att_list = (MemList1*)arg;
            int m_ret = m_att_list->queue.count;
            m_ret = m_ret / THREAD_ID_PROD;
            hb_mem_common_buf_t m_com_out_buf[m_ret];
            hb_mem_common_buf_t m_com_in_buf[m_ret];
            hb_mem_graphic_buf_t m_graph_out_buf[m_ret];
            hb_mem_graphic_buf_t m_graph_in_buf[m_ret];
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_att_list->queue, &m_att_list->slot_array[i], &m_com_out_buf[i], m_att_list->timeout), 0);
                }
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_att_list->queue, m_att_list->slot_array[i], &m_com_in_buf[i]), 0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_att_list->queue, &m_att_list->slot_array[i], &m_graph_out_buf[i], m_att_list->timeout), 0);
                }
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_att_list->queue, m_att_list->slot_array[i], &m_graph_in_buf[i]), 0);
                }
            }
            return NULL;
        }

        //queue_whole_process
        TEST_F(ClassHbmemRandomKillTest, queue_whole_process){
            hb_mem_common_buf_t g_com_in_buf;
            hb_mem_graphic_buf_t g_graph_in_buf;
            MemList1 m_att_list;
            int m_ret = THREAD_ID_PROD + THREAD_ID_CONS;
            MemList1 m_att_list2[m_ret];
            m_att_list.queue.count = QUEUE_SLOT_CNT;
            m_att_list.queue.unique_id = g_unique_id;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                m_att_list.queue.item_size = sizeof(g_com_in_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                m_att_list.queue.item_size = sizeof(g_graph_in_buf);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_module_open(), 0);
                EXPECT_EQ(hb_mem_create_buf_queue(&m_att_list.queue), 0);
                test_info(TAG,"info: queue.count:%d",m_att_list.queue.count);
                for (int i = 0; i < m_ret; i++){
                    m_att_list2[i]=m_att_list;
                }
                pthread_t thread_id[m_ret];
                for (int i = 0; i < THREAD_ID_PROD; i++){
                    pthread_create(&thread_id[i], NULL, thread_queue_loop2, (void*)&m_att_list2[i]);
                }
                for (int i = 0; i < THREAD_ID_PROD; i++){
                    pthread_join(thread_id[i], NULL);
                }
                for (int i = THREAD_ID_PROD; i < m_ret; i++){
                    pthread_create(&thread_id[i], NULL, thread_queue_loop1, (void*)&m_att_list2[i]);
                }
                for (int i = THREAD_ID_PROD; i < m_ret; i++){
                    pthread_join(thread_id[i], NULL);
                }
                EXPECT_EQ(hb_mem_destroy_buf_queue(&m_att_list.queue), 0);
                EXPECT_EQ(hb_mem_module_close(), 0);
            }
        }

        //share_whole_process
        TEST_F(ClassHbmemRandomKillTest,share_whole_process){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                    random_data_common(&m_com_src_mem);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                    random_data_common(&m_com_src_mem);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                    random_data_graphic(&m_graph_src_mem);
                }
                for(int i=0;i<P_OR_T_NUM;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                if (g_hbmem_get_way == 0){
                    if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                        for(int i = 1; i < P_OR_T_NUM ; i++){
                            op_fifo_common(0,i,0,&m_com_src_mem);
                            op_fifo_common(i,0,1,&m_com_local_mem);
                            m_com_src_mem.base = m_com_local_mem.base;
                            EXPECT_EQ(compare_data_common(&m_com_src_mem),0);
                        }
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        for(int i = 1; i < P_OR_T_NUM ; i++){
                            op_fifo_common(0,i,0,&m_graph_src_mem);
                            op_fifo_common(i,0,1,&m_graph_local_mem);
                            m_graph_src_mem.base = m_graph_local_mem.base;
                            EXPECT_EQ(compare_data_graphic(&m_graph_src_mem),0);
                        }
                    }
                }
                else{
                    if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                        op_fifo_common(0,1,0,&m_com_src_mem);
                        op_fifo_common(P_OR_T_NUM-1,0,1,&m_com_local_mem);
                        m_com_src_mem.base = m_com_local_mem.base;
                        EXPECT_EQ(compare_data_common(&m_com_src_mem),0);
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        op_fifo_common(0,1,0,&m_graph_src_mem);
                        op_fifo_common(P_OR_T_NUM-1,0,1,&m_com_local_mem);
                        m_graph_src_mem.base = m_com_local_mem.base;
                        EXPECT_EQ(compare_data_graphic(&m_graph_src_mem),0);
                    }
                }
                for(int i = 1; i < P_OR_T_NUM; i++){
                    op_fifo_common(0,i,0,&m_com_src_mem);
                    op_fifo_common(i,0,0,&m_com_src_mem);
                }
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
                }
            }
            else{
                if (g_hbmem_get_way == 0){
                    if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                        op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);
                        EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                        m_com_local_mem.base = m_com_src_mem.base;
                        EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                        random_data_common(&m_com_local_mem);
                        op_fifo_common(g_hbmem_pid,0,0,&m_com_local_mem);
                        op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);
                        EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                        op_fifo_common(g_hbmem_pid,0,1,&m_com_src_mem);
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        op_fifo_common(0,g_hbmem_pid,1,&m_graph_src_mem);
                        EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                        m_graph_local_mem.base = m_graph_src_mem.base;
                        EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                        random_data_graphic(&m_graph_local_mem);
                        op_fifo_common(g_hbmem_pid,0,0,&m_graph_local_mem);
                        op_fifo_common(0,g_hbmem_pid,1,&m_graph_src_mem);
                        EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
                        op_fifo_common(g_hbmem_pid,0,1,&m_graph_src_mem);
                    }
                }
                else{
                    if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                        op_fifo_common(g_hbmem_pid-1, g_hbmem_pid,1,&m_com_src_mem);
                        EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                        m_com_local_mem.base = m_com_src_mem.base;
                        EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                        random_data_common(&m_com_local_mem);
                        op_fifo_common(g_hbmem_pid,(g_hbmem_pid == P_OR_T_NUM-1)? 0 : g_hbmem_pid+1,0,&m_com_local_mem);
                        op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);
                        EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                        op_fifo_common(g_hbmem_pid,0,1,&m_com_src_mem);
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        op_fifo_common(g_hbmem_pid-1, g_hbmem_pid,1,&m_graph_src_mem);
                        EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                        m_graph_local_mem.base = m_graph_src_mem.base;
                        EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                        random_data_graphic(&m_graph_local_mem);
                        op_fifo_common(g_hbmem_pid,(g_hbmem_pid == P_OR_T_NUM-1)? 0 : g_hbmem_pid+1,0,&m_graph_local_mem);
                        op_fifo_common(0,g_hbmem_pid,1,&m_graph_src_mem);
                        EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
                        op_fifo_common(g_hbmem_pid,0,1,&m_graph_src_mem);
                    }
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //multi process import ,and get all process cnt
        TEST_F(ClassHbmemRandomKillTest,hb_mem_performance_optimize_com_buf_multi_process){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_src_mem;
            mult_proc_data_t_common m_local_mem;
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_src_mem.buf),0);
                }
                random_data_common(&m_src_mem);
                for(int i=0;i<P_OR_T_NUM;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i=1;i<P_OR_T_NUM;i++){
                    op_fifo_common(0,i,0,&m_src_mem);
                    op_fifo_common(i,0,1,&m_local_mem);
                    EXPECT_EQ(hb_mem_get_consume_info(m_src_mem.buf.fd, &g_share_consume_cnt), 0);
                    EXPECT_EQ(g_share_consume_cnt, i);
                }
                for(int i=1;i<P_OR_T_NUM;i++){
                    op_fifo_common(0,i,0,&m_src_mem);
                    op_fifo_common(i,0,1,&m_local_mem);
                }
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_src_mem.buf.virt_addr),0);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
                else{
                    EXPECT_EQ(hb_mem_free_buf(m_src_mem.buf.fd),0);
                }
            }
            else {
                op_fifo_common(0,g_hbmem_pid,1,&m_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_src_mem.buf,&m_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_local_mem.buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(m_local_mem.buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, g_hbmem_pid);
                op_fifo_common(g_hbmem_pid,0,0,&m_local_mem);
                op_fifo_common(0,g_hbmem_pid,1,&m_src_mem);
                EXPECT_EQ(hb_mem_free_buf(m_local_mem.buf.fd),0);
                op_fifo_common(g_hbmem_pid,0,0,&m_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //multi process import ,and get all process cnt
        TEST_F(ClassHbmemRandomKillTest,hb_mem_performance_optimize_graph_buf_multi_process){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                for(int i=0;i<P_OR_T_NUM;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i=1;i<P_OR_T_NUM;i++){
                    op_fifo_common(0,i,0,&m_graph_src_mem);
                    op_fifo_common(i,0,1,&m_graph_local_mem);
                    EXPECT_EQ(hb_mem_get_consume_info(m_graph_src_mem.buf.fd[0], &g_share_consume_cnt), 0);
                    EXPECT_EQ(g_share_consume_cnt, i);
                }
                for(int i=1;i<P_OR_T_NUM;i++){
                    op_fifo_common(0,i,0,&m_graph_src_mem);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else {
                op_fifo_common(0,g_hbmem_pid,1,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_local_mem.buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(m_graph_local_mem.buf.fd[0], &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, g_hbmem_pid);
                op_fifo_common(g_hbmem_pid,0,0,&m_graph_local_mem);
                op_fifo_common(0,g_hbmem_pid,1,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

         //multi process import ,and get all process cnt
        TEST_F(ClassHbmemRandomKillTest,hb_mem_performance_optimize_graph_buf_group_multi_process){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic_group m_graph_group_src_mem;
            mult_proc_data_t_graphic_group m_graph_group_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_src_mem.buf,g_bitmap),0);
                random_data_graphic_group(&m_graph_group_src_mem);
                for(int i=0;i<P_OR_T_NUM;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i=1;i<P_OR_T_NUM;i++){
                    op_fifo_common(0,i,0,&m_graph_group_src_mem);
                    op_fifo_common(i,0,1,&m_graph_group_local_mem);
                    for (int m_j = 0; m_j < HB_MEM_MAXIMUM_GRAPH_BUF; m_j++) {
                        if (m_graph_group_src_mem.buf.bit_map & (1U << m_j)) {
                            for (int m_z = 0; m_z < m_graph_group_src_mem.buf.graph_group[m_j].plane_cnt; m_z++){
                                EXPECT_EQ(hb_mem_get_consume_info(m_graph_group_src_mem.buf.graph_group[m_j].fd[m_z], &g_share_consume_cnt), 0);
                                EXPECT_EQ(g_share_consume_cnt,i);
                            }
                        }
                    }
                }
                for(int i=1;i<P_OR_T_NUM;i++){
                    op_fifo_common(0,i,0,&m_graph_group_src_mem);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_src_mem.buf.graph_group[0].fd[0]),0);
            }
            else {
                op_fifo_common(0,g_hbmem_pid,1,&m_graph_group_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&m_graph_group_src_mem.buf),0);
                for (int m_j = 0; m_j < HB_MEM_MAXIMUM_GRAPH_BUF; m_j++) {
                    if (m_graph_group_local_mem.buf.bit_map & (1U << m_j)) {
                        for (int m_z = 0; m_z < m_graph_group_local_mem.buf.graph_group[m_j].plane_cnt; m_z++){
                            EXPECT_EQ(hb_mem_get_consume_info(m_graph_group_local_mem.buf.graph_group[m_j].fd[m_z], &g_share_consume_cnt), 0);
                            EXPECT_EQ(g_share_consume_cnt,g_hbmem_pid);
                        }
                    }
                }
                op_fifo_common(g_hbmem_pid,0,0,&m_graph_group_local_mem);
                op_fifo_common(0,g_hbmem_pid,1,&m_graph_group_src_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_local_mem.buf.graph_group[0].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }
    }
}
