/**
 * @file test_hbmeg_api_fatigue_test.cpp
 * @author kun.xu (kun.xu@horizon.cc)
 * @brief hbmeg_pool_get_info process call
 * @date 2024.7.12
 * @copyright Copyright (c) 2024
 */

#include "gtest/gtest.h"
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>
#include "include/common.h"

namespace hbmem{
    namespace hbmem_alloc_test{
        class ClassHbmemAppLayerReferenceCount: public :: testing::Test{
        protected:
            ClassHbmemAppLayerReferenceCount(){
            }
            ~ClassHbmemAppLayerReferenceCount(){
            }
        };

        static uint64_t g_size = 1024 * 1024 * 10;
        static int32_t g_width = 1920;
        static int32_t g_height = 1080;
        // static uint8_t g_vaddr_date = 22;
        static int64_t g_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
        static int32_t g_format = MEM_PIX_FMT_YUV422P;
        static hb_mem_common_buf_t g_com_buf = {0,};
        static hb_mem_graphic_buf_t g_graph_buf = {0,};
        static int32_t g_thread_flag = 0;
        static hb_mem_share_pool_t g_share_pool;

        //com_buf_inc_fd_dec_vaddr
        TEST_F(ClassHbmemAppLayerReferenceCount,com_buf_inc_fd_dec_vaddr){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_buf.fd),0);
			EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //com_buf_inc_vaddr_dec_fd
        TEST_F(ClassHbmemAppLayerReferenceCount,com_buf_inc_vaddr_dec_fd){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD,&m_com_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
            EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //graph_buf_inc_fd_dec_vaddr
        TEST_F(ClassHbmemAppLayerReferenceCount,graph_buf_inc_fd_dec_vaddr){
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_graph_buf.fd[0]),0);
			EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_graph_buf.virt_addr[1]),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[1]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //graph_buf_inc_vaddr_dec_fd
        TEST_F(ClassHbmemAppLayerReferenceCount,graph_buf_inc_vaddr_dec_fd){
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD,0,0,&m_graph_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_graph_buf.virt_addr[1]),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
            EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //share_pool_buf_inc_fd_dec_vaddr
        TEST_F(ClassHbmemAppLayerReferenceCount,share_pool_buf_inc_fd_dec_vaddr){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_share_pool_t m_share_pool;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
            EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //non_hbmem_buf_inc_dec_free_vaddr
        TEST_F(ClassHbmemAppLayerReferenceCount,non_hbmem_buf_inc_dec_free_vaddr){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //non_hbmem_buf_inc_free_dec_vaddr
        TEST_F(ClassHbmemAppLayerReferenceCount,non_hbmem_buf_inc_free_dec_vaddr){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //non_hbmem_buf_inc_three_free
        TEST_F(ClassHbmemAppLayerReferenceCount,non_hbmem_buf_inc_three_free){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr),HB_MEM_ERR_INVALID_VADDR);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        static void *com_buf_thread_primary_and_secondary(void *arg){
            int32_t m_break = 0;
            while(1){
                if(g_thread_flag == 1){
                    EXPECT_EQ(hb_mem_inc_user_consume_cnt(g_com_buf.fd),0);
                    break;
                }else{
                    sleep(1);
                    m_break++;
                }
                if(m_break > 10){
                    test_err(TAG,"while timeout, please check code");
                    break;
                }
            }
            EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)g_com_buf.virt_addr),0);
            return NULL;
        }

        //com_buf_thread_primary_and_secondary
        TEST_F(ClassHbmemAppLayerReferenceCount,com_buf_thread_primary_and_secondary){
            pthread_t m_pthread_alloc_mem;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            g_thread_flag = 1;
            pthread_create(&m_pthread_alloc_mem, NULL, com_buf_thread_primary_and_secondary, NULL);
            pthread_join(m_pthread_alloc_mem,NULL);
            EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        static void *com_buf_thread_inc_dec_free(void *arg){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_buf.fd),0);
			EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
            return NULL;
        }

        //com_buf_thread_inc_dec_free
        TEST_F(ClassHbmemAppLayerReferenceCount,com_buf_thread_inc_dec_free){
            pthread_t m_pthread_alloc_mem[P_OR_T_NUM];
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_create(&m_pthread_alloc_mem[m_i], NULL, com_buf_thread_inc_dec_free, NULL);
            }
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_join(m_pthread_alloc_mem[m_i],NULL);
            }
        }

        static void *com_buf_thread_inc_free_dec(void *arg){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD,&m_com_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
            EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
            return NULL;
        }

        //com_buf_thread_inc_free_dec
        TEST_F(ClassHbmemAppLayerReferenceCount,com_buf_thread_inc_free_dec){
            pthread_t m_pthread_alloc_mem[P_OR_T_NUM];
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_create(&m_pthread_alloc_mem[m_i], NULL, com_buf_thread_inc_free_dec, NULL);
            }
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_join(m_pthread_alloc_mem[m_i],NULL);
            }
        }

        static void *graph_buf_thread_primary_and_secondary(void *arg){
            int32_t m_break = 0;
            while(1){
                if(g_thread_flag == 1){
                    EXPECT_EQ(hb_mem_inc_user_consume_cnt(g_graph_buf.fd[0]),0);
                    break;
                }else{
                    sleep(1);
                    m_break++;
                }
                if(m_break > 10){
                    test_err(TAG,"while timeout, please check code");
                    break;
                }
            }
			EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)g_graph_buf.virt_addr[1]),0);
            return NULL;
        }

        //graph_buf_thread_primary_and_secondary
        TEST_F(ClassHbmemAppLayerReferenceCount,graph_buf_thread_primary_and_secondary){
            pthread_t m_pthread_alloc_mem;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf),0);
            g_thread_flag = 1;
            pthread_create(&m_pthread_alloc_mem, NULL, graph_buf_thread_primary_and_secondary, NULL);
            pthread_join(m_pthread_alloc_mem,NULL);
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[1]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        static void *graph_buf_thread_inc_dec_free(void *arg){
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_graph_buf.fd[0]),0);
			EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_graph_buf.virt_addr[1]),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[1]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
            return NULL;
        }

        //graph_buf_thread_inc_dec_free
        TEST_F(ClassHbmemAppLayerReferenceCount,graph_buf_thread_inc_dec_free){
            pthread_t m_pthread_alloc_mem[P_OR_T_NUM];
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_create(&m_pthread_alloc_mem[m_i], NULL, graph_buf_thread_inc_dec_free, NULL);
            }
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_join(m_pthread_alloc_mem[m_i],NULL);
            }
        }

        static void *graph_buf_thread_inc_free_dec(void *arg){
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD,0,0,&m_graph_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_graph_buf.virt_addr[1]),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
            EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
            return NULL;
        }

        //graph_buf_thread_inc_free_dec
        TEST_F(ClassHbmemAppLayerReferenceCount,graph_buf_thread_inc_free_dec){
            pthread_t m_pthread_alloc_mem[P_OR_T_NUM];
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_create(&m_pthread_alloc_mem[m_i], NULL, graph_buf_thread_inc_free_dec, NULL);
            }
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_join(m_pthread_alloc_mem[m_i],NULL);
            }
        }

        static void *share_pool_buf_thread_inc_dec_free(void *arg){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_share_pool_t m_share_pool;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
            EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
            return NULL;
        }

        //share_pool_buf_thread_inc_dec_free
        TEST_F(ClassHbmemAppLayerReferenceCount,share_pool_buf_thread_inc_dec_free){
            pthread_t m_pthread_alloc_mem[P_OR_T_NUM];
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_create(&m_pthread_alloc_mem[m_i], NULL, share_pool_buf_thread_inc_dec_free, NULL);
            }
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_join(m_pthread_alloc_mem[m_i],NULL);
            }
        }

        static void *non_hbmem_buf_thread_inc_dec_free(void *arg){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
            return NULL;
        }

        //non_hbmem_buf_thread_inc_dec_free
        TEST_F(ClassHbmemAppLayerReferenceCount,non_hbmem_buf_thread_inc_dec_free){
            pthread_t m_pthread_alloc_mem[P_OR_T_NUM];
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_create(&m_pthread_alloc_mem[m_i], NULL, non_hbmem_buf_thread_inc_dec_free, NULL);
            }
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_join(m_pthread_alloc_mem[m_i],NULL);
            }
        }

        static void *non_hbmem_buf_thread_inc_free_dec(void *arg){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
            return NULL;
        }

        //non_hbmem_buf_thread_inc_free_dec
        TEST_F(ClassHbmemAppLayerReferenceCount,non_hbmem_buf_thread_inc_free_dec){
            pthread_t m_pthread_alloc_mem[P_OR_T_NUM];
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_create(&m_pthread_alloc_mem[m_i], NULL, non_hbmem_buf_thread_inc_free_dec, NULL);
            }
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_join(m_pthread_alloc_mem[m_i],NULL);
            }
        }

        //com_buf_import_inc_dec_free
        TEST_F(ClassHbmemAppLayerReferenceCount,com_buf_import_inc_dec_free){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_src_mem.buf.fd),0);
                random_data_common(&m_com_src_mem);
                for(int i=0;i<P_OR_T_NUM;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i = 1; i < P_OR_T_NUM ; i++){
                    op_fifo_common(0,i,0,&m_com_src_mem);//write 0 -1
                    op_fifo_common(i,0,1,&m_com_local_mem);//read 1 -0
                    m_com_src_mem.base = m_com_local_mem.base;
                    EXPECT_EQ(compare_data_common(&m_com_src_mem),0);
                }
                //end flag
                for(int i = 1; i < P_OR_T_NUM; i++){
                    op_fifo_common(0,i,0,&m_com_src_mem);//write 0 -1
                    op_fifo_common(i,0,0,&m_com_src_mem);//read 0 -1
                }
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
            }
            else{
                op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_local_mem.buf.fd),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                random_data_common(&m_com_local_mem);
                op_fifo_common(g_hbmem_pid,0,0,&m_com_local_mem);//write 0 -1
                op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);//read 0 -1 =====end flag
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_local_mem.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                op_fifo_common(g_hbmem_pid,0,1,&m_com_src_mem);//write 0 -1 =====end flag
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //com_buf_import_inc_free_dec
        TEST_F(ClassHbmemAppLayerReferenceCount,com_buf_import_inc_free_dec){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD,&m_com_src_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr),0);
                random_data_common(&m_com_src_mem);
                for(int i=0;i<P_OR_T_NUM;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i = 1; i < P_OR_T_NUM ; i++){
                    op_fifo_common(0,i,0,&m_com_src_mem);//write 0 -1
                    op_fifo_common(i,0,1,&m_com_local_mem);//read 1 -0
                    m_com_src_mem.base = m_com_local_mem.base;
                    EXPECT_EQ(compare_data_common(&m_com_src_mem),0);
                }
                    //end flag
                for(int i = 1; i < P_OR_T_NUM; i++){
                    op_fifo_common(0,i,0,&m_com_src_mem);//write 0 -1
                    op_fifo_common(i,0,0,&m_com_src_mem);//read 0 -1
                }
                EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
                EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_com_src_mem.buf.fd),0);
            }
            else{
                op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_local_mem.buf.virt_addr),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                random_data_common(&m_com_local_mem);
                op_fifo_common(g_hbmem_pid,0,0,&m_com_local_mem);//write 0 -1
                op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);//read 0 -1 =====end flag
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
                EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_com_local_mem.buf.fd),0);
                op_fifo_common(g_hbmem_pid,0,1,&m_com_src_mem);//write 0 -1 =====end flag
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //graph_buf_import_inc_dec_free
        TEST_F(ClassHbmemAppLayerReferenceCount,graph_buf_import_inc_dec_free){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_graph_src_mem.buf.fd[0]),0);
                random_data_graphic(&m_graph_src_mem);
                for(int i=0;i<P_OR_T_NUM;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i = 1; i < P_OR_T_NUM ; i++){
                    op_fifo_common(0,i,0,&m_graph_src_mem);//write 0 -1
                    op_fifo_common(i,0,1,&m_graph_local_mem);//read 1 -0
                    m_graph_src_mem.base = m_graph_local_mem.base;
                    EXPECT_EQ(compare_data_graphic(&m_graph_src_mem),0);
                }
                //end flag
                for(int i = 1; i < P_OR_T_NUM; i++){
                    op_fifo_common(0,i,0,&m_graph_src_mem);//write 0 -1
                    op_fifo_common(i,0,0,&m_graph_src_mem);//read 0 -1
                }
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_graph_src_mem.buf.virt_addr[1]),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else{
                op_fifo_common(0,g_hbmem_pid,1,(mult_proc_data_t_graphic *)&m_graph_src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_graph_src_mem.buf.fd[0]),0);
                m_graph_local_mem.base = m_graph_src_mem.base;
                EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                random_data_graphic(&m_graph_local_mem);
                op_fifo_common(g_hbmem_pid,0,0,(mult_proc_data_t_graphic *)&m_graph_local_mem);//write 0 -1
                op_fifo_common(0,g_hbmem_pid,1,&m_graph_src_mem);//read 0 -1 =====end flag
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_graph_local_mem.buf.virt_addr[1]),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
                op_fifo_common(g_hbmem_pid,0,1,&m_graph_src_mem);//write 0 -1 =====end flag
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //graph_buf_import_inc_free_dec
        TEST_F(ClassHbmemAppLayerReferenceCount,graph_buf_import_inc_free_dec){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD,0,0,&m_graph_src_mem.buf), 0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_graph_src_mem.buf.virt_addr[0]),0);
                random_data_graphic(&m_graph_src_mem);
                for(int i=0;i<P_OR_T_NUM;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i = 1; i < P_OR_T_NUM ; i++){
                    op_fifo_common(0,i,0,&m_graph_src_mem);//write 0 -1
                    op_fifo_common(i,0,1,&m_graph_local_mem);//read 1 -0
                    m_graph_src_mem.base = m_graph_local_mem.base;
                    EXPECT_EQ(compare_data_graphic(&m_graph_src_mem),0);
                }
                //end flag
                for(int i = 1; i < P_OR_T_NUM; i++){
                    op_fifo_common(0,i,0,&m_graph_src_mem);//write 0 -1
                    op_fifo_common(i,0,0,&m_graph_src_mem);//read 0 -1
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
                EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_graph_src_mem.buf.fd[1]),0);
            }
            else{
                op_fifo_common(0,g_hbmem_pid,1,(mult_proc_data_t_graphic *)&m_graph_src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_graph_local_mem.buf.virt_addr[0]),0);
                m_graph_local_mem.base = m_graph_src_mem.base;
                EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                random_data_graphic(&m_graph_local_mem);
                op_fifo_common(g_hbmem_pid,0,0,(mult_proc_data_t_graphic *)&m_graph_local_mem);//write 0 -1
                op_fifo_common(0,g_hbmem_pid,1,&m_graph_src_mem);//read 0 -1 =====end flag
                EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
                EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_graph_local_mem.buf.fd[1]),0);
                op_fifo_common(g_hbmem_pid,0,1,&m_graph_src_mem);//write 0 -1 =====end flag
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //share_pool_buf_import_inc_dec_free
        TEST_F(ClassHbmemAppLayerReferenceCount,share_pool_buf_import_inc_dec_free){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_src_mem.buf.fd),0);
                random_data_common(&m_com_src_mem);
                for(int i=0;i<P_OR_T_NUM;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                for(int i = 1; i < P_OR_T_NUM ; i++){
                    op_fifo_common(0,i,0,&m_com_src_mem);//write 0 -1
                    op_fifo_common(i,0,1,&m_com_local_mem);//read 1 -0
                    m_com_src_mem.base = m_com_local_mem.base;
                    EXPECT_EQ(compare_data_common(&m_com_src_mem),0);
                }
                for(int i = 1; i < P_OR_T_NUM; i++){
                    op_fifo_common(0,i,0,&m_com_src_mem);//write 0 -1
                    op_fifo_common(i,0,0,&m_com_src_mem);//read 0 -1
                }
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else{
                op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_local_mem.buf.fd),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                random_data_common(&m_com_local_mem);
                op_fifo_common(g_hbmem_pid,0,0,&m_com_local_mem);//write 0 -1
                op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);//read 0 -1 =====end flag
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_local_mem.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                op_fifo_common(g_hbmem_pid,0,1,&m_com_src_mem);//write 0 -1 =====end flag
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //com_buf_import_main_abnormal_exit
        TEST_F(ClassHbmemAppLayerReferenceCount,com_buf_import_main_abnormal_exit){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_src_mem.buf.fd),0);
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_com_src_mem);//write 0 -1
                while (1){
                    usleep(10);
                }
            }
            else{
                op_fifo_common(0,1,1,&m_com_src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_local_mem.buf.fd),0);
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_local_mem.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //com_buf_import_child_abnormal_exit
        TEST_F(ClassHbmemAppLayerReferenceCount,com_buf_import_child_abnormal_exit){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_src_mem.buf.fd),0);
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_com_src_mem);//write 0 -1
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
            }
            else{
                op_fifo_common(0,1,1,&m_com_src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                while (1){
                    usleep(10);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //com_buf_abnormal_three_free
        TEST_F(ClassHbmemAppLayerReferenceCount,com_buf_abnormal_three_free){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),HB_MEM_ERR_INVALID_FD);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //graph_buf_import_main_abnormal_exit
        TEST_F(ClassHbmemAppLayerReferenceCount,graph_buf_import_main_abnormal_exit){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_graph_src_mem.buf.fd[0]),0);
                random_data_graphic(&m_graph_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_graph_src_mem);//write 0 -1
                while (1){
                    usleep(10);
                }
            }
            else{
                op_fifo_common(0,1,1,(mult_proc_data_t_graphic *)&m_graph_src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                m_graph_local_mem.base = m_graph_src_mem.base;
                EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_graph_src_mem.buf.fd[0]),0);
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_graph_local_mem.buf.virt_addr[1]),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //graph_buf_import_child_abnormal_exit
        TEST_F(ClassHbmemAppLayerReferenceCount,graph_buf_import_child_abnormal_exit){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_graph_src_mem.buf.fd[0]),0);
                random_data_graphic(&m_graph_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_graph_src_mem);//write 0 -1
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_graph_src_mem.buf.virt_addr[1]),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else{
                op_fifo_common(0,1,1,(mult_proc_data_t_graphic *)&m_graph_src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                m_graph_local_mem.base = m_graph_src_mem.base;
                EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                while (1){
                    usleep(10);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //graph_buf_abnormal_three_free
        TEST_F(ClassHbmemAppLayerReferenceCount,graph_buf_abnormal_three_free){
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[1]),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[0]),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[1]),HB_MEM_ERR_INVALID_VADDR);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //share_pool_buf_import_main_abnormal_exit
        TEST_F(ClassHbmemAppLayerReferenceCount,share_pool_buf_import_main_abnormal_exit){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_src_mem.buf.fd),0);
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_com_src_mem);//write 0 -1
                while (1){
                    usleep(10);
                }
            }
            else{
                op_fifo_common(0,1,1,&m_com_src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_local_mem.buf.fd),0);
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_local_mem.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //share_pool_buf_import_child_abnormal_exit
        TEST_F(ClassHbmemAppLayerReferenceCount,share_pool_buf_import_child_abnormal_exit){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_src_mem.buf.fd),0);
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_com_src_mem);//write 0 -1
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else{
                op_fifo_common(0,1,1,&m_com_src_mem);//read 0 -1
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                while (1){
                    usleep(10);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //share_pool_buf_abnormal_free
        TEST_F(ClassHbmemAppLayerReferenceCount,share_pool_buf_abnormal_free){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
            EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf),0);
            EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),HB_MEM_ERR_INVALID_VADDR);
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

    }
}
