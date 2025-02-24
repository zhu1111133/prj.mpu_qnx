/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>
#include <hb_mem_mgr.h>
#include <hb_mem_err.h>
#include <getopt.h>
#include <stdint.h>
#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include "../include/common.h"

namespace hb_mem_share_test{
        namespace test{

		class TestHbMemImportComBuf: public :: testing::Test{
		protected:
			TestHbMemImportComBuf(){
				// You can do set-up work for each test here.
			}
			~TestHbMemImportComBuf(){
				// You can do clean-up work that doesn't throw exceptions here.
			}

			uint64_t size = 1024 * 1024 * 4;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			hb_mem_common_buf_t alloc_out_buf = {0, };
			hb_mem_common_buf_t in_buf = {0, };
			hb_mem_common_buf_t out_buf = {0, };
			int32_t hb_com_fd = 0;
			int32_t hb_com_share_id = 0;
			uint64_t hb_com_virt_addr = 0, hb_com_phys_addr = 0;
			int32_t hbmem_num = 10;

			//open mem_module and alloc_com_buf
			void MySetUp(){
				hb_mem_module_open();
				hb_mem_alloc_com_buf(size,flags,&alloc_out_buf);
			}
			//free and close
			void MyFreeAndClose(int32_t fd){
				hb_mem_free_buf(fd);
				hb_mem_module_close();
			}

			void setup_share(uint32_t m_open,uint32_t m_alloc){
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					EXPECT_EQ(hb_mem_alloc_com_buf(size,flags,&in_buf),0);
				}
			}

			void teardown_share(uint32_t m_close,uint32_t m_free){
				if (m_free == 1){
					EXPECT_EQ(hb_mem_free_buf(in_buf.fd),0);
				}
				if (m_close == 1){
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}

			void my_compare_import_common_buf(hb_mem_common_buf_t *in_buf,
				hb_mem_common_buf_t *out_buf)
			{
				ASSERT_EQ(in_buf->share_id, out_buf->share_id);
				ASSERT_EQ(in_buf->flags, out_buf->flags);
				ASSERT_EQ(in_buf->size, out_buf->size);
				
				ASSERT_EQ(in_buf->phys_addr, out_buf->phys_addr);
				ASSERT_EQ(in_buf->offset, out_buf->offset);
			}

			void compare_import_common_buf(hb_mem_common_buf_t *in_buf,
					hb_mem_common_buf_t *out_buf)
			{
				ASSERT_NE(in_buf->fd, out_buf->fd); // It may be same in differe process
				ASSERT_EQ(in_buf->share_id, out_buf->share_id);
				ASSERT_EQ(in_buf->flags, out_buf->flags);
				ASSERT_EQ(in_buf->size, out_buf->size);
				ASSERT_NE(in_buf->virt_addr, out_buf->virt_addr); // It may be same in differe process
				ASSERT_EQ(in_buf->phys_addr, out_buf->phys_addr);
				ASSERT_EQ(in_buf->offset, out_buf->offset);
			}
		};



		// Tests for hb_mem_import_com_buf normal
		TEST_F(TestHbMemImportComBuf, hbmem_import_com_buf_normal){
			test_api_func_case("hbmem_import_com_buf_normal");
			MySetUp();
			
			EXPECT_EQ(hb_mem_import_com_buf(&alloc_out_buf,&out_buf), 0);
			// compare_import_common_buf(&in_buf,&out_buf);
			MyFreeAndClose(alloc_out_buf.fd);
		}

		// Test for in_buf fd,软件不对fd校验，所以fd有效或者无效，返回值都是0
		TEST_F(TestHbMemImportComBuf,hbmem_import_com_buf_inbuf_fd){
			test_api_func_case("hbmem_import_com_buf_inbuf_fd");
			MySetUp();
			in_buf = alloc_out_buf;               
			in_buf.fd = hb_com_fd;
			printf("in_buf.fd = %d\n",in_buf.fd);               
			EXPECT_EQ(hb_mem_import_com_buf(&in_buf,&out_buf), 0);
			compare_import_common_buf(&in_buf,&out_buf);
			MyFreeAndClose(alloc_out_buf.fd);
		}

		//Test for in_buf share_id  
		TEST_F(TestHbMemImportComBuf,hb_mem_import_com_buf_inbuf_shareid){
			test_api_func_case("hb_mem_import_com_buf_inbuf_shareid");
			MySetUp();
			in_buf = alloc_out_buf;
			alloc_out_buf.share_id = hb_com_share_id;
			printf("alloc_out_buf.share_id = %d\n",alloc_out_buf.share_id);
			// printf("in_buf.share_id = %d\n",in_buf.share_id);
			if(in_buf.share_id != alloc_out_buf.share_id){
				EXPECT_EQ(hb_mem_import_com_buf(&alloc_out_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			}else{
				EXPECT_EQ(hb_mem_import_com_buf(&alloc_out_buf,&out_buf), 0);
			}
			// compare_import_common_buf(&in_buf,&out_buf);
			MyFreeAndClose(alloc_out_buf.fd);
		}

		//Test for in_buf size= length -1
		TEST_F(TestHbMemImportComBuf,hbmem_import_com_buf_inbuf_size_subtract_1){
			test_api_func_case("hbmem_import_com_buf_inbuf_size_subtract_1");
			MySetUp();
			//test for in_buf_size
			// in_buf = alloc_out_buf;
			alloc_out_buf.size = alloc_out_buf.size - 1;
			EXPECT_EQ(hb_mem_import_com_buf(&alloc_out_buf,&out_buf), 0);
			compare_import_common_buf(&alloc_out_buf,&out_buf);
			MyFreeAndClose(alloc_out_buf.fd);
		}

		//Test for in_buf virt_addr 软件不对虚拟地址和fd进行验证，所以虚拟地址不论为多少，都返回0
		TEST_F(TestHbMemImportComBuf,hbmem_import_com_buf_inbuf_virt_addr){
			test_api_func_case("hbmem_import_com_buf_inbuf_virt_addr");
			MySetUp();
			// in_buf = alloc_out_buf;
			alloc_out_buf.virt_addr = (uint8_t*)hb_com_virt_addr;
			printf("alloc_out_buf.virt_addr = %ld\n",(uint64_t)alloc_out_buf.virt_addr);
			EXPECT_EQ(hb_mem_import_com_buf(&alloc_out_buf,&out_buf), 0);
			compare_import_common_buf(&alloc_out_buf,&out_buf);
			MyFreeAndClose(alloc_out_buf.fd);
		}

		//Test for in_buf phys_addr  物理地址不可改，一改就return 错误码
		TEST_F(TestHbMemImportComBuf,hbmem_import_com_buf_inbuf_phys_addr){
			test_api_func_case("hbmem_import_com_buf_inbuf_phys_addr");
			MySetUp();
			
			alloc_out_buf.phys_addr = hb_com_phys_addr;
			printf("alloc_out_buf.phys_addr = %ld\n",(uint64_t)alloc_out_buf.phys_addr);
			EXPECT_EQ(hb_mem_import_com_buf(&alloc_out_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose(alloc_out_buf.fd);
		}

		//Test for in_buf offset 
		TEST_F(TestHbMemImportComBuf,hbmem_import_com_buf_inbuf_offset){
			test_api_func_case("hbmem_import_com_buf_inbuf_offset");
			MySetUp();
			in_buf = alloc_out_buf;
			in_buf.offset = 1;
			// alloc_out_buf.offset = hb_com_offset;
			printf("in_buf.offset = %ld\n",in_buf.offset);
			if (in_buf.offset < alloc_out_buf.size)
			{
				EXPECT_EQ(hb_mem_import_com_buf(&in_buf,&out_buf), 0);
				compare_import_common_buf(&in_buf,&out_buf);
			}else{
				EXPECT_EQ(hb_mem_import_com_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
				
			}
			
			MyFreeAndClose(alloc_out_buf.fd);
		}

		//Test for in_buf is null
		TEST_F(TestHbMemImportComBuf,hbmem_import_in_buf_null){
			test_api_func_case("hbmem_import_com_buf_null");
			MySetUp();
			EXPECT_EQ(hb_mem_import_com_buf(NULL,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose(alloc_out_buf.fd);
		}
		//Test for out_buf is null
		TEST_F(TestHbMemImportComBuf,hbmem_import_out_buf_null){
			test_api_func_case("hbmem_import_com_buf_null");
			MySetUp();
			
			ASSERT_EQ(hb_mem_import_com_buf(&alloc_out_buf, NULL), HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose(alloc_out_buf.fd);
		}

		//flow test
		//no open 
		TEST_F(TestHbMemImportComBuf,hbmem_noopen){
			EXPECT_EQ(hb_mem_import_com_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
		}

		//all flow path loop call
		TEST_F(TestHbMemImportComBuf,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1);
				EXPECT_EQ(hb_mem_import_com_buf(&in_buf,&out_buf), 0);
				compare_import_common_buf(&in_buf,&out_buf);            
				teardown_share(1,1);
			}
		}

		//no alloc
		TEST_F(TestHbMemImportComBuf,hbmem_noalloc){
			setup_share(1,0);
			EXPECT_EQ(hb_mem_import_com_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);         
			teardown_share(1,0);
		}

		//continuous import 
		TEST_F(TestHbMemImportComBuf,hbmem_continuous_import){
			setup_share(1,1);
			EXPECT_EQ(hb_mem_import_com_buf(&in_buf,&out_buf), 0);
			EXPECT_EQ(hb_mem_import_com_buf(&in_buf,&out_buf), 0); 
			EXPECT_EQ(hb_mem_import_com_buf(&in_buf,&out_buf), 0); 
			compare_import_common_buf(&in_buf,&out_buf);
			teardown_share(1,1);
		}

		//free after import 
		TEST_F(TestHbMemImportComBuf,hbmem_free_after_import){
			setup_share(1,1);
			teardown_share(0,1);
			EXPECT_EQ(hb_mem_import_com_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			teardown_share(1,0);
		}

		//close after import 
		TEST_F(TestHbMemImportComBuf,hbmem_close_after_import){
			setup_share(1,1);
			teardown_share(1,1);
			EXPECT_EQ(hb_mem_import_com_buf(&in_buf,&out_buf), HB_MEM_ERR_MODULE_NOT_FOUND);
		}
    } //namespace
} //namespace
