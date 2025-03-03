/**
 * @file test_hbmem_stability.cpp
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
    namespace hbmem_stability_test{
        class ClassHbmemStabilityTest: public :: testing::Test{
        protected:
            ClassHbmemStabilityTest(){
            }
            ~ClassHbmemStabilityTest(){
            }
        };

        //continuous alloc and free com_buf
        TEST_F(ClassHbmemStabilityTest,hb_mem_continuous_alloc_free_buf){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            hb_mem_common_buf_t m_com_buf_2;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_pool_t m_pool;
            hb_mem_share_pool_t m_share_pool;
            hb_mem_graphic_buf_group_t m_graph_in_group;
            uint64_t m_size = 1024 * 1024 * 8;
            int32_t m_width = 1920;
            int32_t m_height = 1080;
            int32_t m_format = MEM_PIX_FMT_YUV420P;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            int32_t m_group_width[HB_MEM_MAXIMUM_GRAPH_BUF] = {1920,1920,1920,1920,1920,1920,1920,1920};
            int32_t m_group_height[HB_MEM_MAXIMUM_GRAPH_BUF] = {1080,1080,1080,1080,1080,1080,1080,1080};
            int32_t m_group_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_format,m_format,m_format,m_format,m_format,m_format,m_format,m_format};
            int64_t m_group_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags,m_flags};
            int32_t m_group_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            int32_t m_group_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
            uint32_t m_bitmap = 255;
            EXPECT_EQ(hb_mem_module_open(),0);
            struct timeval m_tv1;
			struct timeval m_tv2;
			gettimeofday(&m_tv1, NULL);
			test_info(TAG,"info: start_time second: %ld s\n", m_tv1.tv_sec);
            EXPECT_EQ(hb_mem_pool_create(m_size,m_flags,&m_pool),0);
            EXPECT_EQ(hb_mem_share_pool_create(1, m_size, m_flags, &m_share_pool),0);
            while(1){
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_alloc_graph_buf(m_width,m_height,m_format,m_flags,0,0,&m_graph_buf), 0);
                EXPECT_EQ(hb_mem_pool_alloc_buf(m_pool.fd,m_size,&m_com_buf_1),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf_2),0);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(m_group_width,m_group_height,m_group_format,m_group_flags,m_group_stride,m_group_vstride,&m_graph_in_group,m_bitmap),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_in_group.graph_group[0].fd[0]),0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf_2.virt_addr),0);
                EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf_1.virt_addr),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
                gettimeofday(&m_tv2, NULL);
				if ((m_tv2.tv_sec - m_tv1.tv_sec) > g_hbmem_num){
                    test_info(TAG,"info: m_tv2.tv_sec - m_tv1.tv_sec second: %ld s\n", m_tv2.tv_sec - m_tv1.tv_sec);
					break;
				}
            }
            EXPECT_EQ(hb_mem_pool_destroy(m_pool.fd),0);
            EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        void *dma_copy_pthread(void *arg){
            int m_date_flag = *(int *)arg;
            uint8_t m_vaddr_date = 22 + m_date_flag;
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            hb_mem_common_buf_t m_com_buf_2;
            hb_mem_common_buf_t m_com_buf_3;
            hb_mem_common_buf_t m_com_buf_4;
            uint64_t m_size = 1024 * 1024 * 8;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags | HB_MEM_USAGE_PRIV_HEAP_DMA,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD,&m_com_buf_1),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED,&m_com_buf_2),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD,&m_com_buf_3),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED,&m_com_buf_4),0);
            for(uint64_t i = 0; i < m_size; i++ ){
                m_com_buf_0.virt_addr[i] = m_vaddr_date+i;
            }
            for (int32_t i = 0; i < g_hbmem_num; i++){
                if(i%50 == 0){
                    test_info(TAG,"this is %d loop",i);
                }
                EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_com_buf_1.virt_addr,(uint64_t)m_com_buf_0.virt_addr,m_com_buf_0.size),0);
                EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_com_buf_2.virt_addr,(uint64_t)m_com_buf_1.virt_addr,m_com_buf_1.size),0);
                EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_com_buf_3.virt_addr,(uint64_t)m_com_buf_2.virt_addr,m_com_buf_2.size),0);
                EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_com_buf_4.virt_addr,(uint64_t)m_com_buf_3.virt_addr,m_com_buf_3.size),0);
                for(uint64_t i = 0; i < m_size; i++ ){
                    EXPECT_EQ(m_com_buf_0.virt_addr[i],m_com_buf_1.virt_addr[i]);
                    EXPECT_EQ(m_com_buf_1.virt_addr[i],m_com_buf_2.virt_addr[i]);
                    EXPECT_EQ(m_com_buf_2.virt_addr[i],m_com_buf_3.virt_addr[i]);
                    EXPECT_EQ(m_com_buf_3.virt_addr[i],m_com_buf_4.virt_addr[i]);
                    EXPECT_EQ(m_com_buf_4.virt_addr[i],m_com_buf_0.virt_addr[i]);
                    EXPECT_EQ(m_com_buf_4.virt_addr[i],uint8_t(m_vaddr_date+i));
                }
            }
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_1.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_2.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_3.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_4.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
            return NULL;
        }

        //continuous alloc and free com_buf
        TEST_F(ClassHbmemStabilityTest,hb_mem_continuous_dma_copy){
            pthread_t m_dma_copy[10];
            int m_date[10];
            for(int32_t m_i = 0;m_i < 10;m_i++){
                m_date[m_i] = m_i;
                pthread_create(&m_dma_copy[m_i], NULL, dma_copy_pthread, (void *)&m_date[m_i]);
            }
            for(int32_t m_i = 0;m_i < 10;m_i++){
                pthread_join(m_dma_copy[m_i],NULL);
            }
        }
    }
}
