#include <fstream>
#include <iostream>
#include <unistd.h>
#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vio_api_test.h"
#include "vio_api_utilities.h"
#include "vio_test_utilities.h"
#include "vio_test_imgs_and_cfgs.h"

using namespace std;

namespace vps
{
namespace vpm
{
namespace
{
class service_test_hb_vio_free_pymbuf_cimdma : public ::testing::Test {
    protected:
	service_test_hb_vio_free_pymbuf_cimdma()
	{
		// You can do set-up work for each test here.
	}
	~service_test_hb_vio_free_pymbuf_cimdma()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}
	void api_test(int api_order, const char *vio_cfg, uint32_t pipe_mask, int32_t result)
	{
		test_api_func_case("service_test_hb_vio_free_pymbuf_cimdma on pym, free_pym_buf_HB_VIO_PYM_DATA_V3");
		int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
		if (ret != 0) {
			testTearDown(api_order, pipe_mask, cam_index, cam_port_mask, sensor_type);
			return;
		}
		for (int i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				pym_buffer_v3_t pym_buf;
				test_api_info("free_pymbuf test %u times...", get_loops);
				for (int j = 0; j < get_loops; j++) {
					test_api_info("j=%d", j);
					ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf);
					if (ret == 0) {
						EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf), result);
					} else {
						usleep(20);
					}
				}
			}
		}
		testTearDown(api_order, pipe_mask, cam_index, cam_port_mask, sensor_type);
	}

	void api_test_type_bad_case(int api_order, const char *vio_cfg, uint32_t pipe_mask, int32_t data_type,
				    int32_t result)
	{
		int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
		if (ret != 0) {
			testTearDown(api_order, pipe_mask, cam_index, cam_port_mask, sensor_type);
			return;
		}
		for (int i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				pym_buffer_v3_t pym_buf;
				test_api_info("free_pymbuf test %u times...", get_loops);
				for (int j = 0; j < get_loops; j++) {
					test_api_info("j=%d", j);
					ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf);
					if (ret == 0) {
						EXPECT_EQ(hb_vio_free_pymbuf(i, (VIO_DATA_TYPE_S)data_type, &pym_buf),
							  result);
						EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf),
							  HB_VIO_NO_ERR);
					} else {
						usleep(20);
					}
				}
			}
		}
		testTearDown(api_order, pipe_mask, cam_index, cam_port_mask, sensor_type);
	}

	void api_test_type_bad_case_no_vin(int api_order, const char *vio_cfg, uint32_t pipe_mask, int32_t data_type,
					   int32_t result)
	{
		test_api_func_case("service_test_hb_vio_free_pymbuf_cimdma on pym, free_pym_buf_HB_VIO_PYM_DATA_V3");
		int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
		if (ret != 0) {
			testTearDown(api_order, pipe_mask, cam_index, cam_port_mask, sensor_type);
			return;
		}

		for (int i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & 1) {
				hb_vio_buffer_t src_buf;
				pym_buffer_v3_t pym_buf;
				test_api_info("free_pymbuf test %u times...", 1);
				for (int j = 0; j < 1; j++) {
					test_api_info("j=%d", j);
					ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
					if (ret == 0) {
						EXPECT_EQ(hb_vio_run_pym(i, &src_buf), HB_VIO_NO_ERR);
						ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf);
						if (ret == 0) {
							EXPECT_EQ(hb_vio_free_pymbuf(i, (VIO_DATA_TYPE_S)data_type,
										     &pym_buf),
								  result);
							EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf),
								  HB_VIO_NO_ERR);

						} else {
							usleep(20);
						}
						EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf),
							  HB_VIO_NO_ERR);
					}
				}
			}
		}
		testTearDown(api_order, pipe_mask, cam_index, cam_port_mask, sensor_type);
	}
};

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_HB_VIO_PYM_DATA_V3)
{
	api_test(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_HB_VIO_PYM_COMMON_DATA)
{
	test_api_func_case("service_test_hb_vio_free_pymbuf_cimdma on pym, free_pym_buf_HB_VIO_PYM_COMMON_DATA");
	int ret =
		testSetUP(VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			pym_buffer_v3_t pym_buf;
			test_api_info("free_pymbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf);
				if (ret == 0) {
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_COMMON_DATA, &pym_buf),
						  -HB_VIO_CLIENT_BAD_TYPE);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
				} else {
					usleep(20);
				}
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_less_pipeid)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_buf_less_pipeid");

	int ret =
		testSetUP(VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			pym_buffer_v3_t src_buf;
			test_api_info("free_pymbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &src_buf);
				if (ret == 0) {
					EXPECT_EQ(hb_vio_free_pymbuf(-1, HB_VIO_PYM_DATA_V3, &src_buf),
						  -HB_VIO_CLIENT_BAD_PIPEID);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &src_buf), HB_VIO_NO_ERR);
				} else {
					usleep(20);
				}
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_more_pipeid)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_buf_more_pipeid");

	int ret =
		testSetUP(VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			pym_buffer_v3_t pym_buf;
			test_api_info("free_pymbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf);
				if (ret == 0) {
					EXPECT_EQ(hb_vio_free_pymbuf(MAX_PIPE, HB_VIO_PYM_DATA_V3, &pym_buf),
						  -HB_VIO_CLIENT_BAD_PIPEID);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
				} else {
					usleep(20);
				}
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_unexist_pipeid)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_buf_unexist_pipeid");

	int ret =
		testSetUP(VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			pym_buffer_v3_t src_buf;
			test_api_info("free_pymbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &src_buf);
				if (ret == 0) {
					EXPECT_EQ(hb_vio_free_pymbuf(i + 1, HB_VIO_PYM_DATA_V3, &src_buf),
						  -HB_VIO_PIPELINE_NULL_POINTER);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &src_buf), HB_VIO_NO_ERR);
				} else {
					usleep(20);
				}
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_null_dst)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_buf_null_dst");

	int ret =
		testSetUP(VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			pym_buffer_v3_t src_buf;
			test_api_info("free_pymbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &src_buf);
				if (ret == 0) {
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, NULL),
						  -HB_VIO_CLIENT_PARAM_NULL);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &src_buf), HB_VIO_NO_ERR);
				} else {
					usleep(20);
				}
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_no_pym_dst_buffer)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_buf_no_pym_dst_buffer");

	int ret =
		testSetUP(VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			pym_buffer_v3_t src_buf;
			pym_buffer_v3_t temp;
			test_api_info("free_pymbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &src_buf);
				if (ret == 0) {
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V2, &temp),
						  -HB_VIO_CLIENT_BAD_TYPE);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &src_buf), HB_VIO_NO_ERR);
				} else {
					usleep(20);
				}
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_before_init)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_buf_before_init");

	int ret = testSetUP(BEFORE_VIO_INIT, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(BEFORE_VIO_INIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			pym_buffer_v3_t src_buf = {0};
			test_api_info("free_pymbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &src_buf),
					  -HB_VIO_PIPELINE_NULL_POINTER);
			}
		}
	}
	testTearDown(BEFORE_VIO_INIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_after_deinit)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_buf_after_deinit");

	int ret =
		testSetUP(VIO_DEINIT, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
	if (ret != 0) {
		testTearDown(VIO_DEINIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			pym_buffer_v3_t src_buf = {0};
			test_api_info("free_pymbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &src_buf),
					  -HB_VIO_PIPELINE_NULL_POINTER);
			}
		}
	}
	testTearDown(VIO_DEINIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_befor_start)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_buf_befor_start");

	int ret = testSetUP(VIO_INIT, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
	if (ret != 0) {
		testTearDown(VIO_INIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			pym_buffer_v3_t src_buf;
			test_api_info("free_pymbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
				ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &src_buf);
				EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
				if (ret == 0) {
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &src_buf), HB_VIO_NO_ERR);
				} else {
					usleep(20);
				}
			}
		}
	}
	testTearDown(VIO_INIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_after_stop)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_buf_befor_start");

	int ret = testSetUP(VIO_STOP, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
	if (ret != 0) {
		testTearDown(VIO_STOP, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			pym_buffer_v3_t src_buf;
			test_api_info("free_pymbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
				ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &src_buf);
				EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
				if (ret == 0) {
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &src_buf), HB_VIO_NO_ERR);
				} else {
					usleep(20);
				}
			}
		}
	}
	testTearDown(VIO_STOP, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

#if 0
			TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_buf_two_times){
				test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_buf_two_times");

				int ret = testSetUP(VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
				if(ret != 0){
					testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
					return ;
				}
				for(int i=0; i<MAX_PIPE; i++){
					if(BIT(i)&vio_pipe_mask){
						pym_buffer_v3_t src_buf;
						test_api_info("free_pymbuf test %u times...", get_loops);
						for(int j=0; j<get_loops; j++){
							test_api_info("j=%d", j);
							ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &src_buf);
							if(ret == 0){

							EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3,&src_buf), HB_VIO_NO_ERR);
							EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3,&src_buf), -HB_VCS_PYM_FREE_FAIL);
							}
						}
					}
				}
				testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
			}
#endif

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_PYM_FEEDBACK_SRC_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_PYM_FEEDBACK_SRC_DATA");

	int ret = testSetUP(VIO_START, vio_cfg_pipe_1, 1, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, 1, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_pymbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
				if (ret == 0) {
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf),
						  HB_VIO_NO_ERR);
				} else {
					usleep(20);
				}
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_IPU_DS0_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_IPU_DS0_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_IPU_DS0_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_IPU_DS1_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_IPU_DS1_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_IPU_DS1_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_IPU_DS2_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_IPU_DS2_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_IPU_DS2_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_IPU_DS3_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_IPU_DS3_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_IPU_DS3_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_IPU_DS4_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_IPU_DS4_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_IPU_DS4_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_IPU_US_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_IPU_US_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_IPU_US_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_PYM_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_PYM_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_PYM_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_GDC_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_GDC_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_GDC_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_GDC_DATA_with_gdc_config)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_GDC_DATA_with_gdc_config");
	int ret = testSetUP(VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, 1, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, 1, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_pymbuf test %u times...", 1);
			for (int j = 0; j < 1; j++) {
				test_api_info("j=%d", j);
				src_buf.img_info.data_type = HB_VIO_GDC_DATA;
				EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_GDC_DATA, &src_buf), -HB_VIO_CLIENT_BAD_TYPE);
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_GDC1_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_GDC1_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_GDC1_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_GDC_FEEDBACK_SRC_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_GDC_FEEDBACK_SRC_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_GDC_FEEDBACK_SRC_DATA,
			       -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_GDC_FEEDBACK_SRC_DATA_with_gdc_config)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_GDC_FEEDBACK_SRC_DATA_with_gdc_config");
	int ret = testSetUP(VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, 1, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, 1, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_pymbuf test %u times...", 1);
			for (int j = 0; j < 1; j++) {
				test_api_info("j=%d", j);
				src_buf.img_info.data_type = HB_VIO_GDC_FEEDBACK_SRC_DATA;
				EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf),
					  -HB_VIO_CLIENT_BAD_TYPE);
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_GDC1_FEEDBACK_SRC_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_GDC1_FEEDBACK_SRC_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_GDC1_FEEDBACK_SRC_DATA,
			       -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_ISP_RAW_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_ISP_RAW_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_ISP_RAW_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_ISP_RAW_DATA_with_no_isp_cfg)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_ISP_RAW_DATA_with_no_isp_cfg");
	api_test_type_bad_case_no_vin(VIO_START, vio_cfg_pipe_1, vio_pipe_mask, HB_VIO_ISP_RAW_DATA,
				      -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_CIM_RAW_DATA_with_no_vin_cfg)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_CIM_RAW_DATA_with_no_vin_cfg");
	api_test_type_bad_case_no_vin(VIO_START, vio_cfg_pipe_1, vio_pipe_mask, HB_VIO_CIM_RAW_DATA,
				      -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_CIM_YUV_DATA_with_no_vin_cfg)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_CIM_YUV_DATA_with_no_vin_cfg");
	api_test_type_bad_case_no_vin(VIO_START, vio_cfg_pipe_1, vio_pipe_mask, HB_VIO_CIM_YUV_DATA,
				      -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_CIM_ROI_DATA_with_no_vin_cfg)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_CIM_ROI_DATA_with_no_vin_cfg");
	api_test_type_bad_case_no_vin(VIO_START, vio_cfg_pipe_1, vio_pipe_mask, HB_VIO_CIM_ROI_DATA,
				      -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_EMBED_DATA_with_no_vin_cfg)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_EMBED_DATA_with_no_vin_cfg");
	api_test_type_bad_case_no_vin(VIO_START, vio_cfg_pipe_1, vio_pipe_mask, HB_VIO_EMBED_DATA,
				      -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_CIM_RAW_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_CIM_RAW_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_CIM_RAW_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_CIM_YUV_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_CIM_YUV_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_CIM_YUV_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_CIM_ROI_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_CIM_ROI_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_CIM_ROI_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_EMBED_DATA)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_EMBED_DATA");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_EMBED_DATA, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_EMBED_INFO)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_EMBED_INFO");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_EMBED_INFO, -HB_VIO_CLIENT_BAD_TYPE);
}

TEST_F(service_test_hb_vio_free_pymbuf_cimdma, free_pym_HB_VIO_DATA_TYPE_MAX)
{
	test_api_func_case("hb_vio_free_pymbuf on pym, free_pym_HB_VIO_DATA_TYPE_MAX");
	api_test_type_bad_case(VIO_START, vio_cfg_file, vio_pipe_mask, HB_VIO_DATA_TYPE_MAX, -HB_VIO_CLIENT_BAD_TYPE);
}
}
}
}
