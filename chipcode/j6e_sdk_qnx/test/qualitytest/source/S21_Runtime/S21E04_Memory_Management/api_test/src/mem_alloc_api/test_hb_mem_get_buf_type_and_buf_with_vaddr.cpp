/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>
#include <hb_mem_mgr.h>
#include <hb_mem_err.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>

#include "../include/common.h"

namespace hbmem_alloc_test{
	namespace test{
		// The fixture for testing class hb_lkof_init.
		class TestHbMemGetBufTypeAndBufWithVaddr: public :: testing::Test{
		protected:
			TestHbMemGetBufTypeAndBufWithVaddr(){
			// You can do set-up work for each test here.
			}
			~TestHbMemGetBufTypeAndBufWithVaddr(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t w = 1920, h = 1080;
			int32_t format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 4;
			uint64_t virt_addr = 1;
			uint64_t test_size = 0, start_virt = 0, total_size = 0;
			int64_t out_flags = 0;
			int32_t fd = 0;
			int32_t hbmem_num = 10;
			int32_t loop_time = 50;
			hb_mem_common_buf_t com_buf = {0, };
			hb_mem_common_buf_t convert_com_buf = {0, };
			hb_mem_graphic_buf_t graph_buf = {0, };
			hb_mem_graphic_buf_t convert_graph_buf = {0, };
			hb_mem_share_pool_t share_pool = {0, };
			hb_mem_buffer_type_t type = HB_MEM_BUFFER_TYPE_MAX;

			void check_graph_buf_change_com_buf(hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf, int32_t flags)
			{
				if (flags == 1) {
					ASSERT_EQ(com_buf->fd, graph_buf->fd[0]);
					ASSERT_EQ(com_buf->share_id, graph_buf->share_id[0]);
					ASSERT_EQ(com_buf->flags, graph_buf->flags);
					ASSERT_EQ(com_buf->size, graph_buf->size[0]);
					ASSERT_EQ(com_buf->virt_addr, graph_buf->virt_addr[0]);
					ASSERT_EQ(com_buf->phys_addr, graph_buf->phys_addr[0]);
					//ASSERT_EQ(com_buf->offset, graph_buf->offset[0]);
				} else {
					ASSERT_NE(com_buf->fd, graph_buf->fd[0]);
					ASSERT_NE(com_buf->share_id, graph_buf->share_id[0]);
					ASSERT_NE(com_buf->flags, graph_buf->flags);
					ASSERT_NE(com_buf->size, graph_buf->size[0]);
					ASSERT_NE(com_buf->virt_addr, graph_buf->virt_addr[0]);
					ASSERT_NE(com_buf->phys_addr, graph_buf->phys_addr[0]);
				}
			}

			void check_com_buf_change_graph_buf(hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf, int32_t flags)
			{
				if (flags == 1) {
					ASSERT_EQ(graph_buf->is_contig, 1);
				} else {
					ASSERT_EQ(graph_buf->is_contig, 0);
				}
				check_graph_buf_change_com_buf(com_buf, graph_buf, flags);
			}
		};

		//parameter test
		//vaddr is non null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, vaddr_non_null_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr, &type, &convert_com_buf, &convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_free_buf(convert_graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//vaddr is non null offest
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, vaddr_non_null_offest_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr + 1024,&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//vaddr is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, vaddr_null_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(0,&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//vaddr is illegal
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, vaddr_illegal_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr - 1,&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//type is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, type_null_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,NULL,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, com_null_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,NULL,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_free_buf(convert_graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, graph_null_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,NULL),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com/graph_buf is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, com_graph_null_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,NULL,NULL),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//loop_call_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, loop_call_com_buf){
			for (int i = 0; i < loop_time; i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
				EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),0);
				EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
				EXPECT_EQ(hb_mem_free_buf(convert_graph_buf.fd[0]), 0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//no_open_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, no_open_com_buf){
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
		}

		//no_alloc_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, no_alloc_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//continuous_get_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, continuous_get_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_free_buf(convert_graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//free_after_get_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, free_after_get_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//close_after_get_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, close_after_get_com_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//vaddr is non null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, vaddr_non_null_share_pool_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &share_pool),0);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)convert_graph_buf.virt_addr[0]),0);
			EXPECT_EQ(hb_mem_share_pool_destroy(share_pool.fd),0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//vaddr is non null offest
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, vaddr_non_null_offest_share_pool_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &share_pool),0);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr + 1024,&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
			EXPECT_EQ(hb_mem_share_pool_destroy(share_pool.fd),0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//type is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, type_null_share_pool_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &share_pool),0);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,NULL,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
			EXPECT_EQ(hb_mem_share_pool_destroy(share_pool.fd),0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, com_null_share_pool_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &share_pool),0);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,NULL,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)convert_graph_buf.virt_addr[0]),0);
			EXPECT_EQ(hb_mem_share_pool_destroy(share_pool.fd),0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, graph_null_share_pool_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &share_pool),0);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,NULL),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
			EXPECT_EQ(hb_mem_share_pool_destroy(share_pool.fd),0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com/graph_buf is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, com_graph_null_share_pool_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &share_pool),0);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,NULL,NULL),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
			EXPECT_EQ(hb_mem_share_pool_destroy(share_pool.fd),0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//loop_call_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, loop_call_share_pool_buf){
			for (int i = 0; i < loop_time; i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &share_pool),0);
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd,&com_buf),0);
				EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),0);
				EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
				EXPECT_EQ(hb_mem_share_pool_destroy(share_pool.fd),0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//flow test
		//no_open_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, no_open_share_pool_buf){
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
		}

		//no_alloc_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, no_alloc_share_pool_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//continuous_get_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, continuous_get_share_pool_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &share_pool),0);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_COMMON);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
			EXPECT_EQ(hb_mem_share_pool_destroy(share_pool.fd),0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//free_after_get_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, free_after_get_share_pool_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &share_pool),0);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
			EXPECT_EQ(hb_mem_share_pool_destroy(share_pool.fd),0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//close_after_get_com_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, close_after_get_share_pool_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &share_pool),0);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
			EXPECT_EQ(hb_mem_share_pool_destroy(share_pool.fd),0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr,&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//vaddr is non null with flag
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, vaddr_non_null_with_flag_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_GRAPHIC);
			EXPECT_EQ(hb_mem_free_buf(convert_com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//vaddr is non null with flag with offest
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, vaddr_non_null_with_flag_with_offest_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0] + 1024,&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_GRAPHIC);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//vaddr is non null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, vaddr_non_null_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//vaddr is non null with offest
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, vaddr_non_null_with_offest_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0] + 1024,&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//type is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, type_null_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],NULL,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, com_null_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,NULL,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_GRAPHIC);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, graph_null_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,NULL),0);
			EXPECT_EQ(hb_mem_free_buf(convert_com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph is null with offest
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, graph_null_with_offest_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0] + 1024,&type,&convert_com_buf,NULL),0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph is null with flag
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, graph_null_with_flag_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,NULL),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph is null with offest with flag
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, graph_null_with_offest_with_flag_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0] + 1024,&type,&convert_com_buf,NULL),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com/graph is null
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, com_graph_null_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,NULL,NULL),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//loop_call_graph_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, loop_call_graph_buf){
			for (int i = 0; i < loop_time; i++){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&graph_buf), 0);
				EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,&convert_graph_buf),0);
				EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_GRAPHIC);
				EXPECT_EQ(hb_mem_free_buf(convert_com_buf.fd), 0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}

		//no_open_graph_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, no_open_graph_buf){
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
		}

		//no_alloc_graph_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, no_alloc_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//continuous_get_graph_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, continuous_get_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_GRAPHIC);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_GRAPHIC);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,&convert_graph_buf),0);
			EXPECT_EQ(type,HB_MEM_BUFFER_TYPE_GRAPHIC);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//free_after_get_graph_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, free_after_get_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//close_after_get_graph_buf
		TEST_F(TestHbMemGetBufTypeAndBufWithVaddr, close_after_get_graph_buf){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w,h,format,flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&graph_buf), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0],&type,&convert_com_buf,&convert_graph_buf),HB_MEM_ERR_MODULE_NOT_FOUND);
		}
	}
}