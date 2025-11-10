/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file ipc_test.c
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#include <dm.h>
#include <errno.h>
#include <command.h>
#include <power-domain.h>
#include <dm/device_compat.h>
#include <dm/device-internal.h>
#include <dm/devres.h>
#include <linux/compat.h>
#include <mailbox.h>
#include <asm/io.h>
#include <dm/device.h>
#include <asm/global_data.h>

#include "hb-ipc-test.h"

#define DEF_MSG_STR "message from uboot ipc"
#define DEF_MSG_LEN sizeof(DEF_MSG_STR)
#define POLL_CNT (100000)

enum test_type_e
{
	API_TEST = 1,
	FUNCTION_TEST,
	PERFORMANCE_TEST,
	SCENARIO_TEST,
	RELIABILITY_TEST,
	TESTABILITY_TEST
};

enum ins_id_e {
	def_ins = 0
};

enum chan_id_e {
	def_chan = 0
};

enum msg_len_e {
	TH_MIN_LEN = 0, /**< message threshold length*/
	DEF_LEN = 32,
	TH_MAX_LEN = 0x400000
};

static uint8_t *tx_buf;

void ipc_test_handler(uint8_t *userdata, int32_t instance, int32_t chan_id,
			uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;
	test_dbg("ipc_test_handler entry\n");
	test_dbg("recv string: %s\n", buf);
	ret = hb_ipc_release_buf(instance, chan_id, buf);
	test_dbg("hb_ipc_release_buf ret: %d\n", ret);
}

/******************************************************************************/
/*----------------------------------api testing-------------------------------*/
/******************************************************************************/
/*api testing of only open*/
int32_t test_api_open_only(void)
{
	EXPECT_EQ(0, hb_ipc_open_instance(def_ins, &usercfg[def_ins]));

	TEST_CASE_PASS;
}

/*api testing of only ready*/
int32_t test_api_ready_only(void)
{
	EXPECT_EQ(0, hb_ipc_is_remote_ready(def_ins));

	TEST_CASE_PASS;
}

/*api testing of only acquire*/
int32_t test_api_acquire_only(void)
{
	EXPECT_EQ(0, hb_ipc_acquire_buf(def_ins, def_chan, DEF_MSG_LEN, &tx_buf));

	TEST_CASE_PASS;
}

/*api testing of only send*/
int32_t test_api_send_only(void)
{
	EXPECT_EQ(0, hb_ipc_send(def_ins, def_chan, tx_buf, DEF_MSG_LEN));

	TEST_CASE_PASS;
}

/*api testing of only poll*/
int32_t test_api_poll_only(void)
{
	EXPECT_LT(0, hb_ipc_poll_instance(def_ins));

	TEST_CASE_PASS;
}

/*api testing of only close*/
int32_t test_api_close_only(void)
{
	EXPECT_EQ(0, hb_ipc_close_instance(def_ins));

	TEST_CASE_PASS;
}

/******************************************************************************/
/*----------------------------------function testing--------------------------*/
/******************************************************************************/
/*function testing uboot send*/
int32_t test_func_uboot_send(void)
{
	EXPECT_EQ(0, hb_ipc_open_instance(def_ins, &usercfg[def_ins]));
	EXPECT_EQ(0, hb_ipc_acquire_buf(def_ins, def_chan, DEF_MSG_LEN, &tx_buf));
	EXPECT_UNNULL(memcpy(tx_buf, DEF_MSG_STR, DEF_MSG_LEN));
	EXPECT_EQ(0, hb_ipc_send(def_ins, def_chan, tx_buf, DEF_MSG_LEN));
	EXPECT_EQ(0, hb_ipc_close_instance(def_ins));

	TEST_CASE_PASS;
}

/*function testing uboot poll*/
int32_t test_func_uboot_poll(void)
{
	uint64_t cnt = 100000000;
	int32_t ret = 0;

	EXPECT_EQ(0, hb_ipc_open_instance(def_ins, &usercfg[def_ins]));
	EXPECT_EQ(0, hb_ipc_acquire_buf(def_ins, def_chan, DEF_MSG_LEN, &tx_buf));
	EXPECT_UNNULL(memcpy(tx_buf, DEF_MSG_STR, DEF_MSG_LEN));
	EXPECT_EQ(0, hb_ipc_send(def_ins, def_chan, tx_buf, DEF_MSG_LEN));
	while ((!ret) && (cnt--)) {
		ret = hb_ipc_poll_instance(def_ins);
	}
	EXPECT_LT(0, ret);
	EXPECT_EQ(0, hb_ipc_close_instance(def_ins));

	TEST_CASE_PASS;
}

/******************************************************************************/
/*----------------------------------performance testing-----------------------*/
/******************************************************************************/
/*performance testing of uboot to mcu*/
int32_t test_perf_uboot_to_mcu(void)
{
	TEST_CASE_PASS;
}

/******************************************************************************/
/*----------------------------------scenario testing--------------------------*/
/******************************************************************************/
/*scenario testing in mcu sram*/
int32_t test_scen_mcusram(void)
{
	TEST_CASE_PASS;
}

/*reliability testing of uboot to mcu about 24h*/
int32_t test_rely_24h_uboot_to_mcu(void)
{
	uint64_t cnt = 100000000;
	int32_t ret = 0;

	EXPECT_EQ(0, hb_ipc_open_instance(def_ins, &usercfg[def_ins]));
	while(1) {
		EXPECT_EQ(0, hb_ipc_acquire_buf(def_ins, def_chan, DEF_MSG_LEN, &tx_buf));
		EXPECT_UNNULL(memcpy(tx_buf, DEF_MSG_STR, DEF_MSG_LEN));
		EXPECT_EQ(0, hb_ipc_send(def_ins, def_chan, tx_buf, DEF_MSG_LEN));
		while ((!ret) && (cnt--)) {
			ret = hb_ipc_poll_instance(def_ins);
		}
		EXPECT_LT(0, ret);
	}

	EXPECT_EQ(0, hb_ipc_close_instance(def_ins));

	TEST_CASE_PASS;
}

/******************************************************************************/
/*----------------------------------testability testing-----------------------*/
/******************************************************************************/
/*testability testing of share memory information*/
int32_t test_testability_shm_info(void)
{
	TEST_CASE_PASS;
}

/*api testing*/
int32_t ipc_test_api(uint64_t cmd)
{
	int32_t ret = CMD_RET_FAILURE;
	uint64_t command = API_TEST * 100 + cmd;

	test_dbg("%s cmd: %lld\n", __func__, cmd);
	switch (cmd) {
	case 91: ret = test_api_open_only(); break;
	case 92: ret = test_api_ready_only(); break;
	case 93: ret = test_api_acquire_only(); break;
	case 94: ret = test_api_send_only(); break;
	case 95: ret = test_api_poll_only(); break;
	case 96: ret = test_api_close_only(); break;
	default: test_err("cmd %lld is invalid\n", command); break;
	}

	return ret;
}

/*function testing*/
int32_t ipc_test_function(uint64_t cmd)
{
	int32_t ret = CMD_RET_FAILURE;
	uint64_t command = FUNCTION_TEST * 100 + cmd;

	test_dbg("%s cmd: %lld\n", __func__, cmd);
	switch (cmd) {
	case 1: ret = test_func_uboot_send(); break;
	case 2: ret = test_func_uboot_poll(); break;
	default: test_err("cmd %lld is invalid\n", command); break;
	}

	return ret;
}

/*performance testing*/
int32_t ipc_test_performance(uint64_t cmd)
{
	int32_t ret = CMD_RET_FAILURE;
	uint64_t command = PERFORMANCE_TEST * 100 + cmd;

	test_dbg("%s cmd: %lld\n", __func__, cmd);
	switch (cmd) {
	case 1: ret = test_perf_uboot_to_mcu(); break;
	default: test_err("cmd %lld is invalid\n", command); break;
	}

	return ret;
}

/*scenario testing*/
int32_t ipc_test_scenario(uint64_t cmd)
{
	int32_t ret = CMD_RET_FAILURE;
	uint64_t command = SCENARIO_TEST * 100 + cmd;

	test_dbg("%s cmd: %lld\n", __func__, cmd);
	switch (cmd) {
	case 1: ret = test_scen_mcusram();break;
	default: test_err("cmd %lld is invalid\n", command); break;
	}

	return ret;
}

/*reliability testing*/
int32_t ipc_test_reliability(uint64_t cmd)
{
	int32_t ret = CMD_RET_FAILURE;
	uint64_t command = RELIABILITY_TEST * 100 + cmd;

	test_dbg("%s cmd: %lld\n", __func__, cmd);
	switch (cmd) {
	case 1: ret = test_rely_24h_uboot_to_mcu(); break;
	default: test_err("cmd %lld is invalid\n", command); break;
	}

	return ret;
}

/*testability testing*/
int32_t ipc_test_testability(uint64_t cmd)
{
	int32_t ret = CMD_RET_FAILURE;
	uint64_t command = TESTABILITY_TEST * 100 + cmd;

	test_dbg("%s cmd: %lld\n", __func__, cmd);
	switch (cmd) {
	case 1: ret = test_testability_shm_info(); break;
	default: test_err("cmd %lld is invalid\n", command); break;
	}

	return ret;
}

static int32_t do_cmd_ipc_test(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	uint64_t cmd;
	int32_t ret = CMD_RET_SUCCESS;

	test_dbg("ipc test entry\n");
	if (argc < 2)
		return CMD_RET_USAGE;

	cmd = simple_strtoul(argv[1], NULL, 0);
	switch (cmd / 100) {
	case API_TEST: ret = ipc_test_api(cmd % 100); break;
	case FUNCTION_TEST: ret = ipc_test_function(cmd % 100); break;
	case PERFORMANCE_TEST: ret = ipc_test_performance(cmd % 100); break;
	case SCENARIO_TEST: ret = ipc_test_scenario(cmd % 100); break;
	case RELIABILITY_TEST: ret = ipc_test_reliability(cmd % 100); break;
	case TESTABILITY_TEST: ret = ipc_test_testability(cmd % 100); break;
	default: ret = CMD_RET_USAGE; break;
	}

	return ret;
}

U_BOOT_CMD(
	ipc_test, 3, 0, do_cmd_ipc_test,
	"ipc_test utility commands",
	"ipc_test <command>\n"
	"<command>:\n"
	" \t 1xx (api test)\n"
	" \t 2xx (function test)\n"
	" \t 3xx (performance test)\n"
	" \t 4xx (scenario test)\n"
	" \t 5xx (reliability test)\n"
	" \t 6xx (testability test)\n"
	);
