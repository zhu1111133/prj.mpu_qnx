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
	class TestHbMemAllocGraphBuf: public :: testing::Test{
	protected:
	    TestHbMemAllocGraphBuf(){
		// You can do set-up work for each test here.
	    }
	    ~TestHbMemAllocGraphBuf(){
		// You can do clean-up work that doesn't throw exceptions here.
	    }

	public:

		int32_t w = 1920;
		int32_t h = 1080;
		int32_t format = MEM_PIX_FMT_YUV400;
		int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN;
		int32_t stride = 0;
		int32_t vstride = 0;
		hb_mem_graphic_buf_t graph_buf = {0, };
		int32_t hbmem_num = 10;

	    void TestMemAllocGraphBuf(int32_t format, int64_t flags,hb_mem_graphic_buf_t *graph_buf, int32_t expect){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, graph_buf), expect);
			EXPECT_EQ(hb_mem_free_buf(graph_buf->fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
	    }

	    void TestMemAllocGraphBuf_bad_case(int32_t format, int64_t flags,hb_mem_graphic_buf_t *graph_buf, int32_t expect){
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, graph_buf), expect);
			EXPECT_EQ(hb_mem_free_buf(graph_buf->fd[0]), HB_MEM_ERR_INVALID_FD);
			EXPECT_EQ(hb_mem_module_close(), 0);
	    }
	    
	    void setup_alloc() {
			EXPECT_EQ(hb_mem_module_open(), 0);
	    }

	    void teardown_alloc(uint32_t m_close,uint32_t m_free) {
			if (m_free == 1) {
				EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			}
			if (m_close == 1) {
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
	    }
	};

	//parameter test
	//入参w正常测试，值为>0
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_normal){
		printf("hbmem_alloc_graph_buf_w_0");
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w异常测试，值=0
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_w_0){
		printf("hbmem_alloc_graph_buf_w_0");
		w = 0;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INVALID_PARAMS);
	}

	//入参w异常测试，值为<0
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_w__1){
		printf("hbmem_alloc_graph_buf_w__1");
		w = -1;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INVALID_PARAMS);
	}

	//入参w异常测试，值为0x7fffffff
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_w_0x7fffffff){
		printf("hbmem_alloc_graph_buf_w_0x7fffffff");
		w = 0x7fffffff;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INSUFFICIENT_MEM);
	}

	//入参h异常测试，值为=0
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_h_0){
		printf("hbmem_alloc_graph_buf_h_0");
		h = 0;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INVALID_PARAMS);
	}

	//入参h异常测试，值为<0
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_h__1){
		printf("hbmem_alloc_graph_buf_h__1");
		h = -1;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INVALID_PARAMS);
	}

	//入参h异常测试，值为0x7fffffff
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_h_0x7fffffff){
		printf("hbmem_alloc_graph_buf_h_0x7fffffff");
		h = 0x7fffffff;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INSUFFICIENT_MEM);
	}

	//入参w，h常用分辨率测试：960*540
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_960_540){
		printf("hbmem_alloc_graph_buf_960_540");
		w = 960;
		h = 540;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w，h常用分辨率测试：1024*576
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_1024_576){
		printf("hbmem_alloc_graph_buf_1024_576");
		w = 1024;
		h = 576;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w，h常用分辨率测试：1080*720
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_1080_720){
		printf("hbmem_alloc_graph_buf_1080_720");
		w = 1080;
		h = 720;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w，h常用分辨率测试：1920*1080
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_1920_1080){
		printf("hbmem_alloc_graph_buf_1920_1080");
		w = 1920;
		h = 1080;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w，h常用分辨率测试：1920*1280
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_1920_1280){
		printf("hbmem_alloc_graph_buf_1920_1280");
		w = 1920;
		h = 1280;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w，h常用分辨率测试：2048*1620
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_2048_1620){
		printf("hbmem_alloc_graph_buf_2048_1620");
		w = 2048;
		h = 1620;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w，h常用分辨率测试：2560*1440
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_2560_1440){
		printf("hbmem_alloc_graph_buf_2560_1440");
		w = 2560;
		h = 1440;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w，h常用分辨率测试：2880*1620
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_2880_1620){
		printf("hbmem_alloc_graph_buf_2880_1620");
		w = 2880;
		h = 1620;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w，h常用分辨率测试：3840*2160
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_3840_2160){
		printf("hbmem_alloc_graph_buf_3840_2160");
		w = 3840;
		h = 2160;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w，h常用分辨率测试：4096*2160
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_4096_2160){
		printf("hbmem_alloc_graph_buf_4096_2160");
		w = 4096;
		h = 2160;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w，h常用分辨率测试：4096*3240
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_4096_3240){
		printf("hbmem_alloc_graph_buf_4096_3240");
		w = 4096;
		h = 3240;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参w，h常用分辨率测试：4096*4096
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_4096_4096){
		printf("hbmem_alloc_graph_buf_4096_4096");
		w = 4096;
		h = 4096;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_RGB565
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RGB565){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RGB565");
		format = MEM_PIX_FMT_RGB565;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_RGB24
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RGB24){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RGB24");
		format = MEM_PIX_FMT_RGB24;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_BGR24
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_BGR24){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_BGR24");
		format = MEM_PIX_FMT_BGR24;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_ARGB
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_ARGB){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_ARGB");
		format = MEM_PIX_FMT_ARGB;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_RGBA
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RGBA){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RGBA");
		format = MEM_PIX_FMT_RGBA;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_ABGR
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_ABGR){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_ABGR");
		format = MEM_PIX_FMT_ABGR;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_BGRA
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_BGRA){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_BGRA");
		format = MEM_PIX_FMT_BGRA;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_YUV420P
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV420P){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV420P");
		format = MEM_PIX_FMT_YUV420P;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_NV12
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV12){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV12");
		format = MEM_PIX_FMT_NV12;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_NV21
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV21){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV21");
		format = MEM_PIX_FMT_NV21;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_YUV422P
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV422P){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV422P");
		format = MEM_PIX_FMT_YUV422P;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_NV16
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV16){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV16");
		format = MEM_PIX_FMT_NV16;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_NV61
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV61){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV61");
		format = MEM_PIX_FMT_NV61;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_YUYV422
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUYV422){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUYV422");
		format = MEM_PIX_FMT_YUYV422;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_YVYU422
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YVYU422){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YVYU422");
		format = MEM_PIX_FMT_YVYU422;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_UYVY422
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_UYVY422){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_UYVY422");
		format = MEM_PIX_FMT_UYVY422;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_VYUY422
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_VYUY422){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_VYUY422");
		format = MEM_PIX_FMT_VYUY422;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_YUV444
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV444){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV444");
		format = MEM_PIX_FMT_YUV444;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_YUV444P
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV444P){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV444P");
		format = MEM_PIX_FMT_YUV444P;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_NV24
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV24){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV24");
		format = MEM_PIX_FMT_NV24;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_NV42
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV42){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NV42");
		format = MEM_PIX_FMT_NV42;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_YUV440P
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV440P){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV440P");
		format = MEM_PIX_FMT_YUV440P;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_YUV400
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV440){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_YUV440");
		format = MEM_PIX_FMT_YUV400;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_RAW8
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW8){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW8");
		format = MEM_PIX_FMT_RAW8;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_RAW10
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW10){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW10");
		format = MEM_PIX_FMT_RAW10;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_RAW12
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW12){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW12");
		format = MEM_PIX_FMT_RAW12;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_RAW14
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW14){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW14");
		format = MEM_PIX_FMT_RAW14;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_RAW16
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW16){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW16");
		format = MEM_PIX_FMT_RAW16;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_RAW20
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW20){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW20");
		format = MEM_PIX_FMT_RAW20;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format正常测试，值为MEM_PIX_FMT_RAW24
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW24){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_RAW24");
		format = MEM_PIX_FMT_RAW24;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参format异常测试，值为MEM_PIX_FMT_NONE
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NONE){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_NONE");
		format = MEM_PIX_FMT_NONE;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INVALID_PARAMS);
	}

	//入参format异常测试，值为MEM_PIX_FMT_TOTAL
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_TOTAL){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_PIX_FMT_TOTAL");
		format = MEM_PIX_FMT_TOTAL;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INVALID_PARAMS);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CPU_READ_NEVER
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_CPU_READ_NEVER){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_CPU_READ_NEVER");
		flags = HB_MEM_USAGE_CPU_READ_NEVER;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CPU_READ_OFTEN
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_CPU_READ_OFTEN){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_CPU_READ_OFTEN");
		flags = HB_MEM_USAGE_CPU_READ_OFTEN;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CPU_WRITE_NEVER
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_CPU_WRITE_NEVER){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_CPU_WRITE_NEVER");
		flags = HB_MEM_USAGE_CPU_WRITE_NEVER;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CPU_WRITE_OFTEN
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_CPU_WRITE_OFTEN){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_CPU_WRITE_OFTEN");
		flags = HB_MEM_USAGE_CPU_WRITE_OFTEN;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_CIM
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_CIM){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_CIM");
		flags = HB_MEM_USAGE_HW_CIM;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_PYRAMID
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_PYRAMID){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_PYRAMID");
		flags = HB_MEM_USAGE_HW_PYRAMID;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_GDC
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_GDC){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_GDC");
		flags = HB_MEM_USAGE_HW_GDC;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_STITCH
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_STITCH){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_STITCH");
		flags = HB_MEM_USAGE_HW_STITCH;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_OPTICAL_FLOW
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_OPTICAL_FLOW){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_OPTICAL_FLOW");
		flags = HB_MEM_USAGE_HW_OPTICAL_FLOW;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_BPU
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_BPU){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_BPU");
		flags = HB_MEM_USAGE_HW_BPU;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_ISP
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_ISP){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_ISP");
		flags = HB_MEM_USAGE_HW_ISP;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_DISPLAY
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_DISPLAY){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_DISPLAY");
		flags = HB_MEM_USAGE_HW_DISPLAY;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_VIDEO_CODEC
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_VIDEO_CODEC){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_VIDEO_CODEC");
		flags = HB_MEM_USAGE_HW_VIDEO_CODEC;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_JPEG_CODEC
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_JPEG_CODEC){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_JPEG_CODEC");
		flags = HB_MEM_USAGE_HW_JPEG_CODEC;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_VDSP
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_VDSP){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_VDSP");
		flags = HB_MEM_USAGE_HW_VDSP;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_GDC_OUT
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_GDC_OUT){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_GDC_OUT");
		flags = HB_MEM_USAGE_HW_GDC_OUT;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_IPC
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_IPC){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_IPC");
		flags = HB_MEM_USAGE_HW_IPC;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_PCIE
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_PCIE){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_PCIE");
		flags = HB_MEM_USAGE_HW_PCIE;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_YNR
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_YNR){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_HW_YNR");
		flags = HB_MEM_USAGE_HW_YNR;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_MEM_POOL
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_MEM_POOL){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_MEM_POOL");
		flags = HB_MEM_USAGE_MEM_POOL;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_MEM_SHARE_POOL
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_MEM_SHARE_POOL){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_MEM_SHARE_POOL");
		flags = HB_MEM_USAGE_MEM_SHARE_POOL;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_DMA
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_DMA){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_DMA");
		flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVERD
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_RESERVERD){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_RESERVERD");
		flags = HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVED
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_RESERVED){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_RESERVED");
		flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_SRAM){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_SRAM");
		flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD");
		flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_2_RESERVED
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_2_RESERVED){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_2_RESERVED");
		flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT");
		flags = HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC");
		flags = HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//for J6P
/* 	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_SHARE){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_PRIV_HEAP_SHARE");
		flags = HB_MEM_USAGE_PRIV_HEAP_SHARE;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	} */

	//入参flags正常测试，值为HB_MEM_USAGE_MAP_INITIALIZED
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_MAP_INITIALIZED){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_MAP_INITIALIZED");
		flags = HB_MEM_USAGE_MAP_INITIALIZED;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_MAP_UNINITIALIZED
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_MAP_UNINITIALIZED){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_MAP_UNINITIALIZED");
		flags = HB_MEM_USAGE_MAP_UNINITIALIZED;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CACHED
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_CACHED){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_CACHED");
		flags = HB_MEM_USAGE_CACHED;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF){
		printf("hbmem_alloc_graph_buf_flag_HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF");
		flags = HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags异常测试，值为<0
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_0xFFFFFFFFFFFFFFFF){
		printf("hbmem_alloc_graph_buf_flag_0xFFFFFFFFFFFFFFFF");
		flags = 0xFFFFFFFFFFFFFFFF;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参flags正常测试，值随机组合
	TEST_F(TestHbMemAllocGraphBuf, flags_normal){
		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
		flags |= HB_MEM_USAGE_HW_CIM | HB_MEM_USAGE_PRIV_HEAP_DMA;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参stride正常测试，值为=0
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_stride_0){
		printf("hbmem_alloc_graph_buf_flag_stride_0");
		stride = 0;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参stride正常测试，值为=w
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_stride_eq_w){
		printf("hbmem_alloc_graph_buf_flag_stride_eq_w");
		stride = w;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参stride正常测试，值为>w
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_stride_lg_w){
		printf("hbmem_alloc_graph_buf_flag_stride_lg_w");
		stride = w + 1;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参stride异常测试，值为<0
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_stride__1){
		printf("hbmem_alloc_graph_buf_flag_stride__1");
		stride = -1;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INVALID_PARAMS);
	}

	//入参stride异常测试，值为0-w
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_stride_le_w){
		printf("hbmem_alloc_graph_buf_flag_stride_lg_w");
		stride = w - 1;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INVALID_PARAMS);
	}

	//入参vstride正常测试，值为=0
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_vstride_0){
		printf("hbmem_alloc_graph_buf_flag_vstride_0");
		vstride = 0;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参vstride异常测试，值为=h
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_vstride_eq_h){
		printf("hbmem_alloc_graph_buf_flag_vstride_eq_h");
		vstride = h;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参vstride异常测试，值为>h
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_vstride_lg_h){
		printf("hbmem_alloc_graph_buf_flag_vstride_lg_h");
		vstride = h + 1;
		TestMemAllocGraphBuf(format, flags, &graph_buf, 0);
	}

	//入参vstride异常测试，值为<0
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_vstride__1){
		printf("hbmem_alloc_graph_buf_flag_vstride__1");
		vstride = -1;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INVALID_PARAMS);
	}

	//入参vstride异常测试，值为0-h
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_flag_vstride_le_h){
		printf("hbmem_alloc_graph_buf_flag_vstride_le_h");
		vstride = h - 1;
		TestMemAllocGraphBuf_bad_case(format, flags, &graph_buf, HB_MEM_ERR_INVALID_PARAMS);
	}

	//入参buf异常测试，值为NULL
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_graph_buf_buffer_null){
		printf("hbmem_alloc_graph_buf_buffer_null");
		EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, NULL), HB_MEM_ERR_INVALID_PARAMS);
	}

	//flow test

	//流程调用，流程为：open-->alloc-->close 多次调用检查内存泄漏
	TEST_F(TestHbMemAllocGraphBuf,hbmem_alloc_leak) {
		for (int i = 0; i < hbmem_num; i++) {
			setup_alloc();
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			teardown_alloc(1,0);
		}
		// EXPECT_FALSE(hb_mem_check_leak());
	}

	//流程调用，流程为：不open直接alloc 
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_without_open) {
		EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//流程调用，调用流程为：一直分配，看看系统是否会崩溃，200s
	TEST_F(TestHbMemAllocGraphBuf, hbmem_while_alloc) {
		int32_t ret = 0;

		setup_alloc();
		while (true) {
			ret = hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf);
			if (ret < 0)
				break;
			//ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		}
		teardown_alloc(1,0);
	}

	//流程调用，流程为：close后alloc
	TEST_F(TestHbMemAllocGraphBuf, hbmem_alloc_free_multiple) {
		setup_alloc();
		EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
		teardown_alloc(1,1);
		EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//流程调用，流程为：在一个进程内调用全部流程
	TEST_F(TestHbMemAllocGraphBuf, normal_flow) {
		setup_alloc();
		EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
		teardown_alloc(1,1);
	}
	}
}