/**
 * @file test_hbmem_performance_optimization_interface_abnormal.cpp
 * @author kun.xu (kun.xu@horizon.cc)
 * @brief hbmem performance optimization interface abnormal verify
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
    namespace test_hbmem_performance_optimization_interface_abnormal{
        class HbMemSharePerformanceOs: public :: testing::Test{
        protected:
            HbMemSharePerformanceOs(){
            }
            ~HbMemSharePerformanceOs(){
            }
        };

        static uint64_t g_size = 1024 * 1024 * 10;
        static int32_t g_width = 1920;
        static int32_t g_height = 1080;
        static int64_t g_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
        static int32_t g_format = MEM_PIX_FMT_YUV422P;
        static int32_t g_group_width[HB_MEM_MAXIMUM_GRAPH_BUF] = {1920,1920,1920,1920,1920,1920,1920,1920};
		static int32_t g_group_height[HB_MEM_MAXIMUM_GRAPH_BUF] = {1080,1080,1080,1080,1080,1080,1080,1080};
		static int32_t g_group_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {g_format,g_format,g_format,g_format,g_format,g_format,g_format,g_format};
		static int64_t g_group_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {g_flags,g_flags,g_flags,g_flags,g_flags,g_flags,g_flags,g_flags};
		static int32_t g_group_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
		static int32_t g_group_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
        static uint32_t g_bitmap = 255;

        static hb_mem_share_pool_t g_share_pool;
        static hb_mem_common_buf_t g_com_buf;
        static hb_mem_common_buf_t g_com_out_buf[P_OR_T_NUM];
        static hb_mem_graphic_buf_t g_graph_buf;
        static hb_mem_graphic_buf_t g_graph_out_buf[P_OR_T_NUM];
        static hb_mem_graphic_buf_group_t g_graph_group;
        static hb_mem_graphic_buf_group_t g_graph_out_group[P_OR_T_NUM];
        static int g_thread_flag_0 = 0;
        static int g_thread_flag_1 = 0;
        static int32_t g_share_consume_cnt;

        static void *performance_optimize_thread_1(void *arg){
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
                EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[0]),0);
                compare_import_common_buf(&g_com_buf,&g_com_out_buf[0]);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt(g_com_buf.fd), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 0);
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
                EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[0].fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
                EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[0]),0);
                compare_import_common_buf(&g_com_buf,&g_com_out_buf[0]);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt(g_com_buf.fd), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[0].fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
                EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[0]),0);
                compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[0],g_graph_buf.plane_cnt);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
                EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[0], &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_buf.fd[0]), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[0], &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 0);
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[1]),0);
                EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[0].fd[2]),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&g_graph_group,g_bitmap),0);
                EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_group,&g_graph_out_group[0]),0);
                compare_import_graphic_buf_group(&g_graph_group,&g_graph_out_group[0]);
                EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&g_graph_group),0);
                EXPECT_EQ(hb_mem_get_consume_info(g_graph_group.graph_group[0].fd[0], &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
				EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_group.graph_group[0].fd[0]),0);
                EXPECT_EQ(hb_mem_get_consume_info(g_graph_group.graph_group[0].fd[0], &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 0);
				EXPECT_EQ(hb_mem_free_buf(g_graph_group.graph_group[0].fd[1]),0);
				EXPECT_EQ(hb_mem_free_buf(g_graph_out_group[0].graph_group[0].fd[2]),0);
            }
            return NULL;
        }

        //起一个线程，在子线程中alloc,import然后进行inc/dec操作
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_single_process_1){
            EXPECT_EQ(hb_mem_module_open(),0);
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, performance_optimize_thread_1, NULL);
            pthread_join(m_pth,NULL);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        static void *performance_optimize_thread_2(void *arg){
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[m_i]),0);
                    compare_import_common_buf(&g_com_buf,&g_com_out_buf[m_i]);
                    EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
                    EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
                    EXPECT_EQ(g_share_consume_cnt, m_i + 1);
                }
                for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_dec_consume_cnt(g_com_buf.fd), 0);
                    EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[m_i].fd),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[m_i]),0);
                    compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[m_i],g_graph_buf.plane_cnt);
                    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
                    for (int m_j = 0; m_j < g_graph_buf.plane_cnt; m_j++){
                        EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[m_j], &g_share_consume_cnt), 0);
                        EXPECT_EQ(g_share_consume_cnt, m_i + 1);
                    }
                }
                for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_buf.fd[2]), 0);
                    EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[m_i].fd[1]),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_group,&g_graph_out_group[m_i]),0);
                    compare_import_graphic_buf_group(&g_graph_group,&g_graph_out_group[m_i]);
                    EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&g_graph_group),0);
                    for (int m_j = 0; m_j < HB_MEM_MAXIMUM_GRAPH_BUF; m_j++) {
                        if (g_graph_group.bit_map & (1U << m_j)) {
                            for (int32_t m_z = 0; m_z < g_graph_group.graph_group[m_j].plane_cnt; m_z++){
                                EXPECT_EQ(hb_mem_get_consume_info(g_graph_group.graph_group[m_j].fd[m_z], &g_share_consume_cnt), 0);
                                EXPECT_EQ(g_share_consume_cnt, m_i + 1);
                            }
                        }
                    }
                }
                for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_group.graph_group[0].fd[0]),0);
                    EXPECT_EQ(hb_mem_free_buf(g_graph_out_group[m_i].graph_group[0].fd[1]),0);
                }
            }
            return NULL;
        }

        //主线程alloc，在子线程中进行多次import和inc，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_single_process_2){
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&g_graph_group,g_bitmap),0);
            }
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, performance_optimize_thread_2, NULL);
            pthread_join(m_pth,NULL);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
				EXPECT_EQ(hb_mem_free_buf(g_graph_group.graph_group[0].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        static void *performance_optimize_thread_3(void *arg){
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), HB_MEM_ERR_INVALID_FD);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),HB_MEM_ERR_INVALID_FD);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&g_graph_group),HB_MEM_ERR_INVALID_FD);
            }
            return NULL;
        }

        //主线程alloc，free，然后在线程中直接inc
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_single_process_3){
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[1]),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&g_graph_group,g_bitmap),0);
				EXPECT_EQ(hb_mem_free_buf(g_graph_group.graph_group[0].fd[0]),0);
            }
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, performance_optimize_thread_3, NULL);
            pthread_join(m_pth,NULL);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        static void *performance_optimize_thread_4(void *arg){
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                EXPECT_EQ(hb_mem_dec_consume_cnt(g_com_buf.fd), HB_MEM_ERR_INVALID_FD);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_buf.fd[0]),HB_MEM_ERR_INVALID_FD);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_group.graph_group[0].fd[0]),HB_MEM_ERR_INVALID_FD);
            }
            return NULL;
        }

        //主线程alloc，free，然后在线程中直接dec
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_single_process_4){
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&g_graph_group,g_bitmap),0);
				EXPECT_EQ(hb_mem_free_buf(g_graph_group.graph_group[0].fd[0]),0);
            }
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, performance_optimize_thread_4, NULL);
            pthread_join(m_pth,NULL);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //alloc后，直接调用dec接口，返回失败，然后调用inc成功，dec也成功
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_single_process_5){
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_com_buf.fd), HB_MEM_ERR_INVALID_PARAMS);
            EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
            EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
            EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 2);
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_com_buf.fd), 0);
            EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)g_com_buf.virt_addr + 1024),0);
            EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc后，直接调用dec接口，返回失败，然后调用inc成功，dec也成功
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_single_process_5){
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_buf.fd[0]), HB_MEM_ERR_INVALID_PARAMS);
            EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
            EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
            EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[0], &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 2);
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_buf.fd[0]), 0);
            EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)g_graph_buf.virt_addr[1]),0);
            EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[0], &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc后，直接调用dec接口，返回失败，然后调用inc成功，dec也成功
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_single_process_5){
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&g_graph_group,g_bitmap),0);
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_group.graph_group[0].fd[0]), HB_MEM_ERR_INVALID_FD);
            EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&g_graph_group),0);
            EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&g_graph_group),0);
            EXPECT_EQ(hb_mem_get_consume_info(g_graph_group.graph_group[0].fd[0], &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 2);
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)g_graph_group.graph_group[1].virt_addr[2]),0);
            EXPECT_EQ(hb_mem_get_consume_info(g_graph_group.graph_group[0].fd[0], &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc buf后，直接调用inc接口，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_single_process_6){
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
            EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 1);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc buf后，直接调用inc接口，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_single_process_6){
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
            EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
            EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[2], &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 1);
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc buf后，直接调用inc接口，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_single_process_6){
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&g_graph_group,g_bitmap),0);
            EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&g_graph_group),0);
            EXPECT_EQ(hb_mem_get_consume_info(g_graph_group.graph_group[0].fd[1], &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 1);
            EXPECT_EQ(hb_mem_free_buf(g_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc后，import buf，然后连续调用inc接口，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_single_process_7){
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[0]),0);
            compare_import_common_buf(&g_com_buf,&g_com_out_buf[0]);
            EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
            EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
            EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
            EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 3);
            EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[0].fd),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc后，import buf，然后连续调用inc接口，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_single_process_7){
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
            EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[0]),0);
            compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[0],g_graph_buf.plane_cnt);
            EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
            EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
            EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
            EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[1], &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 3);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[0].fd[0]),0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc后，import buf，然后连续调用inc接口，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_single_process_7){
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&g_graph_group,g_bitmap),0);
            EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_group,&g_graph_out_group[0]),0);
            compare_import_graphic_buf_group(&g_graph_group,&g_graph_out_group[0]);
            EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&g_graph_group),0);
            EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&g_graph_group),0);
            EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&g_graph_group),0);
            EXPECT_EQ(hb_mem_get_consume_info(g_graph_group.graph_group[0].fd[0], &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 3);
            EXPECT_EQ(hb_mem_free_buf(g_graph_group.graph_group[0].fd[1]),0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_group[0].graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc后，import buf，调用一次inc，然后连续调用dec接口
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_single_process_8){
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[0]),0);
            compare_import_common_buf(&g_com_buf,&g_com_out_buf[0]);
            EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_com_buf.fd), 0);
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_com_buf.fd), HB_MEM_ERR_INVALID_PARAMS);
            EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)g_com_buf.virt_addr), HB_MEM_ERR_INVALID_PARAMS);
            EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[0].fd),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc后，import buf，调用一次inc，然后连续调用dec接口
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_single_process_8){
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
            EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[0]),0);
            compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[0],g_graph_buf.plane_cnt);
            EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_buf.fd[1]), 0);
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_buf.fd[0]), HB_MEM_ERR_INVALID_PARAMS);
            EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)g_graph_buf.virt_addr[0]+512), HB_MEM_ERR_INVALID_PARAMS);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[0].fd[0]),0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc后，import buf，调用一次inc，然后连续调用dec接口
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_single_process_8){
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&g_graph_group,g_bitmap),0);
            EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_group,&g_graph_out_group[0]),0);
            compare_import_graphic_buf_group(&g_graph_group,&g_graph_out_group[0]);
            EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&g_graph_group),0);
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_group.graph_group[0].fd[0]), 0);
            EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_group.graph_group[0].fd[1]), HB_MEM_ERR_INVALID_FD);
            EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)g_graph_group.graph_group[0].virt_addr[1]), HB_MEM_ERR_INVALID_VADDR);
            EXPECT_EQ(hb_mem_free_buf(g_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_group[0].graph_group[0].fd[1]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc后，import buf多次，只调用一次inc接口，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_single_process_9){
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            for(int m_i=0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[m_i]),0);
                compare_import_common_buf(&g_com_buf,&g_com_out_buf[m_i]);
            }
            EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
            EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 1);
            for(int m_i=0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[m_i].fd),0);
            }
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc后，import buf多次，只调用一次inc接口，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_single_process_9){
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
            for(int m_i=0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[m_i]),0);
                compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[m_i],g_graph_buf.plane_cnt);
            }
            EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
            EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[2], &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 1);
            for(int m_i=0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[m_i].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //alloc后，import buf多次，只调用一次inc接口，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_single_process_9){
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&g_graph_group,g_bitmap),0);
            for(int m_i=0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_group,&g_graph_out_group[m_i]),0);
                compare_import_graphic_buf_group(&g_graph_group,&g_graph_out_group[m_i]);
            }
            EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&g_graph_group),0);
            EXPECT_EQ(hb_mem_get_consume_info(g_graph_group.graph_group[0].fd[1], &g_share_consume_cnt), 0);
            EXPECT_EQ(g_share_consume_cnt, 1);
            for(int m_i=0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_free_buf(g_graph_out_group[m_i].graph_group[0].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_free_buf(g_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //在主进程中alloc buffer，然后发送给子进程。子进程进行import之后inc/dec，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_multi_process_1){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_com_src_mem);
                op_fifo_common(1,0,1,&m_com_local_mem);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
                else{
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
            }
            else {
                op_fifo_common(0,1,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_local_mem.buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(m_com_local_mem.buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_local_mem.buf.virt_addr + 1024), 0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                op_fifo_common(1,0,0,&m_com_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，然后发送给子进程。子进程进行import之后inc/dec，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_multi_process_1){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                random_data_graphic(&m_graph_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_graph_src_mem);
                op_fifo_common(1,0,1,&m_graph_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else {
                op_fifo_common(0,1,1,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                m_graph_local_mem.base = m_graph_src_mem.base;
                EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_local_mem.buf), 0);
                for(int m_j=0; m_j < m_graph_local_mem.buf.plane_cnt; m_j++){
                    EXPECT_EQ(hb_mem_get_consume_info(m_graph_local_mem.buf.fd[m_j], &g_share_consume_cnt), 0);
                    EXPECT_EQ(g_share_consume_cnt, 1);
                }
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_graph_local_mem.buf.virt_addr[1]), 0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[1]),0);
                op_fifo_common(1,0,0,&m_graph_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，然后发送给子进程。子进程进行import之后inc/dec，判断引用计数
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_multi_process_1){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic_group m_graph_group_src_mem;
            mult_proc_data_t_graphic_group m_graph_group_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_src_mem.buf,g_bitmap),0);
                random_data_graphic_group(&m_graph_group_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_graph_group_src_mem);
                op_fifo_common(1,0,1,&m_graph_group_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_src_mem.buf.graph_group[0].fd[0]),0);
            }
            else {
                op_fifo_common(0,1,1,&m_graph_group_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&m_graph_group_src_mem.buf),0);
                for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                    if (m_graph_group_local_mem.buf.bit_map & (1U << m_i)) {
                        for (int32_t m_j = 0; m_j < m_graph_group_local_mem.buf.graph_group[m_i].plane_cnt; m_j++){
                            EXPECT_EQ(hb_mem_get_consume_info(m_graph_group_local_mem.buf.graph_group[m_i].fd[m_j], &g_share_consume_cnt), 0);
                            EXPECT_EQ(g_share_consume_cnt, 1);
                        }
                    }
                }
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_graph_group_local_mem.buf.graph_group[0].virt_addr[0]), 0);
                m_graph_group_local_mem.base = m_graph_group_src_mem.base;
                EXPECT_EQ(compare_data_graphic_group(&m_graph_group_local_mem),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_local_mem.buf.graph_group[0].fd[0]),0);
                op_fifo_common(1,0,0,&m_graph_group_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，import，inc ,然后发送给子进程。子进程进行import之后inc,判断引用计数，然后dec，释放buf，然后主进程判断引用计数，dec，然后释放
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_multi_process_2){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_src_out_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_src_out_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_src_mem.buf), 0);
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_com_src_mem);
                op_fifo_common(1,0,1,&m_com_local_mem);
                EXPECT_EQ(hb_mem_get_consume_info(m_com_src_mem.buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr), 0);
                EXPECT_EQ(hb_mem_free_buf(m_com_src_out_mem.buf.fd),0);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
                else{
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
            }
            else {
                op_fifo_common(0,1,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_local_mem.buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(m_com_local_mem.buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 2);
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_local_mem.buf.virt_addr), 0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                op_fifo_common(1,0,0,&m_com_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，import，inc ,然后发送给子进程。子进程进行import之后inc,判断引用计数，然后dec，释放buf，然后主进程判断引用计数，dec，然后释放
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_multi_process_2){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_src_out_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_src_out_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_src_mem.buf), 0);
                random_data_graphic(&m_graph_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_graph_src_mem);
                op_fifo_common(1,0,1,&m_graph_local_mem);
                for(int m_j=0; m_j < m_graph_src_mem.buf.plane_cnt; m_j++){
                    EXPECT_EQ(hb_mem_get_consume_info(m_graph_src_mem.buf.fd[m_j], &g_share_consume_cnt), 0);
                    EXPECT_EQ(g_share_consume_cnt, 1);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_out_mem.buf.fd[0]),0);
            }
            else{
                op_fifo_common(0,1,1,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                m_graph_local_mem.base = m_graph_src_mem.base;
                EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_local_mem.buf), 0);
                for(int m_j=0; m_j < m_graph_local_mem.buf.plane_cnt; m_j++){
                    EXPECT_EQ(hb_mem_get_consume_info(m_graph_local_mem.buf.fd[m_j], &g_share_consume_cnt), 0);
                    EXPECT_EQ(g_share_consume_cnt, 2);
                }
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_graph_local_mem.buf.virt_addr[0]), 0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
                op_fifo_common(1,0,0,&m_graph_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，import，inc ,然后发送给子进程。子进程进行import之后inc,判断引用计数，然后dec，释放buf，然后主进程判断引用计数，dec，然后释放
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_multi_process_2){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic_group m_graph_group_src_mem;
            mult_proc_data_t_graphic_group m_graph_group_src_out_mem;
            mult_proc_data_t_graphic_group m_graph_group_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_src_mem.buf,g_bitmap),0);
                EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_src_out_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&m_graph_group_src_mem.buf),0);
                random_data_graphic_group(&m_graph_group_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_graph_group_src_mem);
                op_fifo_common(1,0,1,&m_graph_group_local_mem);
                graphic_buf_get_consume_info(&m_graph_group_src_mem.buf,1);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_src_mem.buf.graph_group[0].fd[1]),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_src_out_mem.buf.graph_group[0].fd[0]),0);
            }
            else{
                op_fifo_common(0,1,1,&m_graph_group_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&m_graph_group_src_mem.buf),0);
                graphic_buf_get_consume_info(&m_graph_group_local_mem.buf,2);
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_graph_group_local_mem.buf.graph_group[0].virt_addr[0]), 0);
                m_graph_group_local_mem.base = m_graph_group_src_mem.base;
                EXPECT_EQ(compare_data_graphic_group(&m_graph_group_local_mem),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_local_mem.buf.graph_group[0].fd[2]),0);
                op_fifo_common(1,0,0,&m_graph_group_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，import，inc ,然后发送给子进程。子进程进行import之后inc,判断引用计数，然后主进程，dec，释放buf，子进程判断引用计数，dec，释放buf
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_multi_process_3){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_src_out_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_src_out_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_src_mem.buf), 0);
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_com_src_mem);
                op_fifo_common(1,0,1,&m_com_local_mem);
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr + 2048), 0);
                EXPECT_EQ(hb_mem_free_buf(m_com_src_out_mem.buf.fd),0);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                }
                else{
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
                op_fifo_common(0,1,0,&m_com_src_mem);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    op_fifo_common(1,0,1,&m_com_local_mem);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
            }
            else{
                op_fifo_common(0,1,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_local_mem.buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(m_com_local_mem.buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 2);
                op_fifo_common(1,0,0,&m_com_src_mem);
                op_fifo_common(0,1,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_get_consume_info(m_com_local_mem.buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_local_mem.buf.virt_addr), 0);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    op_fifo_common(1,0,0,&m_com_src_mem);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，import，inc ,然后发送给子进程。子进程进行import之后inc,判断引用计数，然后主进程，dec，释放buf，子进程判断引用计数，dec，释放buf
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_multi_process_3){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_src_out_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_src_out_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_src_mem.buf), 0);
                random_data_graphic(&m_graph_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_graph_src_mem);
                op_fifo_common(1,0,1,&m_graph_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_out_mem.buf.fd[0]),0);
                op_fifo_common(0,1,0,&m_graph_src_mem);
            }
            else {
                op_fifo_common(0,1,1,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_local_mem.buf), 0);
                for(int m_j=0; m_j < m_graph_local_mem.buf.plane_cnt; m_j++){
                    EXPECT_EQ(hb_mem_get_consume_info(m_graph_local_mem.buf.fd[m_j], &g_share_consume_cnt), 0);
                    EXPECT_EQ(g_share_consume_cnt, 2);
                }
                op_fifo_common(1,0,0,&m_graph_local_mem);
                op_fifo_common(0,1,1,&m_graph_src_mem);
                for(int m_j=0; m_j < m_graph_local_mem.buf.plane_cnt; m_j++){
                    EXPECT_EQ(hb_mem_get_consume_info(m_graph_local_mem.buf.fd[m_j], &g_share_consume_cnt), 0);
                    EXPECT_EQ(g_share_consume_cnt, 1);
                }
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_graph_local_mem.buf.virt_addr[0]), 0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，import，inc ,然后发送给子进程。子进程进行import之后inc,判断引用计数，然后主进程，dec，释放buf，子进程判断引用计数，dec，释放buf
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_multi_process_3){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic_group m_graph_group_src_mem;
            mult_proc_data_t_graphic_group m_graph_group_src_out_mem;
            mult_proc_data_t_graphic_group m_graph_group_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_src_mem.buf,g_bitmap),0);
                EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_src_out_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&m_graph_group_src_mem.buf),0);
                random_data_graphic_group(&m_graph_group_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_graph_group_src_mem);
                op_fifo_common(1,0,1,&m_graph_group_local_mem);
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_graph_group_src_mem.buf.graph_group[0].virt_addr[0]), 0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_src_mem.buf.graph_group[0].fd[0]),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_src_out_mem.buf.graph_group[0].fd[0]),0);
                op_fifo_common(0,1,0,&m_graph_group_src_mem);
            }
            else{
                op_fifo_common(0,1,1,&m_graph_group_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&m_graph_group_src_mem.buf),0);
                graphic_buf_get_consume_info(&m_graph_group_local_mem.buf,2);
                op_fifo_common(1,0,0,&m_graph_group_local_mem);
                op_fifo_common(0,1,1,&m_graph_group_src_mem);
                graphic_buf_get_consume_info(&m_graph_group_local_mem.buf,1);
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_graph_group_local_mem.buf.graph_group[0].virt_addr[0]), 0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_local_mem.buf.graph_group[0].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //多进程import，然后调用inc接口，然后get所有buf的cnt信息
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_multi_process_4){
            mult_proc_data_t_common m_src_mem;
            mult_proc_data_t_common m_local_mem;
            EXPECT_EQ(hb_mem_module_open(),0);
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
                    op_fifo_common(0,i,1,&m_local_mem);
                }
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_src_mem.buf.virt_addr),0);
                    for(int i=1;i<P_OR_T_NUM;i++){
                        op_fifo_common(i,0,1,&m_local_mem);
                    }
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
                op_fifo_common(0,g_hbmem_pid,0,&m_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_local_mem.buf.fd),0);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    op_fifo_common(g_hbmem_pid,0,0,&m_local_mem);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //hb_mem_performance_optimize_graph_buf_multi_process_4
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_multi_process_4){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                random_data_graphic(&m_graph_src_mem);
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

        //hb_mem_performance_optimize_graph_buf_group_multi_process_4
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_multi_process_4){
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
                    graphic_buf_get_consume_info(&m_graph_group_src_mem.buf,i);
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
                graphic_buf_get_consume_info(&m_graph_group_local_mem.buf,g_hbmem_pid);
                op_fifo_common(g_hbmem_pid,0,0,&m_graph_group_local_mem);
                op_fifo_common(0,g_hbmem_pid,1,&m_graph_group_src_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_local_mem.buf.graph_group[0].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，然后发送给子进程。子进程直接进行inc。
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_multi_process_5){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_com_src_mem);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
                else{
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
            }
            else {
                op_fifo_common(0,1,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_local_mem.buf), HB_MEM_ERR_INVALID_PARAMS);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，然后发送给子进程。子进程直接进行inc。
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_multi_process_5){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else{
                op_fifo_common(0,1,1,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_src_mem.buf), HB_MEM_ERR_INVALID_FD);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，然后发送给子进程。子进程直接进行inc。
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_multi_process_5){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic_group m_graph_group_src_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_src_mem.buf,g_bitmap),0);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_graph_group_src_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_src_mem.buf.graph_group[0].fd[2]),0);
            }
            else {
                op_fifo_common(0,1,1,&m_graph_group_src_mem);
                EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&m_graph_group_src_mem.buf),HB_MEM_ERR_INVALID_FD);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，inc，然后发送给子进程，子进程import后，主进程异常退出，子进程正常inc/dec，子进程inc后判断计数应该为1
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_multi_process_6){
            int32_t m_break = 0;
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_com_src_mem);
                while(1){
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            else {
                op_fifo_common(0,1,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_local_mem.buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(m_com_local_mem.buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_local_mem.buf.virt_addr), 0);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，inc，然后发送给子进程，子进程import后，主进程异常退出，子进程正常inc/dec，子进程inc后判断计数应该为1
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_multi_process_6){
            int32_t m_break = 0;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_graph_src_mem);
                while(1){
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            else {
                op_fifo_common(0,1,1,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_local_mem.buf), 0);
                for(int m_j=0; m_j < m_graph_local_mem.buf.plane_cnt; m_j++){
                    EXPECT_EQ(hb_mem_get_consume_info(m_graph_local_mem.buf.fd[m_j], &g_share_consume_cnt), 0);
                    EXPECT_EQ(g_share_consume_cnt, 1);
                }
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_graph_local_mem.buf.virt_addr[0]), 0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，inc，然后发送给子进程，子进程import后，主进程异常退出，子进程正常inc/dec，子进程inc后判断计数应该为1
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_multi_process_6){
            int32_t m_break = 0;
            mult_proc_data_t_graphic_group m_graph_group_src_mem;
            mult_proc_data_t_graphic_group m_graph_group_local_mem;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_src_mem.buf,g_bitmap),0);
                random_data_graphic_group(&m_graph_group_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_graph_group_src_mem);
                while(1){
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            else {
                op_fifo_common(0,1,1,&m_graph_group_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_local_mem.buf),0);
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&m_graph_group_local_mem.buf),0);
                graphic_buf_get_consume_info(&m_graph_group_local_mem.buf,1);
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_graph_group_local_mem.buf.graph_group[3].virt_addr[2]), 0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_local_mem.buf.graph_group[0].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，然后发送给子进程，子进程import后，inc/dec，子进程异常退出，主进程判断计数应该为0
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_multi_process_7){
            int32_t m_break = 0;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_com_src_mem);
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_get_consume_info(m_com_src_mem.buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 0);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
                else{
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
            }
            else {
                op_fifo_common(0,1,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_local_mem.buf), 0);
                while(1){
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，然后发送给子进程，子进程import后，inc/dec，子进程异常退出，主进程判断计数应该为0
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_multi_process_7){
            int32_t m_break = 0;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                random_data_graphic(&m_graph_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_graph_src_mem);
                EXPECT_EQ(abnormal_process_exit(),0);
                for(int m_j=0; m_j < m_graph_src_mem.buf.plane_cnt; m_j++){
                    EXPECT_EQ(hb_mem_get_consume_info(m_graph_src_mem.buf.fd[m_j], &g_share_consume_cnt), 0);
                    EXPECT_EQ(g_share_consume_cnt, 0);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else {
                op_fifo_common(0,1,1,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                m_graph_local_mem.base = m_graph_src_mem.base;
                compare_data_graphic(&m_graph_local_mem);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_local_mem.buf), 0);
                while(1){
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //在主进程中alloc buffer，然后发送给子进程，子进程import后，inc/dec，子进程异常退出，主进程判断计数应该为0
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_group_multi_process_7){
            int32_t m_break = 0;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic_group m_graph_group_src_mem;
            mult_proc_data_t_graphic_group m_graph_group_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_src_mem.buf,g_bitmap),0);
                random_data_graphic_group(&m_graph_group_src_mem);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_graph_group_src_mem);
                EXPECT_EQ(abnormal_process_exit(),0);
                graphic_buf_get_consume_info(&m_graph_group_src_mem.buf,0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group_src_mem.buf.graph_group[0].fd[0]),0);
            }
            else {
                op_fifo_common(0,g_hbmem_pid,1,&m_graph_group_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_local_mem.buf),0);
                m_graph_group_local_mem.base = m_graph_group_src_mem.base;
                compare_data_graphic_group(&m_graph_group_local_mem);
                EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&m_graph_group_src_mem.buf),0);
                while(1){
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        static void *performance_optimize_thread_timeout_1(void *arg){
            int32_t m_break = 0;
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[m_i]),0);
                    compare_import_common_buf(&g_com_buf,&g_com_out_buf[m_i]);
                    EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
                }
                while(1){
                    if(g_thread_flag_0 == 1){
                        for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                            EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[m_i].fd),0);
                        }
                        break;
                    }
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[m_i]),0);
                    compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[m_i],g_graph_buf.plane_cnt);
                    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
                }
                while(1){
                    if(g_thread_flag_0 == 1){
                        for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                            EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[m_i].fd[0]),0);
                        }
                        break;
                    }
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            return NULL;
        }

        //timeout>0，主线程alloc，在100ms内等待引用计数等于10，子线程import 后inc（10次）
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_timeout_1){
            EXPECT_EQ(hb_mem_module_open(),0);
            int64_t m_timeout = 100;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
            }
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, performance_optimize_thread_timeout_1, NULL);
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                if(g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_wait_consume_status(g_com_buf.fd,P_OR_T_NUM,m_timeout),0);
                }
                else if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_com_buf.virt_addr + 1024,P_OR_T_NUM,m_timeout),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                if(g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_wait_consume_status(g_graph_buf.fd[0],P_OR_T_NUM,m_timeout),0);
                }
                else if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_graph_buf.virt_addr[1],P_OR_T_NUM,m_timeout),0);
                }
            }
            g_thread_flag_0 = 1;
            pthread_join(m_pth,NULL);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout>0，主线程alloc，在100ms内等待引用计数等于11，失败，等待引用计数等于10，子线程import 后inc（10次）
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_timeout_2){
            EXPECT_EQ(hb_mem_module_open(),0);
            int64_t m_timeout_0 = 100;
            int64_t m_timeout_1 = 110;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
            }
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, performance_optimize_thread_timeout_1, NULL);
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                if(g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_wait_consume_status(g_com_buf.fd,P_OR_T_NUM + 1,m_timeout_0),0);
                    EXPECT_EQ(hb_mem_wait_consume_status(g_com_buf.fd,P_OR_T_NUM,m_timeout_1),0);
                }
                else if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_com_buf.virt_addr,P_OR_T_NUM + 1,m_timeout_0),0);
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_com_buf.virt_addr,P_OR_T_NUM,m_timeout_1),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                if(g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_wait_consume_status(g_graph_buf.fd[0],P_OR_T_NUM + 1,m_timeout_0),0);
                    EXPECT_EQ(hb_mem_wait_consume_status(g_graph_buf.fd[0],P_OR_T_NUM,m_timeout_1),0);
                }
                else if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_graph_buf.virt_addr[0],P_OR_T_NUM + 1,m_timeout_0),0);
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_graph_buf.virt_addr[1] + 1024,P_OR_T_NUM,m_timeout_1),0);
                }
            }
            g_thread_flag_0 = 1;
            pthread_join(m_pth,NULL);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        static void *performance_optimize_thread_timeout_2(void *arg){
            int32_t m_break = 0;
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[m_i]),0);
                    compare_import_common_buf(&g_com_buf,&g_com_out_buf[m_i]);
                    EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
                }
                g_thread_flag_0 = 1;
                while(1){
                    if(g_thread_flag_1 == 1){
                        for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                            EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[m_i].fd),0);
                        }
                        break;
                    }
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[m_i]),0);
                    compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[m_i],g_graph_buf.plane_cnt);
                    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
                }
                g_thread_flag_0 = 1;
                while(1){
                    if(g_thread_flag_1 == 1){
                        for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                            EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[m_i].fd[0]),0);
                        }
                        break;
                    }
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            return NULL;
        }

        //timeout=0，主线程alloc，子线程import 后inc（10次），主线程等待引用计数等于10
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_timeout_3){
            int32_t m_break = 0;
            EXPECT_EQ(hb_mem_module_open(),0);
            int64_t m_timeout_0 = 100;
            int64_t m_timeout_1 = 110;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
            }
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, performance_optimize_thread_timeout_2, NULL);
            while(1){
                if(g_thread_flag_0 == 1){
                    if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                        if(g_hbmem_get_way == 0){
                            EXPECT_EQ(hb_mem_wait_consume_status(g_com_buf.fd,P_OR_T_NUM + 1,m_timeout_0),0);
                            EXPECT_EQ(hb_mem_wait_consume_status(g_com_buf.fd,P_OR_T_NUM,m_timeout_1),0);
                        }
                        else if(g_hbmem_get_way == 1){
                            EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_com_buf.virt_addr,P_OR_T_NUM + 1,m_timeout_0),0);
                            EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_com_buf.virt_addr,P_OR_T_NUM,m_timeout_1),0);
                        }
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        if(g_hbmem_get_way == 0){
                            EXPECT_EQ(hb_mem_wait_consume_status(g_graph_buf.fd[0],P_OR_T_NUM + 1,m_timeout_0),0);
                            EXPECT_EQ(hb_mem_wait_consume_status(g_graph_buf.fd[0],P_OR_T_NUM,m_timeout_1),0);
                        }
                        else if(g_hbmem_get_way == 1){
                            EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_graph_buf.virt_addr[0],P_OR_T_NUM + 1,m_timeout_0),0);
                            EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_graph_buf.virt_addr[0],P_OR_T_NUM,m_timeout_1),0);
                        }
                    }
                    g_thread_flag_1 = 1;
                    break;
                }
                usleep(10);
                if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
            }
            pthread_join(m_pth,NULL);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        static void *performance_optimize_thread_timeout_3(void *arg){
            int32_t m_break = 0;
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[m_i]),0);
                    compare_import_common_buf(&g_com_buf,&g_com_out_buf[m_i]);
                    EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
                }
                while(1){
                    if(g_thread_flag_1 == 1){
                        for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                            EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[m_i].fd),0);
                        }
                        break;
                    }
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[m_i]),0);
                    compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[m_i],g_graph_buf.plane_cnt);
                    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
                }
                while(1){
                    if(g_thread_flag_1 == 1){
                        for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                            EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[m_i].fd[0]),0);
                        }
                        break;
                    }
                    usleep(10);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            return NULL;
        }

        //timeout<0，主线程alloc，子线程import 后inc（10次），主线程等待引用计数等于10
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_timeout_4){
            EXPECT_EQ(hb_mem_module_open(),0);
            int64_t m_timeout = -1;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
            }
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, performance_optimize_thread_timeout_3, NULL);
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                if(g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_wait_consume_status(g_com_buf.fd,P_OR_T_NUM,m_timeout),0);
                }
                else if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_com_buf.virt_addr,P_OR_T_NUM,m_timeout),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                if(g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_wait_consume_status(g_graph_buf.fd[0],P_OR_T_NUM,m_timeout),0);
                }
                else if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)g_graph_buf.virt_addr[0],P_OR_T_NUM,m_timeout),0);
                }
            }
            g_thread_flag_1 = 1;
            pthread_join(m_pth,NULL);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout>0，主进程alloc，在100ms内等待引用计数等于10，子进程import 后inc（10次）
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_timeout_5){
            int64_t m_timeout = 100;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            mult_proc_data_t_common m_com_local_import_mem[P_OR_T_NUM];
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_com_src_mem);
                if(g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_wait_consume_status(m_com_src_mem.buf.fd,P_OR_T_NUM,m_timeout),0);
                }
                else {
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr,P_OR_T_NUM,m_timeout),0);
                }
                op_fifo_common(1,0,1,&m_com_local_mem);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                    op_fifo_common(0,1,1,&m_com_local_mem);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
                else{
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
            }
            else {
                op_fifo_common(0,1,1,&m_com_src_mem);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_import_mem[m_i].buf),0);
                    EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_local_import_mem[m_i].buf), 0);
                }
                op_fifo_common(1,0,0,&m_com_local_import_mem[0]);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_local_import_mem[m_i].buf.virt_addr), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_local_import_mem[m_i].buf.fd),0);
                }
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    op_fifo_common(0,1,0,&m_com_local_import_mem[0]);
                }

            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout>0，主进程alloc，在100ms内等待引用计数等于10，子进程import 后inc（10次）
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_timeout_5){
            int64_t m_timeout = 100;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            mult_proc_data_t_graphic m_graph_local_import_mem[P_OR_T_NUM];
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_graph_src_mem);
                if(g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_wait_consume_status(m_graph_src_mem.buf.fd[0],P_OR_T_NUM,m_timeout),0);
                }
                else if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_graph_src_mem.buf.virt_addr[0],P_OR_T_NUM,m_timeout),0);
                }
                op_fifo_common(1,0,1,&m_graph_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else{
                op_fifo_common(0,1,1,&m_graph_src_mem);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_import_mem[m_i].buf),0);
                    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_local_import_mem[m_i].buf), 0);
                }
                op_fifo_common(1,0,0,&m_graph_local_import_mem[0]);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)(m_graph_local_import_mem[m_i].buf.virt_addr[0])), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_local_import_mem[m_i].buf.fd[0]),0);
                }

            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout>0，主进程alloc，在100ms内等待引用计数等于11，失败，等待引用计数等于10，子进程import 后inc（10次）
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_timeout_6){
            int64_t m_timeout_0 = 100;
            int64_t m_timeout_1 = 110;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            mult_proc_data_t_common m_com_local_import_mem[P_OR_T_NUM];
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_com_src_mem);
                if(g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_wait_consume_status(m_com_src_mem.buf.fd,P_OR_T_NUM + 1,m_timeout_0),0);
                    EXPECT_EQ(hb_mem_wait_consume_status(m_com_src_mem.buf.fd,P_OR_T_NUM,m_timeout_1),0);
                }
                else if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr,P_OR_T_NUM + 1,m_timeout_0),0);
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr,P_OR_T_NUM,m_timeout_1),0);
                }
                op_fifo_common(1,0,1,&m_com_local_mem);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                    op_fifo_common(0,1,1,&m_com_local_mem);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
                else{
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
            }
            else {
                op_fifo_common(0,1,1,&m_com_src_mem);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_import_mem[m_i].buf),0);
                    EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_local_import_mem[m_i].buf), 0);
                }
                op_fifo_common(1,0,0,&m_com_local_import_mem[0]);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_local_import_mem[m_i].buf.virt_addr), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_local_import_mem[m_i].buf.fd),0);
                }
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    op_fifo_common(0,1,0,&m_com_local_import_mem[0]);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout>0，主进程alloc，在100ms内等待引用计数等于11，失败，等待引用计数等于10，子进程import 后inc（10次）
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_timeout_6){
            int64_t m_timeout_0 = 100;
            int64_t m_timeout_1 = 150;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_import_mem[P_OR_T_NUM];
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_graph_src_mem);
                if(g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_wait_consume_status(m_graph_src_mem.buf.fd[0],P_OR_T_NUM + 1,m_timeout_0),0);
                    EXPECT_EQ(hb_mem_wait_consume_status(m_graph_src_mem.buf.fd[0],P_OR_T_NUM,m_timeout_1),0);
                }
                else if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_graph_src_mem.buf.virt_addr[0],P_OR_T_NUM + 1,m_timeout_0),0);
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_graph_src_mem.buf.virt_addr[0],P_OR_T_NUM,m_timeout_1),0);
                }
                op_fifo_common(1,0,0,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else {
                op_fifo_common(0,1,1,&m_graph_src_mem);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_import_mem[m_i].buf),0);
                    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_local_import_mem[m_i].buf), 0);
                }
                op_fifo_common(1,0,1,&m_graph_src_mem);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)(m_graph_local_import_mem[m_i].buf.virt_addr[0])), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_local_import_mem[m_i].buf.fd[0]),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout=0，主进程alloc，子线程import 后inc（10次），主进程等待引用计数等于10
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_timeout_7){
            int64_t m_timeout_0 = 100;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            mult_proc_data_t_common m_com_local_import_mem[P_OR_T_NUM];
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_com_src_mem);
                op_fifo_common(1,0,1,&m_com_local_mem);
                if(g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_wait_consume_status(m_com_src_mem.buf.fd,P_OR_T_NUM,m_timeout_0),0);
                }
                else if(g_hbmem_get_way == 1){
                    EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr,P_OR_T_NUM,m_timeout_0),0);
                }
                op_fifo_common(0,1,0,&m_com_src_mem);
                op_fifo_common(1,0,1,&m_com_local_mem);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
                else{
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
            }
            else {
                op_fifo_common(0,1,1,&m_com_src_mem);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_import_mem[m_i].buf),0);
                    EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_local_import_mem[m_i].buf), 0);
                }
                op_fifo_common(1,0,0,&m_com_local_import_mem[0]);
                op_fifo_common(0,1,1,&m_com_src_mem);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_local_import_mem[m_i].buf.virt_addr), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_local_import_mem[m_i].buf.fd),0);
                }
                op_fifo_common(1,0,0,&m_com_local_import_mem[0]);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout=0，主进程alloc，子线程import 后inc（10次），主进程等待引用计数等于10
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_timeout_7){
            int64_t m_timeout_0 = 100;
            int64_t m_timeout_1 = 110;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            mult_proc_data_t_graphic m_graph_local_import_mem[P_OR_T_NUM];
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_graph_src_mem);
                op_fifo_common(1,0,1,&m_graph_local_mem);
                if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    if(g_hbmem_get_way == 0){
                        EXPECT_EQ(hb_mem_wait_consume_status(m_graph_src_mem.buf.fd[0],P_OR_T_NUM + 1,m_timeout_0),0);
                        EXPECT_EQ(hb_mem_wait_consume_status(m_graph_src_mem.buf.fd[0],P_OR_T_NUM,m_timeout_1),0);
                    }
                    else if(g_hbmem_get_way == 1){
                        EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_graph_src_mem.buf.virt_addr[0],P_OR_T_NUM + 1,m_timeout_0),0);
                        EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_graph_src_mem.buf.virt_addr[0],P_OR_T_NUM,m_timeout_1),0);
                    }
                }
                op_fifo_common(0,1,0,&m_graph_src_mem);
                op_fifo_common(1,0,1,&m_graph_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else {
                op_fifo_common(0,1,1,&m_graph_src_mem);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_import_mem[m_i].buf),0);
                    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_local_import_mem[m_i].buf), 0);
                }
                op_fifo_common(1,0,0,&m_graph_local_import_mem[0]);
                op_fifo_common(0,1,1,&m_graph_src_mem);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)(m_graph_local_import_mem[m_i].buf.virt_addr[0])), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_local_import_mem[m_i].buf.fd[0]),0);
                }
                op_fifo_common(1,0,0,&m_graph_local_import_mem[0]);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout<0，主进程alloc，主线程等待引用计数等于10,子进程import 后inc（10次）
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_timeout_8){
            int64_t m_timeout = -1;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            mult_proc_data_t_common m_com_local_import_mem[P_OR_T_NUM];
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_com_src_mem);
                if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                    if(g_hbmem_get_way == 0){
                        EXPECT_EQ(hb_mem_wait_consume_status(m_com_src_mem.buf.fd,P_OR_T_NUM,m_timeout),0);
                    }
                    else if(g_hbmem_get_way == 1){
                        EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_com_src_mem.buf.virt_addr,P_OR_T_NUM,m_timeout),0);
                    }
                }
                op_fifo_common(1,0,1,&m_com_local_mem);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
                else{
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
            }
            else {
                op_fifo_common(0,1,1,&m_com_src_mem);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_import_mem[m_i].buf),0);
                    EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_local_import_mem[m_i].buf), 0);
                }
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_local_import_mem[m_i].buf.virt_addr), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_local_import_mem[m_i].buf.fd),0);
                }
                op_fifo_common(1,0,0,&m_com_local_import_mem[0]);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //timeout<0，主进程alloc，主线程等待引用计数等于10,子进程import 后inc（10次）
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_timeout_8){
            int64_t m_timeout = -1;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            mult_proc_data_t_graphic m_graph_local_import_mem[P_OR_T_NUM];
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_graph_src_mem);
                if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    if(g_hbmem_get_way == 0){
                        EXPECT_EQ(hb_mem_wait_consume_status(m_graph_src_mem.buf.fd[0],P_OR_T_NUM,m_timeout),0);
                    }
                    else if(g_hbmem_get_way == 1){
                        EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_graph_src_mem.buf.virt_addr[0],P_OR_T_NUM,m_timeout),0);
                    }
                }
                op_fifo_common(1,0,1,&m_graph_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else {
                op_fifo_common(0,1,1,&m_graph_src_mem);
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_import_mem[m_i].buf),0);
                    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_local_import_mem[m_i].buf), 0);
                }
                for(int m_i=0;m_i<P_OR_T_NUM;m_i++){
                    EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)(m_graph_local_import_mem[m_i].buf.virt_addr[0])), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_local_import_mem[m_i].buf.fd[0]),0);
                }
                op_fifo_common(1,0,0,&m_graph_local_import_mem[0]);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //单进程内alloc_buf,然后import,然后完成inc/dec操作-heap
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_single_process_heap){
            EXPECT_EQ(hb_mem_module_open(),0);
            int64_t m_flags;
            if(g_hbmem_get_way == 0){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
            }
            else if(g_hbmem_get_way == 1){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
            }
            else if(g_hbmem_get_way == 2){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
            }
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags,&g_com_buf),0);
                EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[0]),0);
                compare_import_common_buf(&g_com_buf,&g_com_out_buf[0]);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt(g_com_buf.fd), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 0);
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
                EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[0].fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, m_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
                EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[0]),0);
                compare_import_common_buf(&g_com_buf,&g_com_out_buf[0]);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt(g_com_buf.fd), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[0].fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,m_flags,0,0,&g_graph_buf), 0);
                EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[0]),0);
                compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[0],g_graph_buf.plane_cnt);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
                EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[0], &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_buf.fd[0]), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[0], &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 0);
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
                EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[0].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        static void *performance_optimize_thread_heap(void *arg){
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf[0]),0);
                compare_import_common_buf(&g_com_buf,&g_com_out_buf[0]);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&g_com_buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt(g_com_buf.fd), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_com_buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 0);
                EXPECT_EQ(hb_mem_free_buf(g_com_out_buf[0].fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[0]),0);
                compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[0],g_graph_buf.plane_cnt);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&g_graph_buf),0);
                EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[0], &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt(g_graph_buf.fd[0]), 0);
                EXPECT_EQ(hb_mem_get_consume_info(g_graph_buf.fd[0], &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 0);
                EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[0].fd[0]),0);
            }
            return NULL;
        }

        //主线程内alloc_buf,然后子线程import,然后完成inc/dec操作
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_buf_thead_heap){
            EXPECT_EQ(hb_mem_module_open(),0);
            int64_t m_flags;
            if(g_hbmem_get_way == 0){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
            }
            else if(g_hbmem_get_way == 1){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
            }
            else if(g_hbmem_get_way == 2){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
            }
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, m_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,m_flags,0,0,&g_graph_buf), 0);
            }
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, performance_optimize_thread_heap, NULL);
            pthread_join(m_pth,NULL);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //主进程内alloc_buf,然后子进程import,然后完成inc/dec操作
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_com_buf_multi_process_heap){
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            EXPECT_EQ(hb_mem_module_open(),0);
            int64_t m_flags;
            if(g_hbmem_get_way == 0){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
            }
            else if(g_hbmem_get_way == 1){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
            }
            else if(g_hbmem_get_way == 2){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
            }
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags,&m_com_src_mem.buf),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, m_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                }
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_com_src_mem);
                op_fifo_common(1,0,1,&m_com_local_mem);
                if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                }
                else{
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
            }
            else {
                op_fifo_common(0,1,1,&m_com_src_mem);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_local_mem.buf), 0);
                EXPECT_EQ(hb_mem_get_consume_info(m_com_local_mem.buf.fd, &g_share_consume_cnt), 0);
                EXPECT_EQ(g_share_consume_cnt, 1);
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_local_mem.buf.virt_addr), 0);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                op_fifo_common(1,0,0,&m_com_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //主进程内alloc_buf,然后子进程import,然后完成inc/dec操作
        TEST_F(HbMemSharePerformanceOs,hb_mem_performance_optimize_graph_buf_multi_process_heap){
            EXPECT_EQ(hb_mem_module_open(),0);
            int64_t m_flags;
            if(g_hbmem_get_way == 0){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
            }
            else if(g_hbmem_get_way == 1){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
            }
            else if(g_hbmem_get_way == 2){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
            }
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,m_flags,0,0,&m_graph_src_mem.buf), 0);
                random_data_graphic(&m_graph_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_graph_src_mem);
                op_fifo_common(1,0,1,&m_graph_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
            }
            else{
                op_fifo_common(0,1,1,&m_graph_src_mem);
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                m_graph_local_mem.base = m_graph_src_mem.base;
                EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_local_mem.buf), 0);
                for(int m_j=0; m_j < m_graph_local_mem.buf.plane_cnt; m_j++){
                    EXPECT_EQ(hb_mem_get_consume_info(m_graph_local_mem.buf.fd[m_j], &g_share_consume_cnt), 0);
                    EXPECT_EQ(g_share_consume_cnt, 1);
                }
                EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_graph_local_mem.buf.virt_addr[0]), 0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
                op_fifo_common(1,0,0,&m_graph_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }
    }
}
