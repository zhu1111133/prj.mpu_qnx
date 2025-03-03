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
#include <fcntl.h>
#include <iostream>
#include <string>
#include <sys/syscall.h>
#include "../include/common.h"

namespace hb_mem_share_test{
        namespace test{

		class TestHbMemImportGraphBuf: public :: testing::Test{
		protected:
			TestHbMemImportGraphBuf(){
				// You can do set-up work for each test here.
			}
			~TestHbMemImportGraphBuf(){
				// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t width = 1920;
			int32_t height = 1080;
			int32_t format = MEM_PIX_FMT_YUV420P;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN;
			int64_t stride = 0;
			int64_t vstride = 0;
			hb_mem_graphic_buf_t alloc_out_buf = {0, };
			hb_mem_graphic_buf_t in_buf = {0, };
			hb_mem_graphic_buf_t out_buf = {0, };

			void setup_share(uint32_t m_open,uint32_t m_alloc){
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					EXPECT_EQ(hb_mem_alloc_graph_buf(width,height,format,flags,stride,vstride,&in_buf),0);
				}
			}

			void teardown_share(uint32_t m_close,uint32_t m_free){
				if (m_free == 1){
					EXPECT_EQ(hb_mem_free_buf(in_buf.fd[0]),0);
				}
				if (m_close == 1){
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}

			//open mem_module and alloc_com_buf
			void MySetUp_graph(){
				hb_mem_module_open();
				hb_mem_alloc_graph_buf(width,height,format,flags,stride,vstride,&alloc_out_buf);
			}
			//free and close
			void MyFreeAndClose_graph(int32_t fd){
				hb_mem_free_buf(fd);
				hb_mem_module_close();
			}

			//compare
			void my_compare_import_graphic_buf(hb_mem_graphic_buf_t *in_buf,
				hb_mem_graphic_buf_t *out_buf, int32_t planes)
			{
				int32_t i = 0;
				ASSERT_EQ(in_buf->plane_cnt, out_buf->plane_cnt);
				ASSERT_EQ(in_buf->format, out_buf->format);
				ASSERT_EQ(in_buf->width, out_buf->width);
				ASSERT_EQ(in_buf->height, out_buf->height);
				ASSERT_EQ(in_buf->stride, out_buf->stride);
				ASSERT_EQ(in_buf->vstride, out_buf->vstride);
				ASSERT_EQ(in_buf->is_contig, out_buf->is_contig);
				ASSERT_EQ(in_buf->flags, out_buf->flags);
				for (i = 0; i < planes; i++) {
					if (in_buf->is_contig != 0) {
					
					ASSERT_EQ(in_buf->share_id[0], out_buf->share_id[0]);
					} else {
					
					ASSERT_EQ(in_buf->share_id[i], out_buf->share_id[i]);
					}
					ASSERT_EQ(in_buf->size[i], out_buf->size[i]);
					
					ASSERT_EQ(in_buf->phys_addr[i], out_buf->phys_addr[i]);
					ASSERT_EQ(in_buf->offset[i], out_buf->offset[i]);
				}
			}

			void compare_import_graphic_buf(hb_mem_graphic_buf_t *in_buf,
					hb_mem_graphic_buf_t *out_buf, int32_t planes)
			{
				int32_t i = 0;
				ASSERT_EQ(in_buf->plane_cnt, out_buf->plane_cnt);
				ASSERT_EQ(in_buf->format, out_buf->format);
				ASSERT_EQ(in_buf->width, out_buf->width);
				ASSERT_EQ(in_buf->height, out_buf->height);
				ASSERT_EQ(in_buf->stride, out_buf->stride);
				ASSERT_EQ(in_buf->vstride, out_buf->vstride);
				ASSERT_EQ(in_buf->is_contig, out_buf->is_contig);
				ASSERT_EQ(in_buf->flags, out_buf->flags);
				for (i = 0; i < planes; i++) {
					if (in_buf->is_contig != 0) {
						ASSERT_NE(in_buf->fd[0], out_buf->fd[0]);
						ASSERT_EQ(in_buf->share_id[0], out_buf->share_id[0]);
					} else {
						ASSERT_NE(in_buf->fd[i], out_buf->fd[i]);
						ASSERT_EQ(in_buf->share_id[i], out_buf->share_id[i]);
					}
					ASSERT_EQ(in_buf->size[i], out_buf->size[i]);
					ASSERT_NE(in_buf->virt_addr[i], out_buf->virt_addr[i]);
					ASSERT_EQ(in_buf->phys_addr[i], out_buf->phys_addr[i]);
					ASSERT_EQ(in_buf->offset[i], out_buf->offset[i]);
				}
			}
		};
		// Tests for normal
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_normal){
			printf("hb_mem_import_graph_buf_normal");
			MySetUp_graph();
			
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), 0);
			compare_import_graphic_buf(&alloc_out_buf,&out_buf,in_buf.plane_cnt);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		// Test for in_buf fd=0 
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_fd_0){
			printf("hb_mem_import_graph_buf_inbuf_fd");
			MySetUp_graph();
			for(int i=0;i<alloc_out_buf.plane_cnt;i++){
				alloc_out_buf.fd[i] = 0;
			}
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), 0);
			// MyFreeAndClose_graph(alloc_out_buf.fd[0]);
			hb_mem_module_close();
		}

		//Test for in_buf share_id = 0
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_shareid_invalid){
			printf("hb_mem_import_graph_buf_inbuf_shareid_invalid");
			MySetUp_graph();
			
			for(int i=0;i<alloc_out_buf.plane_cnt;i++){
				alloc_out_buf.share_id[i] = 0;
			}
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf plane_cnt=plane_cnt-1
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_plane_cnt_subtract_1){
			printf("hb_mem_import_graph_buf_inbuf_plane_cnt_subtract_1");
			MySetUp_graph();
			
			alloc_out_buf.plane_cnt = alloc_out_buf.plane_cnt-1;
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf plane_cnt=plane_cnt+100
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_plane_cnt_add_100){
			printf("hb_mem_import_graph_buf_inbuf_plane_cnt_add_100");
			MySetUp_graph();
			
			alloc_out_buf.plane_cnt = alloc_out_buf.plane_cnt+100;
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf plane_cnt=0
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_plane_cnt_0){
			printf("hb_mem_import_graph_buf_inbuf_plane_cnt_0");
			MySetUp_graph();
			
			alloc_out_buf.plane_cnt = 0;
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf width = width-1
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_width_subtract_1){
			printf("hb_mem_import_graph_buf_inbuf_width_subtract_1");
			MySetUp_graph();
			
			alloc_out_buf.width = alloc_out_buf.width-1;
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf width = width+100
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_width_add_100){
			printf("hb_mem_import_graph_buf_inbuf_width_add_100");
			MySetUp_graph();
			
			alloc_out_buf.width = alloc_out_buf.width+100;
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf width = 0
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_width_0){
			printf("hb_mem_import_graph_buf_inbuf_width_0");
			MySetUp_graph();
			
			alloc_out_buf.width = 0;
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf height  = height -1
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_height_subtract_1){
			printf("hb_mem_import_graph_buf_inbuf_height_subtract_1");
			MySetUp_graph();
			
			alloc_out_buf.height = alloc_out_buf.height-1;
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf height = height+100
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_height_add_100){
			printf("hb_mem_import_graph_buf_inbuf_height_add_100");
			MySetUp_graph();
			
			alloc_out_buf.height = alloc_out_buf.height+100;
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf height = 0
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_height_0){
			printf("hb_mem_import_graph_buf_inbuf_height_0");
			MySetUp_graph();
			
			alloc_out_buf.height = 0;
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf vstride  = vstride -1
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_vstride_subtract_1){
			printf("hb_mem_import_graph_buf_inbuf_vstride_subtract_1");
			hb_mem_module_open();
			int32_t temp_width = 1920;
			int32_t temp_height = 1080;
			int32_t temp_vstride = 1080;
			printf("temp_width = %d\n",temp_width);
			printf("temp_vstride = %d\n",temp_vstride);
			hb_mem_alloc_graph_buf(temp_width,temp_height,format,flags,stride,temp_vstride,&alloc_out_buf);
			in_buf = alloc_out_buf;
			in_buf.vstride = alloc_out_buf.vstride-1;
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf vstride = vstride+100
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_vstride_add_100){
			printf("hb_mem_import_graph_buf_inbuf_vstride_add_100");
			hb_mem_module_open();
			int32_t temp_width = 1920;
			int32_t temp_height = 1080;
			int32_t temp_vstride = 1080;
			hb_mem_alloc_graph_buf(temp_width,temp_height,format,flags,stride,temp_vstride,&alloc_out_buf);
			in_buf = alloc_out_buf;
			in_buf.vstride = alloc_out_buf.vstride+100;
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf vstride = 0
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_vstride_0){
			printf("hb_mem_import_graph_buf_inbuf_vstride_0");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			in_buf.vstride = 0;
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), 0);
			compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf stride  = stride -1
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_stride_subtract_1){
			printf("hb_mem_import_graph_buf_inbuf_stride_subtract_1");
			hb_mem_module_open();
			int32_t temp_width = 1920;
			int32_t temp_height = 1080;
			int32_t temp_stride = 1920;
			hb_mem_alloc_graph_buf(temp_width,temp_height,format,flags,temp_stride,vstride,&alloc_out_buf);
			in_buf = alloc_out_buf;
			in_buf.stride = alloc_out_buf.stride-1;
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			// compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf stride = stride+100
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_stride_add_100){
			printf("hb_mem_import_graph_buf_inbuf_stride_add_100");
			hb_mem_module_open();
			int32_t temp_width = 1920;
			int32_t temp_height = 1080;
			int32_t temp_stride = 1920;
			hb_mem_alloc_graph_buf(temp_width,temp_height,format,flags,temp_stride,vstride,&alloc_out_buf);
			in_buf = alloc_out_buf;
			in_buf.stride = alloc_out_buf.stride+100;
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		//Test for in_buf stride = 0
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_stride_0){
			printf("hb_mem_import_graph_buf_inbuf_stride_0");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			in_buf.stride = 0;
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), 0);
			compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf is null
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_inbuf_null){
			printf("hb_mem_import_graph_inbuf_null");
			MySetUp_graph();
			EXPECT_EQ(hb_mem_import_graph_buf(NULL,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for out_buf is null
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_outbuf_null){
			printf("hb_mem_import_graph_outbuf_null");
			MySetUp_graph();
			
			ASSERT_EQ(hb_mem_import_graph_buf(&alloc_out_buf, NULL), HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}
		
		//Test for in_buf is_contig  = is_contig -1
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_is_contig_subtract_1){
			printf("hb_mem_import_graph_buf_inbuf_is_contig_subtract_1");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			in_buf.is_contig = alloc_out_buf.is_contig-1;
			printf("in_buf.is_contig= %d",in_buf.is_contig);
			printf("alloc_out_buf.is_contig= %d",alloc_out_buf.is_contig);
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			// compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf is_contig = is_contig+100
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_is_contig_add_100){
			printf("hb_mem_import_graph_buf_inbuf_is_contig_add_100");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			in_buf.is_contig = alloc_out_buf.is_contig+100;
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			// compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf is_contig = invalid
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_is_contig_invalid){
			printf("hb_mem_import_graph_buf_inbuf_is_contig_invalid");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			printf("alloc_out_buf.is_contig=%d",alloc_out_buf.is_contig);
			if (alloc_out_buf.is_contig==0) {
				in_buf.is_contig = 1;
			}else if (alloc_out_buf.is_contig==1) {
				in_buf.is_contig = 0;
			}
			
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			// compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf is_contig = 0
		TEST_F(TestHbMemImportGraphBuf, hb_mem_import_graph_buf_inbuf_is_contig_0){
			printf("hb_mem_import_graph_buf_inbuf_is_contig_0");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			// printf("alloc_out_buf.is_contig=%d",alloc_out_buf.is_contig);
			in_buf.is_contig = 0;
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), 0);
			// compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}


		//Test for in_buf size= length -1
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_size_subtract_1){
			printf("hb_mem_import_graph_buf_inbuf_size_subtract_1");
			MySetUp_graph();
			//test for in_buf_size
			in_buf = alloc_out_buf;
			for (int i = 0; i < alloc_out_buf.plane_cnt; ++i) {
				in_buf.size[i] = alloc_out_buf.size[i]-1;
			}
			
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			// compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf size= length +100
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_size_add_100){
			printf("hb_mem_import_graph_buf_inbuf_size_add_100");
			MySetUp_graph();
			//test for in_buf_size
			in_buf = alloc_out_buf;
			for (int i = 0; i < alloc_out_buf.plane_cnt; ++i)
			{
				in_buf.size[i] = alloc_out_buf.size[i]+100;
				printf("in_buf.size[%d]=%ld", i, in_buf.size[i]);
			}
			
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			// compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf size=0
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_size_0){
			printf("hb_mem_import_graph_buf_inbuf_size_0");
			MySetUp_graph();
			//test for in_buf_size
			in_buf = alloc_out_buf;
			for (int i = 0; i < alloc_out_buf.plane_cnt; ++i)
			{
				in_buf.size[i] = 0;
			}
			
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			// compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf virt_addr=0
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_virt_addr_0){
			printf("hb_mem_import_graph_buf_inbuf_virt_addr_0");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			for(int i=0;i<alloc_out_buf.plane_cnt;i++){
				in_buf.virt_addr[i] = 0;
			}
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), 0);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf virt_addr=invalid
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_virt_addr_invalid){
			printf("hb_mem_import_graph_buf_inbuf_virt_addr_invalid");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			for(int i=0;i<alloc_out_buf.plane_cnt;i++){
				in_buf.virt_addr[i] = (uint8_t*)-1;
			}
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), 0);
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf phys_addr
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_phys_addr_0){
			printf("hb_mem_import_graph_buf_inbuf_phys_addr_0");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			for(int i=0;i<alloc_out_buf.plane_cnt;i++){
				in_buf.phys_addr[i]=0;
			}
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);

			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf phys_addr
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_phys_addr_invalid){
			printf("hb_mem_import_graph_buf_inbuf_phys_addr_invalid");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			for(int i=0;i<alloc_out_buf.plane_cnt;i++){
				in_buf.phys_addr[i]=-1;
			}
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);

			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf offset
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_offset){
			printf("hb_mem_import_graph_buf_inbuf_offset");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			int check_ret = 0;
			printf("alloc_out_buf.offset[0]=%ld\n",alloc_out_buf.offset[0]);
			for(int i = 0;i<alloc_out_buf.plane_cnt;i++){
				in_buf.offset[i] = 1;
				if (in_buf.offset[i] < in_buf.size[i]) {
					check_ret = 1;
				}
			}
			printf("in_buf.offset[0]=%ld\n",in_buf.offset[0]);
			if (check_ret==1) {
				printf("check_ret = 1\n");
				EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), 0);
			}else if (check_ret==0) {
				printf("check_ret != 1\n");
				EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			}
			
			
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf format  有可能出现内存泄漏的问题
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_format){
			printf("hb_mem_import_graph_buf_inbuf_format");
			MySetUp_graph();
			in_buf = alloc_out_buf;
			in_buf.format = format;
			printf("alloc_out_buf.format=%d\n",alloc_out_buf.format);
			if (in_buf.format != alloc_out_buf.format) {
				EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			}else {
				EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), 0);
			}
				
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//Test for in_buf flags
		TEST_F(TestHbMemImportGraphBuf,hb_mem_import_graph_buf_inbuf_flags){
			printf("hb_mem_import_graph_buf_inbuf_flage");
			MySetUp_graph();
			alloc_out_buf.flags = flags;
			printf("alloc_out_buf.flags=%ld\n",alloc_out_buf.flags);
			EXPECT_EQ(hb_mem_import_graph_buf(&alloc_out_buf,&out_buf), 0);
				
			MyFreeAndClose_graph(alloc_out_buf.fd[0]);
		}

		//flow test
		//no open
		TEST_F(TestHbMemImportGraphBuf, hbmem_noopen){
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
		}

		//all flow path loop call
		TEST_F(TestHbMemImportGraphBuf, hbmem_loop_call){
			setup_share(1,1);
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), 0);
			compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			teardown_share(1,1);
		}

		//no alloc
		TEST_F(TestHbMemImportGraphBuf, hbmem_noalloc){
			setup_share(1,0);
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			teardown_share(1,0);
		}

		//continuous import
		TEST_F(TestHbMemImportGraphBuf, hbmem_continuous_import){
			setup_share(1,1);
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), 0);
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), 0);
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), 0);
			compare_import_graphic_buf(&in_buf,&out_buf,in_buf.plane_cnt);
			teardown_share(1,1);
		}

		//free after import
		TEST_F(TestHbMemImportGraphBuf, hbmem_free_after_import){
			setup_share(1,1);
			teardown_share(0,1);
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_INVALID_PARAMS);
			teardown_share(1,0);
		}

		//close after import
		TEST_F(TestHbMemImportGraphBuf, hbmem_close_after_import){
			setup_share(1,1);
			teardown_share(1,1);
			EXPECT_EQ(hb_mem_import_graph_buf(&in_buf,&out_buf), HB_MEM_ERR_MODULE_NOT_FOUND);
		}
    } //namespace
} //namespace