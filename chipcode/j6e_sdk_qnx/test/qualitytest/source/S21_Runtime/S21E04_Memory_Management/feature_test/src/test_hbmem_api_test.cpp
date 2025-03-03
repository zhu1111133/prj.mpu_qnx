/**
 * @file test_hbmeg_api_fatigue_test.cpp
 * @author kun.xu (kun.xu@horizon.cc)
 * @brief hbmeg_pool_get_info process call
 * @date 2023-11-03
 * @copyright Copyright (c) 2023
 */

#include "gtest/gtest.h"
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>
#include "include/common.h"

namespace hbmem{
	namespace hbmem_api_fatigue_test{
		class ClassHbmemApiFatigueTest: public :: testing::Test{
			protected:
				ClassHbmemApiFatigueTest(){
				}
				~ClassHbmemApiFatigueTest(){
				}
			};
		static uint64_t g_size = 1024 * 1024 *10;
		static int32_t g_width = 1920;
		static int32_t g_height = 1080;
		static int32_t g_format = MEM_PIX_FMT_YUV422P;
		static int64_t g_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		static int32_t g_group_width[HB_MEM_MAXIMUM_GRAPH_BUF] = {1920,1920,1920,1920,1920,1920,1920,1920};
		static int32_t g_group_height[HB_MEM_MAXIMUM_GRAPH_BUF] = {1080,1080,1080,1080,1080,1080,1080,1080};
		static int32_t g_group_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {g_format,g_format,g_format,g_format,g_format,g_format,g_format,g_format};
		static int64_t g_group_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {g_flags,g_flags,g_flags,g_flags,g_flags,g_flags,g_flags,g_flags};
		static int32_t g_group_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
		static int32_t g_group_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
		static uint32_t g_bitmap = 255;

		//get version
		TEST_F(ClassHbmemApiFatigueTest,get_version){
			uint32_t m_major,m_minor,m_patch;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_get_version(&m_major,&m_minor,&m_patch),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_alloc_com_buf_0
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_alloc_com_buf_0){
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_alloc_com_buf_1
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_alloc_com_buf_1){
			hb_mem_common_buf_t m_com_buf[g_hbmem_num];
			EXPECT_EQ(hb_mem_module_open(), 0);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size / 10,g_flags,&m_com_buf[m_i]),0);
			}
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_free_buf(m_com_buf[m_i].fd),0);
			}
			EXPECT_EQ(hb_mem_module_close(),0);
		}

		//hb_mem_get_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_get_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_get_com_buf(m_com_buf.fd,&m_com_get_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_alloc_graph_buf_0
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_alloc_graph_buf_0){
			hb_mem_graphic_buf_t m_graph_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_alloc_graph_buf_1
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_alloc_graph_buf_1){
			hb_mem_graphic_buf_t m_graph_buf[g_hbmem_num];
			EXPECT_EQ(hb_mem_module_open(), 0);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf[m_i]),0);
			}
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf[m_i].fd[0]),0);
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//hb_mem_get_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_get_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_get_graph_buf(m_graph_buf.fd[0],&m_graph_get_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_free_buf_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_free_buf_com_buf){
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_free_buf_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_free_buf_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RGB565,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_invalidate_buf_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_invalidate_buf_com_buf){
			hb_mem_common_buf_t m_com_buf;
			EXPECT_EQ(hb_mem_module_open(), 0);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_CACHED,&m_com_buf),0);
				EXPECT_EQ(hb_mem_invalidate_buf(m_com_buf.fd,0,m_com_buf.size),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_invalidate_buf_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_invalidate_buf_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_CACHED,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_invalidate_buf(m_graph_buf.fd[0],0,m_graph_buf.size[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_flush_buf_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_flush_buf_com_buf){
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_CACHED,&m_com_buf),0);
				EXPECT_EQ(hb_mem_flush_buf(m_com_buf.fd,0,m_com_buf.size),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_flush_buf_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_flush_buf_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_CACHED,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_flush_buf(m_graph_buf.fd[0],0,m_graph_buf.size[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_is_valid_buf_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_is_valid_buf_com_buf){
			hb_mem_common_buf_t m_com_buf;
			int32_t m_valid;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)m_com_buf.virt_addr,m_com_buf.size,&m_valid),0);
				EXPECT_EQ(m_valid,1);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_is_valid_buf_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_is_valid_buf_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			int32_t m_valid;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)m_graph_buf.virt_addr[0],m_graph_buf.size[0],&m_valid),0);
				EXPECT_EQ(m_valid,1);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_phys_addr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_phys_addr_com_buf){
			hb_mem_common_buf_t m_com_buf;
			uint64_t m_phys_addr;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_get_phys_addr((uint64_t)m_com_buf.virt_addr,&m_phys_addr),0);
				EXPECT_EQ(m_com_buf.phys_addr,m_phys_addr);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_phys_addr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_phys_addr_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			uint64_t m_phys_addr;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_phys_addr((uint64_t)m_graph_buf.virt_addr[m_j],&m_phys_addr),0);
					EXPECT_EQ(m_graph_buf.phys_addr[m_j],m_phys_addr);
				}
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_info_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_info_com_buf){
			hb_mem_common_buf_t m_com_buf;
			uint64_t m_start, m_size;
			int64_t m_flags;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)m_com_buf.virt_addr,&m_start,&m_size,&m_flags),0);
				EXPECT_EQ((uint64_t)m_com_buf.virt_addr,m_start);
				EXPECT_EQ(m_com_buf.size,m_size);
				EXPECT_EQ(m_com_buf.flags,m_flags);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_info_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_info_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			uint64_t m_start, m_size;
			int64_t m_flags;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_info((uint64_t)m_graph_buf.virt_addr[m_j],&m_start,&m_size,&m_flags),0);
					EXPECT_EQ((uint64_t)m_graph_buf.virt_addr[m_j],m_start);
					EXPECT_EQ(m_graph_buf.size[m_j],m_size);
				}
				EXPECT_EQ(m_graph_buf.flags,m_flags);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_invalidate_buf_with_vaddr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_invalidate_buf_with_vaddr_com_buf){
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_CACHED,&m_com_buf),0);
				EXPECT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)m_com_buf.virt_addr,m_com_buf.size),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_invalidate_buf_with_vaddr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_invalidate_buf_with_vaddr_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_CACHED,0,0,&m_graph_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[m_j],m_graph_buf.size[m_j]),0);
				}
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_flush_buf_with_vaddr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_flush_buf_with_vaddr_com_buf){
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_CACHED,&m_com_buf),0);
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)m_com_buf.virt_addr,m_com_buf.size),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_flush_buf_with_vaddr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_flush_buf_with_vaddr_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_CACHED,0,0,&m_graph_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[m_j],m_graph_buf.size[m_j]),0);
				}
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_free_buf_with_vaddr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_free_buf_with_vaddr_com_buf){
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_free_buf_with_vaddr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_free_buf_with_vaddr_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RGB565,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_com_buf_with_vaddr
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_com_buf_with_vaddr){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_get_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_com_get_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//get hb_mem_get_graph_buf_with_vaddr
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_graph_buf_with_vaddr){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_get_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[m_j],&m_graph_get_buf),0);
				}
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_type_with_vaddr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_type_with_vaddr_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_buffer_type_t m_type;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_type),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_type_with_vaddr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_type_with_vaddr_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_buffer_type_t m_type;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)m_graph_buf.virt_addr[m_j],&m_type),0);
				}
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_type_with_vaddr_share_pool_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_type_with_vaddr_share_pool_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_buffer_type_t m_type;
			hb_mem_share_pool_t m_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(10,g_size,g_flags,&m_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_pool.fd,&m_com_buf),0);
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_type),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_import_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_import_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_share_info_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_share_info_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_client_cnt;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_get_share_info(m_com_buf.fd,&m_share_client_cnt),0);
				EXPECT_EQ(m_share_client_cnt,2);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_share_info_with_vaddr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_share_info_with_vaddr_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_client_cnt;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_share_client_cnt),0);
				EXPECT_EQ(m_share_client_cnt,2);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_wait_share_status_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_wait_share_status_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_client_cnt = 2;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_wait_share_status(m_com_buf.fd,m_share_client_cnt,0),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_wait_share_status_with_vaddr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_wait_share_status_with_vaddr_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_client_cnt = 2;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)m_com_buf.virt_addr,m_share_client_cnt,0),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_import_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_import_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			EXPECT_EQ(hb_mem_module_open(), 0);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[1]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//hb_mem_get_share_info_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_share_info_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			int32_t m_share_client_cnt;
			EXPECT_EQ(hb_mem_module_open(), 0);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_share_info(m_graph_buf.fd[m_j],&m_share_client_cnt),0);
					EXPECT_EQ(m_share_client_cnt,2);
				}
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[2]),0);
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//hb_mem_get_share_info_with_vaddr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_share_info_with_vaddr_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			int32_t m_share_client_cnt;
			EXPECT_EQ(hb_mem_module_open(), 0);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)m_graph_buf.virt_addr[m_j],&m_share_client_cnt),0);
					EXPECT_EQ(m_share_client_cnt,2);
				}
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[2]),0);
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//hb_mem_wait_share_status_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_wait_share_status_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			int32_t m_share_client_cnt = 2;
			EXPECT_EQ(hb_mem_module_open(), 0);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_share_status((uint64_t)m_graph_buf.fd[m_j],m_share_client_cnt,0),0);
				}
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[2]),0);
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//hb_mem_wait_share_status_with_vaddr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_wait_share_status_with_vaddr_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			int32_t m_share_client_cnt = 2;
			EXPECT_EQ(hb_mem_module_open(), 0);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)m_graph_buf.virt_addr[m_j],m_share_client_cnt,0),0);
				}
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[2]),0);
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//hb_mem_create_buf_queue
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_create_buf_queue){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_buf_queue_t m_queue;
			m_queue.count=g_hbmem_num;
			m_queue.item_size=sizeof(m_com_buf);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_create_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_destroy_buf_queue
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_destroy_buf_queue){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_buf_queue_t m_queue;
			m_queue.count=g_hbmem_num;
			m_queue.item_size=sizeof(m_com_buf);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_create_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dequeue_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dequeue_buf){
			hb_mem_buf_queue_t m_queue;
			int32_t m_slot;
			hb_mem_common_buf_t m_com_buf;
			m_queue.count=P_OR_T_NUM;
			m_queue.item_size=sizeof(m_com_buf);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_create_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_dequeue_buf(&m_queue,&m_slot,(void *)&m_com_buf,0),0);
				EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_queue_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_queue_buf){
			hb_mem_buf_queue_t m_queue;
			int32_t m_slot;
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_dq_com_buf;
			m_queue.count=P_OR_T_NUM;
			m_queue.item_size=sizeof(m_com_buf);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_create_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_dequeue_buf(&m_queue,&m_slot,(void *)&m_dq_com_buf,0),0);
				EXPECT_EQ(hb_mem_queue_buf(&m_queue,m_slot,(void *)&m_com_buf),0);
				EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_request_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_request_buf){
			hb_mem_buf_queue_t m_queue;
			int32_t m_slot;
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_dq_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			m_queue.count=P_OR_T_NUM;
			m_queue.item_size=sizeof(m_com_buf);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_create_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_dequeue_buf(&m_queue,&m_slot,(void *)&m_dq_com_buf,0),0);
				EXPECT_EQ(hb_mem_queue_buf(&m_queue,m_slot,(void *)&m_com_buf),0);
				EXPECT_EQ(hb_mem_request_buf(&m_queue,&m_slot,(void *)&m_com_out_buf,0),0);
				EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_release_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_release_buf){
			hb_mem_buf_queue_t m_queue;
			int32_t m_slot;
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_dq_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			m_queue.count=P_OR_T_NUM;
			m_queue.item_size=sizeof(m_com_buf);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_create_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_dequeue_buf(&m_queue,&m_slot,(void *)&m_dq_com_buf,0),0);
				EXPECT_EQ(hb_mem_queue_buf(&m_queue,m_slot,(void *)&m_com_buf),0);
				EXPECT_EQ(hb_mem_request_buf(&m_queue,&m_slot,(void *)&m_com_out_buf,0),0);
				EXPECT_EQ(hb_mem_release_buf(&m_queue,m_slot),0);
				EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_cancel_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_cancel_buf){
			hb_mem_buf_queue_t m_queue;
			int32_t m_slot;
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_dq_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			m_queue.count=P_OR_T_NUM;
			m_queue.item_size=sizeof(m_com_buf);
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_create_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_dequeue_buf(&m_queue,&m_slot,(void *)&m_dq_com_buf,0),0);
				EXPECT_EQ(hb_mem_queue_buf(&m_queue,m_slot,(void *)&m_com_buf),0);
				EXPECT_EQ(hb_mem_request_buf(&m_queue,&m_slot,(void *)&m_com_out_buf,0),0);
				EXPECT_EQ(hb_mem_cancel_buf(&m_queue,m_slot),0);
				EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_pool_create
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_pool_create){
			hb_mem_pool_t m_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&m_pool),0);
				EXPECT_EQ(hb_mem_pool_destroy(m_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_pool_destroy
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_pool_destroy){
			hb_mem_pool_t m_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&m_pool),0);
				EXPECT_EQ(hb_mem_pool_destroy(m_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_pool_alloc_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_pool_alloc_buf){
			hb_mem_pool_t m_pool;
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&m_pool),0);
				EXPECT_EQ(hb_mem_pool_alloc_buf(m_pool.fd,g_size,&m_com_buf),0);
				EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_pool_destroy(m_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_pool_free_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_pool_free_buf){
			hb_mem_pool_t m_pool;
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&m_pool),0);
				EXPECT_EQ(hb_mem_pool_alloc_buf(m_pool.fd,g_size,&m_com_buf),0);
				EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_pool_destroy(m_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_pool_get_info
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_pool_get_info){
			hb_mem_pool_t m_pool;
			hb_mem_pool_t m_pool_get;
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&m_pool),0);
				EXPECT_EQ(hb_mem_pool_alloc_buf(m_pool.fd,g_size,&m_com_buf),0);
				EXPECT_EQ(hb_mem_pool_get_info(m_pool.fd,&m_pool_get),0);
				EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_pool_destroy(m_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_share_pool_create
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_share_pool_create){
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_share_pool_destroy
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_share_pool_destroy){
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_share_pool_alloc_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_share_pool_alloc_buf){
			hb_mem_share_pool_t m_share_pool;
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_share_pool_free_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_share_pool_free_buf){
			hb_mem_share_pool_t m_share_pool;
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_share_pool_get_info
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_share_pool_get_info){
			hb_mem_share_pool_t m_share_pool;
			hb_mem_share_pool_t m_share_pool_get;
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
				EXPECT_EQ(hb_mem_share_pool_get_info(m_share_pool.fd,&m_share_pool_get),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buffer_process_info
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buffer_process_info){
			int32_t m_pid[P_OR_T_NUM];
			int32_t m_ret_num;
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_get_buffer_process_info((uint64_t)m_com_buf.virt_addr,m_pid,16,&m_ret_num),0);
				EXPECT_EQ(m_ret_num,1);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buffer_process_info_with_share_id
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buffer_process_info_with_share_id){
			int32_t m_pid[P_OR_T_NUM];
			int32_t m_ret_num;
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(m_com_buf.share_id,m_pid,16,&m_ret_num),0);
				EXPECT_EQ(m_ret_num,1);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_inc_com_buf_consume_cnt
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_inc_com_buf_consume_cnt){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_inc_graph_buf_consume_cnt
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_inc_graph_buf_consume_cnt){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_out_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dec_consume_cnt_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dec_consume_cnt_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dec_consume_cnt_with_vaddr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dec_consume_cnt_with_vaddr_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_out_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_consume_info_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_consume_info_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_consume_cnt;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_get_consume_info(m_com_buf.fd,&m_share_consume_cnt),0);
				EXPECT_EQ(m_share_consume_cnt,1);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_consume_info_with_vaddr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_consume_info_with_vaddr_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_consume_cnt;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_share_consume_cnt),0);
				EXPECT_EQ(m_share_consume_cnt,1);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_wait_consume_status_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_wait_consume_status_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_consume_cnt = 1;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_wait_consume_status(m_com_buf.fd,m_share_consume_cnt,0),0);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_wait_consume_status_with_vaddr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_wait_consume_status_with_vaddr_com_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_consume_cnt = 1;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_com_buf.virt_addr,m_share_consume_cnt,0),0);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dec_consume_cnt_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dec_consume_cnt_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_out_buf),0);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dec_consume_cnt_with_vaddr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dec_consume_cnt_with_vaddr_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_out_buf),0);
				EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_graph_out_buf.virt_addr[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_consume_info_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_consume_info_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			int32_t m_share_consume_cnt;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_out_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info(m_graph_out_buf.fd[m_j],&m_share_consume_cnt),0);
					EXPECT_EQ(m_share_consume_cnt,1);
				}
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_consume_info_with_vaddr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_consume_info_with_vaddr_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			int32_t m_share_consume_cnt;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_out_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)m_graph_out_buf.virt_addr[m_j],&m_share_consume_cnt),0);
					EXPECT_EQ(m_share_consume_cnt,1);
				}
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_wait_consume_status_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_wait_consume_status_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			int32_t m_share_consume_cnt = 1;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_out_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_consume_status(m_graph_out_buf.fd[m_j],m_share_consume_cnt,0),0);
				}
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_wait_consume_status_with_vaddr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_wait_consume_status_with_vaddr_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_t m_graph_out_buf;
			int32_t m_share_consume_cnt = 1;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_graph_out_buf),0);
				EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&m_graph_out_buf),0);
				for (int32_t m_j = 0; m_j < m_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_graph_out_buf.virt_addr[m_j],m_share_consume_cnt,0),0);
				}
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_out_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_inc_com_buf_consume_cnt_share_pool
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_inc_com_buf_consume_cnt_share_pool){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dec_consume_cnt_share_pool_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dec_consume_cnt_share_pool_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dec_consume_cnt_with_vaddr_share_pool_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dec_consume_cnt_with_vaddr_share_pool_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)m_com_out_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_consume_info_share_pool_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_consume_info_share_pool_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_consume_cnt;
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_get_consume_info(m_com_buf.fd,&m_share_consume_cnt),0);
				EXPECT_EQ(m_share_consume_cnt,1);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_consume_info_with_vaddr_share_pool_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_consume_info_with_vaddr_share_pool_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_consume_cnt;
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_share_consume_cnt),0);
				EXPECT_EQ(m_share_consume_cnt,1);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_wait_consume_status_share_pool_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_wait_consume_status_share_pool_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_consume_cnt = 1;
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_wait_consume_status(m_com_buf.fd,m_share_consume_cnt,0),0);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_wait_consume_status_with_vaddr_share_pool_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_wait_consume_status_with_vaddr_share_pool_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_common_buf_t m_com_out_buf;
			int32_t m_share_consume_cnt = 1;
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
				EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&m_com_out_buf),0);
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)m_com_buf.virt_addr,m_share_consume_cnt,0),0);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_out_buf.fd),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_type_and_buf_with_vaddr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_type_and_buf_with_vaddr_com_buf){
			hb_mem_common_buf_t m_com_buf_0;
			hb_mem_common_buf_t m_com_buf_1;
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_buffer_type_t m_type;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_0),0);
				EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)m_com_buf_0.virt_addr, &m_type, &m_com_buf_1, &m_graph_buf),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_type_and_buf_with_vaddr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_type_and_buf_with_vaddr_graph_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_graphic_buf_t m_graph_buf_0;
			hb_mem_graphic_buf_t m_graph_buf_1;
			hb_mem_buffer_type_t m_type;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&m_graph_buf_0),0);
				EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)m_graph_buf_0.virt_addr[0], &m_type, &m_com_buf, &m_graph_buf_1),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_type_and_buf_with_vaddr_share_pool_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_type_and_buf_with_vaddr_share_pool_buf){
			hb_mem_common_buf_t m_com_buf_0;
			hb_mem_common_buf_t m_com_buf_1;
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_buffer_type_t m_type;
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf_0),0);
				EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)m_com_buf_0.virt_addr, &m_type, &m_com_buf_1, &m_graph_buf),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf_0.virt_addr),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_alloc_graph_buf_group
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_alloc_graph_buf_group){
			hb_mem_graphic_buf_group_t m_buf_group;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_buf_group,g_bitmap),0);
				EXPECT_EQ(hb_mem_free_buf(m_buf_group.graph_group[0].fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_import_graph_buf_group
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_import_graph_buf_group){
			uint32_t g_bitmap = 255;
			hb_mem_graphic_buf_group_t m_buf_group_0;
			hb_mem_graphic_buf_group_t m_buf_group_1;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_buf_group_0,g_bitmap),0);
				EXPECT_EQ(hb_mem_import_graph_buf_group(&m_buf_group_0, &m_buf_group_1),0);
				EXPECT_EQ(hb_mem_free_buf(m_buf_group_0.graph_group[0].fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_buf_group_1.graph_group[0].fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_graph_buf_group
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_graph_buf_group){
			hb_mem_graphic_buf_group_t m_buf_group_0;
			hb_mem_graphic_buf_group_t m_buf_group_1;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_buf_group_0,g_bitmap),0);
				EXPECT_EQ(hb_mem_get_graph_buf_group(m_buf_group_0.graph_group[0].fd[0], &m_buf_group_1),0);
				EXPECT_EQ(hb_mem_free_buf(m_buf_group_0.graph_group[0].fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_graph_buf_group_with_vaddr
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_graph_buf_group_with_vaddr){
			hb_mem_graphic_buf_group_t m_buf_group_0;
			hb_mem_graphic_buf_group_t m_buf_group_1;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_buf_group_0,g_bitmap),0);
				EXPECT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)m_buf_group_0.graph_group[0].virt_addr[0], &m_buf_group_1),0);
				EXPECT_EQ(hb_mem_free_buf(m_buf_group_0.graph_group[0].fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_inc_graph_buf_group_consume_cnt
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_inc_graph_buf_group_consume_cnt){
			hb_mem_graphic_buf_group_t m_buf_group_0;
			hb_mem_graphic_buf_group_t m_buf_group_1;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_buf_group_0,g_bitmap),0);
				EXPECT_EQ(hb_mem_import_graph_buf_group(&m_buf_group_0, &m_buf_group_1),0);
				EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&m_buf_group_0),0);
				EXPECT_EQ(hb_mem_dec_consume_cnt(m_buf_group_0.graph_group[0].fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_buf_group_0.graph_group[0].fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_buf_group_1.graph_group[0].fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_and_type_with_vaddr_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_and_type_with_vaddr_com_buf){
			hb_mem_common_buf_t m_com_buf_0;
			hb_mem_common_buf_t m_com_buf_1;
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_group_t m_buf_group;
			hb_mem_buffer_type_t m_type;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_0),0);
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)m_com_buf_0.virt_addr, &m_type, &m_com_buf_1,&m_graph_buf, &m_buf_group),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_and_type_with_vaddr_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_and_type_with_vaddr_graph_buf){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_graphic_buf_t m_graph_buf_0;
			hb_mem_graphic_buf_t m_graph_buf_1;
			hb_mem_graphic_buf_group_t m_buf_group;
			hb_mem_buffer_type_t m_type;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf_0),0);
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)m_graph_buf_0.virt_addr[0], &m_type, &m_com_buf, &m_graph_buf_1, &m_buf_group),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf_0.fd[1]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_and_type_with_vaddr_share_pool_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_and_type_with_vaddr_share_pool_buf){
			hb_mem_common_buf_t m_com_buf_0;
			hb_mem_common_buf_t m_com_buf_1;
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_buffer_type_t m_type;
			hb_mem_graphic_buf_group_t m_buf_group;
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf_0),0);
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)m_com_buf_0.virt_addr, &m_type, &m_com_buf_1, &m_graph_buf, &m_buf_group),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf_1.virt_addr),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_get_buf_and_type_with_vaddr_graph_buf_group
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_get_buf_and_type_with_vaddr_graph_buf_group){
			hb_mem_common_buf_t m_com_buf;
			hb_mem_graphic_buf_t m_graph_buf;
			hb_mem_graphic_buf_group_t m_buf_group_0;
			hb_mem_graphic_buf_group_t m_buf_group_1;
			hb_mem_buffer_type_t m_type;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_buf_group_0,g_bitmap),0);
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)m_buf_group_0.graph_group[0].virt_addr[0], &m_type, &m_com_buf, &m_graph_buf, &m_buf_group_1),0);
				EXPECT_EQ(hb_mem_free_buf(m_buf_group_0.graph_group[7].fd[2]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dma_copy_com_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dma_copy_com_buf){
			hb_mem_common_buf_t m_com_buf_0;
			hb_mem_common_buf_t m_com_buf_1;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_0),0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_1),0);
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_com_buf_1.virt_addr, (uint64_t)m_com_buf_0.virt_addr, m_com_buf_0.size),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf_1.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dma_copy_graph_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dma_copy_graph_buf){
			hb_mem_graphic_buf_t m_graph_buf_0;
			hb_mem_graphic_buf_t m_graph_buf_1;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf_0),0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf_1),0);
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_graph_buf_1.virt_addr[0], (uint64_t)m_graph_buf_0.virt_addr[0], m_graph_buf_0.size[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf_0.fd[0]),0);
				EXPECT_EQ(hb_mem_free_buf(m_graph_buf_1.fd[0]),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dma_copy_share_pool_buf
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dma_copy_share_pool_buf){
			hb_mem_common_buf_t m_com_buf_0;
			hb_mem_common_buf_t m_com_buf_1;
			hb_mem_share_pool_t m_share_pool;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&m_share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf_0),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf_1),0);
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_com_buf_1.virt_addr, (uint64_t)m_com_buf_0.virt_addr, m_com_buf_0.size),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf_0.virt_addr),0);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf_1.virt_addr),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_import_com_buf_with_paddr
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_import_com_buf_with_paddr){
			hb_mem_common_buf_t m_com_buf_0;
			hb_mem_common_buf_t m_com_buf_1;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_0),0);
				EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
				EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_inc_user_consume_cnt
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_inc_user_consume_cnt){
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dec_user_consume_cnt
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dec_user_consume_cnt){
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_inc_user_consume_cnt(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_dec_user_consume_cnt(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_inc_user_consume_cnt_with_vaddr
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_inc_user_consume_cnt_with_vaddr){
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//hb_mem_dec_user_consume_cnt_with_vaddr
		TEST_F(ClassHbmemApiFatigueTest,hb_mem_dec_user_consume_cnt_with_vaddr){
			hb_mem_common_buf_t m_com_buf;
			for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
				EXPECT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
				EXPECT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}
    }
}
