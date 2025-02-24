
#include <gtest/gtest.h>

#include "display_vnode_test.h"
#include "test_log_utils.h"
#include "hb_mem_mgr.h"
#include "format.h"

#include <hbn_idu_cfg.h>
#include <hbn_vpf_interface.h>
#include <idu_interface.h>
#include <unistd.h>


using namespace std;
using namespace ::testing;

static const char *idu_cfg[2] = {
	"/app/testcase/S12_Display/testsuite/cfg/vnode/soc/idu_plane1_nv12_wb_nv12_1080p_30fps/idu_config.json",
	"/app/testcase/S12_Display/testsuite/cfg/vnode/soc/idu_plane1_nv12_wb_nv12_1080p_30fps/idu_config.json",
};

static const char *idu_wb_cfg[2] = {
	"/app/testcase/S12_Display/testsuite/cfg/vnode/soc/idu_plane1_nv12_wb_nv12_1080p_30fps/idu_config.json",
	"/app/testcase/S12_Display/testsuite/cfg/vnode/soc/idu_plane1_nv12_wb_nv12_1080p_30fps/idu_config.json",
};

static const char *idu_oneshot_cfg[2] = {
	"/app/testcase/S12_Display/testsuite/cfg/vnode/soc/idu_plane1_nv12_wb_nv12_1080p_oneshot/idu_config.json",
	"/app/testcase/S12_Display/testsuite/cfg/vnode/soc/idu_plane1_nv12_wb_nv12_1080p_oneshot/idu_config.json",
};

class DispVnodeVapiTest_I : public testing::TestWithParam<int> {
	protected:
		virtual void SetUp()
		{
			pthread_mutex_init(&vnode_lock, NULL);
		}

		virtual void TearDown()
		{
			pthread_mutex_destroy(&vnode_lock);
		}

		bool check_params(int32_t id)
		{

			if (id < (int32_t)MAX_DISP_NUM && id >= 0) {
				return true;
			}

			return false;
		}

	public:
		pthread_mutex_t vnode_lock;
};

INSTANTIATE_TEST_SUITE_P(DispVnodeVapiRange_I, DispVnodeVapiTest_I, Range(-1, 3, 1));

class DispVnodeVapiTest_C : public testing::TestWithParam< testing::tuple<int32_t, int32_t> > {
	protected:
		virtual void SetUp()
		{
			pthread_mutex_init(&vnode_lock, NULL);
		}

		virtual void TearDown()
		{
			pthread_mutex_destroy(&vnode_lock);
		}

		bool check_params(int32_t id, int32_t layer)
		{

			if ((id < (int32_t)MAX_DISP_NUM && id >= 0) && (layer < IDU_ICHN_NUM && layer >= 0)) {
				return true;
			}

			return false;
		}

		bool check_layer(int32_t layer)
		{

			if ((layer < IDU_ICHN_NUM && layer >= 0)) {
				return true;
			}

			return false;
		}

		bool check_id(int32_t id)
		{

			if ((id < (int32_t)MAX_DISP_NUM && id >= 0)) {
				return true;
			}

			return false;
		}


	public:
		pthread_mutex_t vnode_lock;
};
INSTANTIATE_TEST_SUITE_P(DispVnodeVapiRange_C, DispVnodeVapiTest_C, testing::Combine(::testing::Range(-1, 3, 1), ::testing::Range(-1, IDU_ICHN_NUM + 1, 1)));

class DispVnodeVapiTest_NOID : public testing::TestWithParam<int> {
	protected:
		virtual void SetUp()
		{
			pthread_mutex_init(&vnode_lock, NULL);
		}

		virtual void TearDown()
		{
			pthread_mutex_destroy(&vnode_lock);
		}

		bool check_params(int32_t id)
		{

			if (id < (int32_t)MAX_DISP_NUM && id >= 0) {
				return true;
			}

			return false;
		}

	public:
		pthread_mutex_t vnode_lock;
};

class DispVnodeVapiTest_I_NOID : public testing::TestWithParam<int> {
	protected:
		virtual void SetUp()
		{
			pthread_mutex_init(&vnode_lock, NULL);
		}

		virtual void TearDown()
		{
			pthread_mutex_destroy(&vnode_lock);
		}

		bool check_layer(int32_t layer)
		{

			if ((layer < IDU_ICHN_NUM && layer >= 0)) {
				return true;
			}

			return false;
		}

	public:
		pthread_mutex_t vnode_lock;
};

INSTANTIATE_TEST_SUITE_P(DispVnodeVapiRange_I_NOID, DispVnodeVapiTest_I_NOID, Range(-1, IDU_ICHN_NUM + 1, 1));

//QT-S12E02C04-0001
//QT-S12-API-0001
TEST_P(DispVnodeVapiTest_I, vapi_init_id_repeat)
{

	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I hbn_init_deinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), -HB_DISP_ALREADY_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0002
TEST_P(DispVnodeVapiTest_I, vapi_init_dev_id_multiprocess_p1)
{
	disp_test_params_t params;
	uint32_t flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
		sleep(3);
		EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
	}
}
//QT-S12-API-0002
TEST_P(DispVnodeVapiTest_I, vapi_init_dev_id_multiprocess_p2)
{
	disp_test_params_t params;
	uint32_t flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), -HB_DISP_OPEN_DEVICE_FAIL);
	}
}

//QT-S12E02C04-0002
//TODO:2 process init same idu

//QT-S12E02C04-0003
//QT-S12-API-0003
TEST_P(DispVnodeVapiTest_I, vapi_init_id_invalid_id)
{

	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I hbn_init_deinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[0]), -HB_DISP_INVALID_DISP_ID);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[1]), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//QT-S12E02C04-0004
//QT-S12-API-0004
TEST_P(DispVnodeVapiTest_I, vapi_init_id_invalid_cfg)
{

	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I hbn_init_deinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);

	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, NULL), -HB_DISP_OPEN_CFG_FILE_FAIL);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, "/usr/share/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, "/usr/share/idu/null_cfg/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0005
TEST_P(DispVnodeVapiTest_I, vapi_start_id_repeat)
{

	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I hbn_init_deinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);	//init
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);	//start after init
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);	//start after start
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

TEST_P(DispVnodeVapiTest_I, vapi_start_id_startstop)
{

	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_start_id_startstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);	//init
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);	//start after init
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);	//start after start
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0006
//QT-S12-API-0006
TEST_P(DispVnodeVapiTest_I, vapi_start_id_afterstop)
{

	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I hbn_init_deinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0007
//QT-S12-API-0007
TEST_P(DispVnodeVapiTest_I, vapi_start_id_beforeinit)
{

	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I hbn_init_deinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_start_id(params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0008
//QT-S12-API-0008
TEST_P(DispVnodeVapiTest_I, vapi_start_id_afterclose)
{

	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I hbn_init_deinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0009
//QT-S12-API-0009
TEST_P(DispVnodeVapiTest_I, vapi_start_id_mismatch)
{

	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I hbn_init_deinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id((params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0010
//QT-S12-API-0010
TEST_P(DispVnodeVapiTest_I, vapi_start_id_invalid_id)
{

	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I hbn_init_deinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_start_id(params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//////////////hb_disp_layer_on_id///////////////////

//QT-S12E02C04-0011
//QT-S12-API-0011
TEST_P(DispVnodeVapiTest_C, vapi_layer_on_id_afterinit)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_layer_on_id(layer, params.idu_id), -HB_DISP_LAYER_ON_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0012
//QT-S12-API-0012
TEST_P(DispVnodeVapiTest_C, vapi_layer_on_id_afterstart)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_layer_on_id(layer, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0013
//QT-S12-API-0013
TEST_P(DispVnodeVapiTest_C, vapi_layer_on_id_afterstop)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_layer_on_id(layer, params.idu_id), -HB_DISP_LAYER_ON_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0014
//QT-S12-API-0014
TEST_P(DispVnodeVapiTest_C, vapi_layer_on_id_repeat)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_layer_on_id(layer, params.idu_id), 0);
			EXPECT_EQ(hb_disp_layer_on_id(layer, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0015
//QT-S12-API-0015
TEST_P(DispVnodeVapiTest_C, vapi_layer_on_id_beforeinit)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_layer_on_id(layer, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0016
//QT-S12-API-0016
TEST_P(DispVnodeVapiTest_C, vapi_layer_on_id_afterclose)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_layer_on_id(layer, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0017
//QT-S12-API-0017
TEST_P(DispVnodeVapiTest_C, vapi_layer_on_id_invalid_layer)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_invalid_layer id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			if (check_id(params.idu_id)) {
				EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
				EXPECT_EQ(hb_disp_layer_on_id(layer, params.idu_id), -HB_DISP_INVALID_CHN_NO);
				EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			}
		}
	}
}

//QT-S12E02C04-0018
//QT-S12-API-0018
TEST_P(DispVnodeVapiTest_C, vapi_layer_on_id_mismatch)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_layer_on_id(layer, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0019
//QT-S12-API-0019
TEST_P(DispVnodeVapiTest_C, vapi_layer_on_id_invalid_id)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_id(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			if (check_layer(layer)) {
				EXPECT_EQ(hb_disp_layer_on_id(layer, params.idu_id), -HB_DISP_INVALID_DISP_ID);
			}
		}
	}
}

//QT-S12E02C04-0020
//QT-S12-API-0020
TEST_P(DispVnodeVapiTest_C, vapi_layer_off_id_afteron)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_afteron id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_layer_on_id(layer, params.idu_id), -HB_DISP_LAYER_ON_FAIL);
			EXPECT_EQ(hb_disp_layer_off_id(layer, params.idu_id), -HB_DISP_LAYER_ON_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0021
//QT-S12-API-0021
TEST_P(DispVnodeVapiTest_C, vapi_layer_off_id_repeat)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_layer_on_id(layer, params.idu_id), -HB_DISP_LAYER_ON_FAIL);
			EXPECT_EQ(hb_disp_layer_off_id(layer, params.idu_id), -HB_DISP_LAYER_ON_FAIL);
			EXPECT_EQ(hb_disp_layer_off_id(layer, params.idu_id), -HB_DISP_LAYER_ON_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0022
//QT-S12-API-0022
TEST_P(DispVnodeVapiTest_C, vapi_layer_off_id_beforeinit)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_layer_off_id(layer, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0023
//QT-S12-API-0023
TEST_P(DispVnodeVapiTest_C, vapi_layer_off_id_afterclose)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_layer_off_id(layer, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0024
//QT-S12-API-0024
TEST_P(DispVnodeVapiTest_C, vapi_layer_off_id_invalid_layer)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag && check_id(params.idu_id)) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_layer_off_id(layer, params.idu_id), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}


//QT-S12E02C04-0025
//QT-S12-API-0025
TEST_P(DispVnodeVapiTest_C, vapi_layer_off_id_mismatch)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_layer_off_id(layer, (params.idu_id + 1) % 2), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0026
//QT-S12-API-0026
TEST_P(DispVnodeVapiTest_C, vapi_layer_off_id_invalid_id)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_id(params.idu_id);
	if (false == flag && check_layer(layer)) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_layer_off_id(layer, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//QT-S12E02C04-0027
//QT-S12-API-0027
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_afterinit)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0028
//QT-S12-API-0028
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_afterstart)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_SET_OUT_CFG_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0029
//QT-S12-API-0029
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_afterstop)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_SET_OUT_CFG_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0030
//QT-S12-API-0030
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_repeat)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_SET_OUT_CFG_FAIL);
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_SET_OUT_CFG_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0031
//QT-S12-API-0031
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_beforeinit)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0032
//QT-S12-API-0032
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_afterclose)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0033
//QT-S12-API-0033
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_cfgnull)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_output_cfg_id(NULL, params.idu_id), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0034
//QT-S12-API-0034
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_errsize)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_errsize id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			cfg.width = 4000;
			cfg.height = 4000;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12-API-0035
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_errppcon1)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon1.dithering_flag = 2;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon1.dithering_en = 2;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon1.gamma_en = 2;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon1.hue_en = 2;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon1.sat_en = 2;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon1.con_en = 2;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon1.bright_en = 2;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon1.contrast = 64;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12-API-0036
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_errppcon2)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon2.theta_abs = 256;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon2.saturation = 256;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon2.off_contrast = 256;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.ppcon2.off_bright = 128;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12-API-0037
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_errtiming)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.timing.hbp = 0x1000;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.timing.hfp = 0x1000;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.timing.hs = 0x1000;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.timing.vbp = 0x1000;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.timing.vfp = 0x1000;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			cfg.timing.vs = 0x1000;
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0035
//QT-S12-API-0038
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_mismatch)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_output_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0036
//QT-S12-API-0039
TEST_P(DispVnodeVapiTest_I, vapi_set_output_id_invalid_id)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_output_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//QT-S12E02C04-0037
//QT-S12-API-0040
TEST_P(DispVnodeVapiTest_I, vapi_get_output_id_afterinit)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0038
//QT-S12-API-0041
TEST_P(DispVnodeVapiTest_I, vapi_get_output_id_afterstart)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0039
//QT-S12-API-0042
TEST_P(DispVnodeVapiTest_I, vapi_get_output_id_afterstop)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0040
//QT-S12-API-0043
TEST_P(DispVnodeVapiTest_I, vapi_get_output_id_repeat)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0041
//QT-S12-API-0044
TEST_P(DispVnodeVapiTest_I, vapi_get_output_id_beforeinit)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0042
//QT-S12-API-0045
TEST_P(DispVnodeVapiTest_I, vapi_get_output_id_afterclose)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0043
//QT-S12-API-0046
TEST_P(DispVnodeVapiTest_I, vapi_get_output_id_cfgnull)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_cfgnull id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(NULL, params.idu_id), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0044
//QT-S12-API-0047
TEST_P(DispVnodeVapiTest_I, vapi_get_output_id_mismatch)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0045
//QT-S12-API-0048
TEST_P(DispVnodeVapiTest_I, vapi_get_output_id_invalid_id)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_output_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//QT-S12E02C04-0046
//QT-S12-API-0049
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_afterinit)
{
	upscaling_cfg_t cfg = {0};
	struct channel_base_cfg_s chn_cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_upscaling_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &chn_cfg, params.idu_id), 0);
			cfg.layer_no = layer;
			cfg.tgt_height = 1620;
			cfg.tgt_width = 2880;
			cfg.src_height = chn_cfg.crop_height;
			cfg.src_width = chn_cfg.crop_width;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0047
//QT-S12-API-0050
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_afterstart)
{
	upscaling_cfg_t cfg = {0};
	struct channel_base_cfg_s chn_cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_upscaling_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &chn_cfg, params.idu_id), 0);
			cfg.layer_no = layer;
			cfg.tgt_height = 1620;
			cfg.tgt_width = 2880;
			cfg.src_height = chn_cfg.crop_height;
			cfg.src_width = chn_cfg.crop_width;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0048
//QT-S12-API-0051
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_afterstop)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;
	struct channel_base_cfg_s chn_cfg = {0};

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_upscaling_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &chn_cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);

			cfg.layer_no = layer;
			cfg.tgt_height = chn_cfg.crop_height;
			cfg.tgt_width = chn_cfg.crop_width;
			cfg.src_height = chn_cfg.crop_height / 2;
			cfg.src_width = chn_cfg.crop_width / 2;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_SET_UPSCALE_CFG_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0049
//QT-S12-API-0052
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_repeat)
{
	upscaling_cfg_t cfg = {0};
	struct channel_base_cfg_s chn_cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_upscaling_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &chn_cfg, params.idu_id), 0);
			cfg.layer_no = layer;
			cfg.tgt_height = 1620;
			cfg.tgt_width = 2880;
			cfg.src_height = chn_cfg.crop_height;
			cfg.src_width = chn_cfg.crop_width;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0050
//QT-S12-API-0053
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_beforeinit)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_upscaling_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_NOT_INIT);
			cfg.layer_no = layer;
			cfg.tgt_height = 1000;
			cfg.tgt_width = 1000;
			cfg.src_height = 500;
			cfg.src_width = 500;
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0051
//QT-S12-API-0054
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_afterclose)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_upscaling_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			cfg.layer_no = layer;
			cfg.tgt_height = 1000;
			cfg.tgt_width = 1000;
			cfg.src_height = 500;
			cfg.src_width = 500;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0052
//QT-S12-API-0055
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_cfgnull)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_upscaling_id_cfgnull id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(NULL, params.idu_id), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0053
//QT-S12-API-0056
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_errcfg)
{
	upscaling_cfg_t cfg = {0};
	upscaling_cfg_t right_cfg = {1, 0, 1920, 1080, 2880, 1440};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_upscaling_id_cfgnull id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			memcpy((void *)&cfg, &right_cfg, sizeof(upscaling_cfg_t));
			cfg.layer_no = layer;
			cfg.enable=2;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			memcpy((void *)&cfg, &right_cfg, sizeof(upscaling_cfg_t));
			cfg.layer_no = layer;
			cfg.src_width = 0;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			memcpy((void *)&cfg, &right_cfg, sizeof(upscaling_cfg_t));
			cfg.layer_no = layer;
			cfg.src_width = 4000;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			memcpy((void *)&cfg, &right_cfg, sizeof(upscaling_cfg_t));
			cfg.layer_no = layer;
			cfg.src_height = 0;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			memcpy((void *)&cfg, &right_cfg, sizeof(upscaling_cfg_t));
			cfg.layer_no = layer;
			cfg.src_height = 3000;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			memcpy((void *)&cfg, &right_cfg, sizeof(upscaling_cfg_t));
			cfg.layer_no = layer;
			cfg.tgt_height = 1000;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			memcpy((void *)&cfg, &right_cfg, sizeof(upscaling_cfg_t));
			cfg.layer_no = layer;
			cfg.tgt_width = 1000;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0054
//QT-S12-API-0057
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_mismatch)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_upscaling_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			cfg.layer_no = layer;
			cfg.src_width = 500;
			cfg.src_height = 500;
			cfg.tgt_width = 250;
			cfg.tgt_height = 250;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0055
//QT-S12-API-0058
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_inivalid_id)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_upscaling_id_mismatch id%d -----\n", params.idu_id);
	flag = check_id(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			cfg.layer_no = layer;
			cfg.src_width = 500;
			cfg.src_height = 500;
			cfg.tgt_width = 250;
			cfg.tgt_height = 250;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//QT-S12-API-0059
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_closed_layer)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	flag = check_id(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			layer = 1;
			cfg.layer_no = layer;
			cfg.src_width = 500;
			cfg.src_height = 500;
			cfg.tgt_width = 250;
			cfg.tgt_height = 250;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12-API-0060
TEST_P(DispVnodeVapiTest_C, vapi_set_upscaling_id_invalid_layer)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	flag = check_id(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			layer = 6;
			cfg.layer_no = layer;
			cfg.src_width = 500;
			cfg.src_height = 500;
			cfg.tgt_width = 250;
			cfg.tgt_height = 250;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//////////////////////////////////////////

//QT-S12E02C04-0056
//QT-S12-API-0061
TEST_P(DispVnodeVapiTest_C, vapi_get_upscaling_id_afterinit)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_upscaling_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_get_upscaling_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0057
//QT-S12-API-0062
TEST_P(DispVnodeVapiTest_C, vapi_get_upscaling_id_afterstart)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_upscaling_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_get_upscaling_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0058
//QT-S12-API-0063
TEST_P(DispVnodeVapiTest_C, vapi_get_upscaling_id_afterstop)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_upscaling_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_get_upscaling_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0059
//QT-S12-API-0064
TEST_P(DispVnodeVapiTest_C, vapi_get_upscaling_id_repeat)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_upscaling_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_get_upscaling_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_upscaling_cfg_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0060
//QT-S12-API-0065
TEST_P(DispVnodeVapiTest_C, vapi_get_upscaling_id_beforeinit)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_upscaling_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0061
//QT-S12-API-0066
TEST_P(DispVnodeVapiTest_C, vapi_get_upscaling_id_afterclose)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_upscaling_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_get_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0062
//QT-S12-API-0067
TEST_P(DispVnodeVapiTest_C, vapi_get_upscaling_id_cfgnull)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_upscaling_id_cfgnull id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_upscaling_cfg_id(NULL, params.idu_id), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0063
//QT-S12-API-0068
TEST_P(DispVnodeVapiTest_C, vapi_get_upscaling_id_mismatch)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_upscaling_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_get_upscaling_cfg_id(&cfg, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0064
//QT-S12-API-0069
TEST_P(DispVnodeVapiTest_C, vapi_get_upscaling_id_inivalid_id)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_upscaling_id_inivalid_id id%d -----\n", params.idu_id);
	flag = check_id(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			cfg.layer_no = layer;
			cfg.src_width = 500;
			cfg.src_height = 500;
			cfg.tgt_width = 250;
			cfg.tgt_height = 250;
			EXPECT_EQ(hb_disp_get_upscaling_cfg_id(&cfg, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

/////////////////////////////////////////

//QT-S12E02C04-0065
//QT-S12-API-0070
TEST_P(DispVnodeVapiTest_C, vapi_set_channel_id_afterinit)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_channel_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0066
//QT-S12-API-0071
TEST_P(DispVnodeVapiTest_C, vapi_set_channel_id_afterstart)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_channel_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0067
//QT-S12-API-0072
TEST_P(DispVnodeVapiTest_C, vapi_set_channel_id_afterstop)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_channel_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0068
//QT-S12-API-0073
TEST_P(DispVnodeVapiTest_C, vapi_set_channel_id_repeat)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_channel_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0069
//QT-S12-API-0074
TEST_P(DispVnodeVapiTest_C, vapi_set_channel_id_beforeinit)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_channel_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0070
//QT-S12-API-0075
TEST_P(DispVnodeVapiTest_C, vapi_set_channel_id_afterclose)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_channel_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0071
//QT-S12-API-0076
TEST_P(DispVnodeVapiTest_C, vapi_set_channel_id_invalid_layer)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_channel_id_invalid_layer id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag && check_id(params.idu_id)) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0072
//QT-S12-API-0077
TEST_P(DispVnodeVapiTest_C, vapi_set_channel_id_nullcfg)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_channel_id_nullcfg id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, NULL, params.idu_id), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0073
//QT-S12-API-0078
TEST_P(DispVnodeVapiTest_C, vapi_set_channel_id_errcfg)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_channel_id_errcfg id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			memset(&cfg, 0, sizeof(struct channel_base_cfg_s));
			cfg.channel = layer;
			if (cfg.channel == IDU_ICHN3 || cfg.channel == IDU_ICHN4) {
				cfg.format = MEM_PIX_FMT_ARGB;
			} else {
				cfg.format = MEM_PIX_FMT_NV16;
			}

			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);

			cfg.width = MAX_FRAME_WIDTH + 1;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_INPUT_WIDTH;
			cfg.crop_height = MAX_INPUT_HEIGHT;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT + 1;
			cfg.crop_width = MAX_INPUT_WIDTH;
			cfg.crop_height = MAX_INPUT_HEIGHT;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_INPUT_WIDTH + 1;
			cfg.crop_height = MAX_INPUT_HEIGHT;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_INPUT_WIDTH;
			cfg.height = MAX_INPUT_HEIGHT;
			cfg.crop_width = MAX_INPUT_WIDTH;
			cfg.crop_height = MAX_INPUT_HEIGHT + 1;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_INPUT_WIDTH + 1;
			cfg.crop_height = cfg.height;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_INPUT_WIDTH;
			cfg.crop_height = cfg.height + 1;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_INPUT_WIDTH;
			cfg.crop_height = MAX_INPUT_HEIGHT;
			cfg.enable = 2;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_SET_CHN_CFG_FAIL);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_INPUT_WIDTH;
			cfg.crop_height = MAX_INPUT_HEIGHT;
			cfg.pri = 6;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = 0;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = 0;
			cfg.crop_height = MAX_INPUT_HEIGHT;
			cfg.pri = layer;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_SET_CHN_CFG_FAIL);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = 0;
			cfg.crop_width = MAX_INPUT_WIDTH;
			cfg.crop_height = 0;
			cfg.pri = layer;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_SET_CHN_CFG_FAIL);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_INPUT_WIDTH;
			cfg.crop_height = MAX_INPUT_HEIGHT;
			cfg.xposition = MAX_FRAME_WIDTH + 1;
			cfg.pri = layer;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_INPUT_WIDTH;
			cfg.crop_height = MAX_INPUT_HEIGHT;
			cfg.xposition = 0;
			cfg.yposition = MAX_FRAME_HEIGHT + 1;
			cfg.pri = layer;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_INPUT_WIDTH;
			cfg.crop_height = MAX_INPUT_HEIGHT;
			cfg.alpha_en = 1;
			cfg.alpha = 256;
			cfg.pri = layer;
			cfg.xposition = 0;
			cfg.yposition = 0;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_INPUT_WIDTH;
			cfg.crop_height = MAX_INPUT_HEIGHT;
			cfg.xposition = 0;
			cfg.yposition = 0;
			cfg.alpha = 0;
			cfg.ov_mode = 6;
			cfg.pri = layer;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = cfg.width + 1;
			cfg.crop_height = cfg.height;
			cfg.xposition = 0;
			cfg.yposition = 0;
			cfg.pri = layer;
			cfg.ov_mode = 2;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = cfg.width;
			cfg.crop_height = cfg.height + 1;
			cfg.xposition = 0;
			cfg.yposition = 0;
			cfg.pri = layer;
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);

			if (cfg.channel == IDU_ICHN3 || cfg.channel == IDU_ICHN4) {
				cfg.width = MAX_FRAME_WIDTH;
				cfg.height = MAX_FRAME_HEIGHT;
				cfg.crop_width = MAX_INPUT_WIDTH;
				cfg.crop_height = MAX_INPUT_HEIGHT;
				cfg.xposition = 0;
				cfg.yposition = 0;
				cfg.format = MEM_PIX_FMT_NV16;
				cfg.pri = layer;
				EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			} else {
				cfg.width = MAX_FRAME_WIDTH;
				cfg.height = MAX_FRAME_HEIGHT;
				cfg.crop_width = MAX_INPUT_WIDTH;
				cfg.crop_height = MAX_INPUT_HEIGHT;
				cfg.xposition = 0;
				cfg.yposition = 0;
				cfg.format = MEM_PIX_FMT_ARGB;
				cfg.pri = layer;
				EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			}

			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0074
//QT-S12-API-0079
TEST_P(DispVnodeVapiTest_C, vapi_set_channel_id_mismatch)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_channel_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0075
//QT-S12-API-0080
TEST_P(DispVnodeVapiTest_C, vapi_set_channel_id_invalid_id)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_channel_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_id(params.idu_id);
	if (false == flag && check_layer(layer)) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

/////////////////////////////////////////

//QT-S12E02C04-0076
//QT-S12-API-0081
TEST_P(DispVnodeVapiTest_C, vapi_get_channel_id_afterinit)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_channel_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0077
//QT-S12-API-0082
TEST_P(DispVnodeVapiTest_C, vapi_get_channel_id_afterstart)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_channel_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0078
//QT-S12-API-0083
TEST_P(DispVnodeVapiTest_C, vapi_get_channel_id_afterstop)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_channel_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0079
//QT-S12-API-0084
TEST_P(DispVnodeVapiTest_C, vapi_get_channel_id_repeat)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_channel_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0080
//QT-S12-API-0085
TEST_P(DispVnodeVapiTest_C, vapi_get_channel_id_beforeinit)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_channel_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0081
//QT-S12-API-0086
TEST_P(DispVnodeVapiTest_C, vapi_get_channel_id_afterclose)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_channel_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0082
//QT-S12-API-0087
TEST_P(DispVnodeVapiTest_C, vapi_get_channel_id_invalid_layer)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_channel_id_invalid_layer id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag && check_id(params.idu_id)) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0083
//QT-S12-API-0088
TEST_P(DispVnodeVapiTest_C, vapi_get_channel_id_nullcfg)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_channel_id_nullcfg id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, NULL, params.idu_id), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0084
//QT-S12-API-0089
TEST_P(DispVnodeVapiTest_C, vapi_get_channel_id_mismatch)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_channel_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0085
//QT-S12-API-0090
TEST_P(DispVnodeVapiTest_C, vapi_get_channel_id_invalid_id)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id =  testing::get<0>(GetParam());
	layer= testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_channel_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_id(params.idu_id);
	if (false == flag && check_layer(layer)) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//////////////hb_disp_set_timing_id///////////////////

//QT-S12E02C04-0086
//QT-S12-API-0091
TEST_P(DispVnodeVapiTest_I, vapi_set_timing_id_afterinit)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0087
//QT-S12-API-0092
TEST_P(DispVnodeVapiTest_I, vapi_set_timing_id_afterstart)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_SET_TIMING_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0088
//QT-S12-API-0093
TEST_P(DispVnodeVapiTest_I, vapi_set_timing_id_afterstop)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_SET_TIMING_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0089
//QT-S12-API-0094
TEST_P(DispVnodeVapiTest_I, vapi_set_timing_id_repeat)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_SET_TIMING_FAIL);
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_SET_TIMING_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0090
//QT-S12-API-0095
TEST_P(DispVnodeVapiTest_I, vapi_set_timing_id_beforeinit)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0091
//QT-S12-API-0096
TEST_P(DispVnodeVapiTest_I, vapi_set_timing_id_afterclose)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0092
//QT-S12-API-0097
TEST_P(DispVnodeVapiTest_I, vapi_set_timing_id_nullcfg)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_nullcfg id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_timing_id(NULL, params.idu_id), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12-API-0098
TEST_P(DispVnodeVapiTest_I, vapi_set_timing_id_errcfg)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			memset(&cfg, 0, sizeof(disp_timing_t));
			cfg.hbp = 0x400;
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			memset(&cfg, 0, sizeof(disp_timing_t));
			cfg.hfp = 0x400;
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			memset(&cfg, 0, sizeof(disp_timing_t));
			cfg.hs = 0x400;
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			memset(&cfg, 0, sizeof(disp_timing_t));
			cfg.vbp = 0x400;
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			memset(&cfg, 0, sizeof(disp_timing_t));
			cfg.vfp = 0x400;
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			memset(&cfg, 0, sizeof(disp_timing_t));
			cfg.vs = 0x400;
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0093
//QT-S12-API-0099
TEST_P(DispVnodeVapiTest_I, vapi_set_timing_id_mismatch)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_nullcfg id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0094
//QT-S12-API-0100
TEST_P(DispVnodeVapiTest_I, vapi_set_timing_id_invalid_id)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_timing_id(&cfg, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//////////////hb_disp_set_gamma_cfg_id///////////////////

//QT-S12E02C04-0095
//QT-S12-API-0101
TEST_P(DispVnodeVapiTest_I, vapi_set_gamma_id_afterinit)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0096
//QT-S12-API-0102
TEST_P(DispVnodeVapiTest_I, vapi_set_gamma_id_afterstart)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0097
//QT-S12-API-0103
TEST_P(DispVnodeVapiTest_I, vapi_set_gamma_id_afterstop)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0098
//QT-S12-API-0104
TEST_P(DispVnodeVapiTest_I, vapi_set_gamma_id_repeat)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0099
//QT-S12-API-0105
TEST_P(DispVnodeVapiTest_I, vapi_set_gamma_id_beforeinit)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-00100
//QT-S12-API-0106
TEST_P(DispVnodeVapiTest_I, vapi_set_gamma_id_afterclose)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0101
//QT-S12-API-0107
TEST_P(DispVnodeVapiTest_I, vapi_set_gamma_id_errcfg)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_errcfg id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		gamma = -0.5;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0102
//QT-S12-API-0108
TEST_P(DispVnodeVapiTest_I, vapi_set_gamma_id_mismatch)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0103
//QT-S12-API-0109
TEST_P(DispVnodeVapiTest_I, vapi_set_gamma_id_invalid_id)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//////////////hb_disp_set_output_dynamic_cfg_id///////////////////
static output_dynamic_cfg_t get_output_dynamic_cfg(uint32_t disp_id)
{
	output_cfg_t output_cfg;

	EXPECT_EQ(0, hb_disp_get_output_cfg_id(&output_cfg, disp_id));

	output_dynamic_cfg_t output_dynamic_cfg;
	output_dynamic_cfg.bgmode = output_cfg.bgmode;
	output_dynamic_cfg.bgcolor = output_cfg.bgcolor;
	output_dynamic_cfg.bt601_709_sel = output_cfg.bt601_709_sel;
	output_dynamic_cfg.ppcon1 = output_cfg.ppcon1;
	output_dynamic_cfg.ppcon2 = output_cfg.ppcon2;
	output_dynamic_cfg.gamma_cfg = output_cfg.gamma_cfg;

	return output_dynamic_cfg;
}

TEST_P(DispVnodeVapiTest_I, vapi_set_output_dynamic_cfg_id_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			auto output_dynamic_cfg = get_output_dynamic_cfg(params.idu_id);
			EXPECT_EQ(hb_disp_set_output_dynamic_cfg_id(&output_dynamic_cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

TEST_P(DispVnodeVapiTest_I, vapi_set_output_dynamic_cfg_id_afterstart)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			auto output_dynamic_cfg = get_output_dynamic_cfg(params.idu_id);
			EXPECT_EQ(hb_disp_set_output_dynamic_cfg_id(&output_dynamic_cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

TEST_P(DispVnodeVapiTest_I, vapi_set_output_dynamic_cfg_id_afterstop)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			auto output_dynamic_cfg = get_output_dynamic_cfg(params.idu_id);
			EXPECT_EQ(hb_disp_set_output_dynamic_cfg_id(&output_dynamic_cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_output_dynamic_cfg_id(&output_dynamic_cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

TEST_P(DispVnodeVapiTest_I, vapi_set_output_dynamic_cfg_id_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			auto output_dynamic_cfg = get_output_dynamic_cfg(params.idu_id);
			EXPECT_EQ(hb_disp_set_output_dynamic_cfg_id(&output_dynamic_cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_output_dynamic_cfg_id(&output_dynamic_cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

TEST_P(DispVnodeVapiTest_I, vapi_set_output_dynamic_cfg_id_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			output_dynamic_cfg_t output_dynamic_cfg;
			EXPECT_EQ(hb_disp_set_output_dynamic_cfg_id(&output_dynamic_cfg, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

TEST_P(DispVnodeVapiTest_I, vapi_set_output_dynamic_cfg_id_afterclose)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			auto output_dynamic_cfg = get_output_dynamic_cfg(params.idu_id);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_output_dynamic_cfg_id(&output_dynamic_cfg, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

TEST_P(DispVnodeVapiTest_I, vapi_set_output_dynamic_cfg_id_errcfg)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			auto output_dynamic_cfg = get_output_dynamic_cfg(params.idu_id);
			EXPECT_EQ(hb_disp_set_output_dynamic_cfg_id(&output_dynamic_cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

TEST_P(DispVnodeVapiTest_I, vapi_set_output_dynamic_cfg_id_mismatch)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			auto output_dynamic_cfg = get_output_dynamic_cfg(params.idu_id);
			EXPECT_EQ(hb_disp_set_output_dynamic_cfg_id(&output_dynamic_cfg, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//////////////hb_disp_get_gamma_cfg_id///////////////////

//QT-S12E02C04-0104
////QT-S12-API-0110
TEST_P(DispVnodeVapiTest_I, vapi_get_gamma_id_afterinit)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg_id(&gamma, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0105
//QT-S12-API-0111
TEST_P(DispVnodeVapiTest_I, vapi_get_gamma_id_afterstart)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg_id(&gamma, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0106
//QT-S12-API-0112
TEST_P(DispVnodeVapiTest_I, vapi_get_gamma_id_afterstop)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg_id(&gamma, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0107
//QT-S12-API-0113
TEST_P(DispVnodeVapiTest_I, vapi_get_gamma_id_repeat)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg_id(&gamma, params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg_id(&gamma, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0108
//QT-S12-API-0114
TEST_P(DispVnodeVapiTest_I, vapi_get_gamma_id_beforeinit)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_gamma_cfg_id(&gamma, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0109
//QT-S12-API-0115
TEST_P(DispVnodeVapiTest_I, vapi_get_gamma_id_afterclose)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg_id(&gamma, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0110
//QT-S12-API-0116
TEST_P(DispVnodeVapiTest_I, vapi_get_gamma_id_nullcfg)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_nullcfg id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg_id(NULL, params.idu_id), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0111
//QT-S12-API-0117
TEST_P(DispVnodeVapiTest_I, vapi_get_gamma_id_mismatch)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg_id(&gamma, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0112
//QT-S12-API-0118
TEST_P(DispVnodeVapiTest_I, vapi_get_gamma_id_invalid_id)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_gamma_cfg_id(&gamma, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//////////////hb_disp_set_layer_cfg_id///////////////////

//QT-S12E02C04-0113
//QT-S12-API-0119
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_afterinit)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0114
//QT-S12-API-0120
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_afterstart)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0115
//QT-S12-API-0121
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_afterstop)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0116
//QT-S12-API-0122
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_repeat)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0117
//QT-S12-API-0123
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_beforeinit)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0118
//QT-S12-API-0124
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_afterclose)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0119
//QT-S12-API-0125
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_invalid_layer)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_invalid_layer id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag && check_id(params.idu_id)) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0120
//QT-S12-API-0126
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_errwidth)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_errwidth id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH + 1;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0121
//QT-S12-API-0127
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_errheight)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_errheight id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT + 1;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0122
//QT-S12-API-0128
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_errx)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_errx id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = width + 1;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0123
//QT-S12-API-0129
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_erry)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_erry id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = height + 1;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0124
//QT-S12-API-0130
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_mismatch)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0125
//QT-S12-API-0131
TEST_P(DispVnodeVapiTest_C, vapi_set_layer_id_invalid_id)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_layer_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_id(params.idu_id);
	if (false == flag && check_id(layer)) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_layer_cfg_id(layer, width, height, x_pos, y_pos, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//////////////hb_disp_out_upscale_id///////////////////

//QT-S12E02C04-0126
//QT-S12-API-0132
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0127
//QT-S12-API-0133
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_afterstart)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0128
//QT-S12-API-0134
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_afterstop)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), -HB_DISP_SET_UPSCALE_CFG_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0129
//QT-S12-API-0135
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), 0);
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0130
//QT-S12-API-0136
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0131
//QT-S12-API-0137
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_afterclose)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0132
//QT-S12-API-0138
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_errsrcw)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_errsrcw id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH + 1;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0133
//QT-S12-API-0139
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_errsrch)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_errsrch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT + 1;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0134
//QT-S12-API-0140
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_errtagw)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_errtagw id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			tag_w = src_w;
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), 0);
			tag_w = src_w - 1;
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			tag_w = MAX_FRAME_WIDTH + 1;
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0135
//QT-S12-API-0141
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_errtagh)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_errtagh id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			tag_h = src_h;
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), 0);
			tag_h = src_h - 1;
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			tag_h = MAX_FRAME_WIDTH + 1;
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0136
//QT-S12-API-0142
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_mismatch)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0137
//QT-S12-API-0143
TEST_P(DispVnodeVapiTest_I, vapi_out_upscale_id_invalid_id)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (false == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_out_upscale_id(src_w, src_h, tag_w, tag_h, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//////////////hb_disp_check_video_bufaddr_valid_id///////////////////

//QT-S12E02C04-0138
//QT-S12-API-0144
TEST_P(DispVnodeVapiTest_C, vapi_check_video_buf_id_afterinit)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size, layer, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0139
//QT-S12-API-0145
TEST_P(DispVnodeVapiTest_C, vapi_check_video_buf_id_afterstart)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_check_video_buf_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size, layer, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0140
//QT-S12-API-0146
TEST_P(DispVnodeVapiTest_C, vapi_check_video_buf_id_afterstop)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_check_video_buf_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size, layer, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0141
//QT-S12-API-0147
TEST_P(DispVnodeVapiTest_C, vapi_check_video_buf_id_repeat)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_check_video_buf_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size, layer, params.idu_id), 0);
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size, layer, params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0142
//QT-S12-API-0148
TEST_P(DispVnodeVapiTest_C, vapi_check_video_buf_id_beforeinit)
{
	size_t size = 0;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_check_video_buf_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size, layer, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0143
//QT-S12-API-0149
TEST_P(DispVnodeVapiTest_C, vapi_check_video_buf_id_afterclose)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_check_video_buf_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size, layer, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0144
//QT-S12-API-0150
TEST_P(DispVnodeVapiTest_C, vapi_check_video_buf_id_smallsize)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_check_video_buf_id_smallsize id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size - 1, layer, params.idu_id), -HB_DISP_CHN_SIZE_LARGE_THAN_IMAGE_SIZE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0145
//QT-S12-API-0151
TEST_P(DispVnodeVapiTest_C, vapi_check_video_buf_id_bigsize)
{
	size_t size = 0;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_check_video_buf_id_bigsize id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size + 1, layer, params.idu_id), -HB_DISP_CHN_SIZE_SMALL_THAN_IMAGE_SIZE);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0146
//QT-S12-API-0152
TEST_P(DispVnodeVapiTest_C, vapi_check_video_buf_id_invalid_layer)
{
	size_t size = 0;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_check_video_buf_id_bigsize id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag && check_id(params.idu_id)) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size, layer, params.idu_id), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0147
//QT-S12-API-0153
TEST_P(DispVnodeVapiTest_C, vapi_check_video_buf_id_mismatch)
{
	size_t size = 0;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_check_video_buf_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size, layer, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0148
//QT-S12-API-0154
TEST_P(DispVnodeVapiTest_C, vapi_check_video_buf_id_invalid_id)
{
	size_t size = 0;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_check_video_buf_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_id(params.idu_id);
	if (false == flag && check_layer(layer)) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size, layer, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//////////////hb_disp_set_video_bufaddr_id///////////////////

//QT-S12E02C04-0149
//QT-S12-API-0155
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_afterinit)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0150
//QT-S12-API-0156
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_afterstart)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0151
//QT-S12-API-0157
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_afterstop)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0152
//QT-S12-API-0158
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_repeat)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0153
//QT-S12-API-0159
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_NOT_INIT);

		}
	}
}

//QT-S12E02C04-0154
//QT-S12-API-0160
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_afterclose)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0155
//QT-S12-API-0161
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_nulladdr)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_nulladdr id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, NULL, NULL), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0156
//QT-S12-API-0162
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_nulladdry)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_nulladdry id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, NULL, buf.virt_addr[1]), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0157
//QT-S12-API-0163
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_smallsize)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_smallsize id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * (cfg.width / 2);
			vstride = (cfg.height / 2);
			EXPECT_EQ(hb_mem_alloc_graph_buf((cfg.width / 2), (cfg.height / 2),
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0158
//QT-S12-API-0164
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_bigsize)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_bigsize id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * (cfg.width + 1);
			vstride = (cfg.height + 1);
			EXPECT_EQ(hb_mem_alloc_graph_buf((cfg.width + 1), (cfg.height + 1),
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0159
//QT-S12-API-0165
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_invalid_buf)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp;
	void *buf;


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_invalid_buf id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			buf = (void*)malloc(cfg.width*cfg.height*bpp);
			// EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf, NULL), -HB_DISP_INVALID_BUF_VADDR);
			free(buf);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0160
//QT-S12-API-0166
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_combuf)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp;
	hb_mem_common_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_bigsize id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			EXPECT_EQ(hb_mem_alloc_com_buf(cfg.width * cfg.height * bpp, 0, &buf), 0);
			// EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr, NULL), -HB_DISP_INVALID_BUF_VADDR);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0161
//QT-S12-API-0167
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_layeroff)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_nulladdr id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			disp_gtest_info("buffer format%d bpp%d", cfg.format, bpp);
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_layer_off_id(layer, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0162
//QT-S12-API-0168
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_errformat)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_errformat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			disp_gtest_info("buffer format%d bpp%d", cfg.format, bpp);
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			if (layer == 0 || layer == 1 || layer == 4 || layer == 5) {
				layer = 2;
			} else {
				layer = 0;
			}
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12-API-0169
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_invalid_layer)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			disp_gtest_info("buffer format%d bpp%d", cfg.format, bpp);
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			layer = 6;
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0163
//QT-S12-API-0170
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_mismatch)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(layer, &cfg, params.idu_id), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			disp_gtest_info("buffer format%d bpp%d", cfg.format, bpp);
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr_id((params.idu_id + 1) % MAX_DISP_NUM, layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0164
//QT-S12-API-0171
TEST_P(DispVnodeVapiTest_C, vapi_set_video_buf_id_invalid_id)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_video_buf_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_id(params.idu_id);
	if (false == flag && check_layer(layer)) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//////////////hb_disp_get_display_done_id///////////////////
//QT-S12E02C04-0
//QT-S12-API-0172
TEST_P(DispVnodeVapiTest_I, vapi_get_display_done_id_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_display_done_id_afterinit id%d-----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_display_done_id(params.idu_id), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0173
TEST_P(DispVnodeVapiTest_I, vapi_get_display_done_id_afterstart)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_display_done_id_afterstart id%d-----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_display_done_id(params.idu_id), 1);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0174
TEST_P(DispVnodeVapiTest_I, vapi_get_display_done_id_afterstop)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_display_done_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_display_done_id(params.idu_id), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0175
TEST_P(DispVnodeVapiTest_I, vapi_get_display_done_id_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_display_done_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_display_done_id(params.idu_id), 1);
			EXPECT_EQ(hb_disp_get_display_done_id(params.idu_id), 1);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0176
TEST_P(DispVnodeVapiTest_I, vapi_get_display_done_id_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_display_done_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_display_done_id(params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0177
TEST_P(DispVnodeVapiTest_I, vapi_get_display_done_id_nullstream)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_display_done_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_display_done_id(params.idu_id), 1);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0178
TEST_P(DispVnodeVapiTest_I, vapi_get_display_done_id_afterclose)
{
	disp_test_params_t params;
	uint32_t i, flag;



	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_display_done_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_display_done_id(params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0179
TEST_P(DispVnodeVapiTest_I, vapi_get_display_done_id_mismatch)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_display_done_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_display_done_id((params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0180
TEST_P(DispVnodeVapiTest_I, vapi_get_display_done_id_invalid_id)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_display_done_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_display_done_id(params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//////////////hb_disp_get_video_display_done_id///////////////////

//QT-S12E02C04-0
//QT-S12-API-0181
TEST_P(DispVnodeVapiTest_C, vapi_get_video_display_done_id_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;



	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_video_display_done_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, params.idu_id), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0182
TEST_P(DispVnodeVapiTest_C, vapi_get_video_display_done_id_afterstart)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;



	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_video_display_done_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, params.idu_id), 1);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0183
TEST_P(DispVnodeVapiTest_C, vapi_get_video_display_done_id_afterstop)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;



	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_video_display_done_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, params.idu_id), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0184
TEST_P(DispVnodeVapiTest_C, vapi_get_video_display_done_id_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;



	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_video_display_done_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, params.idu_id), 1);
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, params.idu_id), 1);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0185
TEST_P(DispVnodeVapiTest_C, vapi_get_video_display_done_id_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;



	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_video_display_done_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0186
TEST_P(DispVnodeVapiTest_C, vapi_get_video_display_done_id_nullstream)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;



	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_video_display_done_id_nullstream id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, params.idu_id), 1);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0187
TEST_P(DispVnodeVapiTest_C, vapi_get_video_display_done_id_afterclose)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;



	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_video_display_done_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0188
TEST_P(DispVnodeVapiTest_C, vapi_get_video_display_done_id_invalid_layer)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_video_display_done_id_invalid_layer id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag && check_id(params.idu_id)) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, params.idu_id), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0189
TEST_P(DispVnodeVapiTest_C, vapi_get_video_display_done_id_layeroff)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_video_display_done_id_layeroff id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_layer_off_id(layer, params.idu_id), -HB_DISP_LAYER_ON_FAIL);
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, params.idu_id), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0190
TEST_P(DispVnodeVapiTest_C, vapi_get_video_display_done_id_mismatch)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_video_display_done_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id, layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, (params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0191
TEST_P(DispVnodeVapiTest_C, vapi_get_video_display_done_id_invalid_id)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = testing::get<0>(GetParam());
	layer = testing::get<1>(GetParam());

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_get_video_display_done_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_id(params.idu_id);
	if (false == flag && check_layer(layer)) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_video_display_done_id(layer, params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//////////////hb_disp_stop_id///////////////////

//QT-S12E02C04-0005
//QT-S12-API-0201
TEST_P(DispVnodeVapiTest_I, vapi_stop_id_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_stop_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);	//init
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);	//start after init
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0202
TEST_P(DispVnodeVapiTest_I, vapi_stop_id_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_stop_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);	//init
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0203
TEST_P(DispVnodeVapiTest_I, vapi_stop_id_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_stop_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0204
TEST_P(DispVnodeVapiTest_I, vapi_stop_id_afterclose)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_stop_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0205
TEST_P(DispVnodeVapiTest_I, vapi_stop_id_mismatch)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_stop_id_mismatch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_stop_id((1 + params.idu_id) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0206
TEST_P(DispVnodeVapiTest_I, vapi_stop_id_invalid_id)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_stop_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0207
TEST_P(DispVnodeVapiTest_I, vapi_close_id_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_close_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0208
TEST_P(DispVnodeVapiTest_I, vapi_close_id_afterstart)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_close_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0209
TEST_P(DispVnodeVapiTest_I, vapi_close_id_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_close_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_close_id(params.idu_id), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0210
TEST_P(DispVnodeVapiTest_I, vapi_close_id_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_close_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0211
TEST_P(DispVnodeVapiTest_I, vapi_close_id_mismatch)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_close_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id((params.idu_id + 1) % MAX_DISP_NUM), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0212
TEST_P(DispVnodeVapiTest_I, vapi_close_id_invalid_id)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_close_id_invalid_id id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_close_id(params.idu_id), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

//QT-S12-API-0213
TEST_F(DispVnodeVapiTest_NOID, vapi_init_repeat)
{
	disp_test_params_t params;
	uint32_t i;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_I hbn_init_deinit id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), -HB_DISP_INIT_DEV_FAIL);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12-API-0215
TEST_F(DispVnodeVapiTest_NOID, vapi_init_invalid_cfg)
{

	disp_test_params_t params;
	uint32_t i;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_I hbn_init_deinit id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(NULL), -HB_DISP_INIT_DEV_FAIL);
		EXPECT_EQ(hb_disp_init_cfg("/usr/share/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		EXPECT_EQ(hb_disp_init_cfg("/usr/share/idu/null_cfg/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
	}
}

//hb_disp_start
//QT-S12-API-0216
TEST_F(DispVnodeVapiTest_NOID, vapi_start_repeat)
{
	disp_test_params_t params;
	uint32_t i;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);	//init
		EXPECT_EQ(hb_disp_start(), 0);	//start after init
		EXPECT_EQ(hb_disp_start(), 0);	//start after start
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0006
//QT-S12-API-0217
TEST_F(DispVnodeVapiTest_NOID, vapi_start_afterstop)
{

	disp_test_params_t params;
	uint32_t i;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_start(), 0);
		EXPECT_EQ(hb_disp_stop(), 0);
		EXPECT_EQ(hb_disp_start(), 0);
		EXPECT_EQ(hb_disp_close(), 0);
	}

}

//QT-S12E02C04-0007
//QT-S12-API-0218
TEST_F(DispVnodeVapiTest_NOID, vapi_start_beforeinit)
{

	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_start(), -HB_DISP_NOT_INIT);
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0008
//QT-S12-API-0219
TEST_F(DispVnodeVapiTest_NOID, vapi_start_afterclose)
{

	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_close(), 0);
		EXPECT_EQ(hb_disp_start(), -HB_DISP_NOT_INIT);
	}
}


//hb_disp_layer_on
//QT-S12-API-0220
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_on_afterinit)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_afterinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_layer_on(layer), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0012
//QT-S12-API-0221
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_on_afterstart)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_afterstart id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_layer_on(layer), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0013
//QT-S12-API-0222
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_on_afterstop)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_afterstop id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_layer_on(layer), -HB_DISP_LAYER_ON_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0014
//QT-S12-API-0223
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_on_repeat)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_afterstop id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_layer_on(layer), 0);
			EXPECT_EQ(hb_disp_layer_on(layer), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0015
//QT-S12-API-0224
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_on_beforeinit)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_layer_on(layer), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0016
//QT-S12-API-0225
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_on_afterclose)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_layer_on(layer), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0017
//QT-S12-API-0226
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_on_invalid_layer)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_on_id_invalid_layer id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_layer_on(layer), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0020
//QT-S12-API-0227
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_off_afteron)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_afteron id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_layer_on(layer), 0);
			EXPECT_EQ(hb_disp_layer_off(layer), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0021
//QT-S12-API-0228
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_off_repeat)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_repeat id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_layer_on(layer), 0);
			EXPECT_EQ(hb_disp_layer_off(layer), 0);
			EXPECT_EQ(hb_disp_layer_off(layer), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0022
//QT-S12-API-0229
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_off_beforeinit)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_layer_off(layer), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0023
//QT-S12-API-0230
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_off_afterclose)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_layer_off(layer), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0024
//QT-S12-API-0231
TEST_P(DispVnodeVapiTest_I_NOID, vapi_layer_off_invalid_layer)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_layer_off_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag ) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_layer_off(layer), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//hb_disp_set_outut_cfg
//QT-S12-API-0232
TEST_F(DispVnodeVapiTest_NOID, vapi_set_output_afterinit)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_afterinit id%d -----\n", params.idu_id);
	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_set_output_cfg(&cfg), -HB_DISP_SET_OUT_CFG_FAIL);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0028
//QT-S12-API-0233
TEST_F(DispVnodeVapiTest_NOID, vapi_set_output_afterstart)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_afterstart id%d -----\n", params.idu_id);
	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_start(), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_set_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0029
//QT-S12-API-0234
TEST_F(DispVnodeVapiTest_NOID, vapi_set_output_afterstop)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_afterstop id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_start(), 0);
		EXPECT_EQ(hb_disp_stop(), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_set_output_cfg(&cfg), -HB_DISP_SET_OUT_CFG_FAIL);
		EXPECT_EQ(hb_disp_start(), 0);
		EXPECT_EQ(hb_disp_set_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0030
//QT-S12-API-0235
TEST_F(DispVnodeVapiTest_NOID, vapi_set_output_repeat)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_repeat id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_start(), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_set_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_set_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0031
//QT-S12-API-0236
TEST_F(DispVnodeVapiTest_NOID, vapi_set_output_beforeinit)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_beforeinit id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_set_output_cfg(&cfg), -HB_DISP_NOT_INIT);
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0032
//QT-S12-API-0237
TEST_F(DispVnodeVapiTest_NOID, vapi_set_output_afterclose)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_beforeinit id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_close(), 0);
		EXPECT_EQ(hb_disp_set_output_cfg(&cfg), -HB_DISP_NOT_INIT);
	}
}

//QT-S12E02C04-0033
//QT-S12-API-0238
TEST_F(DispVnodeVapiTest_NOID, vapi_set_output_cfgnull)
{
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_id_beforeinit id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_set_output_cfg(NULL), -HB_DISP_INPUT_POINTER_NULL);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0034
//QT-S12-API-0238
TEST_F(DispVnodeVapiTest_NOID, vapi_set_output_errsize)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_C vapi_set_output_errsize id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		cfg.width = MAX_FRAME_WIDTH + 1;
		cfg.height = MAX_FRAME_HEIGHT + 1;
		EXPECT_EQ(hb_disp_set_output_cfg(&cfg), -HB_DISP_INVALID_PAR_RANGE);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0037
//QT-S12-API-0240
TEST_F(DispVnodeVapiTest_NOID, vapi_get_output_afterinit)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_afterinit id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0038
//QT-S12-API-0241
TEST_F(DispVnodeVapiTest_NOID, vapi_get_output_afterstart)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_afterstart id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_start(), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0039
//QT-S12-API-0242
TEST_F(DispVnodeVapiTest_NOID, vapi_get_output_afterstop)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_afterstop id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_start(), 0);
		EXPECT_EQ(hb_disp_stop(), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0040
//QT-S12-API-0242
TEST_F(DispVnodeVapiTest_NOID, vapi_get_output_repeat)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_repeat id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&cfg), 0);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0041
//QT-S12-API-0244
TEST_F(DispVnodeVapiTest_NOID, vapi_get_output_beforeinit)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_beforeinit id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_get_output_cfg(&cfg), -HB_DISP_NOT_INIT);
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

//QT-S12E02C04-0042
//QT-S12-API-0245
TEST_F(DispVnodeVapiTest_NOID, vapi_get_output_afterclose)
{
	output_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_afterclose id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_close(), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&cfg), -HB_DISP_NOT_INIT);
	}
}

//QT-S12E02C04-0043
//QT-S12-API-0246
TEST_F(DispVnodeVapiTest_NOID, vapi_get_output_cfgnull)
{
	disp_test_params_t params;
	uint32_t i;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_output_id_cfgnull id%d -----\n", params.idu_id);

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(NULL), -HB_DISP_INPUT_POINTER_NULL);
		EXPECT_EQ(hb_disp_close(), 0);
	}

}

//QT-S12E02C04-0046
//QT-S12-API-0247
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_upscaling_afterinit)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_upscaling_id_afterinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			cfg.layer_no = layer;
			cfg.tgt_height = 1000;
			cfg.tgt_width = 1000;
			cfg.src_height = 500;
			cfg.src_width = 500;
			EXPECT_EQ(hb_disp_set_upscaling_cfg(&cfg), -HB_DISP_SET_UPSCALE_CFG_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0047
//QT-S12-API-0248
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_upscaling_afterstart)
{
	upscaling_cfg_t cfg = {0};
	struct channel_base_cfg_s chn_cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_upscaling_id_afterstart id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &chn_cfg), 0);
			cfg.layer_no = layer;
			cfg.tgt_height = 1620;
			cfg.tgt_width = 2880;
			cfg.src_height = chn_cfg.crop_height;
			cfg.src_width = chn_cfg.crop_width;
			EXPECT_EQ(hb_disp_set_upscaling_cfg(&cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0048
//QT-S12-API-0249
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_upscaling_afterstop)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_upscaling_id_afterstart id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			cfg.layer_no = layer;
			cfg.tgt_height = 1000;
			cfg.tgt_width = 1000;
			cfg.src_height = 500;
			cfg.src_width = 500;
			EXPECT_EQ(hb_disp_set_upscaling_cfg(&cfg), -HB_DISP_SET_UPSCALE_CFG_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0049
//QT-S12-API-0250
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_upscaling_repeat)
{
	upscaling_cfg_t cfg = {0};
	struct channel_base_cfg_s chn_cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_upscaling_id_afterstart id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &chn_cfg), 0);
			cfg.layer_no = layer;
			cfg.tgt_height = 1620;
			cfg.tgt_width = 2880;
			cfg.src_height = chn_cfg.crop_height;
			cfg.src_width = chn_cfg.crop_width;
			EXPECT_EQ(hb_disp_set_upscaling_cfg(&cfg), 0);
			EXPECT_EQ(hb_disp_set_upscaling_cfg(&cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0050
//QT-S12-API-0251
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_upscaling_beforeinit)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_upscaling_id_afterstart id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_upscaling_cfg(&cfg), -HB_DISP_NOT_INIT);
			cfg.layer_no = layer;
			cfg.tgt_height = 1000;
			cfg.tgt_width = 1000;
			cfg.src_height = 500;
			cfg.src_width = 500;
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0051
//QT-S12-API-0252
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_upscaling_afterclose)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_upscaling_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			cfg.layer_no = layer;
			cfg.tgt_height = 1000;
			cfg.tgt_width = 1000;
			cfg.src_height = 500;
			cfg.src_width = 500;
			EXPECT_EQ(hb_disp_set_upscaling_cfg(&cfg), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0052
//QT-S12-API-0253
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_upscaling_cfgnull)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_upscaling_id_cfgnull id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_upscaling_cfg(NULL), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0053
//QT-S12-API-0254
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_upscaling_errcfg)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_upscaling_id_cfgnull id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			cfg.layer_no = layer;
			cfg.src_width = 500;
			cfg.src_height = 500;
			cfg.tgt_width = 250;
			cfg.tgt_height = 250;
			EXPECT_EQ(hb_disp_set_upscaling_cfg(&cfg), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//////////////////////////////////////////

//QT-S12E02C04-0056
//QT-S12-API-0255
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_upscaling_afterinit)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_upscaling_id_afterinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_get_upscaling_cfg(&cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0057
//QT-S12-API-0256
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_upscaling_afterstart)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_upscaling_id_afterstart id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_get_upscaling_cfg(&cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0058
//QT-S12-API-0257
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_upscaling_id_afterstop)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_upscaling_id_afterstop id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_get_upscaling_cfg(&cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0059
//QT-S12-API-0258
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_upscaling_repeat)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_upscaling_id_repeat id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_get_upscaling_cfg(&cfg), 0);
			EXPECT_EQ(hb_disp_get_upscaling_cfg(&cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0060
//QT-S12-API-0259
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_upscaling_beforeinit)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_upscaling_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_set_upscaling_cfg(&cfg), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0061
//QT-S12-API-0260
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_upscaling_afterclose)
{
	upscaling_cfg_t cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_upscaling_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			cfg.layer_no = layer;
			EXPECT_EQ(hb_disp_get_upscaling_cfg(&cfg), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0062
//QT-S12-API-0261
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_upscaling_cfgnull)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_upscaling_id_cfgnull id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_upscaling_cfg(NULL), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

/////////////////////////////////////////

//QT-S12E02C04-0065
//QT-S12-API-0262
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_channel_afterinit)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_channel_id_afterinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0066
//QT-S12-API-0263
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_channel_id_afterstart)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_channel_id_afterinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0067
//QT-S12-API-0264
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_channel_afterstop)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_channel_id_afterstop id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0068
//QT-S12-API-0265
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_channel_repeat)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_channel_id_repeat id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0069
//QT-S12-API-0266
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_channel_beforeinit)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_channel_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0070
//QT-S12-API-0267
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_channel_afterclose)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_channel_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0071
//QT-S12-API-0268
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_channel_invalid_layer)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_channel_id_invalid_layer id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0072
//QT-S12-API-0269
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_channel_nullcfg)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_channel_id_nullcfg id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, NULL), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0073
//QT-S12-API-0270
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_channel_errcfg)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_channel_id_errcfg id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			cfg.width = MAX_FRAME_WIDTH + 1;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_FRAME_WIDTH;
			cfg.crop_height = MAX_FRAME_HEIGHT;
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT + 1;
			cfg.crop_width = MAX_FRAME_WIDTH;
			cfg.crop_height = MAX_FRAME_HEIGHT;
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_FRAME_WIDTH + 1;
			cfg.crop_height = MAX_FRAME_HEIGHT;
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = MAX_FRAME_WIDTH;
			cfg.crop_height = MAX_FRAME_HEIGHT + 1;
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = cfg.width + 1;
			cfg.crop_height = cfg.height;
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_INVALID_PAR_RANGE);

			cfg.width = MAX_FRAME_WIDTH;
			cfg.height = MAX_FRAME_HEIGHT;
			cfg.crop_width = cfg.width;
			cfg.crop_height = cfg.height + 1;
			EXPECT_EQ(hb_disp_set_channel_cfg(layer, &cfg), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

/////////////////////////////////////////

//QT-S12E02C04-0076
//QT-S12-API-0271
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_channel_afterinit)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_channel_id_afterinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0077
//QT-S12-API-0272
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_channel_afterstart)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_channel_id_afterstart id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0078
//QT-S12-API-0273
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_channel_afterstop)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_channel_id_afterstop id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0079
//QT-S12-API-0274
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_channel_repeat)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_channel_id_repeat id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0080
//QT-S12-API-0275
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_channel_beforeinit)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_channel_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0081
//QT-S12-API-0276
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_channel_afterclose)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_channel_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0082
//QT-S12-API-0277
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_channel_invalid_layer)
{
	struct channel_base_cfg_s cfg = {0};
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_channel_id_invalid_layer id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag) {
		cfg.channel = layer;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0083
//QT-S12-API-0278
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_channel_nullcfg)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_channel_id_nullcfg id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, NULL), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//////////////hb_disp_set_timing_id///////////////////

//QT-S12E02C04-0086
//QT-S12-API-0279
TEST_F(DispVnodeVapiTest_NOID, vapi_set_timing_afterinit)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_timing(&cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0087
//QT-S12-API-0280
TEST_F(DispVnodeVapiTest_NOID, vapi_set_timing_afterstart)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_set_timing(&cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0088
//QT-S12-API-0281
TEST_F(DispVnodeVapiTest_NOID, vapi_set_timing_afterstop)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_set_timing(&cfg), -HB_DISP_SET_TIMING_FAIL);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_set_timing(&cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0089
//QT-S12-API-0282
TEST_F(DispVnodeVapiTest_NOID, vapi_set_timing_repeat)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_set_timing(&cfg), 0);
			EXPECT_EQ(hb_disp_set_timing(&cfg), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0090
//QT-S12-API-0283
TEST_F(DispVnodeVapiTest_NOID, vapi_set_timing_beforeinit)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_timing(&cfg), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0091
//QT-S12-API-0284
TEST_F(DispVnodeVapiTest_NOID, vapi_set_timing_afterclose)
{
	disp_timing_t cfg = { 0 };
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_set_timing(&cfg), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0092
//QT-S12-API-0285
TEST_F(DispVnodeVapiTest_NOID, vapi_set_timing_nullcfg)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_timing_id_nullcfg id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_timing(NULL), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}


//////////////hb_disp_set_gamma_cfg_id///////////////////

//QT-S12E02C04-0095
//QT-S12-API-0286
TEST_F(DispVnodeVapiTest_NOID, vapi_set_gamma_afterinit)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg(gamma), -HB_DISP_SET_OUT_CFG_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0096
//QT-S12-API-0287
TEST_F(DispVnodeVapiTest_NOID, vapi_set_gamma_afterstart)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg(gamma), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0097
//QT-S12-API-0288
TEST_F(DispVnodeVapiTest_NOID, vapi_set_gamma_afterstop)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg(gamma), -HB_DISP_SET_OUT_CFG_FAIL);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg(gamma), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0098
//QT-S12-API-0289
TEST_F(DispVnodeVapiTest_NOID, vapi_set_gamma_repeat)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg(gamma), -HB_DISP_SET_OUT_CFG_FAIL);
			EXPECT_EQ(hb_disp_set_gamma_cfg(gamma), -HB_DISP_SET_OUT_CFG_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0099
//QT-S12-API-0290
TEST_F(DispVnodeVapiTest_NOID, vapi_set_gamma_beforeinit)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_gamma_cfg(gamma), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-00100
//QT-S12-API-0291
TEST_F(DispVnodeVapiTest_NOID, vapi_set_gamma_afterclose)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg(gamma), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0101
//QT-S12-API-0292
TEST_F(DispVnodeVapiTest_NOID, vapi_set_gamma_errcfg)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_set_gamma_id_errcfg id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		gamma = -0.5;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_gamma_cfg(gamma), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}


//////////////hb_disp_get_gamma_cfg///////////////////

//QT-S12E02C04-0104
//QT-S12-API-0293
TEST_F(DispVnodeVapiTest_NOID, vapi_get_gamma_afterinit)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg(&gamma), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0105
//QT-S12-API-0294
TEST_F(DispVnodeVapiTest_NOID, vapi_get_gamma_afterstart)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg(&gamma), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0106
//QT-S12-API-0295
TEST_F(DispVnodeVapiTest_NOID, vapi_get_gamma_afterstop)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg(&gamma), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0107
//QT-S12-API-0296
TEST_F(DispVnodeVapiTest_NOID, vapi_get_gamma_repeat)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg(&gamma), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg(&gamma), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0108
//QT-S12-API-0297
TEST_F(DispVnodeVapiTest_NOID, vapi_get_gamma_beforeinit)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_gamma_cfg(&gamma), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0109
//QT-S12-API-0298
TEST_F(DispVnodeVapiTest_NOID, vapi_get_gamma_afterclose)
{
	float32_t gamma = 0;
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg(&gamma), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0110
//QT-S12-API-0299
TEST_F(DispVnodeVapiTest_NOID, vapi_get_gamma_nullcfg)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_get_gamma_id_nullcfg id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_gamma_cfg(NULL), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}


//////////////hb_disp_set_layer_cfg_id///////////////////

//QT-S12E02C04-0113
//QT-S12-API-0300
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_layer_afterinit)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_layer_id_afterinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0114
//QT-S12-API-0301
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_layer_afterstart)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_layer_id_afterstart id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0115
//QT-S12-API-0302
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_layer_afterstop)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_layer_id_afterstop id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), -HB_DISP_SET_CHN_CFG_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0116
//QT-S12-API-0303
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_layer_repeat)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_layer_id_repeat id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0117
//QT-S12-API-0304
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_layer_beforeinit)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_layer_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0118
//QT-S12-API-0305
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_layer_afterclose)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_layer_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0119
//QT-S12-API-0306
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_layer_invalid_layer)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_layer_id_invalid_layer id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0120
//QT-S12-API-0307
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_layer_errwidth)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_layer_id_errwidth id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH + 1;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0121
//QT-S12-API-0308
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_layer_errheight)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_layer_id_errheight id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT + 1;
		x_pos = 0;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0122
//QT-S12-API-0309
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_layer_errx)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_layer_id_errx id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = width + 1;
		y_pos = 0;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0123
//QT-S12-API-0310
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_layer_erry)
{

	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t width, height, x_pos, y_pos;

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_layer_id_erry id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		width = MAX_FRAME_WIDTH;
		height = MAX_FRAME_HEIGHT;
		x_pos = 0;
		y_pos = height + 1;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_set_layer_cfg(layer, width, height, x_pos, y_pos), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}


//////////////hb_disp_out_upscale_id///////////////////

//QT-S12E02C04-0126
//QT-S12-API-0311
TEST_F(DispVnodeVapiTest_NOID, vapi_out_upscale_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0127
//QT-S12-API-0312
TEST_F(DispVnodeVapiTest_NOID, vapi_out_upscale_afterstart)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0128
//QT-S12-API-0313
TEST_F(DispVnodeVapiTest_NOID, vapi_out_upscale_afterstop)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), -HB_DISP_SET_UPSCALE_CFG_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0129
//QT-S12-API-0314
TEST_F(DispVnodeVapiTest_NOID, vapi_out_upscale_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), 0);
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0130
//QT-S12-API-0315
TEST_F(DispVnodeVapiTest_NOID, vapi_out_upscale_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0131
//QT-S12-API-0316
TEST_F(DispVnodeVapiTest_NOID, vapi_out_upscale_afterclose)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0132
//QT-S12-API-0317
TEST_F(DispVnodeVapiTest_NOID, vapi_out_upscale_errsrcw)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_errsrcw id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH + 1;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0133
//QT-S12-API-0318
TEST_F(DispVnodeVapiTest_NOID, vapi_out_upscale_errsrch)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_errsrch id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT + 1;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0134
//QT-S12-API-0319
TEST_F(DispVnodeVapiTest_NOID, vapi_out_upscale_errtagw)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_errtagw id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			tag_w = src_w;
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), 0);
			tag_w = src_w - 1;
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), -HB_DISP_INVALID_PAR_RANGE);
			tag_w = MAX_FRAME_WIDTH + 1;
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0135
//QT-S12-API-0320
TEST_F(DispVnodeVapiTest_NOID, vapi_out_upscale_errtagh)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	uint32_t src_w, src_h, tag_w, tag_h;

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_out_upscale_id_errtagh id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		src_w = MAX_FRAME_WIDTH / 2;
		src_h = MAX_FRAME_HEIGHT / 2;
		tag_w = MAX_FRAME_WIDTH;
		tag_h = MAX_FRAME_HEIGHT;
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			tag_h = src_h;
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), 0);
			tag_h = src_h - 1;
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), -HB_DISP_INVALID_PAR_RANGE);
			tag_h = MAX_FRAME_WIDTH + 1;
			EXPECT_EQ(hb_disp_out_upscale(src_w, src_h, tag_w, tag_h), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//////////////hb_disp_check_video_bufaddr_valid_id///////////////////

//QT-S12E02C04-0138
//QT-S12-API-0321
TEST_P(DispVnodeVapiTest_I_NOID, vapi_check_video_buf_afterinit)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_layer_on_id_afterinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid(size, layer), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0139
//QT-S12-API-0322
TEST_P(DispVnodeVapiTest_I_NOID, vapi_check_video_buf_afterstart)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_check_video_buf_id_afterstart id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid(size, layer), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0140
//QT-S12-API-0323
TEST_P(DispVnodeVapiTest_I_NOID, vapi_check_video_buf_afterstop)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_check_video_buf_id_afterstop id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid(size, layer), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0141
//QT-S12-API-0324
TEST_P(DispVnodeVapiTest_I_NOID, vapi_check_video_buf_repeat)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_check_video_buf_id_repeat id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid(size, layer), 0);
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid(size, layer), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0142
//QT-S12-API-0325
TEST_P(DispVnodeVapiTest_I_NOID, vapi_check_video_buf_beforeinit)
{
	size_t size = 0;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_check_video_buf_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid(size, layer), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0143
//QT-S12-API-0326
TEST_P(DispVnodeVapiTest_I_NOID, vapi_check_video_buf_afterclose)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_check_video_buf_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid(size, layer), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0144
//QT-S12-API-0327
TEST_P(DispVnodeVapiTest_I_NOID, vapi_check_video_buf_smallsize)
{
	size_t size;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_check_video_buf_id_smallsize id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size - 1, layer, params.idu_id), -HB_DISP_CHN_SIZE_LARGE_THAN_IMAGE_SIZE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0145
//QT-S12-API-0328
TEST_P(DispVnodeVapiTest_I_NOID, vapi_check_video_buf_bigsize)
{
	size_t size = 0;
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_check_video_buf_id_bigsize id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			size = hbmem_format_to_bpp(cfg.format) * cfg.width * cfg.height;
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(size + 1, layer, params.idu_id), -HB_DISP_CHN_SIZE_SMALL_THAN_IMAGE_SIZE);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0146
//QT-S12-API-0329
TEST_P(DispVnodeVapiTest_I_NOID, vapi_check_video_buf_invalid_layer)
{
	size_t size = 0;
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_check_video_buf_id_bigsize id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_check_video_bufaddr_valid(size, layer), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}


//////////////hb_disp_set_video_bufaddr_id///////////////////

//QT-S12E02C04-0149
//QT-S12-API-0330
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_afterinit)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_afterinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0150
//QT-S12-API-0331
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_id_afterstart)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_afterstart id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0151
//QT-S12-API-0332
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_afterstop)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_afterstop id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0152
//QT-S12-API-0333
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_repeat)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_repeat id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_SET_DISP_ADDR_FAIL);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0153
//QT-S12-API-0334
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	hb_mem_graphic_buf_t buf = {0};

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_repeat id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_NOT_INIT);

		}
	}
}

//QT-S12E02C04-0154
//QT-S12-API-0335
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_afterclose)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0155
//QT-S12-API-0336
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_nulladdr)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_nulladdr id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, NULL, NULL), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0156
//QT-S12-API-0337
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_nulladdry)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_nulladdry id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, NULL, buf.virt_addr[1]), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0157
//QT-S12-API-0340
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_smallsize)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_smallsize id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * (cfg.width / 2);
			vstride = (cfg.height / 2);
			EXPECT_EQ(hb_mem_alloc_graph_buf((cfg.width / 2), (cfg.height / 2),
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0158
//QT-S12-API-0341
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_bigsize)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_bigsize id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * (cfg.width + 1);
			vstride = (cfg.height + 1);
			EXPECT_EQ(hb_mem_alloc_graph_buf((cfg.width + 1), (cfg.height + 1),
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0159
//QT-S12-API-0338
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_invalid_buf)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp;
	void *buf;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_invalid_buf id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			buf = (void*)malloc(cfg.width*cfg.height*bpp);
			// EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf, NULL), -HB_DISP_INVALID_BUF_VADDR);
			free(buf);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0160
//QT-S12-API-0339
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_combuf)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp;
	hb_mem_common_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_bigsize id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			EXPECT_EQ(hb_mem_alloc_com_buf(cfg.width * cfg.height * bpp, 0, &buf), 0);
			// EXPECT_EQ(hb_disp_set_video_bufaddr_id(params.idu_id, layer, buf.virt_addr, NULL), -HB_DISP_INVALID_BUF_VADDR);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0161
//QT-S12-API-0342
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_layeroff)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_id_nulladdr id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			disp_gtest_info("buffer format%d bpp%d", cfg.format, bpp);
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			EXPECT_EQ(hb_disp_layer_off_id(layer, params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, buf.virt_addr[0], buf.virt_addr[1]), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0162
//QT-S12-API-0343
TEST_P(DispVnodeVapiTest_I_NOID, vapi_set_video_buf_errformat)
{
	channel_base_cfg_t cfg;
	disp_test_params_t params;
	uint32_t i, flag, layer;
	uint32_t bpp, stride, vstride;
	hb_mem_graphic_buf_t buf = {0};


	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_set_video_buf_errformat id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg(layer, &cfg), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_mem_module_open(), 0);
			bpp = hbmem_format_to_bpp(cfg.format);
			stride = bpp * cfg.width;
			vstride = cfg.height;
			disp_gtest_info("buffer format%d bpp%d", cfg.format, bpp);
			EXPECT_EQ(hb_mem_alloc_graph_buf(cfg.width, cfg.height,
							cfg.format, 0,
							stride, vstride, &buf), 0);
			if (layer == 0 || layer == 1 || layer == 4 || layer == 5) {
				layer = 2;
			} else {
				layer = 0;
			}
			EXPECT_EQ(hb_disp_set_video_bufaddr(layer, buf.virt_addr[0], buf.virt_addr[1]), -HB_DISP_INVALID_PAR_RANGE);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}
//////////////hb_disp_get_display_done_id///////////////////
//QT-S12E02C04-0
//QT-S12-API-0345
TEST_F(DispVnodeVapiTest_NOID, vapi_get_display_done_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_display_done_id_afterinit id%d-----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_display_done(), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0346
TEST_F(DispVnodeVapiTest_NOID, vapi_get_display_done_afterstart)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_display_done_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_get_display_done(), 1);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0347
TEST_F(DispVnodeVapiTest_NOID, vapi_get_display_done_afterstop)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_display_done_id_afterstop id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_get_display_done(), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0348
TEST_F(DispVnodeVapiTest_NOID, vapi_get_display_done_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_display_done_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_get_display_done(), 1);
			EXPECT_EQ(hb_disp_get_display_done(), 1);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0349
TEST_F(DispVnodeVapiTest_NOID, vapi_get_display_done_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_display_done_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_display_done(), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0350
TEST_F(DispVnodeVapiTest_NOID, vapi_get_display_done_nullstream)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_display_done_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_get_display_done(), 1);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0351
TEST_F(DispVnodeVapiTest_NOID, vapi_get_display_done_afterclose)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_display_done_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_get_display_done(), -HB_DISP_NOT_INIT);
		}
	}
}

//////////////hb_disp_get_video_display_done_id///////////////////

//QT-S12E02C04-0
//QT-S12-API-0352
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_video_display_done_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_video_display_done_id_afterinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_video_display_done(layer), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0353
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_video_display_done_afterstart)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_video_display_done_afterstart id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_get_video_display_done(layer), 1);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0354
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_video_display_done_afterstop)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_video_display_done_id_afterstop id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_get_video_display_done(layer), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0355
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_video_display_done_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;



	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_video_display_done_id_repeat id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_get_video_display_done(layer), 1);
			EXPECT_EQ(hb_disp_get_video_display_done(layer), 1);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0356
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_video_display_done_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_video_display_done_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_video_display_done(layer), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0357
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_video_display_done_nullstream)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_video_display_done_id_nullstream id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_get_video_display_done(layer), 1);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0358
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_video_display_done_afterclose)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_video_display_done_id_afterclose id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_get_video_display_done(layer), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0359
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_video_display_done_invalid_layer)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_video_display_done_id_invalid_layer id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_get_video_display_done(layer), -HB_DISP_INVALID_CHN_NO);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0
//QT-S12-API-0360
TEST_P(DispVnodeVapiTest_I_NOID, vapi_get_video_display_done_layeroff)
{
	disp_test_params_t params;
	uint32_t i, flag, layer;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	layer = GetParam();

	disp_gtest_info("------- Test case DispVnodeVapiTest_I_NOID vapi_get_video_display_done_id_layeroff id%d -----\n", params.idu_id);
	flag = check_layer(layer);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_layer_off_id(layer, params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_video_display_done(layer), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//////////////hb_disp_stop_id///////////////////

//QT-S12E02C04-0005
//QT-S12-API-0361
TEST_F(DispVnodeVapiTest_NOID, vapi_stop_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_stop_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);	//init
			EXPECT_EQ(hb_disp_stop(), 0);	//start after init
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0362
TEST_F(DispVnodeVapiTest_NOID, vapi_stop_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_stop_id_repeat id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);	//init
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_stop(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0363
TEST_F(DispVnodeVapiTest_NOID, vapi_stop_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_stop_id_beforeinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_stop(), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0364
TEST_F(DispVnodeVapiTest_NOID, vapi_stop_afterclose)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_stop_id_afterclose id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_stop(), -HB_DISP_NOT_INIT);
		}
	}
}


//QT-S12E02C04-0005
//QT-S12-API-0365
TEST_F(DispVnodeVapiTest_NOID, vapi_close_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_close_id_afterinit id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0366
TEST_F(DispVnodeVapiTest_NOID, vapi_close_afterstart)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_close_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_start(), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0367
TEST_F(DispVnodeVapiTest_NOID, vapi_close_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_close_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_close(), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
		}
	}
}

//QT-S12E02C04-0005
//QT-S12-API-0368
TEST_F(DispVnodeVapiTest_NOID, vapi_close_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;


	disp_gtest_info("------- Test case DispVnodeVapiTest_I vapi_close_id_afterstart id%d -----\n", params.idu_id);
	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[0]), 0);
			EXPECT_EQ(hb_disp_close(), 0);
			EXPECT_EQ(hb_disp_close(), -HB_DISP_NOT_INIT);
		}
	}
}

// hb_disp_init_dev_cfg
//QT-S12-API-0192
TEST_P(DispVnodeVapiTest_I, vapi_get_disp_done_sync_id_afterinit)
{
	disp_test_params_t params;
	uint32_t i, flag;
	uint64_t rel_seq = 30;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_disp_done_sync_id(params.idu_id, rel_seq), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12-API-0193
TEST_P(DispVnodeVapiTest_I, vapi_get_disp_done_sync_id_afterstart)
{
	disp_test_params_t params;
	uint32_t i, flag;
	uint64_t rel_seq = 1;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_disp_done_sync_id(params.idu_id, rel_seq), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12-API-0194
TEST_P(DispVnodeVapiTest_I, vapi_get_disp_done_sync_id_afterstop)
{
	disp_test_params_t params;
	uint32_t i, flag;
	uint64_t rel_seq = 1;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_disp_done_sync_id(params.idu_id, rel_seq), -HB_DISP_GET_DISP_DONE_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0195
TEST_P(DispVnodeVapiTest_I, vapi_get_disp_done_sync_id_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;
	uint64_t rel_seq = 1;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_disp_done_sync_id(params.idu_id, rel_seq), 0);
			EXPECT_EQ(hb_disp_get_disp_done_sync_id(params.idu_id, rel_seq), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0196
TEST_P(DispVnodeVapiTest_I, vapi_get_disp_done_sync_id_beforeinit)
{
	disp_test_params_t params;
	uint32_t i, flag;
	uint64_t rel_seq = 1;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_disp_done_sync_id(params.idu_id, rel_seq), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0197
TEST_P(DispVnodeVapiTest_I, vapi_get_disp_done_sync_id_nullstream)
{
	disp_test_params_t params;
	uint32_t i, flag;
	uint64_t rel_seq = 1;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_disp_done_sync_id(params.idu_id, rel_seq), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0198
TEST_P(DispVnodeVapiTest_I, vapi_get_disp_done_sync_id_afterclose)
{
	disp_test_params_t params;
	uint32_t i, flag;
	uint64_t rel_seq = 1;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_disp_done_sync_id(params.idu_id, rel_seq), -HB_DISP_NOT_INIT);
		}
	}
}
//QT-S12-API-0199
TEST_P(DispVnodeVapiTest_I, vapi_get_disp_done_sync_id_mismatch)
{
	disp_test_params_t params;
	uint32_t i, flag;
	uint64_t rel_seq = 1;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_disp_done_sync_id((params.idu_id + 1) % MAX_DISP_NUM, rel_seq), -HB_DISP_NOT_INIT);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0200
TEST_P(DispVnodeVapiTest_I, vapi_get_disp_done_sync_id_invalid_id)
{
	disp_test_params_t params;
	uint32_t i, flag;
	uint64_t rel_seq = 1;

	memset((void *)&params, 0x0, sizeof(disp_test_params_t));
	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (false == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_get_disp_done_sync_id(params.idu_id, rel_seq), -HB_DISP_INVALID_DISP_ID);
		}
	}
}

// hb_disp_init_dev_cfg
TEST_P(DispVnodeVapiTest_I, vapi_init_id_multiprocess_p1)
{
	disp_test_params_t params;
	uint32_t flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[params.idu_id]), 0);
		sleep(3);
		EXPECT_EQ(hb_disp_close(), 0);
	}
}

TEST_P(DispVnodeVapiTest_I, vapi_init_id_multiprocess_p2)
{
	disp_test_params_t params;
	uint32_t flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		EXPECT_EQ(hb_disp_init_cfg(idu_cfg[params.idu_id]), -HB_DISP_INIT_DEV_FAIL);
	}
}
//QT-S12-API-0369
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_abs_path)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0370
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_rel_path)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, (std::string("./") + idu_cfg[params.idu_id]).c_str()), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0371
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_empty)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/idu_empty/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}
//QT-S12-API-0372
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_invalid_json)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/idu_invalid_json/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}
//QT-S12-API-0373
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_id_mismatch)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(1, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_single/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}
//QT-S12-API-0374
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_id_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(1, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_repeat_id/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}
//QT-S12-API-0375
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_miss_channel0)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(1, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_miss_channel0/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}
//QT-S12-API-0376
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_miss_format)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(1, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_miss_format/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}
//QT-S12-API-0377
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_format_none_key)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(1, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_format_none_key/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}
//QT-S12-API-0378
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_format_none_value)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(1, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_format_none_value/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}
//QT-S12-API-0379
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_format_err_type)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(1, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_format_err_type/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}
//QT-S12-API-0381
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_empty_upscale_config)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(1, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_empty_upscale_config/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}
//QT-S12-API-0382
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_empty_timing_config)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(1, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_empty_timing_config/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}
//QT-S12-API-0384
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_dev_cfg_empty_outputconfig)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(1, "/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_empty_outputconfig/idu_config.json"), -HB_DISP_OPEN_CFG_FILE_FAIL);
		}
	}
}

// hb_disp_init_cfg
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_abs_path)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg(idu_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_rel_path)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg((std::string("./") + idu_cfg[params.idu_id]).c_str()), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0395
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_empty)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/idu_empty/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}
//QT-S12-API-0396
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_invalid_json)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/idu_invalid_json/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}
//QT-S12-API-0397
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_id_mismatch)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_single/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}
//QT-S12-API-0398
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_id_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_repeat_id/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}
//QT-S12-API-0399
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_miss_channel0)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_miss_channel0/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}
//QT-S12-API-0400
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_miss_format)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_miss_format/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}
//QT-S12-API-0401
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_format_none_key)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_format_none_key/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}
//QT-S12-API-0402
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_format_none_value)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_format_none_value/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}
//QT-S12-API-0403
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_format_err_type)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_format_err_type/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}
//QT-S12-API-0405
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_empty_upscale_config)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_empty_upscale_config/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}
//QT-S12-API-0406
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_empty_timing_config)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_empty_timing_config/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}
//QT-S12-API-0407
TEST_P(DispVnodeVapiTest_I, vapi_disp_init_cfg_empty_outputconfig)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_cfg("/app/testcase/S12_Display/testsuite/cfg/vnode/api/api/idu_empty_outputconfig/idu_config.json"), -HB_DISP_INIT_DEV_FAIL);
		}
	}
}

// hb_disp_set_disp_oneshot_trigger_id
//QT-S12-API-0416
TEST_P(DispVnodeVapiTest_I, vapi_set_disp_oneshot_trigger_id_after_init)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_oneshot_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_set_disp_oneshot_trigger_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0417
TEST_P(DispVnodeVapiTest_I, vapi_set_disp_oneshot_trigger_id_after_initstart)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_oneshot_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_disp_oneshot_trigger_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0418
TEST_P(DispVnodeVapiTest_I, vapi_set_disp_oneshot_trigger_id_after_initstartstop)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_oneshot_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_disp_oneshot_trigger_id(params.idu_id), -HB_DISP_ONESHOT_TRIG_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0419
TEST_P(DispVnodeVapiTest_I, vapi_set_disp_oneshot_trigger_id_after_initstart_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_oneshot_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_disp_oneshot_trigger_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_disp_oneshot_trigger_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_disp_oneshot_trigger_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0420
TEST_P(DispVnodeVapiTest_I, vapi_set_disp_oneshot_trigger_id_before_init)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_disp_oneshot_trigger_id(params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}
//QT-S12-API-0422
TEST_P(DispVnodeVapiTest_I, vapi_set_disp_oneshot_trigger_id_after_initstartstopclose)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_oneshot_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_disp_oneshot_trigger_id(params.idu_id), -HB_DISP_NOT_INIT);
		}
	}
}
//QT-S12-API-0423
TEST_P(DispVnodeVapiTest_I, vapi_set_disp_oneshot_trigger_id_not_init)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_set_disp_oneshot_trigger_id(0), -HB_DISP_NOT_INIT);
		}
	}
}
//QT-S12-API-0424
TEST_P(DispVnodeVapiTest_I, vapi_set_disp_oneshot_trigger_id_invalid_iduid)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_oneshot_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_set_disp_oneshot_trigger_id(2), -HB_DISP_INVALID_DISP_ID);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

// hb_disp_get_capture_buf_id
//QT-S12-API-0425
TEST_P(DispVnodeVapiTest_I, vapi_get_capture_buf_id_normal_loop)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_capture_buf_id(params.idu_id, 400, &out_buf), 0);
			EXPECT_EQ(hb_disp_release_capture_buf_id(params.idu_id, &out_buf), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0426
TEST_P(DispVnodeVapiTest_I, vapi_get_capture_buf_id_before_init)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_get_capture_buf_id(params.idu_id, 400, &out_buf), -HB_DISP_NOT_INIT);
		}
	}
}
//QT-S12-API-0427
TEST_P(DispVnodeVapiTest_I, vapi_get_capture_buf_id_before_start)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_get_capture_buf_id(params.idu_id, 400, &out_buf), -HB_DISP_GET_FRAME_FAIL);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0428
TEST_P(DispVnodeVapiTest_I, vapi_get_capture_buf_id_not_release)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			for (int j = 0; j < 6; j++) {
				EXPECT_EQ(hb_disp_get_capture_buf_id(params.idu_id, 400, &out_buf), 0);
			}
			EXPECT_EQ(hb_disp_get_capture_buf_id(params.idu_id, 400, &out_buf), -HB_DISP_GET_FRAME_FAIL);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12-API-0430
TEST_P(DispVnodeVapiTest_I, vapi_get_capture_buf_id_after_stop)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_capture_buf_id(params.idu_id, 400, &out_buf), -HB_DISP_GET_FRAME_FAIL);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12-API-0431
TEST_P(DispVnodeVapiTest_I, vapi_get_capture_buf_id_after_close)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_capture_buf_id(params.idu_id, 400, &out_buf), -HB_DISP_NOT_INIT);
		}
	}
}

//QT-S12-API-0432
TEST_P(DispVnodeVapiTest_I, vapi_get_capture_buf_id_invaid_id)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_capture_buf_id(2, 400, &out_buf), -HB_DISP_INVALID_DISP_ID);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12-API-0433
TEST_P(DispVnodeVapiTest_I, vapi_get_capture_buf_id_outbuf_null)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_capture_buf_id(params.idu_id, 400, nullptr), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

// hb_disp_release_capture_buf_id
//QT-S12-API-0434
TEST_P(DispVnodeVapiTest_I, vapi_release_capture_buf_id_normal_loop)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_capture_buf_id(params.idu_id, 400, &out_buf), 0);
			EXPECT_EQ(hb_disp_release_capture_buf_id(params.idu_id, &out_buf), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0435
TEST_P(DispVnodeVapiTest_I, vapi_release_capture_buf_id_before_init)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_release_capture_buf_id(params.idu_id, &out_buf), -HB_DISP_NOT_INIT);
		}
	}
}
//QT-S12-API-0436
TEST_P(DispVnodeVapiTest_I, vapi_release_capture_buf_id_before_start)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_release_capture_buf_id(params.idu_id, &out_buf), -HB_DISP_FAILED);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}

//QT-S12-API-0437
TEST_P(DispVnodeVapiTest_I, vapi_release_capture_buf_id_release_repeat)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_get_capture_buf_id(params.idu_id, 400, &out_buf), 0);
			EXPECT_EQ(hb_disp_release_capture_buf_id(params.idu_id, &out_buf), 0);
			EXPECT_EQ(hb_disp_release_capture_buf_id(params.idu_id, &out_buf), -HB_DISP_FAILED);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0438
TEST_P(DispVnodeVapiTest_I, vapi_release_capture_buf_id_after_stop)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_release_capture_buf_id(params.idu_id, &out_buf), -HB_DISP_FAILED);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0439
TEST_P(DispVnodeVapiTest_I, vapi_release_capture_buf_id_after_close)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_release_capture_buf_id(params.idu_id, &out_buf), -HB_DISP_NOT_INIT);
		}
	}
}
//QT-S12-API-0440
TEST_P(DispVnodeVapiTest_I, vapi_release_capture_buf_id_invaid_id)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			hb_mem_graphic_buf_t out_buf = { 0 };
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_release_capture_buf_id(2, &out_buf), -HB_DISP_INVALID_DISP_ID);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
//QT-S12-API-0441
TEST_P(DispVnodeVapiTest_I, vapi_release_capture_buf_id_outbuf_null)
{
	disp_test_params_t params;
	uint32_t i, flag;
	memset((void *)&params, 0x0, sizeof(disp_test_params_t));

	params.run_time = time_ms;
	params.loop_cnt = loop;
	params.idu_id = GetParam();

	flag = check_params(params.idu_id);
	if (true == flag) {
		for (i = 0; i < params.loop_cnt; i++) {
			EXPECT_EQ(hb_disp_init_dev_cfg(params.idu_id, idu_wb_cfg[params.idu_id]), 0);
			EXPECT_EQ(hb_disp_start_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_release_capture_buf_id(params.idu_id, nullptr), -HB_DISP_INPUT_POINTER_NULL);
			EXPECT_EQ(hb_disp_stop_id(params.idu_id), 0);
			EXPECT_EQ(hb_disp_close_id(params.idu_id), 0);
		}
	}
}
