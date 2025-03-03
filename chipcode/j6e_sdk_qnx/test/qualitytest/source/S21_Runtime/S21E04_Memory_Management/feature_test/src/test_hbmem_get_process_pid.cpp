/**
 * @file test_hbmem_get_process_pid.cpp
 * @author kun.xu (kun.xu@horizon.cc)
 * @brief hbmem get process pid verify
 * @date 2023-11-03
 * @copyright Copyright (c) 2023
 */

#include "gtest/gtest.h"
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/syscall.h>
#include "include/common.h"
#include <stdio.h>
#include <string>
#include <time.h>

namespace hbmem{
        namespace hbmem_get_process_pid_test{
            class HbMemGetProcessPidTest: public :: testing::Test{
            protected:
                HbMemGetProcessPidTest(){
                }
                ~HbMemGetProcessPidTest(){
                }
            };

        static uint64_t g_size = 1024 * 1024 * 10;
        static int32_t g_width = 1920;
        static int32_t g_height = 1080;
        static int64_t g_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
        static int32_t g_format = MEM_PIX_FMT_YUV420P;
        static hb_mem_share_pool_t g_share_pool;
        static hb_mem_common_buf_t g_com_buf;
        static hb_mem_common_buf_t g_come_out_buf[P_OR_T_NUM];
        static hb_mem_graphic_buf_t g_graph_buf;
        static hb_mem_graphic_buf_t g_graph_out_buf[P_OR_T_NUM];
        static int32_t g_pid_g0[TEST_LEN]={0};
        static int32_t g_num_g0 = 16;
        static int32_t g_ret_num_g0 = 0;
        static int32_t g_pid_g1[TEST_LEN]={0};
        static int32_t g_num_g1 = 16;
        static int32_t g_ret_num_g1 = 0;

        //carvout com_buf and cma_reserved share_pool_buf
        TEST_F(HbMemGetProcessPidTest,hb_mem_one_process_get_com_buf){
            memset(g_pid_g0,-1,sizeof(g_pid_g0));
            memset(g_pid_g1,-1,sizeof(g_pid_g1));
            int64_t m_flags_com = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
            int64_t m_flags_share_pool = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags_com,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, m_flags_share_pool, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_come_out_buf[0]),0);
            EXPECT_EQ(hb_mem_get_buffer_process_info((uint64_t)g_com_buf.virt_addr, &g_pid_g0[0], g_num_g0, &g_ret_num_g0),0);
            EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(g_come_out_buf[0].share_id, &g_pid_g1[0], g_num_g1, &g_ret_num_g1),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVED),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
            }
            EXPECT_EQ(g_pid_g0[0],g_pid_g1[0]);
            EXPECT_EQ(g_pid_g0[1],-1);
            EXPECT_EQ(g_pid_g1[1],-1);
            EXPECT_EQ(g_ret_num_g0,1);
            EXPECT_EQ(g_ret_num_g1,1);
            EXPECT_EQ(hb_mem_free_buf(g_come_out_buf[0].fd),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //ion_cma graph_buf
        TEST_F(HbMemGetProcessPidTest,hb_mem_one_process_get_graph_buf){
            memset(g_pid_g0,-1,sizeof(g_pid_g0));
            memset(g_pid_g1,-1,sizeof(g_pid_g1));
            int64_t m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,m_flags,0,0,&g_graph_buf), 0);
            EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[0]),0);
            EXPECT_EQ(hb_mem_get_buffer_process_info((uint64_t)g_graph_buf.virt_addr[1], &g_pid_g0[0], g_num_g0, &g_ret_num_g0),0);
            EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(g_graph_out_buf[0].share_id[0], &g_pid_g1[0], g_num_g1, &g_ret_num_g1),0);
            EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_DMA),0);
            EXPECT_EQ(g_pid_g0[0],g_pid_g1[0]);
            EXPECT_EQ(g_pid_g0[1],-1);
            EXPECT_EQ(g_pid_g1[1],-1);
            EXPECT_EQ(g_ret_num_g0,1);
            EXPECT_EQ(g_ret_num_g1,1);
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //thread: get thread com_buf/share_pool_buf pid
        static void *thread_get_pid_com_buf(void *arg){
            EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_come_out_buf[0]),0);
            EXPECT_EQ(hb_mem_get_buffer_process_info((uint64_t)g_com_buf.virt_addr, &g_pid_g0[0], g_num_g0, &g_ret_num_g0),0);
            EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(g_come_out_buf[0].share_id, &g_pid_g1[0], g_num_g1, &g_ret_num_g1),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_DMA),0);
            }
            EXPECT_EQ(g_pid_g0[0],g_pid_g1[0]);
            EXPECT_EQ(g_pid_g0[1],-1);
            EXPECT_EQ(g_pid_g1[1],-1);
            EXPECT_EQ(g_ret_num_g0,1);
            EXPECT_EQ(g_ret_num_g1,1);
            EXPECT_EQ(hb_mem_free_buf(g_come_out_buf[0].fd),0);
            return NULL;
        }

        //get com_buf/share_pool_buf pid in pthread
        TEST_F(HbMemGetProcessPidTest,hb_mem_thread_get_com_buf){
            memset(g_pid_g0,-1,sizeof(g_pid_g0));
            memset(g_pid_g1,-1,sizeof(g_pid_g1));
            int64_t m_flags_com = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
            int64_t m_flags_share_pool = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags_com,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, m_flags_share_pool, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, thread_get_pid_com_buf, NULL);
            pthread_join(m_pth,NULL);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            hb_mem_module_close();
        }

        //thread: get thread graph_buf pid
        static void *thread_get_pid_graph_buf(void *arg){
            EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[0]),0);
            EXPECT_EQ(hb_mem_get_buffer_process_info((uint64_t)g_graph_buf.virt_addr[1], &g_pid_g0[0], g_num_g0, &g_ret_num_g0),0);
            EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(g_graph_out_buf[0].share_id[0], &g_pid_g1[0], g_num_g1, &g_ret_num_g1),0);
            EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVED),0);
            EXPECT_EQ(g_pid_g0[0],g_pid_g1[0]);
            EXPECT_EQ(g_pid_g0[1],-1);
            EXPECT_EQ(g_pid_g1[1],-1);
            EXPECT_EQ(g_ret_num_g0,1);
            EXPECT_EQ(g_ret_num_g1,1);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[0].fd[0]),0);
            return NULL;
        }

        TEST_F(HbMemGetProcessPidTest,hb_mem_thread_get_graph_buf){
            memset(g_pid_g0,-1,sizeof(g_pid_g0));
            memset(g_pid_g1,-1,sizeof(g_pid_g1));
            int64_t m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,m_flags,0,0,&g_graph_buf), 0);
            pthread_t pth;
            pthread_create(&pth, NULL, thread_get_pid_graph_buf, NULL);
            pthread_join(pth,NULL);
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //multi process get pid com_buf
        TEST_F(HbMemGetProcessPidTest,hb_mem_multi_process_get_pid_com_buf){
            memset(g_pid_g0,-1,sizeof(g_pid_g0));
            memset(g_pid_g1,-1,sizeof(g_pid_g1));
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    int64_t m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    int64_t m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, m_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                random_data_common(&m_com_src_mem);
                for(int i=0;i<g_hbmem_num;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i = 1; i < g_hbmem_num ; i++){
                    op_fifo_common(0,i,0,&m_com_src_mem);
                    op_fifo_common(i,0,1,&m_com_local_mem);
                    m_com_src_mem.base = m_com_local_mem.base;
                    EXPECT_EQ(compare_data_common(&m_com_src_mem),0);
                }
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )m_com_src_mem.buf.virt_addr),0);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
            }
            else{
                op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_src_mem.buf.share_id, g_pid_g0, g_num_g0, &g_ret_num_g0),0);
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_local_mem.buf.share_id, g_pid_g1, g_num_g1, &g_ret_num_g1),0);
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_DMA),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVED),0);
                }
                for (int32_t i = 0; i < g_ret_num_g0 + 1; i++){
                    if (i == g_ret_num_g0){
                        EXPECT_EQ(g_pid_g0[g_ret_num_g0],-1);
                        EXPECT_EQ(g_pid_g1[g_ret_num_g0],-1);
                    }
                    else{
                        EXPECT_EQ(g_ret_num_g0,g_hbmem_pid + 1);
                        EXPECT_EQ(g_ret_num_g1,g_hbmem_pid + 1);
                    }
                }
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                random_data_common(&m_com_local_mem);
                op_fifo_common(g_hbmem_pid,0,0,&m_com_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //multi process get pid graph_buf
        TEST_F(HbMemGetProcessPidTest,hb_mem_multi_process_get_pid_graph_buf){
            memset(g_pid_g0,-1,sizeof(g_pid_g0));
            memset(g_pid_g1,-1,sizeof(g_pid_g1));
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                int64_t m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,m_flags,0,0,&m_graph_src_mem.buf), 0);
                random_data_graphic(&m_graph_src_mem);
                for(int i=0;i<g_hbmem_num;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i = 1; i < g_hbmem_num ; i++){
                    op_fifo_common(0,i,0,&m_graph_src_mem);
                    op_fifo_common(i,0,1,&m_graph_src_mem);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else{
                op_fifo_common(0,g_hbmem_pid,1,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_graph_src_mem.buf.share_id[0], g_pid_g0, g_num_g0, &g_ret_num_g0),0);
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_graph_local_mem.buf.share_id[0], g_pid_g1, g_num_g1, &g_ret_num_g1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
                for (int32_t i = 0; i < g_ret_num_g0 + 1; i++){
                    if (i == g_ret_num_g0){
                        EXPECT_EQ(g_pid_g0[g_ret_num_g0],-1);
                        EXPECT_EQ(g_pid_g1[g_ret_num_g0],-1);
                    }
                    else{
                        EXPECT_EQ(g_ret_num_g0,g_hbmem_pid + 1);
                        EXPECT_EQ(g_ret_num_g1,g_hbmem_pid + 1);
                    }
                }
                m_graph_local_mem.base = m_graph_src_mem.base;
                EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                random_data_graphic(&m_graph_local_mem);
                op_fifo_common(g_hbmem_pid,0,0,&m_graph_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //multi process get pid com_buf trends
        TEST_F(HbMemGetProcessPidTest,hb_mem_multi_process_get_pid_com_buf_trends){
            memset(g_pid_g0,-1,sizeof(g_pid_g0));
            memset(g_pid_g1,-1,sizeof(g_pid_g1));
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    int64_t m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    int64_t m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, m_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                random_data_common(&m_com_src_mem);
                for(int i=0;i<g_hbmem_num;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i = 1; i < g_hbmem_num ; i++){
                    op_fifo_common(0,i,0,&m_com_src_mem);
                    op_fifo_common(i,0,1,&m_com_local_mem);
                }
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_src_mem.buf.share_id, g_pid_g0, g_num_g0, &g_ret_num_g0),0);
                EXPECT_EQ(g_ret_num_g0,1);
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )m_com_src_mem.buf.virt_addr),0);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
            }
            else{
                op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_src_mem.buf.share_id, g_pid_g0, g_num_g0, &g_ret_num_g0),0);
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_local_mem.buf.share_id, g_pid_g1, g_num_g1, &g_ret_num_g1),0);
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_DMA),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVED),0);
                }
                for (int32_t i = 0; i < g_ret_num_g0 + 1; i++){
                    if (i == g_ret_num_g0){
                        EXPECT_EQ(g_pid_g0[g_ret_num_g0],-1);
                        EXPECT_EQ(g_pid_g1[g_ret_num_g0],-1);
                    }
                    else{
                        EXPECT_EQ(g_ret_num_g0,g_hbmem_pid + 1);
                        EXPECT_EQ(g_ret_num_g1,g_hbmem_pid + 1);
                    }
                }
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                random_data_common(&m_com_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                op_fifo_common(g_hbmem_pid,0,0,&m_com_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //multi process get pid graph_buf
        TEST_F(HbMemGetProcessPidTest,hb_mem_multi_process_get_pid_graph_buf_trends){
            memset(g_pid_g0,-1,sizeof(g_pid_g0));
            memset(g_pid_g1,-1,sizeof(g_pid_g1));
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                int64_t m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,m_flags,0,0,&m_graph_src_mem.buf), 0);
                random_data_graphic(&m_graph_src_mem);
                for(int i=0;i<g_hbmem_num;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i = 1; i < g_hbmem_num ; i++){
                    op_fifo_common(0,i,0,&m_graph_src_mem);
                    op_fifo_common(i,0,1,&m_graph_src_mem);
                }
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_graph_src_mem.buf.share_id[0], g_pid_g0, g_num_g0, &g_ret_num_g0),0);
                test_info(TAG,"info: many_process,g_pid_g0[%d] = %d;g_num_g0 = %d;g_ret_num_g0 = %d",g_hbmem_pid,g_pid_g0[0],g_num_g0,g_ret_num_g0);
                EXPECT_EQ(g_ret_num_g0,1);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else{
                op_fifo_common(0,g_hbmem_pid,1,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_graph_src_mem.buf.share_id[0], g_pid_g0, g_num_g0, &g_ret_num_g0),0);
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_graph_local_mem.buf.share_id[0], g_pid_g1, g_num_g1, &g_ret_num_g1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
                for (int32_t i = 0; i < g_ret_num_g0 + 1; i++){
                    if (i == g_ret_num_g0){
                        EXPECT_EQ(g_pid_g0[g_ret_num_g0],-1);
                        EXPECT_EQ(g_pid_g1[g_ret_num_g0],-1);
                    }
                    else{
                        EXPECT_EQ(g_ret_num_g0,g_hbmem_pid + 1);
                        EXPECT_EQ(g_ret_num_g1,g_hbmem_pid + 1);
                    }
                }
                m_graph_local_mem.base = m_graph_src_mem.base;
                EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                random_data_graphic(&m_graph_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
                op_fifo_common(g_hbmem_pid,0,0,&m_graph_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //many_process_com_buf
        TEST_F(HbMemGetProcessPidTest,main_process_abnormal_exit){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_com_src_mem);
                while (1){
                    usleep(10);
                }
            }
            else{
                op_fifo_common(0,1,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                int32_t m_wr = 0;
                FILE *m_fp;
                char m_fp_buf[256];
                while(1){
                    m_fp = fopen("kill_subprocess.log","r");
                    if (m_fp != NULL)
                        break;
                }
                fgets(m_fp_buf,sizeof(m_fp_buf),m_fp);
                sscanf(m_fp_buf,"%d",&m_wr);
                fclose(m_fp);
                if (m_wr == 1){
                    EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_local_mem.buf.share_id, g_pid_g0, g_num_g0, &g_ret_num_g0),0);
                    EXPECT_EQ(g_ret_num_g0,1);
                    EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //many_process_com_buf
        TEST_F(HbMemGetProcessPidTest,child_process_abnormal_exit){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_com_src_mem);
                int32_t m_wr = 0;
                FILE *m_fp;
                char m_fp_buf[256];
                while(1){
                    m_fp = fopen("kill_subprocess.log","r");
                    if (m_fp != NULL)
                        break;
                }
                fgets(m_fp_buf,sizeof(m_fp_buf),m_fp);
                sscanf(m_fp_buf,"%d",&m_wr);
                fclose(m_fp);
                if (m_wr == 1){
                    EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_src_mem.buf.share_id, g_pid_g0, g_num_g0, &g_ret_num_g0),0);
                    EXPECT_EQ(g_ret_num_g0,1);
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
            }
            else{
                op_fifo_common(0,1,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                while (1){
                    usleep(10);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //16 process get pid com_buf trends
        TEST_F(HbMemGetProcessPidTest,hb_mem_16_process_get_pid_com_buf){
            memset(g_pid_g0,-1,sizeof(g_pid_g0));
            memset(g_pid_g1,-1,sizeof(g_pid_g1));
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                int64_t m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags,&m_com_src_mem.buf),0);
                random_data_common(&m_com_src_mem);
                for(int i=0;i<g_hbmem_num;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i = 1; i < g_hbmem_num ; i++){
                    op_fifo_common(0,i,0,&m_com_src_mem);
                    op_fifo_common(i,0,1,&m_com_local_mem);
                    if(i == 15){
                        EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_src_mem.buf.share_id, g_pid_g0, g_num_g0, &g_ret_num_g0),0);
                    }
                }
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_src_mem.buf.share_id, g_pid_g1, g_num_g1, &g_ret_num_g1),0);
                EXPECT_EQ(g_ret_num_g0,16);
                EXPECT_EQ(g_ret_num_g1,16);
                for(int i = 1; i < g_hbmem_num ; i++){
                    op_fifo_common(0,i,0,&m_com_src_mem);
                }
                EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
            }
            else{
                op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_src_mem.buf.share_id, g_pid_g0, g_num_g0, &g_ret_num_g0),0);
                EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_local_mem.buf.share_id, g_pid_g1, g_num_g1, &g_ret_num_g1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_DMA),0);
                for (int32_t i = 0; i < g_ret_num_g0 + 1; i++){
                    if (i == g_ret_num_g0){
                        EXPECT_EQ(g_pid_g0[g_ret_num_g0],-1);
                        EXPECT_EQ(g_pid_g1[g_ret_num_g0],-1);
                    }
                    else{
                        if (g_hbmem_pid < 16){
                            EXPECT_EQ(g_ret_num_g0,g_hbmem_pid + 1);
                            EXPECT_EQ(g_ret_num_g1,g_hbmem_pid + 1);
                        }
                        else{
                            EXPECT_EQ(g_ret_num_g0,g_hbmem_pid);
                            EXPECT_EQ(g_ret_num_g1,g_hbmem_pid);
                            m_com_local_mem.buf.virt_addr[0] = getpid();
                        }
                    }
                }
                op_fifo_common(g_hbmem_pid,0,0,&m_com_local_mem);
                op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //no import get com_buf
        TEST_F(HbMemGetProcessPidTest,hb_mem_one_process_get_com_buf_no_import){
            memset(g_pid_g0,-1,sizeof(g_pid_g0));
            memset(g_pid_g1,-1,sizeof(g_pid_g1));
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            EXPECT_EQ(hb_mem_get_buffer_process_info((uint64_t)g_com_buf.virt_addr, &g_pid_g0[0], g_num_g0, &g_ret_num_g0),0);
            EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(g_com_buf.share_id, &g_pid_g1[0], g_num_g1, &g_ret_num_g1),0);
            EXPECT_EQ(g_pid_g0[0],g_pid_g1[0]);
            EXPECT_EQ(g_pid_g0[1],-1);
            EXPECT_EQ(g_pid_g1[1],-1);
            EXPECT_EQ(g_ret_num_g0,1);
            EXPECT_EQ(g_ret_num_g1,1);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //ion_cma graph_buf
        TEST_F(HbMemGetProcessPidTest,hb_mem_one_process_get_graph_buf_no_import){
            memset(g_pid_g0,-1,sizeof(g_pid_g0));
            memset(g_pid_g1,-1,sizeof(g_pid_g1));
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
            EXPECT_EQ(hb_mem_get_buffer_process_info((uint64_t)g_graph_buf.virt_addr[1], &g_pid_g0[0], g_num_g0, &g_ret_num_g0),0);
            EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(g_graph_buf.share_id[0], &g_pid_g1[0], g_num_g1, &g_ret_num_g1),0);
            EXPECT_EQ(g_ret_num_g0,1);
            EXPECT_EQ(g_ret_num_g1,1);
            EXPECT_EQ(g_pid_g0[0],g_pid_g1[0]);
            EXPECT_EQ(g_pid_g0[1],-1);
            EXPECT_EQ(g_pid_g1[1],-1);
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }
    }
}

