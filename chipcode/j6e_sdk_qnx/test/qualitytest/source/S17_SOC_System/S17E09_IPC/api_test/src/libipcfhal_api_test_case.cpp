/*************************************************************************
 *					 COPYRIGHT NOTICE
 *			Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *					All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <pthread.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#include "gtest/gtest.h"
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"
#include "include/common.h"

#define IPCFHAL_CHANNEL_CONFIG_MIN 128
/*param info*/

#define TEST_CHAN		(0)
#define MIN_CHAN		(0)
#define TEST_POOL		(0)
#define MIN_POOL		(0)

#define test_err(fmt, ...)	printf("libipcfhal-test: %s() [%d] error :" fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
#define test_dbg(fmt, ...)	printf("libipcfhal-test: %s() [%d] info :" fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define test_dbg(fmt, ...)
#endif /*DEBUG*/
#define TEST_MAJOR		(1U)
#define TEST_MINOR		(0U)
#define TEST_PATCH		(0U)
#define ERRCODE_INVALID		(1)
#define TEST_CHAN_NUM		(4)
#define INPUT_CONFIG_PATH_LEN	(256u)
#define TEST_INVALID_CH_MIN	(-1)
#define TEST_INVALID_CH_MAX	(100)
#define TEST_DATA_LEN		(32)
#define TEST_DATA_INVALID_LEN	(-1)
#define TEST_TIMEOUT_POLL	(-1)
#define TEST_TIMEOUT_VAL	(1000)
#define TEST_CHAN_ID0		(0)
#define TEST_CHAN_ID1		(1)
#define TEST_INVALID_INS_MAX	(100)

#define TEST_CHAN_TX_SELF0	0
#define TEST_CHAN_RX_SELF0	1

#define TEST_CHAN_TX_SELF1	2
#define TEST_CHAN_RX_SELF1	3

#define CHANNEL_NAME_LEN	64

enum test_chan_e
{
	MIN_CH = 0,
	MAX_CH = 12,
	TYPICAL_CH = 2,
	TEST_CH_TX = 14,
	TEST_CH_RX = 15
};

class IPCFHALApiTest : public testing::Test {
protected:
	static void SetUpTestCase() {
		std::cout << "Setup CaseTest IPCFHALApiTest" << std::endl;
	}

	static void TearDownTestCase() {
		std::cout << "Tear down CaseTest IPCFHALApiTest" << std::endl;
	}

public:
	ipcfhal_chan_t TEST_CH[TEST_CHAN_NUM];
	const char *CH_NAME[TEST_CHAN_NUM] = {
		"cpu-cpu-ch0",
		"cpu-cpu-ch1",
		"cpu-cpu-ch2",
		"cpu-cpu-ch3"
	};
	const char *CFG_FILE = "/app/testcase/S17_SOC_System/S17E09_IPC/api_test/testsuite/ipcf_config.json";

	void SetUp() override {
		// init

	}

	void TearDown() override {
		// deinit
	}
};

//done
/* int32_t hb_ipcfhal_trans_err(int32_t err_code, char **err_str); */
TEST_F(IPCFHALApiTest, test_api_param_version) {
	uint32_t major, minor, patch;

	// get version by valid paramter
	EXPECT_EQ(0, hb_ipcfhal_get_version(&major, &minor, &patch));
	EXPECT_EQ(major, TEST_MAJOR);
	EXPECT_EQ(minor, TEST_MINOR);
	EXPECT_EQ(patch, TEST_PATCH);

	// get version by invalid paramter
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_get_version(NULL, &minor, &patch));
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_get_version(&major, NULL, &patch));
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_get_version(&major, &minor, NULL));
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_get_version(NULL, NULL, NULL));
}

//done
/* int32_t hb_ipcfhal_get_version(uint32_t *major, uint32_t *minor, uint32_t *patch); */
TEST_F(IPCFHALApiTest, test_api_param_strerror) {
	int32_t err_code;
	char *p;

	// error code to string description by valid parameter
	err_code = IPCF_HAL_E_OK;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("General OK\n", p);

	err_code = -IPCF_HAL_E_NOK;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("General Not OK\n", p);

	err_code = -IPCF_HAL_E_CONFIG_FAIL;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Config fail\n", p);

	err_code = -IPCF_HAL_E_WRONG_CONFIGURATION;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Wrong configuration\n", p);

	err_code = -IPCF_HAL_E_NULL_POINTER;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("A null pointer was passed as an argument\n", p);

	err_code = -IPCF_HAL_E_PARAM_INVALID;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("A parameter was invalid\n", p);

	err_code = -IPCF_HAL_E_LENGTH_TOO_SMALL;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Length too small\n", p);

	err_code = -IPCF_HAL_E_INIT_FAILED;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Initialization failed\n", p);

	err_code = -IPCF_HAL_E_UNINIT;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Called before initialization\n", p);

	err_code = -IPCF_HAL_E_BUFFER_OVERFLOW;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Source address or destination address Buffer overflow\n", p);

	err_code = -IPCF_HAL_E_ALLOC_FAIL;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Source alloc fail\n", p);

	err_code = -IPCF_HAL_E_TIMEOUT;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Expired the time out\n", p);

	err_code = -IPCF_HAL_E_REINIT;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Re initilize\n", p);

	err_code = -IPCF_HAL_E_BUSY;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Busy\n", p);

	err_code = -IPCF_HAL_E_CHANNEL_INVALID;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Channel is invalid\n", p);

	// error code to string description by invalid error code
	err_code = ERRCODE_INVALID;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID, hb_ipcfhal_trans_err(err_code, &p));

	// error code to string description by NULL error buffer
	err_code = -IPCF_HAL_E_NOK;
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_trans_err(err_code, NULL));
}

//done
/* int32_t hb_ipcfhal_init(ipcfhal_chan_t *channel); */
TEST_F(IPCFHALApiTest, test_api_init_invalid_param) {
	ipcfhal_chan_t channel = {0};

	//传入错误的channel进行初始化
	/*channel id is invalid*/
	channel.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_init(&channel));

	/*channel name is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_init(&channel));

	/*channel ipcf_hal init_state is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = true;
	EXPECT_EQ(-IPCF_HAL_E_REINIT, hb_ipcfhal_init(&channel));

	/*channel ipcf_dev dev_name is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	channel.ipcf_dev.dev_name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_init(&channel));

	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_init(NULL));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_init(&channel));
}

//done
TEST_F(IPCFHALApiTest, test_api_init_valid_param) {

	//传入正确的channel进行初始化
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_ID0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_ID0]));
}

//done
/* int32_t hb_ipcfhal_getchan_byjson(const char *name,
				ipcfhal_chan_t *channel,
				const char *json_file); */
TEST_F(IPCFHALApiTest, test_api_getchan_invalid_param) {
	//通过错误的name获取chan
	EXPECT_EQ((int32_t)(-IPCFHAL_CHANNEL_ID_UNUSED),
		hb_ipcfhal_getchan_byjson("invalid-channel", &TEST_CH[TEST_CHAN_ID0], CFG_FILE));

	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_getchan_byjson(NULL, &TEST_CH[TEST_CHAN_ID0], CFG_FILE));

	//通过错误的json_file获取chan
	EXPECT_EQ(-IPCF_HAL_E_CONFIG_FAIL,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], "invalid.json"));

	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], NULL));

	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], NULL, CFG_FILE));
}

//done
TEST_F(IPCFHALApiTest, test_api_getchan_valid_param) {
	//通过正确的name和json文件获取chan
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], CFG_FILE));
}

//done
/* int32_t hb_ipcfhal_config(ipcfhal_chan_t *channel); */
TEST_F(IPCFHALApiTest, test_api_config_invalid_param) {
	ipcfhal_chan_t channel;
	ipcfhal_chan_t channel2;

	//传入错误的channe进行配置
	/*channel id is invalid: min */
	channel.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_config(&channel));

	/*channel id is invalid: max */
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&channel));
	channel.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID, hb_ipcfhal_config(&channel));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel));

	/*channel name is invalid*/
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &channel2, CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&channel));
	channel.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_config(&channel));
	memcpy((void *)channel.name, (void *)channel2.name, CHANNEL_NAME_LEN);
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel));

	/*channel ipcf_hal init_state is invalid*/
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	EXPECT_EQ(-IPCF_HAL_E_UNINIT, hb_ipcfhal_config(&channel));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel));

	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_config(NULL));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_config(&channel));

	/*instance is invalid: max */
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&channel));
	channel.instance = TEST_INVALID_INS_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID, hb_ipcfhal_config(&channel));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel));
}

//done
TEST_F(IPCFHALApiTest, test_api_config_valid_param) {

	//传入正确的channel进行配置
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_ID0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_ID0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_ID0]));
}

//done
/* int32_t hb_ipcfhal_send(const uint8_t *data, int16_t length,
			ipcfhal_chan_t *channel); */
TEST_F(IPCFHALApiTest, test_api_send_invalid_param) {
	ipcfhal_chan_t channel;
	ipcfhal_chan_t channel2;
	uint8_t data[TEST_DATA_LEN] = {0};
	int32_t ins = 0;

	//data为空指针进行发送
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_send(NULL, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_ID0]));

	//channel为空指针
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_send(data, TEST_DATA_LEN, NULL));

	//channel错误，使用不存在的channel进行发送
	channel.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));

	/*name is invalid*/
	channel.instance = 0;
	channel.id = 0;
	channel.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));

	//channel错误，使用json中存在，但是未进行init和config的channel进行发送
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &channel2, CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&channel));
	EXPECT_EQ(0, hb_ipcfhal_config(&channel));
	channel.id = 1;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));
	channel.id = channel2.id;
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel));

	/*ins or ch is invalid: max*/
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&channel));
	EXPECT_EQ(0, hb_ipcfhal_config(&channel));
	channel.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));
	channel.instance = ins;
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel));

}

TEST_F(IPCFHALApiTest, test_api_send_valid_param) {
	uint8_t data[TEST_DATA_LEN] = {0};
	ipcfhal_chan_t channel_tx = {0};
	ipcfhal_chan_t channel_rx = {0};

	//所有参数正确的情况下进行发送
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &channel_tx, CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &channel_rx, CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&channel_tx));
	EXPECT_EQ(0, hb_ipcfhal_init(&channel_rx));
	EXPECT_EQ(0, hb_ipcfhal_config(&channel_tx));
	EXPECT_EQ(0, hb_ipcfhal_config(&channel_rx));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &channel_tx));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel_rx));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel_tx));

	//length>实际发送数据大小
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN + 1, hb_ipcfhal_send(data, TEST_DATA_LEN + 1, &TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//length<实际发送数据大小
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN - 1, hb_ipcfhal_send(data, TEST_DATA_LEN - 1, &TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));
}

//done
/* int32_t hb_ipcfhal_recv(uint8_t *data, int16_t length, int32_t timeout,
			ipcfhal_chan_t *channel); */
TEST_F(IPCFHALApiTest, test_api_recv_invalid_param) {
	int32_t timeout = 0;
	uint8_t data[TEST_DATA_LEN] = {0};
	ipcfhal_chan_t channel;
	int32_t ins = 0;

	//data为空指针进行接收
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(NULL, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_ID0]));

	//channel为空指针
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, NULL));

	//channel错误，使用不存在的channel进行接收
	channel.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, &channel));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, &channel));
	
	/*name is invalid*/
	channel.instance = 0;
	channel.id = 0;
	channel.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, &channel));

	/*ins or ch is invalid: max*/
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&channel));
	EXPECT_EQ(0, hb_ipcfhal_config(&channel));
	channel.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, &channel));
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, &channel));
	channel.instance = ins;
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel));
}

TEST_F(IPCFHALApiTest, test_api_recv_valid_param) {
	uint8_t data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN + 1] = {0};
	int32_t timeout = 0;
	uint8_t tmp_value = 0x55;

	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);

	//length<实际发送过来的数据大小
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	sleep(1);
	EXPECT_EQ(-IPCF_HAL_E_BUFFER_OVERFLOW, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN - 1, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//length>实际发送过来的数据大小
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	sleep(1);
	EXPECT_EQ(TEST_DATA_LEN,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN + 1, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//所有参数正确的情况下进行接收
	//timeout=0
	timeout = 0;
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	sleep(1);
	EXPECT_EQ(TEST_DATA_LEN,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
		EXPECT_EQ(tmp_value, rx_data[i]);
	}
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//channel 1
	EXPECT_EQ(TEST_CHAN_ID1,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF1], &TEST_CH[TEST_CHAN_TX_SELF1], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID1,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF1], &TEST_CH[TEST_CHAN_RX_SELF1], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF1]));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF1]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF1]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF1]));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF1]));
	sleep(1);
	EXPECT_EQ(TEST_DATA_LEN,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF1]));
	for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
		EXPECT_EQ(tmp_value, rx_data[i]);
	}
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF1]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF1]));

	//timeout>0
	(void)memset((void *)rx_data, 0, TEST_DATA_LEN);
	timeout = TEST_TIMEOUT_VAL;
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
		EXPECT_EQ(tmp_value, rx_data[i]);
	}
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//timeout<0
	(void)memset((void *)rx_data, 0, TEST_DATA_LEN);
	timeout = TEST_TIMEOUT_POLL;
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));
}

//done
/* int32_t hb_ipcfhal_deinit(ipcfhal_chan_t *channel); */
TEST_F(IPCFHALApiTest, test_api_deinit_invalid_param) {
	ipcfhal_chan_t channel;
	int32_t ins;

	//channel错误进行deinit
	/*channel id is invalid: min */
	channel.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_deinit(&channel));

	/*channel id is invalid: max */
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&channel));
	EXPECT_EQ(0, hb_ipcfhal_config(&channel));
	channel.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel));

	/*channel name is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_deinit(&channel));

	/*instance is invalid*/
	ins = channel.instance;
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_deinit(&channel));
	channel.instance = ins;

	/*channel ipcf_hal init_state is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel));

	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_deinit(NULL));

	/*instance is invalid: max */
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&channel));
	EXPECT_EQ(0, hb_ipcfhal_config(&channel));
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel));
	channel.instance = ins;
	EXPECT_EQ(0, hb_ipcfhal_deinit(&channel));
}

//done
TEST_F(IPCFHALApiTest, test_api_deinit_valid_param) {
	//channel正确进行deinit
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_ID0]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_ID0]));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_ID0]));
}

/************************************************************************************************************
*********************************************Horizon IPCF HAL************************************************
*************************************************************************************************************/
//done
/* int32_t HorizonHal_IPCF_Init(IPCFHAL_Channel *channel); */
TEST_F(IPCFHALApiTest, test_api_Horizon_Init_invalid_param) {
	IPCFHAL_Channel channel = {0};

	//传入错误的channel进行初始化
	/*channel id is invalid*/
	channel.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Init(&channel));

	/*channel name is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Init(&channel));

	/*channel ipcf_hal init_state is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = true;
	EXPECT_EQ(-IPCF_HAL_E_REINIT, HorizonHal_IPCF_Init(&channel));

	/*channel ipcf_dev dev_name is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	channel.ipcf_dev.dev_name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Init(&channel));

	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Init(NULL));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Init(NULL));
}

//done
TEST_F(IPCFHALApiTest, test_api_Horizon_Init_valid_param) {
	//传入正确的channel进行初始化
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_ID0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_ID0]));
}

//done
/* int32_t HorizonHal_IPCF_GetChannelbyJson(const char *name,
					IPCFHAL_Channel *channel,
					const char *json_file); */
TEST_F(IPCFHALApiTest, test_api_Horizon_GetChan_invalid_param) {
	//通过错误的name获取chan
	EXPECT_EQ((int32_t)(-IPCFHAL_CHANNEL_ID_UNUSED),
		HorizonHal_IPCF_GetChannelbyJson("invalid-channel", &TEST_CH[TEST_CHAN_ID0], CFG_FILE));

	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_GetChannelbyJson(NULL, &TEST_CH[TEST_CHAN_ID0], CFG_FILE));

	//通过错误的json_file获取chan
	EXPECT_EQ(-IPCF_HAL_E_CONFIG_FAIL,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], "invalid.json"));

	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], NULL));

	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], NULL, CFG_FILE));
}

//done
TEST_F(IPCFHALApiTest, test_api_Horizon_GetChan_valid_param) {
	//通过正确的name和json文件获取chan
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], CFG_FILE));
}

//done
/* int32_t HorizonHal_IPCF_Config(IPCFHAL_Channel *channel); */
TEST_F(IPCFHALApiTest, test_api_Horizon_Config_invalid_param) {
	IPCFHAL_Channel channel;
	IPCFHAL_Channel channel2;
	int32_t ins;

	//传入错误的channe进行配置
	/*channel id is invalid: min */
	channel.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Config(&channel));

	/*channel id is invalid: max */
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&channel));
	channel.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID, HorizonHal_IPCF_Config(&channel));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel));

	/*channel name is invalid*/
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &channel2, CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&channel));
	channel.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Config(&channel));
	memcpy((void *)channel.name, (void *)channel2.name, CHANNEL_NAME_LEN);
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel));

	/*channel ipcf_hal init_state is invalid*/
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	EXPECT_EQ(-IPCF_HAL_E_UNINIT, HorizonHal_IPCF_Config(&channel));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel));

	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Config(NULL));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Config(&channel));

	/*instance is invalid: max */
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&channel));
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID, HorizonHal_IPCF_Config(&channel));
	channel.instance = ins;
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&channel));

	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel));
}

//done
TEST_F(IPCFHALApiTest, test_api_Horizon_Config_valid_param) {
	//传入正确的channel进行配置
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_ID0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_ID0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_ID0]));
}

//done
/* int32_t HorizonHal_IPCF_Send(const uint8_t *data, int16_t length,
				IPCFHAL_Channel *channel); */
TEST_F(IPCFHALApiTest, test_api_Horizon_Send_invalid_param) {
	IPCFHAL_Channel channel;
	IPCFHAL_Channel channel2;
	uint8_t data[TEST_DATA_LEN] = {0};
	int32_t ins = 0;

	//data为空指针进行发送
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Send(NULL, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_ID0]));

	//channel为空指针
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, NULL));

	//channel错误，使用不存在的channel进行发送
	channel.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));

	/*name is invalid*/
	channel.instance = 0;
	channel.id = 0;
	channel.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));

	//channel错误，使用json中存在，但是未进行init和config的channel进行发送
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &channel2, CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&channel));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&channel));
	channel.id = 1;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));
	channel.id = channel2.id;
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel));

	/*ins or ch is invalid: max*/
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&channel));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&channel));
	channel.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));
	channel.instance = ins;
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel));
}

TEST_F(IPCFHALApiTest, test_api_Horizon_Send_valid_param) {
	uint8_t data[TEST_DATA_LEN] = {0};
	IPCFHAL_Channel channel_tx = {0};
	IPCFHAL_Channel channel_rx = {0};

	//所有参数正确的情况下进行发送
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &channel_tx, CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &channel_rx, CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&channel_tx));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&channel_rx));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&channel_tx));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&channel_rx));
	EXPECT_EQ(TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel_tx));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel_rx));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel_tx));

	//length>实际发送数据大小
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN + 1, HorizonHal_IPCF_Send(data, TEST_DATA_LEN + 1, &TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//length<实际发送数据大小
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN - 1, HorizonHal_IPCF_Send(data, TEST_DATA_LEN - 1, &TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));
}

//done
/* int32_t HorizonHal_IPCF_Recv(uint8_t *data, int16_t length, int32_t timeout,
				IPCFHAL_Channel *channel); */
TEST_F(IPCFHALApiTest, test_api_Horizon_Recv_invalid_param) {
	int32_t timeout = 0;
	uint8_t data[TEST_DATA_LEN] = {0};
	IPCFHAL_Channel channel;
	int32_t ins = 0;

	//data为空指针进行接收
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Recv(NULL, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_ID0]));

	//channel为空指针
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, NULL));

	//channel错误，使用不存在的channel进行接收
	channel.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, &channel));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, &channel));
	
	/*name is invalid*/
	channel.instance = 0;
	channel.id = 0;
	channel.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, &channel));

	/*ins or ch is invalid: max*/
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&channel));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&channel));
	channel.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, &channel));
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, &channel));
	channel.instance = ins;
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel));
}

TEST_F(IPCFHALApiTest, test_api_Horizon_Recv_valid_param) {
	uint8_t data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN + 1] = {0};
	int32_t timeout = 0;
	uint8_t tmp_value = 0x55;

	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);

	//length<实际发送过来的数据大小
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	sleep(1);
	EXPECT_EQ(-IPCF_HAL_E_BUFFER_OVERFLOW, HorizonHal_IPCF_Recv(rx_data, TEST_DATA_LEN - 1, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//length>实际发送过来的数据大小
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	sleep(1);
	EXPECT_EQ(TEST_DATA_LEN,
		HorizonHal_IPCF_Recv(rx_data, TEST_DATA_LEN + 1, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//所有参数正确的情况下进行接收
	//timeout=0
	timeout = 0;
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	sleep(1);
	EXPECT_EQ(TEST_DATA_LEN,
		HorizonHal_IPCF_Recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
		EXPECT_EQ(tmp_value, rx_data[i]);
	}
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//channel 1
	EXPECT_EQ(TEST_CHAN_ID1,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF1], &TEST_CH[TEST_CHAN_TX_SELF1], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID1,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF1], &TEST_CH[TEST_CHAN_RX_SELF1], CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF1]));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF1]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF1]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF1]));
	EXPECT_EQ(TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF1]));
	sleep(1);
	EXPECT_EQ(TEST_DATA_LEN,
		HorizonHal_IPCF_Recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF1]));
	for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
		EXPECT_EQ(tmp_value, rx_data[i]);
	}
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF1]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF1]));

	//timeout>0
	(void)memset((void *)rx_data, 0, TEST_DATA_LEN);
	timeout = TEST_TIMEOUT_VAL;
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN,
		HorizonHal_IPCF_Recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
		EXPECT_EQ(tmp_value, rx_data[i]);
	}
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//timeout<0
	(void)memset((void *)rx_data, 0, TEST_DATA_LEN);
	timeout = TEST_TIMEOUT_POLL;
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	EXPECT_EQ(TEST_DATA_LEN,
		HorizonHal_IPCF_Recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));
}

//done
/* int32_t HorizonHal_IPCF_Deinit(IPCFHAL_Channel *channel); */
TEST_F(IPCFHALApiTest, test_api_Horizon_Deinit_invalid_param) {
	IPCFHAL_Channel channel;
	int32_t ins = 0;

	//channel错误进行deinit
	/*channel id is invalid: min */
	channel.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Deinit(&channel));

	/*channel id is invalid: max */
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&channel));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&channel));
	channel.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel));

	/*channel name is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Deinit(&channel));

	/*instance is invalid*/
	ins = channel.instance;
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Deinit(&channel));
	channel.instance = ins;

	/*channel ipcf_hal init_state is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel));

	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK, HorizonHal_IPCF_Deinit(NULL));

	/*instance is invalid: max */
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &channel, CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&channel));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&channel));
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel));
	channel.instance = ins;
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&channel));
}

//done
TEST_F(IPCFHALApiTest, test_api_Horizon_Deinit_valid_param) {
	//channel正确进行deinit
	EXPECT_EQ(TEST_CHAN_ID0,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID0], &TEST_CH[TEST_CHAN_ID0], CFG_FILE));
	EXPECT_EQ(0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_ID0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_ID0]));
	EXPECT_EQ(0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_ID0]));
}

