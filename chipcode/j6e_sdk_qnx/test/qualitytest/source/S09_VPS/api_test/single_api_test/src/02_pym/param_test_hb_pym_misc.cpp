#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "common_utils.h"
#include "hb_vpfhl_interface.h"
#include "hb_vpfhl_common.h"
#include "hb_mem_mgr.h"
#define vio_test_pr_fmt(fmt) "[VIO TEST UTIL QUE]:[%s][%d]" fmt, __func__, __LINE__

namespace vps
{
namespace vpm
{
namespace
{
// The fixture for testing class pymProcessImage.
class param_test_hb_pym_misc : public ::testing::Test {
	protected:
	param_test_hb_pym_misc()
	{
		// You can do set-up work for each test here.
	}
	~param_test_hb_pym_misc()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}
	// If the constructor and destructor are not enough for setting up
	// and cleaning up each test, you can define the following methods:
	void SetUp() override
	{
		// Code here will be called immediately after the constructor (right
		// before each test).
		std::cout << "SetUp" << std::endl;
	}
	void TearDown() override
	{
		// Code here will be called immediately after each test (right
		// before the destructor).
		std::cout << "TearDown" << std::endl;
	}
	// Class members declared here can be used by all tests in the test suite
	// for pymProcessImage
};


void pym_init_attr(pymAttr *pymattr)
{
	pymattr->chnCtrl.blMaxLayerEn = 5;
	pymattr->chnCtrl.dsRoiEn = 63;
	pymattr->chnCtrl.srcInHeight = 1080;
	pymattr->chnCtrl.srcInWidth = 1920;
	pymattr->chnCtrl.srcInStrideY = 1920;
	pymattr->chnCtrl.srcInStrideUv = 1920;
	pymattr->chnCtrl.dsRoiUvBypass = 0;

	pymattr->chnCtrl.dsRoiSel[0] = 0;
	pymattr->chnCtrl.dsRoiLayer[0] = 0;
	pymattr->chnCtrl.dsRoiInfo[0].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[0].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[0].outWidth = 1920;
	pymattr->chnCtrl.dsRoiInfo[0].outHeight = 1080;
	pymattr->chnCtrl.dsRoiInfo[0].regionWidth = 1920;
	pymattr->chnCtrl.dsRoiInfo[0].regionHeight = 1080;
	pymattr->chnCtrl.dsRoiInfo[0].wstrideY = 1920;
	pymattr->chnCtrl.dsRoiInfo[0].wstrideUv = 1920;


	pymattr->chnCtrl.dsRoiSel[1] = 1;
	pymattr->chnCtrl.dsRoiLayer[1] = 0;
	pymattr->chnCtrl.dsRoiInfo[1].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[1].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[1].outWidth = 960;
	pymattr->chnCtrl.dsRoiInfo[1].outHeight = 540;
	pymattr->chnCtrl.dsRoiInfo[1].regionWidth = 960;
	pymattr->chnCtrl.dsRoiInfo[1].regionHeight = 540;
	pymattr->chnCtrl.dsRoiInfo[1].wstrideY = 960;
	pymattr->chnCtrl.dsRoiInfo[1].wstrideUv = 960;


	pymattr->chnCtrl.dsRoiSel[2] = 1;
	pymattr->chnCtrl.dsRoiLayer[2] = 1;
	pymattr->chnCtrl.dsRoiInfo[2].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[2].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[2].outWidth = 480;
	pymattr->chnCtrl.dsRoiInfo[2].outHeight = 270;
	pymattr->chnCtrl.dsRoiInfo[2].regionWidth = 480;
	pymattr->chnCtrl.dsRoiInfo[2].regionHeight = 270;
	pymattr->chnCtrl.dsRoiInfo[2].wstrideY = 480;
	pymattr->chnCtrl.dsRoiInfo[2].wstrideUv = 480;


	pymattr->chnCtrl.dsRoiSel[3] = 1;
	pymattr->chnCtrl.dsRoiLayer[3] = 2;
	pymattr->chnCtrl.dsRoiInfo[3].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[3].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[3].outWidth = 240;
	pymattr->chnCtrl.dsRoiInfo[3].outHeight = 134;
	pymattr->chnCtrl.dsRoiInfo[3].regionWidth = 240;
	pymattr->chnCtrl.dsRoiInfo[3].regionHeight = 134;
	pymattr->chnCtrl.dsRoiInfo[3].wstrideY = 240;
	pymattr->chnCtrl.dsRoiInfo[3].wstrideUv = 240;


	pymattr->chnCtrl.dsRoiSel[4] = 1;
	pymattr->chnCtrl.dsRoiLayer[4] = 3;
	pymattr->chnCtrl.dsRoiInfo[4].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[4].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[4].outWidth = 120;
	pymattr->chnCtrl.dsRoiInfo[4].outHeight = 66;
	pymattr->chnCtrl.dsRoiInfo[4].regionWidth = 120;
	pymattr->chnCtrl.dsRoiInfo[4].regionHeight = 66;
	pymattr->chnCtrl.dsRoiInfo[4].wstrideY = 128;
	pymattr->chnCtrl.dsRoiInfo[4].wstrideUv = 128;


	pymattr->chnCtrl.dsRoiSel[5] = 1;
	pymattr->chnCtrl.dsRoiLayer[5] = 4;
	pymattr->chnCtrl.dsRoiInfo[5].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[5].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[5].outWidth = 60;
	pymattr->chnCtrl.dsRoiInfo[5].outHeight = 32;
	pymattr->chnCtrl.dsRoiInfo[5].regionWidth = 60;
	pymattr->chnCtrl.dsRoiInfo[5].regionHeight = 32;
	pymattr->chnCtrl.dsRoiInfo[5].wstrideY = 64;
	pymattr->chnCtrl.dsRoiInfo[5].wstrideUv = 64;

	return;
}


// Tests that the pymProcessImage
TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_normal)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_normal -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_EQ(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_with_invalid_handle)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_with_invalid_handle -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = pymProcessImage(0, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_with_NULL_inputBufferY)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_with_NULL_inputBufferY -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, NULL, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_with_NULL_inputBufferUV)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_with_NULL_inputBufferUV -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, NULL,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_with_NULL_pymAttr)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_with_NULL_pymAttr -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	pymAttr pymattr_NULL;
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr_NULL, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_with_NULL_outputBufferY)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_with_NULL_outputBufferY -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	void *outbufferY_NULL[HB_PYM_MAX_DS_NUM] = {NULL};
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY_NULL, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_with_NULL_outputBufferUV)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_with_NULL_outputBufferUV -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	void *outbufferUv_NULL[HB_PYM_MAX_DS_NUM] = {NULL};
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv_NULL);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_srcInWidth_is_less_than_32)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_srcInWidth_is_less_than_32 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.srcInWidth = 31;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_srcInWidth_is_greater_than_4096)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_srcInWidth_is_less_than_32 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.srcInWidth = 4097;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_srcInHeight_is_less_than_32)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_srcInHeight_is_less_than_32 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.srcInHeight = 31;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_srcInHeight_is_greater_than_4096)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_srcInHeight_is_greater_than_4096 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.srcInHeight = 4097;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_srcInStrideY_is_less_than_width)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_srcInWidth_is_less_than_32 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.srcInStrideY = 1919;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_srcInStrideY_is_not_16bit_aligned)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_srcInStrideY_is_not_16bit_aligned -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.srcInStrideY = 1921;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_srcInStrideUv_is_less_than_width)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_srcInStrideUv_is_less_than_width -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.srcInStrideUv = 1919;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_srcInStrideUv_is_not_16bit_aligned)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_srcInStrideUv_is_not_16bit_aligned -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.srcInStrideUv = 1921;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_blMaxLayerEn_is_greater_than_5)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_blMaxLayerEn_is_greater_than_5 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.blMaxLayerEn = 6;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_dsRoiEn_is_greater_than_63)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_dsRoiEn_is_greater_than_63 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiEn = 64;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_dsRoiUvBypass_is_greater_than_63)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_dsRoiUvBypass_is_greater_than_63 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiUvBypass = 64;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_dsRoiSel_is_greater_than_1)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_dsRoiSel_is_greater_than_1 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiSel[0] = 2;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_blMaxLayerEn_is_0_dsRoiSel_is_1)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_blMaxLayerEn_is_0_dsRoiSel_is_1 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.blMaxLayerEn = 0;
	pymattr.chnCtrl.dsRoiSel[0] = 1;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_dsRoiSel_is_0_dsRoiLayer_is_1)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_dsRoiSel_is_0_dsRoiLayer_is_1 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiSel[0] = 0;
	pymattr.chnCtrl.dsRoiLayer[0] = 1;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_dsRoiSel_is_1_dsRoiLayer_is_5)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_dsRoiSel_is_0_dsRoiLayer_is_1 -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiSel[5] = 1;
	pymattr.chnCtrl.dsRoiLayer[5] = 5;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_dsRoiSel_is_1_blMaxLayer_is_greater_than_enable)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_dsRoiSel_is_1_blMaxLayer_is_greater_than_enable -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.blMaxLayerEn = 4;
	pymattr.chnCtrl.dsRoiSel[5] = 1;
	pymattr.chnCtrl.dsRoiLayer[5] = 4;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_startTop_is_greater_than_input_height)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_startTop_is_greater_than_input_height -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiInfo[0].startTop = 1081;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_startLeft_is_greater_than_input_width)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_startLeft_is_greater_than_input_width -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiInfo[0].startLeft = 1921;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_startLeft_add_regionWidth_is_greater_than_input_width)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_startLeft_add_regionWidth_is_greater_than_input_width -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiInfo[0].startLeft = 1;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_startTop_add_regionHeight_is_greater_than_input_height)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_startTop_add_regionHeight_is_greater_than_input_height -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiInfo[0].startTop = 1;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_wstrideY_is_less_than_out_width)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_wstrideY_is_less_than_out_width -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiInfo[0].wstrideY = 1919;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_wstrideUv_is_less_than_out_width)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_wstrideUv_is_less_than_out_width -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiInfo[0].wstrideUv = 1919;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_wstrideY_is_not_16bit_aligned)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_wstrideY_is_not_16bit_aligned -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiInfo[0].wstrideY = 1921;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_wstrideUv_is_not_16bit_aligned)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_wstrideUv_is_not_16bit_aligned -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiInfo[0].wstrideUv = 1921;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_vstride_is_less_than_out_height)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_vstride_is_less_than_out_height -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiInfo[0].vstride = 1079;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].vstride;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].vstride * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_misc, api_pym_pymProcessImage_pymAttr_unsupported_outSize)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_pym_pymProcessImage_pymAttr_unsupported_outSize -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	int32_t pym_handle = 0, size;
	int32_t i, temp_total_size, tempy_size, tempuv_size;
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	int ret = 0;
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};
	pymAttr pymattr;
	memset(&pymattr, 0, sizeof(pymAttr));
	pym_init_attr(&pymattr);

	pymattr.chnCtrl.dsRoiInfo[0].outHeight = 500;
	pymattr.chnCtrl.dsRoiInfo[0].outWidth = 900;
	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
	}
	ret = 0;
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	ret = pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);
	EXPECT_LT(ret, 0);

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();
	pymDeinit(pym_handle);
}


}
}
}
