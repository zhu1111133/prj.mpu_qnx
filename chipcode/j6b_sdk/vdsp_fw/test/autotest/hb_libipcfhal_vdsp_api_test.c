/*************************************************************************
 *					 COPYRIGHT NOTICE
 *			Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *					All rights reserved.
 *************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos.h>

#include "hb_ipcfhal_interface.h"
#include "ipcf_hal_errno.h"
#include "hb_rpmsg_interface.h"
#include "hb_auto_test.h"

#define FAIL(x, a, b) {fprintf(stderr, "%s:%d Failure, %d : %d\n", x, __LINE__, a, b); return -1;}
#define SUSS(x) {fprintf(stdout, "%s:%d Success\n", x, __LINE__);}

#define ASSERT_EQ(f, a, b) \
	if ((a) == (b)) \
		SUSS(f) \
	else \
		FAIL(f, a, b)

#define ASSERT_LE(f, a, b) \
	if ((a) < (b)) \
		SUSS(f) \
	else \
		FAIL(f, a, b)

#define EXPECT_STREQ(a, b) \
	if (strcmp(a, b) == 0) \
		fprintf(stdout, "%s:%d Success\n", __func__, __LINE__); \
	else \
		fprintf(stdout, "%s:%d Failure, %s : %s\n", __func__, __LINE__, a, b);

#define IPCFHAL_CHANNEL_CONFIG_MIN 128
/*param info*/
#define TEST_MAJOR		(1U)
#define TEST_MINOR		(0U)
#define TEST_PATCH		(0U)
#define ERRCODE_INVALID		(1)
#define TEST_CHAN_NUM		(5)

#define TEST_INVALID_CH_MIN	(-1)
#define TEST_INVALID_CH_MAX	(100)
#define TEST_DATA_LEN		(32)
#define TEST_DATA_INVALID_LEN	(-1)
#define TEST_TIMEOUT_POLL	(-1)
#define TEST_TIMEOUT_VAL	(1000)
#define TEST_CHAN_ID		(3)
#define TEST_CHAN_TX_SELF0	(3)
#define TEST_CHAN_RX_SELF0	(4)
#define TEST_CHAN_ID_GET	(0)
#define TEST_INVALID_INS_MAX	(100)

#define CHANNEL_NAME_LEN	64

ipcfhal_chan_t TEST_CH[TEST_CHAN_NUM];
const char *CH_NAME[TEST_CHAN_NUM] = {
	"cpu-vdsp-ins0ch0",
	"cpu-vdsp-ins1ch0",
	"cpu-vdsp-ins2ch0",
	"cpu-vdsp-ins5ch0",
	"cpu-vdsp-ins6ch0",
};
const char *CFG_FILE = "ipcf_config.json";

/* int32_t hb_ipcfhal_trans_err(int32_t err_code, char **err_str); */
static int32_t hb_libipcfhal_vdsp_api_param_version(rpmsg_handle *handle_test, int32_t *param)
{
	uint32_t major, minor, patch;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	// get version by valid paramter
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_get_version(&major, &minor, &patch));
	ASSERT_EQ(__FUNCTION__, major, TEST_MAJOR);
	ASSERT_EQ(__FUNCTION__, minor, TEST_MINOR);
	ASSERT_EQ(__FUNCTION__, patch, TEST_PATCH);

	// get version by invalid paramter
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_get_version(NULL, &minor, &patch));
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_get_version(&major, NULL, &patch));
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_get_version(&major, &minor, NULL));
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_get_version(NULL, NULL, NULL));

	return 0;
}

/* int32_t hb_ipcfhal_get_version(uint32_t *major, uint32_t *minor, uint32_t *patch); */
static int32_t hb_libipcfhal_vdsp_api_param_strerror(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t err_code;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	char *p;

	// error code to string description by valid parameter
	err_code = IPCF_HAL_E_OK;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("General OK\n", p);

	err_code = -IPCF_HAL_E_NOK;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("General Not OK\n", p);

	err_code = -IPCF_HAL_E_CONFIG_FAIL;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Config fail\n", p);

	err_code = -IPCF_HAL_E_WRONG_CONFIGURATION;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Wrong configuration\n", p);

	err_code = -IPCF_HAL_E_NULL_POINTER;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("A null pointer was passed as an argument\n", p);

	err_code = -IPCF_HAL_E_PARAM_INVALID;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("A parameter was invalid\n", p);

	err_code = -IPCF_HAL_E_LENGTH_TOO_SMALL;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Length too small\n", p);

	err_code = -IPCF_HAL_E_INIT_FAILED;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Initialization failed\n", p);

	err_code = -IPCF_HAL_E_UNINIT;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Called before initialization\n", p);

	err_code = -IPCF_HAL_E_BUFFER_OVERFLOW;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Source address or destination address Buffer overflow\n", p);

	err_code = -IPCF_HAL_E_ALLOC_FAIL;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Source alloc fail\n", p);

	err_code = -IPCF_HAL_E_TIMEOUT;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Expired the time out\n", p);

	err_code = -IPCF_HAL_E_REINIT;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Re initilize\n", p);

	err_code = -IPCF_HAL_E_BUSY;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Busy\n", p);

	err_code = -IPCF_HAL_E_CHANNEL_INVALID;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Channel is invalid\n", p);

	// error code to string description by invalid error code
	err_code = ERRCODE_INVALID;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID, hb_ipcfhal_trans_err(err_code, &p));

	// error code to string description by NULL error buffer
	err_code = -IPCF_HAL_E_NOK;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_trans_err(err_code, NULL));

	return 0;
}

/* int32_t hb_ipcfhal_init(ipcfhal_chan_t *channel); */
static int32_t hb_libipcfhal_vdsp_api_init_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	ipcfhal_chan_t channel = {};

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//传入错误的channel进行初始化
	/*channel id is invalid*/
	channel.id = TEST_INVALID_CH_MIN;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_init(&channel));

	/*channel name is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_init(&channel));

	/*channel ipcf_hal init_state is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = true;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_REINIT, hb_ipcfhal_init(&channel));

	/*channel ipcf_dev dev_name is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	channel.ipcf_dev.dev_name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_init(&channel));

	/*channel is NULL*/
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_init(NULL));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_init(&channel));

	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_init_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	//传入正确的channel进行初始化
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_ID]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_ID]));

	return 0;
}

/* int32_t hb_ipcfhal_getchan_byjson(const char *name,
				ipcfhal_chan_t *channel,
				const char *json_file); */
static int32_t hb_libipcfhal_vdsp_api_getchan_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	//通过错误的name获取chan
	ASSERT_EQ(__FUNCTION__, (int32_t)(-IPCFHAL_CHANNEL_ID_UNUSED),
		hb_ipcfhal_getchan_byjson("invalid-channel", &TEST_CH[TEST_CHAN_ID], CFG_FILE));

	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_getchan_byjson(NULL, &TEST_CH[TEST_CHAN_ID], CFG_FILE));

	//通过错误的json_file获取chan
	/* ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_CONFIG_FAIL,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], "invalid.json")); */

	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], NULL));

	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], NULL, CFG_FILE));

	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_getchan_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	//通过正确的name和json文件获取chan
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], CFG_FILE));

	return 0;
}

/* int32_t hb_ipcfhal_config(ipcfhal_chan_t *channel); */
static int32_t hb_libipcfhal_vdsp_api_config_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	ipcfhal_chan_t channel;
	ipcfhal_chan_t channel2;
	int32_t channel_id;
	int32_t ins;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//传入错误的channe进行配置
	/*channel id is invalid: min */
	channel.id = TEST_INVALID_CH_MIN;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_config(&channel));

	/*channel id is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel));
	channel_id = channel.id;
	channel.id = TEST_INVALID_CH_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID, hb_ipcfhal_config(&channel));
	channel.id = channel_id;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel));

	/*channel name is invalid*/
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &channel2, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel));
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_config(&channel));
	memcpy((void *)channel.name, (void *)channel2.name, CHANNEL_NAME_LEN);
	channel.id = channel2.id;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel));

	/*channel ipcf_hal init_state is invalid*/
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_UNINIT, hb_ipcfhal_config(&channel));

	/*channel is NULL*/
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_config(NULL));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_config(&channel));

	/*instance is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel));
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID, hb_ipcfhal_config(&channel));
	channel.instance = ins;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel));

	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_config_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	//传入正确的channel进行配置
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_ID]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_ID]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_ID]));

	return 0;
}

/* int32_t hb_ipcfhal_send(const uint8_t *data, int16_t length,
			ipcfhal_chan_t *channel); */
static int32_t hb_libipcfhal_vdsp_api_send_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	ipcfhal_chan_t channel;
	ipcfhal_chan_t channel2;
	uint8_t data[TEST_DATA_LEN] = {0};
	int32_t channel_id;
	int32_t ins;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//data为空指针进行发送
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_send(NULL, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_ID]));

	//channel为空指针
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_send(data, TEST_DATA_LEN, NULL));

	//channel错误，使用不存在的channel进行发送
	channel.id = TEST_INVALID_CH_MIN;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));

	/*name is invalid*/
	channel.instance = 0;
	channel.id = 0;
	channel.name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));

	//channel错误，使用json中存在，但是未进行init和config的channel进行发送
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &channel2, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&channel));
	channel.id = 1;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_CHANNEL_INVALID,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));
	channel.id = channel2.id;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel));

	/*instance or channel id is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&channel));
	channel_id = channel.id;
	channel.id = TEST_INVALID_CH_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));
	channel.id = channel_id;
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_send(data, TEST_DATA_LEN, &channel));
	channel.instance = ins;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel));

	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_send_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	uint8_t data[TEST_DATA_LEN] = {0};
	ipcfhal_chan_t channel_tx = {0};
	ipcfhal_chan_t channel_rx = {0};

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//所有参数正确的情况下进行发送
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &channel_tx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &channel_rx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&channel_rx));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel_tx));

	//length>实际发送数据大小
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &channel_tx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &channel_rx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&channel_rx));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN + 1, hb_ipcfhal_send(data, TEST_DATA_LEN + 1, &channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel_tx));

	//length<实际发送数据大小
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &channel_tx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &channel_rx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&channel_rx));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN - 1, hb_ipcfhal_send(data, TEST_DATA_LEN - 1, &channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel_tx));

	return 0;
}

/* int32_t hb_ipcfhal_recv(uint8_t *data, int16_t length, int32_t timeout,
			ipcfhal_chan_t *channel); */
static int32_t hb_libipcfhal_vdsp_api_recv_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t timeout = 0;
	uint8_t data[TEST_DATA_LEN] = {0};
	ipcfhal_chan_t channel;
	int32_t channel_id;
	int32_t ins;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//data为空指针进行接收
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(NULL, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_ID]));

	//channel为空指针
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, NULL));

	//channel错误，使用不存在的channel进行接收
	channel.id = TEST_INVALID_CH_MIN;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, &channel));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, &channel));
	
	/*name is invalid*/
	channel.instance = 0;
	channel.id = 0;
	channel.name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, &channel));

	/*instance or channel id is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&channel));
	channel_id = channel.id;
	channel.id = TEST_INVALID_CH_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, &channel));
	channel.id = channel_id;
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_recv(data, TEST_DATA_LEN, timeout, &channel));
	channel.instance = ins;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel));

	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_recv_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	uint8_t data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN + 1] = {0};
	int32_t timeout = 0;
	uint8_t tmp_value = 0x55;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);

	fprintf(stdout, "%s, data in buffer:%d, %d, %d\n", __FUNCTION__, data[0], data[1], data[2]);

	//length<实际发送过来的数据大小
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	xos_thread_sleep_msec(10);
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_BUFFER_OVERFLOW, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN - 1, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);
	fprintf(stdout, "%s, data in buffer:%d, %d, %d\n", __FUNCTION__, data[0], data[1], data[2]);
	//length>实际发送过来的数据大小
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	xos_thread_sleep_msec(10);
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN + 1, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//timeout=0
	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);
	fprintf(stdout, "%s, data in buffer:%d, %d, %d\n", __FUNCTION__, data[0], data[1], data[2]);
	timeout = 0;
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	xos_thread_sleep_msec(10);
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
		ASSERT_EQ(__FUNCTION__, tmp_value, rx_data[i]);
	}
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//所有参数正确的情况下进行接收
	//timeout>0
	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);
	fprintf(stdout, "%s, data in buffer:%d, %d, %d\n", __FUNCTION__, data[0], data[1], data[2]);
	(void)memset((void *)rx_data, 0, TEST_DATA_LEN);
	timeout = TEST_TIMEOUT_VAL;
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	xos_thread_sleep_msec(10);
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
		ASSERT_EQ(__FUNCTION__, tmp_value, rx_data[i]);
	}
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//timeout<0
	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);
	fprintf(stdout, "%s, data in buffer:%d, %d, %d\n", __FUNCTION__, data[0], data[1], data[2]);
	(void)memset((void *)rx_data, 0, TEST_DATA_LEN);
	timeout = TEST_TIMEOUT_POLL;
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	xos_thread_sleep_msec(10);
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));
	fprintf(stdout, "%s:%d Success\n", __FUNCTION__, __LINE__);

	return 0;
}

/* int32_t hb_ipcfhal_deinit(ipcfhal_chan_t *channel); */
static int32_t hb_libipcfhal_vdsp_api_deinit_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	ipcfhal_chan_t channel;
	int32_t channel_id;
	int32_t ins;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//channel错误进行deinit
	/*channel id is invalid: min */
	channel.id = TEST_INVALID_CH_MIN;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_deinit(&channel));

	/*channel id is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&channel));
	channel_id = channel.id;
	channel.id = TEST_INVALID_CH_MAX;
	ASSERT_LE(__FUNCTION__, hb_ipcfhal_deinit(&channel), 0);
	channel.id = channel_id;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel));

	/*channel name is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_deinit(&channel));

	/*channel ipcf_hal init_state is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	ASSERT_EQ(__FUNCTION__, hb_ipcfhal_deinit(&channel), IPCF_HAL_E_OK);

	/*channel is NULL*/
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_deinit(NULL));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_deinit(&channel));

	/*instance is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&channel));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&channel));
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	ASSERT_LE(__FUNCTION__, hb_ipcfhal_deinit(&channel), 0);
	channel.instance = ins;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&channel));

	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_deinit_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	//channel正确进行deinit
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_ID]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_ID]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_ID]));

	return 0;
}


/************************************************************************************************************
*********************************************Horizon IPCF HAL************************************************
*************************************************************************************************************/
/* int32_t HorizonHal_IPCF_Init(IPCFHAL_Channel *channel); */
static int32_t hb_libipcfhal_vdsp_api_Horizon_Init_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	ipcfhal_chan_t channel;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//传入错误的channel进行初始化
	/*channel id is invalid*/
	channel.instance = 0;
	channel.id = TEST_INVALID_CH_MIN;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Init(&channel));

	/*channel name is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Init(&channel));

	/*channel ipcf_hal init_state is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = true;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_REINIT, HorizonHal_IPCF_Init(&channel));

	/*channel ipcf_dev dev_name is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	channel.ipcf_dev.dev_name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Init(&channel));

	/*channel is NULL*/
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Init(NULL));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Init(&channel));

	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_Horizon_Init_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	//传入正确的channel进行初始化
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_ID]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_ID]));

	return 0;
}

/* int32_t HorizonHal_IPCF_GetChannelbyJson(const char *name,
					IPCFHAL_Channel *channel,
					const char *json_file); */
static int32_t hb_libipcfhal_vdsp_api_Horizon_GetChan_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	//通过错误的name获取chan
	ASSERT_EQ(__FUNCTION__, (int32_t)(-IPCFHAL_CHANNEL_ID_UNUSED),
		HorizonHal_IPCF_GetChannelbyJson("invalid-channel", &TEST_CH[TEST_CHAN_ID], CFG_FILE));

	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_GetChannelbyJson(NULL, &TEST_CH[TEST_CHAN_ID], CFG_FILE));

	//通过错误的json_file获取chan
	/* ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_CONFIG_FAIL,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], "invalid.json")); */

	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], NULL));

	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], NULL, CFG_FILE));

	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_Horizon_GetChan_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	//通过正确的name和json文件获取chan
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], CFG_FILE));

	return 0;
}

/* int32_t HorizonHal_IPCF_Config(IPCFHAL_Channel *channel); */
static int32_t hb_libipcfhal_vdsp_api_Horizon_Config_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	ipcfhal_chan_t channel;
	ipcfhal_chan_t channel2;
	int32_t channel_id;
	int32_t ins;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//传入错误的channe进行配置
	/*channel id is invalid: min */
	channel.instance = 0;
	channel.id = TEST_INVALID_CH_MIN;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Config(&channel));

	/*channel id is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel));
	channel_id = channel.id;
	channel.id = TEST_INVALID_CH_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID, HorizonHal_IPCF_Config(&channel));
	channel.id = channel_id;
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel));

	/*channel name is invalid*/
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &channel2, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel));
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Config(&channel));
	memcpy((void *)channel.name, (void *)channel2.name, CHANNEL_NAME_LEN);
	channel.id = channel2.id;
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel));

	/*channel ipcf_hal init_state is invalid*/
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_UNINIT, HorizonHal_IPCF_Config(&channel));

	/*channel is NULL*/
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Config(NULL));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Config(&channel));

	/*instance is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel));
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID, HorizonHal_IPCF_Config(&channel));
	channel.instance = ins;
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel));


	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_Horizon_Config_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	//传入正确的channel进行配置
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_ID]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_ID]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_ID]));

	return 0;
}

/* int32_t HorizonHal_IPCF_Send(const uint8_t *data, int16_t length,
				IPCFHAL_Channel *channel); */
static int32_t hb_libipcfhal_vdsp_api_Horizon_Send_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	ipcfhal_chan_t channel;
	ipcfhal_chan_t channel2;
	uint8_t data[TEST_DATA_LEN] = {0};
	int32_t channel_id;
	int32_t ins;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//data为空指针进行发送
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Send(NULL, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_ID]));

	//channel为空指针
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, NULL));

	//channel错误，使用不存在的channel进行发送
	channel.instance = 0;
	channel.id = TEST_INVALID_CH_MIN;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));

	/*name is invalid*/
	channel.instance = 0;
	channel.id = 0;
	channel.name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));

	//channel错误，使用json中存在，但是未进行init和config的channel进行发送
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &channel2, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&channel));
	channel.id = 1;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_CHANNEL_INVALID,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));
	channel.id = channel2.id;
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel));

	/*instance or channel id is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&channel));
	channel_id = channel.id;
	channel.id = TEST_INVALID_CH_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));
	channel.id = channel_id;
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID,
		HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel));
	channel.instance = ins;
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel));

	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_Horizon_Send_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	uint8_t data[TEST_DATA_LEN] = {0};
	ipcfhal_chan_t channel_tx = {0};
	ipcfhal_chan_t channel_rx = {0};

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//所有参数正确的情况下进行发送
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &channel_tx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &channel_rx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&channel_rx));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel_tx));

	//length>实际发送数据大小
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &channel_tx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &channel_rx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&channel_rx));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN + 1, HorizonHal_IPCF_Send(data, TEST_DATA_LEN + 1, &channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel_tx));

	//length<实际发送数据大小
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &channel_tx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &channel_rx, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&channel_rx));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN - 1, HorizonHal_IPCF_Send(data, TEST_DATA_LEN - 1, &channel_tx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel_rx));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel_tx));

	return 0;
}

/* int32_t HorizonHal_IPCF_Recv(uint8_t *data, int16_t length, int32_t timeout,
				IPCFHAL_Channel *channel); */
static int32_t hb_libipcfhal_vdsp_api_Horizon_Recv_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t timeout = 0;
	uint8_t data[TEST_DATA_LEN] = {0};
	ipcfhal_chan_t channel;
	int32_t channel_id;
	int32_t ins;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//data为空指针进行接收
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Recv(NULL, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_ID]));

	//channel为空指针
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, NULL));

	//channel错误，使用不存在的channel进行接收
	channel.instance = 0;
	channel.id = TEST_INVALID_CH_MIN;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, &channel));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, &channel));
	
	/*name is invalid*/
	channel.instance = 0;
	channel.id = 0;
	channel.name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, &channel));

	/*instance or channel id is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&channel));
	channel_id = channel.id;
	channel.id = TEST_INVALID_CH_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, &channel));
	channel.id = channel_id;
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID,
		HorizonHal_IPCF_Recv(data, TEST_DATA_LEN, timeout, &channel));
	channel.instance = ins;
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel));

	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_Horizon_Recv_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	uint8_t data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN + 1] = {0};
	int32_t timeout = 0;
	uint8_t tmp_value = 0x55;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);

	fprintf(stdout, "%s, data in buffer:%d, %d, %d\n", __FUNCTION__, data[0], data[1], data[2]);

	//length<实际发送过来的数据大小
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	xos_thread_sleep_msec(10);
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_BUFFER_OVERFLOW, HorizonHal_IPCF_Recv(rx_data, TEST_DATA_LEN - 1, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);
	fprintf(stdout, "%s, data in buffer:%d, %d, %d\n", __FUNCTION__, data[0], data[1], data[2]);
	//length>实际发送过来的数据大小
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	xos_thread_sleep_msec(10);
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN,
		HorizonHal_IPCF_Recv(rx_data, TEST_DATA_LEN + 1, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//timeout=0
	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);
	fprintf(stdout, "%s, data in buffer:%d, %d, %d\n", __FUNCTION__, data[0], data[1], data[2]);
	timeout = 0;
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	xos_thread_sleep_msec(10);
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN,
		HorizonHal_IPCF_Recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
		ASSERT_EQ(__FUNCTION__, tmp_value, rx_data[i]);
	}
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//所有参数正确的情况下进行接收
	//timeout>0
	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);
	fprintf(stdout, "%s, data in buffer:%d, %d, %d\n", __FUNCTION__, data[0], data[1], data[2]);
	(void)memset((void *)rx_data, 0, TEST_DATA_LEN);
	timeout = TEST_TIMEOUT_VAL;
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	xos_thread_sleep_msec(10);
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN,
		HorizonHal_IPCF_Recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
		ASSERT_EQ(__FUNCTION__, tmp_value, rx_data[i]);
	}
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));

	//timeout<0
	(void)memset((void *)data, tmp_value, TEST_DATA_LEN);
	fprintf(stdout, "%s, data in buffer:%d, %d, %d\n", __FUNCTION__, data[0], data[1], data[2]);
	(void)memset((void *)rx_data, 0, TEST_DATA_LEN);
	timeout = TEST_TIMEOUT_POLL;
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_TX_SELF0], &TEST_CH[TEST_CHAN_TX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_RX_SELF0], &TEST_CH[TEST_CHAN_RX_SELF0], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_TX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, HorizonHal_IPCF_Send(data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX_SELF0]));
	xos_thread_sleep_msec(10);
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN,
		HorizonHal_IPCF_Recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_RX_SELF0]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_TX_SELF0]));
	fprintf(stdout, "%s:%d Success\n", __FUNCTION__, __LINE__);

	return 0;
}

/* int32_t HorizonHal_IPCF_Deinit(IPCFHAL_Channel *channel); */
static int32_t hb_libipcfhal_vdsp_api_Horizon_Deinit_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	ipcfhal_chan_t channel;
	int32_t channel_id;
	int32_t ins;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//channel错误进行deinit
	/*channel id is invalid: min */
	channel.instance = 0;
	channel.id = TEST_INVALID_CH_MIN;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Deinit(&channel));

	/*channel id is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&channel));
	channel_id = channel.id;
	channel.id = TEST_INVALID_CH_MAX;
	ASSERT_LE(__FUNCTION__, HorizonHal_IPCF_Deinit(&channel), 0);
	channel.id = channel_id;
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel));

	/*channel name is invalid*/
	channel.instance = 0;
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = '\0';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Deinit(&channel));

	/*channel ipcf_hal init_state is invalid*/
	channel.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	channel.name[0] = 'i';
	channel.ipcf_hal.init_state = false;
	ASSERT_EQ(__FUNCTION__, HorizonHal_IPCF_Deinit(&channel), IPCF_HAL_E_OK);

	/*channel is NULL*/
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Deinit(NULL));

	/*instance is invalid*/
	channel.instance = -1;
	channel.id = 0;
	channel.name[0] = 'i';
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, HorizonHal_IPCF_Deinit(&channel));

	/*instance is invalid: max */
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &channel, CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&channel));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&channel));
	ins = channel.instance;
	channel.instance = TEST_INVALID_INS_MAX;
	ASSERT_LE(__FUNCTION__, HorizonHal_IPCF_Deinit(&channel), 0);
	channel.instance = ins;
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&channel));

	return 0;
}

static int32_t hb_libipcfhal_vdsp_api_Horizon_Deinit_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
	//channel正确进行deinit
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID_GET,
		HorizonHal_IPCF_GetChannelbyJson(CH_NAME[TEST_CHAN_ID], &TEST_CH[TEST_CHAN_ID], CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Init(&TEST_CH[TEST_CHAN_ID]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Config(&TEST_CH[TEST_CHAN_ID]));
	ASSERT_EQ(__FUNCTION__, 0, HorizonHal_IPCF_Deinit(&TEST_CH[TEST_CHAN_ID]));

	return 0;
}

/************************************************************************************************************
*********************************************register callback************************************************
*************************************************************************************************************/
static uint8_t test_data[] = {"test data"};
static void test_ipcfhal_callback(uint8_t *userdata, int32_t instance, int32_t chan_id,
			  uint8_t *buf, uint64_t size)
{
	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);
}

static int32_t hb_libipcfhal_vdsp_api_hb_ipcfhal_register_callback_param(rpmsg_handle *handle_test, int32_t *param)
{
	ipcfhal_chan_t channel;

	fprintf(stdout, "%s:%d\n", __FUNCTION__, __LINE__);

	//channel正确
	channel.instance = 0;
	channel.id = 0;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_register_callback(NULL, test_ipcfhal_callback, &channel));
	channel.instance = 1;
	channel.id = 1;
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_register_callback(NULL, test_ipcfhal_callback, &channel));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_register_callback(test_data, NULL, &channel));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_register_callback(test_data, test_ipcfhal_callback, &channel));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_register_callback(NULL, NULL, &channel));

	//channel异常
	channel.instance = -1;
	channel.id = 0;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_register_callback(NULL, test_ipcfhal_callback, &channel));
	channel.instance = 0;
	channel.id = -1;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_register_callback(NULL, test_ipcfhal_callback, &channel));
	channel.instance = -1;
	channel.id = -1;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_register_callback(NULL, test_ipcfhal_callback, &channel));
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_NOK, hb_ipcfhal_register_callback(NULL, NULL, NULL));
	channel.instance = 64;
	channel.id = 0;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_register_callback(NULL, test_ipcfhal_callback, &channel));
	channel.instance = 0;
	channel.id = 64;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_register_callback(NULL, test_ipcfhal_callback, &channel));
	channel.instance = 64;
	channel.id = 64;
	ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_register_callback(NULL, test_ipcfhal_callback, &channel));

	return 0;
}

#define VDSP_IPCF_GET_VERSION_TEST		1
#define VDSP_IPCF_STE_ERROR_TEST		2
#define VDSP_IPCF_INIT_INVALID_TEST		3
#define VDSP_IPCF_INIT_VALID_TEST		4
#define VDSP_IPCF_GETCHAN_INVALID_TEST		5
#define VDSP_IPCF_GETCHAN_VALID_TEST		6
#define VDSP_IPCF_CONFIG_INVALID_TEST		7
#define VDSP_IPCF_CONFIG_VALID_TEST		8
#define VDSP_IPCF_SEND_INVALID_TEST		9
#define VDSP_IPCF_SEND_VALID_TEST		10
#define VDSP_IPCF_RECV_INVALID_TEST		11
#define VDSP_IPCF_RECV_VALID_TEST		12
#define VDSP_IPCF_DEINIT_INVALID_TEST		13
#define VDSP_IPCF_DEINIT_VALID_TEST		14
#define VDSP_IPCF_H_INIT_INVALID_TEST		15
#define VDSP_IPCF_H_INIT_VALID_TEST		16
#define VDSP_IPCF_H_GETCHAN_INVALID_TEST	17
#define VDSP_IPCF_H_GETCHAN_VALID_TEST		18
#define VDSP_IPCF_H_CONFIG_INVALID_TEST		19
#define VDSP_IPCF_H_CONFIG_VALID_TEST		20
#define VDSP_IPCF_H_SEND_INVALID_TEST		21
#define VDSP_IPCF_H_SEND_VALID_TEST		22
#define VDSP_IPCF_H_RECV_INVALID_TEST		23
#define VDSP_IPCF_H_RECV_VALID_TEST		24
#define VDSP_IPCF_H_DEINIT_INVALID_TEST		25
#define VDSP_IPCF_H_DEINIT_VALID_TEST		26
#define VDSP_IPCF_REGISTER_TEST			27


int32_t hb_libipcfhal_vdsp_api_test_func(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	switch(param[0]) {
		case VDSP_IPCF_GET_VERSION_TEST:
			ret = hb_libipcfhal_vdsp_api_param_version(handle_test, param);
			break;
		case VDSP_IPCF_STE_ERROR_TEST:
			ret = hb_libipcfhal_vdsp_api_param_strerror(handle_test, param);
			break;
		case VDSP_IPCF_INIT_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_init_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_INIT_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_init_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_GETCHAN_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_getchan_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_GETCHAN_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_getchan_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_CONFIG_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_config_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_CONFIG_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_config_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_SEND_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_send_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_SEND_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_send_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_RECV_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_recv_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_RECV_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_recv_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_DEINIT_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_deinit_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_DEINIT_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_deinit_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_INIT_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_Init_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_INIT_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_Init_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_GETCHAN_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_GetChan_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_GETCHAN_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_GetChan_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_CONFIG_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_Config_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_CONFIG_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_Config_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_SEND_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_Send_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_SEND_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_Send_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_RECV_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_Recv_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_RECV_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_Recv_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_DEINIT_INVALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_Deinit_invalid_param(handle_test, param);
			break;
		case VDSP_IPCF_H_DEINIT_VALID_TEST:
			ret = hb_libipcfhal_vdsp_api_Horizon_Deinit_valid_param(handle_test, param);
			break;
		case VDSP_IPCF_REGISTER_TEST:
			ret = hb_libipcfhal_vdsp_api_hb_ipcfhal_register_callback_param(handle_test, param);
			break;
		default:
			fprintf(stderr, "%s:%d invalid parameter: %d\n", __FUNCTION__, __LINE__, param[0]);
			break;
	}

	printf("%s:%d Success done\n", __FUNCTION__, __LINE__);
	xos_thread_sleep_msec(3000);
	printf("%s:%d sleep done\n", __FUNCTION__, __LINE__);

	return ret;
}
