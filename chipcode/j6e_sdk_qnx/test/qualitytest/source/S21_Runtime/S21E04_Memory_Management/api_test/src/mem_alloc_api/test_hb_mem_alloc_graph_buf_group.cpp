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
		class TestHbMemAllocGraphBufGroup: public :: testing::Test{
		protected:
			TestHbMemAllocGraphBufGroup(){
				// You can do set-up work for each test here.
			}
			~TestHbMemAllocGraphBufGroup(){
				// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t s_w = 1280, s_h = 720;
			int32_t s_format = MEM_PIX_FMT_YUV400;
			int64_t s_flags = HB_MEM_USAGE_CPU_READ_OFTEN;
			int32_t s_stride = 0;
			int32_t s_vstride = 0;
			int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			hb_mem_graphic_buf_group_t graph_buf_group = {0, };
			hb_mem_graphic_buf_group_t graph_buf_group_1 = {0, };
			int32_t fd = 0, i = 0;
			int32_t loop_time = 50;
			uint32_t bitmap = 0xFF;

			void setup_alloc(int32_t in_w, int32_t in_h, int32_t in_format, int64_t in_flags, int32_t in_stride, int32_t in_vstride) {
				EXPECT_EQ(hb_mem_module_open(), 0);
				for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
					if (bitmap & (1u << i)) {
						w[i] = in_w;
						h[i] = in_h;
						format[i] = in_format;
						flags[i] = in_flags;
						stride[i] = in_stride;
						vstride[i] = in_vstride;
					}
				}
			}

			void teardown_alloc() {
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		};

		//parameters test
		//入参w正常测试，值为非NULL
		TEST_F(TestHbMemAllocGraphBufGroup, normal){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参w异常测试，值为NULL
		TEST_F(TestHbMemAllocGraphBufGroup, w_null){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(NULL, h, format, flags, stride, vstride, &graph_buf_group, bitmap), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参h异常测试，值为NULL
		TEST_F(TestHbMemAllocGraphBufGroup, h_null){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, NULL, format, flags, stride, vstride, &graph_buf_group, bitmap), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_RGB565
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_RGB565){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_RGB565, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_RGB24
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_RGB24){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_RGB24, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_BGR24
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_BGR24){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_BGR24, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_ARGB
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_ARGB){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_ARGB, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_RGBA
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_RGBA){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_RGBA, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_ABGR
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_ABGR){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_ABGR, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_BGRA
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_BGRA){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_BGRA, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_YUV420P
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_YUV420P){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_YUV420P, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_NV12
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_NV12){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_NV12, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_NV21
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_NV21){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_NV21, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_YUV422P
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_YUV422P){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_YUV422P, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_NV16
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_NV16){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_NV16, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_NV61
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_NV61){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_NV61, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_YUYV422
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_YUYV422){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_YUYV422, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_YVYU422
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_YVYU422){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_YVYU422, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_UYVY422
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_UYVY422){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_UYVY422, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_VYUY422
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_VYUY422){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_VYUY422, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_YUV444
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_YUV444){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_YUV444, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_YUV444P
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_YUV444P){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_YUV444P, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_NV24
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_NV24){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_NV24, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_NV42
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_NV42){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_NV42, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_YUV440P
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_YUV440P){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_YUV440P, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_YUV400
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_YUV400){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_YUV400, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_RAW8
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_RAW8){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_RAW8, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_RAW10
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_RAW10){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_RAW10, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_RAW12
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_RAW12){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_RAW12, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_RAW14
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_RAW14){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_RAW14, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_RAW16
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_RAW16){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_RAW16, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_RAW20
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_RAW20){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_RAW20, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format正常测试，值为MEM_PIX_FMT_RAW24
		TEST_F(TestHbMemAllocGraphBufGroup, format_MEM_PIX_FMT_RAW24){
			setup_alloc(s_w, s_h, MEM_PIX_FMT_RAW24, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参format异常测试，值为NULL
		TEST_F(TestHbMemAllocGraphBufGroup, format_NULL){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, NULL, flags, stride, vstride, &graph_buf_group, bitmap), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_CPU_READ_NEVER
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_CPU_READ_NEVER){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_CPU_READ_NEVER, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_CPU_READ_OFTEN
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_CPU_READ_OFTEN){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_CPU_READ_OFTEN, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_CPU_WRITE_NEVER
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_CPU_WRITE_NEVER){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_CPU_WRITE_NEVER, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_CPU_WRITE_OFTEN
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_CPU_WRITE_OFTEN){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_CPU_WRITE_OFTEN, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_CIM
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_CIM){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_CIM, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_PYRAMID
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_PYRAMID){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_PYRAMID, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_GDC
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_GDC){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_GDC, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_STITCH
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_STITCH){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_STITCH, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_OPTICAL_FLOW
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_OPTICAL_FLOW){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_OPTICAL_FLOW, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_BPU
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_BPU){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_BPU, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_ISP
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_ISP){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_ISP, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_DISPLAY
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_DISPLAY){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_DISPLAY, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_VIDEO_CODEC
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_VIDEO_CODEC){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_VIDEO_CODEC, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_JPEG_CODEC
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_JPEG_CODEC){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_JPEG_CODEC, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_VDSP
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_VDSP){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_VDSP, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_GDC_OUT
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_GDC_OUT){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_GDC_OUT, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_IPC
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_IPC){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_IPC, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_PCIE
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_PCIE){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_PCIE, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_HW_YNR
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_HW_YNR){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_HW_YNR, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_MAP_INITIALIZED
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_MAP_INITIALIZED){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_MAP_INITIALIZED, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_MAP_UNINITIALIZED
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_MAP_UNINITIALIZED){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_MAP_UNINITIALIZED, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_CACHED
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_CACHED){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_CACHED, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_DMA
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_PRIV_HEAP_DMA){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_PRIV_HEAP_DMA, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVERD
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_PRIV_HEAP_RESERVERD){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_PRIV_HEAP_RESERVERD, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}
		
		//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVED
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_PRIV_HEAP_RESERVED){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_PRIV_HEAP_RESERVED, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM
		//for J6P
/* 		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_PRIV_HEAP_SRAM){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_PRIV_HEAP_SRAM, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		} */

		//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_2_RESERVED
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_PRIV_HEAP_2_RESERVED){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_PRIV_HEAP_2_RESERVED, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC
		TEST_F(TestHbMemAllocGraphBufGroup, flags_HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC){
			setup_alloc(s_w, s_h, s_format, HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag正常测试，值为随机组合
		TEST_F(TestHbMemAllocGraphBufGroup, flags_normal){
			s_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
			s_flags |= HB_MEM_USAGE_HW_CIM | HB_MEM_USAGE_PRIV_HEAP_DMA;
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参flag异常测试，值为NULL
		TEST_F(TestHbMemAllocGraphBufGroup, flags_NULL){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, NULL, stride, vstride, &graph_buf_group, bitmap), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参stride正常测试，值为0
		TEST_F(TestHbMemAllocGraphBufGroup, stride_0){
			setup_alloc(s_w, s_h, s_format, s_flags, 0, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参stride正常测试，值为=w
		TEST_F(TestHbMemAllocGraphBufGroup, stride_eq_w){
			setup_alloc(s_w, s_h, s_format, s_flags, s_w, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参stride正常测试，值为>w
		TEST_F(TestHbMemAllocGraphBufGroup, stride_qt_w){
			setup_alloc(s_w, s_h, s_format, s_flags, s_w + 1, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参stride异常测试，值为<0
		TEST_F(TestHbMemAllocGraphBufGroup, stride_le_0){
			setup_alloc(s_w, s_h, s_format, s_flags, -1, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参stride异常测试，值为0<stride<w
		TEST_F(TestHbMemAllocGraphBufGroup, stride_le_w){
			setup_alloc(s_w, s_h, s_format, s_flags, s_w - 1, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参stride异常测试，值为NULL
		TEST_F(TestHbMemAllocGraphBufGroup, stride_null){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, NULL, vstride, &graph_buf_group, bitmap), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参vstride正常测试，值为0
		TEST_F(TestHbMemAllocGraphBufGroup, vstride_0){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参vstride正常测试，值为=h
		TEST_F(TestHbMemAllocGraphBufGroup, vstride_eq_h){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_h);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参vstride正常测试，值为>h
		TEST_F(TestHbMemAllocGraphBufGroup, vstride_lg_h){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_h + 1);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参vstride异常测试，值为<0
		TEST_F(TestHbMemAllocGraphBufGroup, vstride_le_0){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, -1);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参vstride异常测试，值为0<vstride<h
		TEST_F(TestHbMemAllocGraphBufGroup, vstride_le_h){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_h - 1);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参vstride异常测试，值为NULL
		TEST_F(TestHbMemAllocGraphBufGroup, vstride_null){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, NULL, &graph_buf_group, bitmap), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参buf_group异常测试，值为NULL
		TEST_F(TestHbMemAllocGraphBufGroup, buf_group_null){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, NULL, bitmap), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参bitmap正常测试，值为0XFF
		TEST_F(TestHbMemAllocGraphBufGroup, bitmap_0xff){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//入参bitmap异常测试，值为0
		TEST_F(TestHbMemAllocGraphBufGroup, bitmap_0){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, 0), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc();
		}

		//入参bitmap正常测试，值为-1
		TEST_F(TestHbMemAllocGraphBufGroup, bitmap__1){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, -1), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//flow test
		//流程调用，流程为: 不open，直接alloc
		TEST_F(TestHbMemAllocGraphBufGroup, no_open){
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					w[i] = s_w;
					h[i] = s_h;
					format[i] = s_format;
					flags[i] = s_flags;
					stride[i] = s_stride;
					vstride[i] = s_vstride;
				}
			}
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//流程调用，流程为: 连续alloc，再连续free
		TEST_F(TestHbMemAllocGraphBufGroup, multi_alloc_multi_free){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group_1, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group_1.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//流程调用，流程为: 连续alloc和free
		TEST_F(TestHbMemAllocGraphBufGroup, multi_alloc_free){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group_1, bitmap), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf_group_1.graph_group[0].fd[0]), 0);
			teardown_alloc();
		}

		//流程调用，流程为: close后alloc
		TEST_F(TestHbMemAllocGraphBufGroup, after_close){
			setup_alloc(s_w, s_h, s_format, s_flags, s_stride, s_vstride);
			teardown_alloc();
			EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), HB_MEM_ERR_MODULE_NOT_FOUND);
		}

    }
}