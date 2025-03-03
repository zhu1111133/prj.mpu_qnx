/**
 * @file test_hbmem_share_import_test.cpp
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
    namespace hbmem_performance_test{
        class ClassHbmemPerformanceTest: public :: testing::Test{
        protected:
            ClassHbmemPerformanceTest(){
            }
            ~ClassHbmemPerformanceTest(){
            }
        };

        static hb_mem_share_pool_t g_share_pool;
        static hb_mem_common_buf_t g_com_buf;
        static hb_mem_common_buf_t g_com_out_buf;
        static hb_mem_graphic_buf_t g_graph_buf;
        static hb_mem_graphic_buf_t g_graph_out_buf;
        static hb_mem_graphic_buf_group_t g_graph_in_group;
        static hb_mem_graphic_buf_group_t g_graph_out_group;
        static struct timeval g_start;
        static struct timeval g_end;
        static float g_temp_0;
        static float g_temp_1;

        //empty_load multi process import
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_multi_process_import){
            uint64_t m_size = 1024 * 1024 * 8;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_src_mem.buf),0);
                random_data_common(&m_com_src_mem);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_common(0,1,0,&m_com_src_mem);
                op_fifo_common(1,0,1,&m_com_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
            }
            else{
                op_fifo_common(0,1,1,&m_com_src_mem);
                gettimeofday(&g_start,NULL);
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                gettimeofday(&g_end,NULL);
                g_temp_0 = g_end.tv_usec - g_start.tv_usec;
                test_info(TAG,"info: result import time = %f us",g_temp_0);
                m_com_local_mem.base = m_com_src_mem.base;
                EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                random_data_common(&m_com_local_mem);
                EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                op_fifo_common(1,0,0,&m_com_local_mem);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //thread: import time
        static void *thread_share_buf_import(void *arg){
            gettimeofday(&g_start,NULL);
            EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf),0);
            gettimeofday(&g_end,NULL);
            g_temp_0 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: result import time = %f us",g_temp_0);
            compare_import_common_buf(&g_com_buf,&g_com_out_buf);
            EXPECT_EQ(hb_mem_free_buf(g_com_out_buf.fd),0);
            return NULL;
        }

        //empty_load multi thread import
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_multi_thread_import){
            uint64_t m_size = 1024 * 1024 * 8;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&g_com_buf),0);
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, thread_share_buf_import, NULL);
            pthread_join(m_pth,NULL);
            EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //empty_load com_buf
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_com_buf_import){
            uint64_t m_size = 1024 * 1024 * 8;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&g_com_buf),0);
            gettimeofday(&g_start,NULL);
            EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf),0);
            gettimeofday(&g_end,NULL);
            g_temp_0 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: result import time = %f us",g_temp_0);
            compare_import_common_buf(&g_com_buf,&g_com_out_buf);
            EXPECT_EQ(hb_mem_free_buf(g_com_out_buf.fd),0);
            EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //empty_load yuv_buf
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_yuv_buf_import){
            int32_t m_width = 1920;
            int32_t m_height = 1080;
            int32_t m_format = MEM_PIX_FMT_YUV420P;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(m_width,m_height,m_format,m_flags,0,0,&g_graph_buf), 0);
            gettimeofday(&g_start,NULL);
            EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf),0);
            gettimeofday(&g_end,NULL);
            g_temp_0 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: result import time = %f us",g_temp_0);
            compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf,g_graph_buf.plane_cnt);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //empty_load rgb_buf
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_rgb_buf_import){
            int32_t m_width = 1920;
            int32_t m_height = 1080;
            int32_t m_format = MEM_PIX_FMT_RGB24;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(m_width,m_height,m_format,m_flags,0,0,&g_graph_buf), 0);
            gettimeofday(&g_start,NULL);
            EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf),0);
            gettimeofday(&g_end,NULL);
            g_temp_0 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: result import time = %f us",g_temp_0);
            compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf,g_graph_buf.plane_cnt);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //empty_load raw_buf
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_raw_buf_import){
            int32_t m_width = 1920;
            int32_t m_height = 1080;
            int32_t m_format = MEM_PIX_FMT_RAW24;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(m_width,m_height,m_format,m_flags,0,0,&g_graph_buf), 0);
            gettimeofday(&g_start,NULL);
            EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf),0);
            gettimeofday(&g_end,NULL);
            g_temp_0 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: result import time = %f us",g_temp_0);
            compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf,g_graph_buf.plane_cnt);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //empty_load share_pool_com_buf
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_share_pool_buf_import){
            uint64_t m_size = 1024 * 1024 * 8;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, m_size, m_flags, &g_share_pool),0);
            EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            gettimeofday(&g_start,NULL);
            EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_com_out_buf),0);
            gettimeofday(&g_end,NULL);
            g_temp_0 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: result import time = %f us",g_temp_0);
            compare_import_common_buf(&g_com_buf,&g_com_out_buf);
            EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_free_buf(g_com_out_buf.fd),0);
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //L2SRAM write and read performance
        TEST_F(ClassHbmemPerformanceTest,hb_mem_write_read_HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT){
            uint64_t m_size=1024*1024*12;
            uint8_t m_vaddr_date = 0x22;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&g_com_buf),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&g_com_out_buf),0);
            EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(1024 * 1024 * 15,m_flags,&g_com_buf),0);
            gettimeofday(&g_start,NULL);
            memset(g_com_buf.virt_addr,m_vaddr_date,g_com_buf.size);
            gettimeofday(&g_end,NULL);
            g_temp_0 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: L2SRAM result write time = %f us",g_temp_0);
            gettimeofday(&g_start,NULL);
            test_info(TAG,"info: L2SRAM g_com_buf.virt_addr = %d",g_com_buf.virt_addr[0]);
            gettimeofday(&g_end,NULL);
            g_temp_1 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: L2SRAM result read time = %f us",g_temp_1);
            EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //inside and outside the memory pool HB_MEM_USAGE_PRIV_HEAP_DMA
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_alloc_HB_MEM_USAGE_PRIV_HEAP_DMA){
            int64_t m_flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
            share_pool_in_out_alloc_time(m_flags);
        }

        //inside and outside the memory pool HB_MEM_USAGE_PRIV_HEAP_RESERVERD
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_alloc_HB_MEM_USAGE_PRIV_HEAP_RESERVERD){
            int64_t m_flags = HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
            share_pool_in_out_alloc_time(m_flags);
        }

        //inside and outside the memory pool HB_MEM_USAGE_PRIV_HEAP_RESERVED
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_alloc_HB_MEM_USAGE_PRIV_HEAP_RESERVED){
            int64_t m_flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
            share_pool_in_out_alloc_time(m_flags);
        }

        //inside and outside the memory pool HB_MEM_USAGE_PRIV_HEAP_SRAM
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_alloc_HB_MEM_USAGE_PRIV_HEAP_SRAM){
            int64_t m_flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
            share_pool_in_out_alloc_time(m_flags);
        }

        //inside and outside the memory pool HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_alloc_HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD){
            int64_t m_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD;
            share_pool_in_out_alloc_time(m_flags);
        }

        //inside and outside the memory pool HB_MEM_USAGE_PRIV_HEAP_2_RESERVED
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_alloc_HB_MEM_USAGE_PRIV_HEAP_2_RESERVED){
            int64_t m_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
            share_pool_in_out_alloc_time(m_flags);
        }

        //inside and outside the memory pool HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT
        TEST_F(ClassHbmemPerformanceTest,hb_mem_empty_load_alloc_HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT){
            int64_t m_flags = HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
            share_pool_in_out_alloc_time(m_flags);
        }

        //import_buf_group_empty_load_yuv
        TEST_F(ClassHbmemPerformanceTest,import_buf_group_empty_load_yuv){
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            int32_t m_format = MEM_PIX_FMT_YUV420P;
            int32_t m_group_width[HB_MEM_MAXIMUM_GRAPH_BUF] = {1920,1920,1920,1920,1920,1920,1920,1920};
            int32_t m_group_height[HB_MEM_MAXIMUM_GRAPH_BUF] = {1080,1080,1080,1080,1080,1080,1080,1080};
            int32_t m_group_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_format,m_format,m_format,m_format,m_format,m_format,m_format,m_format};
            int64_t m_group_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags};
            int32_t m_group_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            int32_t m_group_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            uint32_t m_bitmap = 255;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(m_group_width,m_group_height,m_group_format,m_group_flags,m_group_stride,m_group_vstride,&g_graph_in_group,m_bitmap),0);
            gettimeofday(&g_start,NULL);
            EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_in_group, &g_graph_out_group),0);
            gettimeofday(&g_end,NULL);
            g_temp_0 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: yuv graph_buf_group import time = %f us",g_temp_0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_in_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_buf_group_empty_load_rgb
        TEST_F(ClassHbmemPerformanceTest,import_buf_group_empty_load_rgb){
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            int32_t m_format = MEM_PIX_FMT_RGB565;
            int32_t m_group_width[HB_MEM_MAXIMUM_GRAPH_BUF] = {1920,1920,1920,1920,1920,1920,1920,1920};
            int32_t m_group_height[HB_MEM_MAXIMUM_GRAPH_BUF] = {1080,1080,1080,1080,1080,1080,1080,1080};
            int32_t m_group_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_format,m_format,m_format,m_format,m_format,m_format,m_format,m_format};
            int64_t m_group_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags};
            int32_t m_group_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            int32_t m_group_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            uint32_t m_bitmap = 255;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(m_group_width,m_group_height,m_group_format,m_group_flags,m_group_stride,m_group_vstride,&g_graph_in_group,m_bitmap),0);
            gettimeofday(&g_start,NULL);
            EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_in_group, &g_graph_out_group),0);
            gettimeofday(&g_end,NULL);
            g_temp_0 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: rgb graph_buf_group import time = %f us",g_temp_0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_in_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_buf_group_empty_load_raw
        TEST_F(ClassHbmemPerformanceTest,import_buf_group_empty_load_raw){
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            int32_t m_format = MEM_PIX_FMT_RAW24;
            int32_t m_group_width[HB_MEM_MAXIMUM_GRAPH_BUF] = {1920,1920,1920,1920,1920,1920,1920,1920};
            int32_t m_group_height[HB_MEM_MAXIMUM_GRAPH_BUF] = {1080,1080,1080,1080,1080,1080,1080,1080};
            int32_t m_group_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_format,m_format,m_format,m_format,m_format,m_format,m_format,m_format};
            int64_t m_group_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags};
            int32_t m_group_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            int32_t m_group_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            uint32_t m_bitmap = 255;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(m_group_width,m_group_height,m_group_format,m_group_flags,m_group_stride,m_group_vstride,&g_graph_in_group,m_bitmap),0);
            gettimeofday(&g_start,NULL);
            EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_in_group, &g_graph_out_group),0);
            gettimeofday(&g_end,NULL);
            g_temp_0 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: raw graph_buf_group import time = %f us",g_temp_0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_in_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //thread: graph_buf_group import time
        static void *thread_graph_buf_group_import(void *arg){
            gettimeofday(&g_start,NULL);
            EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_in_group, &g_graph_out_group),0);
            gettimeofday(&g_end,NULL);
            g_temp_0 = g_end.tv_usec - g_start.tv_usec;
            test_info(TAG,"info: thread graph_buf_group import time = %f us",g_temp_0);
            EXPECT_EQ(hb_mem_free_buf(g_graph_out_group.graph_group[0].fd[0]),0);
            return NULL;
        }

        //import_buf_group_empty_load_thread
        TEST_F(ClassHbmemPerformanceTest,import_buf_group_empty_load_thread){
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            int32_t m_format = MEM_PIX_FMT_RAW24;
            int32_t m_group_width[HB_MEM_MAXIMUM_GRAPH_BUF] = {1920,1920,1920,1920,1920,1920,1920,1920};
            int32_t m_group_height[HB_MEM_MAXIMUM_GRAPH_BUF] = {1080,1080,1080,1080,1080,1080,1080,1080};
            int32_t m_group_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_format,m_format,m_format,m_format,m_format,m_format,m_format,m_format};
            int64_t m_group_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags};
            int32_t m_group_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            int32_t m_group_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            uint32_t m_bitmap = 255;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(m_group_width,m_group_height,m_group_format,m_group_flags,m_group_stride,m_group_vstride,&g_graph_in_group,m_bitmap),0);
            pthread_t m_pth;
            pthread_create(&m_pth, NULL, thread_graph_buf_group_import, NULL);
            pthread_join(m_pth,NULL);
            EXPECT_EQ(hb_mem_free_buf(g_graph_in_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_buf_group_empty_load_process
        TEST_F(ClassHbmemPerformanceTest,import_buf_group_empty_load_process){
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            int32_t m_format = MEM_PIX_FMT_RAW24;
            int32_t m_group_width[HB_MEM_MAXIMUM_GRAPH_BUF] = {1920,1920,1920,1920,1920,1920,1920,1920};
            int32_t m_group_height[HB_MEM_MAXIMUM_GRAPH_BUF] = {1080,1080,1080,1080,1080,1080,1080,1080};
            int32_t m_group_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_format,m_format,m_format,m_format,m_format,m_format,m_format,m_format};
            int64_t m_group_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags};
            int32_t m_group_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            int32_t m_group_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            uint32_t m_bitmap = 255;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(m_group_width,m_group_height,m_group_format,m_group_flags,m_group_stride,m_group_vstride,&g_graph_in_group,m_bitmap),0);
                creat_fifo(0,1);
                creat_fifo(1,0);
                op_fifo_graph_group(0,1,0,&g_graph_in_group);
                op_fifo_graph_group(1,0,1,&g_graph_out_group);
                EXPECT_EQ(hb_mem_free_buf(g_graph_in_group.graph_group[0].fd[0]),0);
            }
            else{
                op_fifo_graph_group(0,1,1,&g_graph_in_group);
                gettimeofday(&g_start,NULL);
                EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_in_group, &g_graph_out_group),0);
                gettimeofday(&g_end,NULL);
                g_temp_0 = g_end.tv_usec - g_start.tv_usec;
                test_info(TAG,"info: process graph_buf_group import time = %f us",g_temp_0);
                EXPECT_EQ(hb_mem_free_buf(g_graph_out_group.graph_group[0].fd[0]),0);
                op_fifo_graph_group(1,0,0,&g_graph_out_group);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }
    }
}
