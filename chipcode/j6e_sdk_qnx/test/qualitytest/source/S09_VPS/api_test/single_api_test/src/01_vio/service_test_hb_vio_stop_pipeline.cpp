#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vio_api_test.h"
#include "vio_test_utilities.h"

namespace vps
{
namespace vpm
{
namespace
{
// The fixture for testing class hb_vio_deinit.
class service_test_hb_vio_stop_pipeline : public ::testing::Test {
    protected:
	int MySetUP(int api_order, const char *vio_cfg, uint32_t pipe_mask)
	{
		test_api_info("============MySetUP begin============");
		int ret = 0;
		if (api_order == BEFORE_VIO_INIT) {
			test_api_info("BEFORE_VIO_INIT");
		}
		if (api_order >= VIO_INIT) {
			test_api_info("VIO_INIT");
			ret += hb_vio_init(vio_cfg);
		}
		if (api_order >= VIO_START) {
			test_api_info("VIO_START");
			for (int i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					ret += hb_vio_start_pipeline(i);
				}
			}
		}
		if (api_order >= VIO_STOP) {
			test_api_info("VIO_STOP");
			for (int i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					ret += hb_vio_stop_pipeline(i);
				}
			}
		}
		if (api_order >= VIO_DEINIT) {
			ret += hb_vio_deinit();
		}
		if (ret != 0) {
			test_api_info("MySetUP failed..., ret=%d", ret);
			EXPECT_EQ(ret, 0);
		}
		test_api_info("============MySetUP   end============");
		return ret;
	}

	void MyTearDown(int api_order, uint32_t pipe_mask)
	{
		test_api_info("============MyTearDown begin============");
		if (api_order >= VIO_STOP) {
			for (int i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					hb_vio_stop_pipeline(i);
				}
			}

		}
		if (api_order >= VIO_DEINIT) {
			test_api_info("VIO_DEINIT");
			hb_vio_deinit();
		}
		test_api_info("============MyTearDown   end============");
	}

};

TEST_F(service_test_hb_vio_stop_pipeline, stop_total_pipeline_1_and_24)
{
	test_api_func_case("hb_vio_stop_pipeline with 1 pipe cfg");
	uint32_t pipe_mask = 1;
	int ret = MySetUP(VIO_START, vio_cfg_pipe_1, pipe_mask);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
		}
	}
	MyTearDown(VIO_DEINIT, pipe_mask);
	test_api_func_case("hb_vio_stop_pipeline with 24 pipes cfg");
	pipe_mask = 0xFFFF;
	ret = MySetUP(VIO_START, vio_cfg_pipes_24, pipe_mask);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
		}
	}
	MyTearDown(VIO_DEINIT, pipe_mask);
}

TEST_F(service_test_hb_vio_stop_pipeline, stop_less_pipeid)
{
	test_api_bad_case("hb_vio_stop_pipeline stop_less_pipeid");
	uint32_t pipe_mask = 1;
	int ret = MySetUP(VIO_START, vio_cfg_pipe_1, pipe_mask);
	if (ret != 0) {
		return;
	}
	EXPECT_EQ(hb_vio_stop_pipeline(-1), -HB_VIO_CLIENT_BAD_PIPEID);
	MyTearDown(VIO_DEINIT, pipe_mask);
}

TEST_F(service_test_hb_vio_stop_pipeline, stop_more_pipeid)
{
	test_api_bad_case("hb_vio_stop_pipeline stop_more_pipeid");
	uint32_t pipe_mask = 1;
	int ret = MySetUP(VIO_START, vio_cfg_pipe_1, pipe_mask);
	if (ret != 0) {
		return;
	}

	EXPECT_EQ(hb_vio_stop_pipeline(HB_VIO_PIPELINE_MAX), -HB_VIO_CLIENT_BAD_PIPEID);
	MyTearDown(VIO_DEINIT, pipe_mask);
}

TEST_F(service_test_hb_vio_stop_pipeline, stop_unnit_pipeid)
{
	uint32_t pipe_mask = 1;
	int ret = MySetUP(VIO_INIT, vio_cfg_pipe_1, pipe_mask);
	if (ret != 0) {
		return;
	}
	EXPECT_EQ(hb_vio_stop_pipeline(pipe_mask + 1), -HB_VIO_INVALID_OPERATION);
	MyTearDown(VIO_DEINIT, pipe_mask);
}

TEST_F(service_test_hb_vio_stop_pipeline, stop_before_init)
{
	test_api_bad_case("hb_vio_stop_pipeline stop_uninit_pipeid");
	EXPECT_EQ(hb_vio_stop_pipeline(0), -HB_VIO_INVALID_OPERATION);
}

TEST_F(service_test_hb_vio_stop_pipeline, stop_uninit_vio)
{
	uint32_t pipe_mask = 1;
	int ret = MySetUP(VIO_INIT, vio_cfg_pipe_1, pipe_mask);
	if (ret != 0) {
		return;
	}
	EXPECT_EQ(hb_vio_stop_pipeline(pipe_mask + 1), -HB_VIO_INVALID_OPERATION);
	MyTearDown(VIO_DEINIT, pipe_mask);
}

TEST_F(service_test_hb_vio_stop_pipeline, stop_after_deinit)
{
	test_api_bad_case("hb_vio_stop_pipeline after pipes deinit");
	int ret = MySetUP(VIO_DEINIT, vio_cfg_file, vio_pipe_mask);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			EXPECT_EQ(hb_vio_stop_pipeline(i), -HB_VIO_INVALID_OPERATION);
		}
	}
}

TEST_F(service_test_hb_vio_stop_pipeline, stop_after_stop)
{
	test_api_bad_case("hb_vio_stop_pipeline after pipes stop");
	int ret = MySetUP(VIO_STOP, vio_cfg_file, vio_pipe_mask);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
		}
	}
	MyTearDown(VIO_DEINIT, vio_pipe_mask);
}

}
}
}
