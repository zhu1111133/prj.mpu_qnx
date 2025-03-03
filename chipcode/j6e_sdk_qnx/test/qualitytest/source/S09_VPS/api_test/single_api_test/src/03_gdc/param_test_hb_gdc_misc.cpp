#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "common_utils.h"
#include "hb_vpfhl_interface.h"
#include "hb_vpfhl_common.h"
#include "hb_mem_mgr.h"
#include "gdc_json_parser.h"
#define vio_test_pr_fmt(fmt) "[VIO TEST UTIL QUE]:[%s][%d]" fmt, __func__, __LINE__
#define ALIGN_UP(a, size) (((a) + (size)-1u) & (~((size)-1u)))

namespace vps
{
namespace vpm
{
namespace
{
// The fixture for testing class gdcProcessImage.
class param_test_hb_gdc_misc : public ::testing::Test {
    protected:
	param_test_hb_gdc_misc()
	{
		// You can do set-up work for each test here.
	}
	~param_test_hb_gdc_misc()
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
	// for gdcProcessImage
};


int gdc_cfg_bin_gen(const char *layout_file, char *config_file, void **cfg_buf, uint64_t *config_size)
{
	int ret = 0;
	window_t *windows = NULL;
	uint32_t wnd_num = 0;
	param_t gdc_param;
	size_t json_sz;
	FILE *f = fopen(layout_file, "r");
	if (!f) {
		vio_gtest_err("Can't open transfo para file %s\n", layout_file);
		return -1;
	}

	fseek(f, 0, SEEK_END);
	errno = 0;
	long ftell_ret = ftell(f);

	if (ftell_ret == -1) {
		fclose(f);
		return -1;
	}
	else
		json_sz = ftell_ret;

	char *json = (char *)malloc(json_sz + 1);
	rewind(f);
	json[fread(json, sizeof(char), json_sz, f)] = 0;
	fclose(f);

	memset(&gdc_param, 0, sizeof(gdc_param));

	if (gdc_parse_json(json, &gdc_param, &windows, &wnd_num)) {
		vio_gtest_err("ERROR: Can't process json\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	free(json);
	json = NULL;

	if (gdc_param.format == FMT_UNKNOWN) {
		vio_gtest_err("Can't process json: unknown frame format.\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	if (wnd_num == 0) {
		vio_gtest_err("Warning: no windows are specified.\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	ret = hb_vio_gen_gdc_cfg(&gdc_param, windows, wnd_num, cfg_buf, config_size);

	if (ret == 0 && config_file != NULL) {
		FILE *f = fopen(config_file, "wb");
		if (f != NULL) {
			fwrite(*cfg_buf, sizeof(char), *config_size, f);
			fclose(f);
		}
	}
	vio_gtest_dbg("gdc gen cfg_buf %p, size %lu \n", *cfg_buf, *config_size);
	gdc_parse_json_clean(&windows, wnd_num);
	return ret;
}

int gdc_cfg_bin_update(uint32_t pipe_id, const char *layout_file)
{
	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	ret = gdc_cfg_bin_gen(layout_file, (char *)"./gdc.bin", (void **)&cfg_buf, &config_size);

	if (ret == 0) {
		vio_gtest_dbg("pipe(%u) cfg_buf(%p) size(%lu)\n", pipe_id, cfg_buf, config_size);
		ret = hb_vio_set_gdc_cfg(pipe_id, cfg_buf, config_size);
		if (cfg_buf) {
			hb_vio_free_gdc_cfg(cfg_buf);
			vio_gtest_dbg("free config_buf %p size(%lu)\n", cfg_buf, config_size);
			cfg_buf = NULL;
		}
		if (ret < 0) {
			vio_gtest_dbg("gdc cfg bin set failed.\n");
			return -1;
		}
	} else {
		vio_gtest_dbg("gdc cfg bin gen failed.\n");
		return -1;
	}
	vio_gtest_dbg("pipe(%u)gdc bin update done.File %s size %lu\n", pipe_id, layout_file, config_size);
	return ret;
}


// Tests that the gdcProcessImage
TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_normal)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_normal -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size, outputBufferY, outputBufferUV, &gdc_config);
	EXPECT_EQ(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_invalid_gdc_handle)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_invalid_gdc_handle -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle + 1, src_common_buf.virt_addr, src_common_buf.virt_addr + size, outputBufferY, outputBufferUV, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_NULL_inputBufferY)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_NULL_inputBufferY -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, NULL, src_common_buf.virt_addr + size, outputBufferY, outputBufferUV, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_invalid_inputBufferY)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_invalid_inputBufferY -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr - 1, src_common_buf.virt_addr + size, outputBufferY, outputBufferUV, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_NULL_inputBufferUV)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_NULL_inputBufferUV -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr, NULL, outputBufferY, outputBufferUV, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_invalid_inputBufferUV)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_invalid_inputBufferUV -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + 2 * size, outputBufferY, outputBufferUV, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_NULL_outputBufferY)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_NULL_outputBufferY -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size, NULL, outputBufferUV, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_invalid_outputBufferY)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_invalid_outputBufferY -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size, dst_common_buf.virt_addr - 1, outputBufferUV, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_NULL_outputBufferUV)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_NULL_outputBufferUV -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size, outputBufferY, NULL, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_invalid_outputBufferUV)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_invalid_outputBufferUV -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size, outputBufferY, dst_common_buf.virt_addr - 1, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_NULL_gdc_config)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_NULL_gdc_config -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_config_t gdc_config_NULL = {0};
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size, outputBufferY, outputBufferUV, &gdc_config_NULL);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_invalid_config_addr)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_invalid_config_addr -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = 0;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size, outputBufferY, outputBufferUV, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_smaller_config_size)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_smaller_config_size -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size / 2;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size, outputBufferY, outputBufferUV, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


TEST_F(param_test_hb_gdc_misc, api_gdc_gdcProcessImage_with_larger_config_size)
{
	vio_gtest_dbg("------- Test case param_test_hb_pym_misc api_gdc_gdcProcessImage_with_larger_config_size -----\n");
	char src_input_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char gdc_cfg_file[128] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *src_pic = src_input_file;
	const char *gdc_cfg = gdc_cfg_file;

	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t size = 0;
	void *outputBufferY = {NULL};
	void *outputBufferUV = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;

	hbn_vnode_handle_t gdc_handle;
	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size * 2;
	gdc_config.input_width = 1920;
	gdc_config.input_height = 1080;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 1920;
	gdc_config.output_height = 1080;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 1;
	gdc_config.sequential_mode = 0;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer src_img success\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");
		else
			vio_gtest_info("GDC alloc buffer out_img success\n");

		ret = read_yuv420_file(src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");
		else
			vio_gtest_info("read_yuv420_file buffer success\n");

		outputBufferY = dst_common_buf.virt_addr;
		outputBufferUV = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
	}

	ret = gdcProcessImage(gdc_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size, outputBufferY, outputBufferUV, &gdc_config);
	EXPECT_NE(ret, 0);

	ret = hb_mem_free_buf(config_bin.fd);
	if (ret < 0)
		vio_gtest_err("gdc config bin free failed\n");
	else
		vio_gtest_info("gdc config bin free success\n");

	hbn_free_gdc_cfg(cfg_buf);
	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		ret = hb_mem_free_buf(src_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc src buffer free failed\n");
		else
			vio_gtest_info("gdc src buffer free success\n");

		ret = hb_mem_free_buf(dst_common_buf.fd);
		if (ret < 0)
			vio_gtest_err("gdc out buffer free failed\n");
		else
			vio_gtest_info("gdc out buffer free success\n");
	}
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
}


}
}
}
