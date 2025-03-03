/**
 * @file test_hbmem_share.cpp
 * @author kun.xu (kun.xu@horizon.cc)
 * @brief hbmem share os verify
 * @date 2023-11-03
 * @copyright Copyright (c) 2023
 */

#include "gtest/gtest.h"
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <hbmem.h>
#include <sys/syscall.h>
#include "include/common.h"
#include <string.h>

namespace hbmem{
    namespace hbmem_share_wait_test{
        class ClassHbmemShareWaitTest: public :: testing::Test{
        protected:
            ClassHbmemShareWaitTest(){
            }
            ~ClassHbmemShareWaitTest(){
            }
        };

        static uint64_t g_size = 1024 * 1024 * 10;
        static int32_t g_width = 1920;
        static int32_t g_height = 1080;
        static int64_t g_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
        static int32_t g_format = MEM_PIX_FMT_YUV420P;
        static hb_mem_share_pool_t g_share_pool;
        hb_mem_common_buf_t g_com_buf;
        hb_mem_common_buf_t g_come_out_buf[P_OR_T_NUM];
        hb_mem_graphic_buf_t g_graph_buf;
        static int g_thread_flag_0 = 0;
        static char g_import_ready[1024];

        static void *thread_get_share_cnt_1(void *arg){
            int32_t m_share_client_cnt = 0;
            if(strcmp(g_hbmem_buf_flag,"com") == 0 || strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                if (g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_get_share_info(g_com_buf.fd,&m_share_client_cnt),0);
                }
                else{
                    EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)g_com_buf.virt_addr,&m_share_client_cnt),0);
                }
                EXPECT_EQ(m_share_client_cnt,P_OR_T_NUM+1);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (int32_t m_i = 0; m_i < g_graph_buf.plane_cnt; m_i++){
                    if (g_hbmem_get_way == 0){
                        EXPECT_EQ(hb_mem_get_share_info(g_graph_buf.fd[m_i],&m_share_client_cnt),0);
                    }
                    else{
                        EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)g_graph_buf.virt_addr[m_i],&m_share_client_cnt),0);
                    }
                    EXPECT_EQ(m_share_client_cnt,P_OR_T_NUM+1);
                }
            }
            return NULL;
        }

        //verify multi thread get share cnt consistent
        TEST_F(ClassHbmemShareWaitTest,verify_multi_thread_get_share_cnt){
            hb_mem_common_buf_t m_com_buf[P_OR_T_NUM];
            hb_mem_graphic_buf_t m_graph_buf[P_OR_T_NUM];
            pthread_t m_thread_get_1[P_OR_T_NUM];
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
                for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&m_com_buf[m_i]),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
                for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&m_graph_buf[m_i]),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
                for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&m_com_buf[m_i]),0);
                }
            }
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                pthread_create(&m_thread_get_1[m_i], NULL, thread_get_share_cnt_1, NULL);
            }
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                pthread_join(m_thread_get_1[m_i],NULL);
            }
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
                for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf[m_i].fd),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
                for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_free_buf(m_graph_buf[m_i].fd[0]),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf[m_i].fd),0);
                }
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify multi thread get share cnt consistent
        TEST_F(ClassHbmemShareWaitTest,verify_multi_process_get_share_cnt){
            hb_mem_common_buf_t m_com_out_buf[P_OR_T_NUM];
            hb_mem_graphic_buf_t m_graph_out_buf[P_OR_T_NUM];
            mult_proc_data_t_common m_date_com_buf;
            mult_proc_data_t_common m_local_date_com_buf;
            mult_proc_data_t_graphic m_date_graph_buf;
            mult_proc_data_t_graphic m_local_date_graph_buf;
            int32_t m_share_client_cnt = 0;
            int m_thread_id = 0;
            EXPECT_EQ(hb_mem_module_open(),0);
            if (g_hbmem_pid == 0){
                for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    creat_fifo(0,m_i);
                    creat_fifo(m_i,0);
                    if(m_i > 0){
                        creat_fifo(m_i-1,m_i);
                        creat_fifo(m_i,m_i-1);
                    }
                }
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_date_com_buf.buf),0);
                    for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                        EXPECT_EQ(hb_mem_import_com_buf(&m_date_com_buf.buf,&m_com_out_buf[m_i]),0);
                    }
                    for (int32_t m_i = 1; m_i < P_OR_T_NUM; m_i++){
                        op_fifo_common(0,m_i,0,&m_date_com_buf);
                        op_fifo_common(m_i,0,1,&m_local_date_com_buf);
                    }
                    EXPECT_EQ(hb_mem_free_buf(m_date_com_buf.buf.fd),0);
                    for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                        EXPECT_EQ(hb_mem_free_buf(m_com_out_buf[m_i].fd),0);
                    }
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_date_graph_buf.buf), 0);
                    for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                        EXPECT_EQ(hb_mem_import_graph_buf(&m_date_graph_buf.buf,&m_graph_out_buf[m_i]),0);
                    }
                    for (int32_t m_i = 1; m_i < P_OR_T_NUM; m_i++){
                        op_fifo_common(0,m_i,0,&m_date_graph_buf);
                        op_fifo_common(m_i,0,1,&m_local_date_graph_buf);
                    }
                    EXPECT_EQ(hb_mem_free_buf(m_date_graph_buf.buf.fd[0]),0);
                    for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                        EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf[m_i].fd[0]),0);
                    }
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_date_com_buf.buf),0);
                    for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                        EXPECT_EQ(hb_mem_import_com_buf(&m_date_com_buf.buf,&m_com_out_buf[m_i]),0);
                    }
                    for (int32_t m_i = 1; m_i < P_OR_T_NUM; m_i++){
                        op_fifo_common(0,m_i,0,&m_date_com_buf);
                        op_fifo_common(m_i,0,1,&m_local_date_com_buf);
                    }
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_date_com_buf.buf.virt_addr),0);
                    for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                        EXPECT_EQ(hb_mem_free_buf(m_com_out_buf[m_i].fd),0);
                    }
                }
            }
            else{
                if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                    op_fifo_common(0,g_hbmem_pid,1,&m_date_com_buf);
                    EXPECT_EQ(hb_mem_import_com_buf(&m_date_com_buf.buf,&m_local_date_com_buf.buf),0);
                    m_local_date_com_buf.buf.virt_addr[m_thread_id] = 1;
                    if (g_hbmem_get_way == 0){
                        EXPECT_EQ(hb_mem_get_share_info(m_local_date_com_buf.buf.fd,&m_share_client_cnt),0);
                    }
                    else{
                        EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)m_local_date_com_buf.buf.virt_addr,&m_share_client_cnt),0);
                    }
                    EXPECT_EQ(m_share_client_cnt,P_OR_T_NUM+2);
                    test_info(TAG,"info: with process_id = %d,m_share_client_cnt = %d in %s_buf",g_hbmem_pid,m_share_client_cnt,g_hbmem_buf_flag);
                    EXPECT_EQ(hb_mem_free_buf(m_local_date_com_buf.buf.fd),0);
                    op_fifo_common(g_hbmem_pid,0,0,&m_local_date_com_buf);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    op_fifo_common(0,g_hbmem_pid,1,(mult_proc_data_t_graphic *)&m_date_graph_buf);
                    EXPECT_EQ(hb_mem_import_graph_buf(&m_date_graph_buf.buf,&m_local_date_graph_buf.buf),0);
                    for (int32_t m_i = 0; m_i < m_local_date_graph_buf.buf.plane_cnt; m_i++){
                        if (g_hbmem_get_way == 0){
                            EXPECT_EQ(hb_mem_get_share_info(m_local_date_graph_buf.buf.fd[m_i],&m_share_client_cnt),0);
                        }
                        else{
                            EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)m_local_date_graph_buf.buf.virt_addr[m_i],&m_share_client_cnt),0);
                        }
                        EXPECT_EQ(m_share_client_cnt,P_OR_T_NUM+2);
                        test_info(TAG,"info: with process_id = %d,m_share_client_cnt = %d in %s_buf",g_hbmem_pid,m_share_client_cnt,g_hbmem_buf_flag);
                    }
                    EXPECT_EQ(hb_mem_free_buf(m_local_date_graph_buf.buf.fd[0]),0);
                    op_fifo_common(g_hbmem_pid,0,0,&m_local_date_graph_buf);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout gt 0, verify share cnt lt target cnt
        TEST_F(ClassHbmemShareWaitTest,verify_timeout_gt_0_share_cnt_lt_target_cnt){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_local_com_buf;
            int32_t m_share_client_cnt = 10;
            uint64_t m_timeout = 100;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
            EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_local_com_buf),0);
            if (g_hbmem_get_way == 0){
                EXPECT_EQ(hb_mem_wait_share_status(m_com_buf.fd,m_share_client_cnt,m_timeout),0);
            }
            else{
                EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)m_com_buf.virt_addr,m_share_client_cnt,m_timeout),0);
            }
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_local_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //thread: thread wait share status
        static void *thread_timeout_0(void *arg){
            uint64_t m_timeout = 2000;
            int32_t m_share_client_cnt = P_OR_T_NUM - 2;
            hb_mem_common_buf_t *m_com_buf = (hb_mem_common_buf_t *)arg;
            if (g_hbmem_get_way == 0){
                EXPECT_EQ(hb_mem_wait_share_status(m_com_buf->fd,m_share_client_cnt,m_timeout),0);
            }
            else{
                EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)m_com_buf->virt_addr,m_share_client_cnt,m_timeout),0);
            }
            return NULL;
        }

        //timeout gt 0, verify share cnt gt target cnt and free
        TEST_F(ClassHbmemShareWaitTest,verify_timeout_gt_0_share_cnt_gt_target_cnt_free){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_com_out_buf[P_OR_T_NUM];
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf[m_i]),0);
            }
            pthread_t m_thread_timeout_0;
            pthread_create(&m_thread_timeout_0, NULL, thread_timeout_0, (void *)&m_com_buf);
            sleep(1);
            for (int32_t m_i = 0; m_i < 3; m_i++){
                EXPECT_EQ(hb_mem_free_buf(m_com_out_buf[m_i].fd),0);
            }
            pthread_join(m_thread_timeout_0,NULL);
            for (int32_t m_i = 3; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_free_buf(m_com_out_buf[m_i].fd),0);
            }
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout gt 0, verify share cnt gt target cnt and no free
        TEST_F(ClassHbmemShareWaitTest,verify_timeout_gt_0_share_cnt_gt_target_cnt_no_free){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_com_out_buf[P_OR_T_NUM];
            uint64_t m_timeout = 2000;
            int32_t m_share_client_cnt = P_OR_T_NUM - 2;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf[m_i]),0);
            }
            if (g_hbmem_get_way == 0){
                EXPECT_EQ(hb_mem_wait_share_status(m_com_buf.fd,m_share_client_cnt,m_timeout),HB_MEM_ERR_TIMEOUT);
            }
            else{
                EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)m_com_buf.virt_addr,m_share_client_cnt,m_timeout),HB_MEM_ERR_TIMEOUT);
            }
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_free_buf(m_com_out_buf[m_i].fd),0);
            }
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout eq 0, verify share cnt lt target cnt
        TEST_F(ClassHbmemShareWaitTest,verify_timeout_eq_0_share_cnt_lt_target_cnt){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_local_com_buf;
            int32_t m_share_client_cnt = 10;
            uint64_t m_timeout = 0;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
            EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_local_com_buf),0);
            if (g_hbmem_get_way == 0){
                EXPECT_EQ(hb_mem_wait_share_status(m_com_buf.fd,m_share_client_cnt,m_timeout),0);
            }
            else{
                EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)m_com_buf.virt_addr,m_share_client_cnt,m_timeout),0);
            }
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_local_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout eq 0, verify share cnt gt target cnt and no free
        TEST_F(ClassHbmemShareWaitTest,verify_timeout_eq_0_share_cnt_gt_target_cnt){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_com_out_buf[P_OR_T_NUM];
            uint64_t m_timeout = 0;
            int32_t m_share_client_cnt = P_OR_T_NUM - 2;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf[m_i]),0);
            }
            if (g_hbmem_get_way == 0){
                EXPECT_EQ(hb_mem_wait_share_status(m_com_buf.fd,m_share_client_cnt,m_timeout),HB_MEM_ERR_WAIT_SHARE_FAILURE);
            }
            else{
                EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)m_com_buf.virt_addr,m_share_client_cnt,m_timeout),HB_MEM_ERR_WAIT_SHARE_FAILURE);
            }
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_free_buf(m_com_out_buf[m_i].fd),0);
            }
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //thread:
        static void *verify_timeout_lt_0_share_cnt_gt_target_cnt_no_free(void *arg){
            sleep(2);
            EXPECT_EQ(hb_mem_free_buf(g_come_out_buf[P_OR_T_NUM - 1].fd),0);
            EXPECT_EQ(hb_mem_free_buf(g_come_out_buf[P_OR_T_NUM - 2].fd),0);
            return NULL;
        }

        //timeout lt 0, verify share cnt gt target cnt no free
        TEST_F(ClassHbmemShareWaitTest,verify_timeout_lt_0_share_cnt_gt_target_cnt_no_free){
            uint64_t m_timeout = -1;
            int32_t m_share_client_cnt = P_OR_T_NUM - 1;
            pthread_t m_thread_timeout_lt_0;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_come_out_buf[m_i]),0);
            }
            pthread_create(&m_thread_timeout_lt_0, NULL, verify_timeout_lt_0_share_cnt_gt_target_cnt_no_free, NULL);
            if (g_hbmem_get_way == 0){
                EXPECT_EQ(hb_mem_wait_share_status(g_com_buf.fd,m_share_client_cnt,m_timeout),0);
            }
            else{
                EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)g_com_buf.virt_addr,m_share_client_cnt,m_timeout),0);
            }
            for (int32_t m_i = 0; m_i < P_OR_T_NUM - 2; m_i++){
                EXPECT_EQ(hb_mem_free_buf(g_come_out_buf[m_i].fd),0);
            }
            pthread_join(m_thread_timeout_lt_0,NULL);
            EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //thread: timeout lt 0, thread free buf
        static void *thread_timeout_1(void *arg){
            hb_mem_common_buf_t m_com_out_buf[P_OR_T_NUM];
            hb_mem_common_buf_t *m_com_buf = (hb_mem_common_buf_t *)arg;
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_import_com_buf(m_com_buf,&m_com_out_buf[m_i]),0);
            }
            g_thread_flag_0 = 1;
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                test_info(TAG,"info: free m_com_out_buf[%d]",m_i);
                EXPECT_EQ(hb_mem_free_buf(m_com_out_buf[m_i].fd),0);
            }
            return NULL;
        }

        //timeout lt 0, verify share cnt gt target cnt free
        TEST_F(ClassHbmemShareWaitTest,verify_timeout_lt_0_share_cnt_gt_target_cnt_free){
            hb_mem_common_buf_t m_com_buf;
            uint64_t m_timeout = -1;
            int32_t m_share_client_cnt = 5;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
            pthread_t m_thread_timeout_0;
            pthread_create(&m_thread_timeout_0, NULL, thread_timeout_1, (void *)&m_com_buf);
            while(1){
                if (g_thread_flag_0 == 1){
                    if (g_hbmem_get_way == 0){
                        EXPECT_EQ(hb_mem_wait_share_status(m_com_buf.fd,m_share_client_cnt,m_timeout),0);
                        test_info(TAG,"info: wait_share_status ended, share_cnt = [%d]",m_share_client_cnt);
                    }
                    else{
                        EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)m_com_buf.virt_addr,m_share_client_cnt,m_timeout),0);
                        test_info(TAG,"info: wait_share_status ended, share_cnt = [%d]",m_share_client_cnt);
                    }
                    break;
                }
                usleep(10);
            }
            pthread_join(m_thread_timeout_0,NULL);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //thread: verify cnt eq 0
        static void *thread_cnt_eq_0(void *arg){
            uint64_t m_timeout = 1000;
            int32_t m_share_client_cnt = 0;
            g_thread_flag_0 = 1;
            if (g_hbmem_get_way == 0){
                EXPECT_EQ(hb_mem_wait_share_status(g_com_buf.fd,m_share_client_cnt,m_timeout),0);
            }
            else{
                EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)g_com_buf.virt_addr,m_share_client_cnt,m_timeout),0);
            }
            return NULL;
        }

        //timeout lt 0, verify share cnt gt target cnt free
        TEST_F(ClassHbmemShareWaitTest,verify_cnt_eq_0){
            int32_t m_break = 0 ;
            EXPECT_EQ(hb_mem_module_open(),0);
            pthread_t m_thread_timeout_0;
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            pthread_create(&m_thread_timeout_0, NULL, thread_cnt_eq_0, NULL);
            while(1){
                if (g_thread_flag_0 == 1){
                    EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
                    break;
                }
                if (m_break > 100000){
                    test_err(TAG,"while timeout, please check code");
                    break;
                }
                usleep(10);
                m_break++;
            }
            pthread_join(m_thread_timeout_0,NULL);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify multi thread import buf check share_cnt
        static void *thread_share_buf_import_common_1(void *arg){
            int g_thread_id = *(int *)arg;
            int32_t m_share_client_cnt = 0;
            test_info(TAG,"info: this is g_thread_id %d",g_thread_id);
            EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_come_out_buf[g_thread_id]),0);
            compare_import_common_buf(&g_com_buf,&g_come_out_buf[g_thread_id]);
            g_import_ready[g_thread_id] = 1;
            char m_ret = 1;
            while(1){
                for (int i = 0; i < P_OR_T_NUM; i++){
                    m_ret = g_import_ready[i] & m_ret ;
                }
                if(m_ret == 1)
                    break;
                else
                    m_ret = 1;
            }
            EXPECT_EQ(hb_mem_get_share_info(g_come_out_buf[g_thread_id].fd,&m_share_client_cnt),0);
            test_info(TAG,"info: m_share_client_cnt = %d",m_share_client_cnt);
            if(g_thread_id == 0) {
                test_info(TAG,"test time out  = 0 for 10\n");
                test_info(TAG,"test time out  = 0 for 10");
                if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t )g_come_out_buf[g_thread_id].virt_addr,10,0),HB_MEM_ERR_WAIT_SHARE_FAILURE);
                }else{
                    EXPECT_EQ(hb_mem_wait_share_status(g_come_out_buf[g_thread_id].fd,10,0),HB_MEM_ERR_WAIT_SHARE_FAILURE);
                    test_info(TAG,"test time out  = 0 for 11");
                }
                if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t )g_come_out_buf[g_thread_id].virt_addr,11,0),0);
                }else{
                    EXPECT_EQ(hb_mem_wait_share_status(g_come_out_buf[g_thread_id].fd,11,0),0);
                    test_info(TAG,"test time out  = 10 for 12");
                }
                if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t )g_come_out_buf[g_thread_id].virt_addr,9,10),HB_MEM_ERR_TIMEOUT);
                }else{
                    EXPECT_EQ(hb_mem_wait_share_status(g_come_out_buf[g_thread_id].fd,9,10),HB_MEM_ERR_TIMEOUT);
                    test_info(TAG,"test free");
                }
                EXPECT_EQ(hb_mem_free_buf(g_come_out_buf[g_thread_id].fd),0);
            }
            else{
                test_info(TAG,"thread id %d wait %d \n", g_thread_id,P_OR_T_NUM - g_thread_id + 1);
                if(g_hbmem_get_way == 1)
                    EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t )g_come_out_buf[g_thread_id].virt_addr + g_thread_id -1,P_OR_T_NUM - g_thread_id + 1,-1),0);
                else
                    EXPECT_EQ(hb_mem_wait_share_status(g_come_out_buf[g_thread_id].fd,P_OR_T_NUM - g_thread_id + 1,-1),0);
                test_info(TAG,"thread id %d wait %d done \n", g_thread_id,P_OR_T_NUM - g_thread_id + 1);
                EXPECT_EQ(hb_mem_free_buf(g_come_out_buf[g_thread_id].fd),0);
            }
            return NULL;
        }

        //verify multi thread wait import share cnt
        TEST_F(ClassHbmemShareWaitTest,hbmem_share_os_thread_common){
            int32_t m_share_client_cnt = 0;
            EXPECT_EQ(hb_mem_module_open(),0);
            memset(g_import_ready,0,sizeof(g_import_ready));
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            int m_data[P_OR_T_NUM];
            pthread_t pth_1[P_OR_T_NUM];
            for (int i = 0; i < P_OR_T_NUM; i++){
                m_data[i] = i;
                pthread_create(&pth_1[i], NULL, thread_share_buf_import_common_1, (void *)&m_data[i]);
            }
            for (int i = 0; i < P_OR_T_NUM; i++){
                pthread_join(pth_1[i],NULL);
            }
            test_info(TAG,"info: all thread done");
            if(g_hbmem_get_way == 1)
                EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)g_com_buf.virt_addr+5,&m_share_client_cnt),0);
            else
                EXPECT_EQ(hb_mem_get_share_info(g_com_buf.fd,&m_share_client_cnt),0);
            EXPECT_EQ(m_share_client_cnt,1);
            EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify multi process wait import share cnt
        TEST_F(ClassHbmemShareWaitTest,verify_multi_process_wait_import_share_cnt){
            int32_t share_client_cnt = 0;
            mult_proc_data_t_common src_mem;
            mult_proc_data_t_common local_mem;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&src_mem.buf),0);
                for (int i = 0; i < (P_OR_T_NUM-1); i++){
                    src_mem.buf.virt_addr[i] = 0;
                }
                for(int i = 0;i < P_OR_T_NUM; i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i = 1; i < P_OR_T_NUM ; i++){
                    op_fifo_common(0,i,0,&src_mem);//write 0-pid
                    op_fifo_common(i,0,1,&local_mem);//read pid-0
                    src_mem.base = local_mem.base;
                }
                for(int i = 1; i < P_OR_T_NUM; i++){
                    op_fifo_common(0,i,0,&src_mem);//write 0-pid
                }
                test_info(TAG,"all process done");
                if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)src_mem.buf.virt_addr+5,&share_client_cnt),0);
                }else{
                    EXPECT_EQ(hb_mem_get_share_info(src_mem.buf.fd,&share_client_cnt),0);
                }
                EXPECT_EQ(share_client_cnt,1);
                EXPECT_EQ(hb_mem_free_buf(src_mem.buf.fd),0);
            }
            else{
                int m_thread_id = g_hbmem_pid -1;
                op_fifo_common(0,g_hbmem_pid,1,&src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_com_buf(&src_mem.buf,&local_mem.buf),0);
                local_mem.base = src_mem.base;
                //import flag set to 1
                local_mem.buf.virt_addr[m_thread_id] = 1;
                op_fifo_common(g_hbmem_pid,0,0,&local_mem);//write 0 -1
                char m_ret = 1;
                while(1){
                    for (int i = 0; i < (P_OR_T_NUM-1); i++){
                        m_ret = local_mem.buf.virt_addr[i] & m_ret ;
                    }
                    if(m_ret == 1)
                        break;
                    else
                        m_ret = 1;
                }
                int m_all_share_cnt = P_OR_T_NUM ;
                EXPECT_EQ(hb_mem_get_share_info(local_mem.buf.fd,&share_client_cnt),0);
                test_info(TAG,"share_client_cnt = %d / %d \n",share_client_cnt,m_all_share_cnt);
                if(m_thread_id == 0){
                    test_info(TAG,"test time out  = 0 for %d \n",m_all_share_cnt -1);
                    if(g_hbmem_get_way == 1){
                        EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t )local_mem.buf.virt_addr,m_all_share_cnt -1,0),HB_MEM_ERR_WAIT_SHARE_FAILURE);
                    }else{
                        EXPECT_EQ(hb_mem_wait_share_status(local_mem.buf.fd,m_all_share_cnt -1,0),HB_MEM_ERR_WAIT_SHARE_FAILURE);
                        test_info(TAG,"test time out  = 0 for %d \n",m_all_share_cnt );
                    }
                    if(g_hbmem_get_way == 1){
                        EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t )local_mem.buf.virt_addr,m_all_share_cnt ,0),0);
                    }else{
                        EXPECT_EQ(hb_mem_wait_share_status(local_mem.buf.fd,m_all_share_cnt,0),0);
                        test_info(TAG,"test time out  = 10 for %d \n",m_all_share_cnt -2);
                    }
                    if(g_hbmem_get_way == 1){
                        EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t )local_mem.buf.virt_addr,m_all_share_cnt -2,10),HB_MEM_ERR_TIMEOUT);
                    }else{
                        EXPECT_EQ(hb_mem_wait_share_status(local_mem.buf.fd,m_all_share_cnt -2,10),HB_MEM_ERR_TIMEOUT);
                    }
                }
                else{
                    test_info(TAG,"m_thread_id id %d wait %d \n", m_thread_id,m_all_share_cnt - m_thread_id); //
                    if(g_hbmem_get_way == 1){
                        EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t )local_mem.buf.virt_addr + m_thread_id -1,m_all_share_cnt - m_thread_id,-1),0);
                    }else{
                        EXPECT_EQ(hb_mem_wait_share_status(local_mem.buf.fd,m_all_share_cnt - m_thread_id,-1),0);
                    }
                    test_info(TAG,"m_thread_id id %d wait %d done \n", m_thread_id,m_all_share_cnt - m_thread_id);
                }
                EXPECT_EQ(hb_mem_get_share_info(local_mem.buf.fd,&share_client_cnt),0);
                test_info(TAG,"pid[%d] : share_client_cnt = %d \n",g_hbmem_pid,share_client_cnt);
                EXPECT_EQ(hb_mem_free_buf(local_mem.buf.fd),0);
                op_fifo_common(0,g_hbmem_pid,1,&src_mem);//read 0 -1 =====end flag
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }
    }
}
