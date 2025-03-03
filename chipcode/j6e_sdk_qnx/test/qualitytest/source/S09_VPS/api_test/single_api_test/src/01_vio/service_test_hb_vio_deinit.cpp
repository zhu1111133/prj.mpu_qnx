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
class service_test_hb_vio_deinit : public ::testing::Test {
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
		}
		test_api_info("============MySetUP   end============");
		return ret;
	}

	void MyTearDown(int api_order, uint32_t pipe_mask)
	{
		test_api_info("============MyTearDown begin============");
		if (api_order == VIO_INIT || api_order == VIO_STOP) {
			hb_vio_deinit();
		}
		if (api_order == VIO_START) {
			for (int i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					hb_vio_stop_pipeline(i);
				}
			}
			hb_vio_deinit();
		}
		test_api_info("============MyTearDown   end============");
	}
};

TEST_F(service_test_hb_vio_deinit, deinit_total_pipeline_1_and_24)
{
	test_api_func_case("hb_vio_deinit with 1 pipe cfg");
	// EXPECT_EQ(hb_vio_init(vio_cfg_pipe_1), HB_VIO_NO_ERR);
	int ret = MySetUP(VIO_INIT, vio_cfg_pipe_1, vio_pipe_mask);
	if (ret != 0) {
		return;
	}
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);

	test_api_func_case("hb_vio_deinit with 24 pipes cfg");
	ret = MySetUP(VIO_INIT, vio_cfg_pipes_24, vio_pipe_mask);
	if (ret != 0) {
		return;
	}
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_deinit, deinit_before_init)
{
	test_api_bad_case("hb_vio_deinit before hb_vio_init");
	EXPECT_EQ(hb_vio_deinit(), -HB_VIO_INVALID_OPERATION);
}

TEST_F(service_test_hb_vio_deinit, deinit_2_times)
{
	test_api_bad_case("hb_vio_deinit 2 times");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_deinit(), -HB_VIO_INVALID_OPERATION);
}

TEST_F(service_test_hb_vio_deinit, deinit_before_stop)
{
	test_api_bad_case("hb_vio_deinit before pipes stop");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
		}
	}
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}
#if 0
			TEST_F(test_hb_vio_deinit, deinit_vio_cfg_invalid){
				test_api_bad_case("hb_vio_deinit before some pipes stop");
				EXPECT_EQ(hb_vio_init(vio_cfg_pipes_24), HB_VIO_NO_ERR);
				for(int i=0; i<MAX_PIPE; i++){
					EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
				}
				sleep(1);
				for(int i=0; i<MAX_PIPE/2; i++){
					EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
				}
				EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
				for(int i=MAX_PIPE/2; i<MAX_PIPE; i++){
					EXPECT_EQ(hb_vio_stop_pipeline(i), -HB_VIO_INVALID_OPERATION);
				}
				EXPECT_EQ(hb_vio_deinit(), -HB_VIO_INVALID_OPERATION);
			}
#endif
}
}
}