/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <xtensa/xtutil.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "hb_rpmsg_interface.h"
#include "hb_msg_interface.h"
#include <xtensa/xos.h>

#define FAIL(x) {fprintf(stderr, "%s:%d Failure\n", x, __LINE__); return -1;}
#define SUSS(x) {fprintf(stdout, "%s:%d Success\n", x, __LINE__);}

#define ASSERT_EQ(f, a, b) \
	if ((a) == (b)) \
		SUSS(f) \
	else \
		FAIL(f)

#define ASSERT_LE(f, a, b) \
	if ((a) < (b)) \
		SUSS(f) \
	else \
		FAIL(f)

#define VDSP_EVENT_CB_REG_API_1		1
#define VDSP_EVENT_CB_REG_API_2		2
#define VDSP_EVENT_CB_REG_API_3		3
#define VDSP_EVENT_CB_REG_API_4		4
#define VDSP_EVENT_CB_REG_API_5		5
#define VDSP_MSG_CB_REG_API_1		6
#define VDSP_MSG_CB_REG_API_2		7
#define VDSP_MSG_CB_REG_API_3		8
#define VDSP_MSG_CB_REG_API_4		9
#define VDSP_MSG_CB_REG_API_5		10
#define VDSP_MSG_REPLY_API_1		11
#define VDSP_MSG_REPLY_API_2		12
#define VDSP_MSG_REPLY_API_3		13
#define VDSP_MSG_REPLY_API_4		14
#define VDSP_MSG_REPLY_API_5		15

static uint16_t const crc16_table[256] = {
	0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241, /* PRQA S 2850 */
	0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440, /* PRQA S 2850 */
	0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40, /* PRQA S 2850 */
	0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841, /* PRQA S 2850 */
	0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40, /* PRQA S 2850 */
	0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41, /* PRQA S 2850 */
	0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641, /* PRQA S 2850 */
	0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040, /* PRQA S 2850 */
	0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240, /* PRQA S 2850 */
	0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441, /* PRQA S 2850 */
	0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41, /* PRQA S 2850 */
	0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840, /* PRQA S 2850 */
	0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41, /* PRQA S 2850 */
	0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40, /* PRQA S 2850 */
	0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640, /* PRQA S 2850 */
	0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041, /* PRQA S 2850 */
	0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240, /* PRQA S 2850 */
	0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441, /* PRQA S 2850 */
	0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41, /* PRQA S 2850 */
	0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840, /* PRQA S 2850 */
	0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41, /* PRQA S 2850 */
	0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40, /* PRQA S 2850 */
	0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640, /* PRQA S 2850 */
	0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041, /* PRQA S 2850 */
	0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241, /* PRQA S 2850 */
	0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440, /* PRQA S 2850 */
	0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40, /* PRQA S 2850 */
	0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841, /* PRQA S 2850 */
	0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40, /* PRQA S 2850 */
	0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41, /* PRQA S 2850 */
	0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641, /* PRQA S 2850 */
	0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040  /* PRQA S 2850 */
};

static uint16_t crc16(const uint8_t *data, int32_t length)
{
	uint16_t result = 0;
	uint16_t tableno = 0;
	int32_t i = 0;

	for (i = 0; i < length; i++) {
		tableno = ((result & 0xff) ^ (data[i] & 0xff)); /* PRQA S 1861, 4542, 4434, 4543, 4532, 1851 */
		result = ((result >> 8) & 0xff) ^ (uint16_t)crc16_table[tableno]; /* PRQA S 1861, 4542, 4434 */
	}

	return result;
}

static uint8_t msg_userdata[256];
static uint8_t msg_ret_data[512];

static void hb_vdsp_msg_callback_crc_test(
	unit64_t vch_id, const uint8_t *msg_data, uint32_t msg_size, void *userdata)
{
	uint16_t recv_crc_in, send_crc, recv_crc;
	char fail_str[] = "failed";
	struct hb_vdsp_user_msg * user_msg = NULL;

	memcpy(msg_ret_data, msg_data, msg_size);
	user_msg = (struct hb_vdsp_user_msg *)msg_ret_data;

	//crc data check
	recv_crc = crc16(msg_ret_data, msg_size - 2U);
	recv_crc_in = (msg_ret_data[msg_size - 2U] << 0x8U) | msg_ret_data[msg_size - 1U];
	if (recv_crc_in != recv_crc) {
		memset(user_msg->msg_data, 0x0, msg_size - sizeof(struct hb_vdsp_user_msg));
		memcpy(user_msg->msg_data, fail_str, sizeof(fail_str) - 1);
	} else if (userdata != NULL) {
		//userdata write
		memcpy(user_msg->msg_data, msg_userdata, msg_size - sizeof(struct hb_vdsp_user_msg));
	} else {
		//do nothing
	}
	send_crc = crc16(msg_ret_data, msg_size - 2U);
	msg_ret_data[msg_size - 2U] = (send_crc & 0xFF00U) >> 8U;
	msg_ret_data[msg_size - 1U] = send_crc & 0xFFU;
	hb_vdsp_msg_reply(vch_id, msg_ret_data, msg_size);
}

static void hb_vdsp_event_callback_api_test(
	unit64_t vch_id, const struct hb_vdsp_event *event, void *userdata)
{
	return;
}

static int32_t hb_event_callback_register_api_test1(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//callback == NULL, userdata == NULL
	ret = hb_vdsp_event_callback_register(NULL, NULL);
	ASSERT_EQ(__FUNCTION__, HB_MSG_OK, ret);

	return 0;
}

static int32_t hb_event_callback_register_api_test2(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//callback == NULL, userdata != NULL
	ret = hb_vdsp_event_callback_register(NULL, msg_userdata);
	ASSERT_EQ(__FUNCTION__, HB_MSG_OK, ret);

	return 0;
}

static int32_t hb_event_callback_register_api_test3(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//callback != NULL, userdata == NULL
	ret = hb_vdsp_event_callback_register(hb_vdsp_event_callback_api_test, NULL);
	ASSERT_EQ(__FUNCTION__, HB_MSG_OK, ret);

	return 0;
}

static int32_t hb_event_callback_register_api_test4(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//callback != NULL, userdata != NULL
	ret = hb_vdsp_event_callback_register(hb_vdsp_event_callback_api_test, msg_userdata);
	ASSERT_EQ(__FUNCTION__, HB_MSG_OK, ret);

	return 0;
}

static int32_t hb_event_callback_register_api_test5(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//no msg mode
	ret = hb_vdsp_event_callback_register(hb_vdsp_event_callback_api_test, msg_userdata);
	ASSERT_EQ(__FUNCTION__, HB_MSG_ERR_MODE_OFF, ret);

	return 0;
}

static int32_t hb_msg_callback_register_api_test1(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//callback == NULL, userdata == NULL
	ret = hb_vdsp_msg_callback_register(NULL, NULL);
	ASSERT_EQ(__FUNCTION__, HB_MSG_OK, ret);

	return 0;
}

static int32_t hb_msg_callback_register_api_test2(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//callback == NULL, userdata != NULL
	ret = hb_vdsp_msg_callback_register(NULL, msg_userdata);
	ASSERT_EQ(__FUNCTION__, HB_MSG_OK, ret);

	return 0;
}

static int32_t hb_msg_callback_register_api_test3(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//callback != NULL, userdata == NULL
	ret = hb_vdsp_msg_callback_register(hb_vdsp_msg_callback_crc_test, NULL);
	ASSERT_EQ(__FUNCTION__, HB_MSG_OK, ret);

	return 0;
}

static int32_t hb_msg_callback_register_api_test4(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//callback != NULL, userdata != NULL
	ret = hb_vdsp_msg_callback_register(hb_vdsp_msg_callback_crc_test, msg_userdata);
	ASSERT_EQ(__FUNCTION__, HB_MSG_OK, ret);

	return 0;
}

static int32_t hb_msg_callback_register_api_test5(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//no msg mode
	ret = hb_vdsp_msg_callback_register(hb_vdsp_msg_callback_crc_test, msg_userdata);
	ASSERT_EQ(__FUNCTION__, HB_MSG_ERR_MODE_OFF, ret);

	return 0;
}

static int32_t hb_msg_reply_api_test1(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//invalid vch_id
	ret = hb_vdsp_msg_reply(1, NULL, 0);
	ASSERT_EQ(__FUNCTION__, HB_MSG_ERR_INVALID_PARAMS, ret);

	//msg_data = NULL
	ret = hb_vdsp_msg_reply(0, NULL, 0);
	ASSERT_EQ(__FUNCTION__, HB_MSG_ERR_INVALID_PARAMS, ret);

	//msg_size = 0
	ret = hb_vdsp_msg_reply(0, msg_ret_data, 0);
	ASSERT_EQ(__FUNCTION__, HB_MSG_ERR_INVALID_PARAMS, ret);

	return 0;
}

static int32_t hb_msg_reply_api_test3(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//msg size > 4096
	ret = hb_vdsp_msg_reply(0, msg_ret_data, 4097);
	ASSERT_EQ(__FUNCTION__, HB_MSG_ERR_MODE_OFF, ret);

	return 0;
}

static int32_t hb_msg_reply_api_test2(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//no msg mode
	ret = hb_vdsp_msg_reply(0, msg_ret_data, 0);
	ASSERT_EQ(__FUNCTION__, HB_MSG_ERR_MODE_OFF, ret);

	return 0;
}

int32_t hb_msg_vdsp_api_test_func(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	switch(param[0]) {
		case VDSP_EVENT_CB_REG_API_1:
			ret = hb_event_callback_register_api_test1(handle_test, param);
			break;
		case VDSP_EVENT_CB_REG_API_2:
			ret = hb_event_callback_register_api_test2(handle_test, param);
			break;
		case VDSP_EVENT_CB_REG_API_3:
			ret = hb_event_callback_register_api_test3(handle_test, param);
			break;
		case VDSP_EVENT_CB_REG_API_4:
			ret = hb_event_callback_register_api_test4(handle_test, param);
			break;
		case VDSP_EVENT_CB_REG_API_5:
			ret = hb_event_callback_register_api_test5(handle_test, param);
			break;
		case VDSP_MSG_CB_REG_API_1:
			ret = hb_msg_callback_register_api_test1(handle_test, param);
			break;
		case VDSP_MSG_CB_REG_API_2:
			ret = hb_msg_callback_register_api_test2(handle_test, param);
			break;
		case VDSP_MSG_CB_REG_API_3:
			ret = hb_msg_callback_register_api_test3(handle_test, param);
			break;
		case VDSP_MSG_CB_REG_API_4:
			ret = hb_msg_callback_register_api_test4(handle_test, param);
			break;
		case VDSP_MSG_CB_REG_API_5:
			ret = hb_msg_callback_register_api_test5(handle_test, param);
			break;
		case VDSP_MSG_REPLY_API_1:
			ret = hb_msg_reply_api_test1(handle_test, param);
			break;
		case VDSP_MSG_REPLY_API_2:
			ret = hb_msg_reply_api_test2(handle_test, param);
			break;
		case VDSP_MSG_REPLY_API_3:
			ret = hb_msg_reply_api_test3(handle_test, param);
			break;
		default:
			fprintf(stderr, "%s:%d invalid parameter: %d\n", __FUNCTION__, __LINE__, param[0]);
			break;
	}

	return ret;
}