/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file hbn_camera_api.c
 *
 * @NO{S10E02}
 * @ASIL{B}
 */

#define pr_fmt(fmt)		"[hbn_camera_api]:" fmt

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <getopt.h>
#include <time.h>
#include <signal.h>
#include <string.h>
#include <pthread.h>
#include <sys/prctl.h>

#include "hb_camera_interface.h"
#include "hb_deserial_interface.h"
#include "hb_txser_interface.h"
#ifndef CAMERA_NOVPF
#include "hbn_vpf_interface.h"
#endif

/**
 * print macros.
 */
#define pr_raw(fmt, ...)	fprintf(stdout, fmt, ##__VA_ARGS__)
#define pr_info(fmt, ...)	fprintf(stdout, pr_fmt(fmt), ##__VA_ARGS__)
#define pr_err(fmt, ...)	fprintf(stderr, pr_fmt(fmt), ##__VA_ARGS__)

#define DBG_RUN 		(0x1 << 0)
#define DBG_PARSE		(0x1 << 1)
#define DBG_TIME		(0x1 << 2)
#define DBG_TEST		(0x1 << 3)
#define pr_debug(flag, fmt, ...)	do { \
		if ((cam_run_log & flag) == DBG_RUN) \
			pr_info("> " fmt, ##__VA_ARGS__); \
		else if ((cam_run_log & flag) == DBG_PARSE) \
			pr_info("= " fmt, ##__VA_ARGS__); \
		else if ((cam_run_log & flag) == DBG_TIME) \
			pr_info("-- " fmt, ##__VA_ARGS__); \
		else if ((cam_run_log & flag) == DBG_TEST) \
			pr_info("|- " fmt, ##__VA_ARGS__); \
	} while(0)
#define run_err(fmt, ...) \
			pr_err(">*** " fmt, ##__VA_ARGS__)
#define test_err(fmt, ...) \
			pr_err("|* %s " fmt, __func__, ##__VA_ARGS__)

/**
 * @def TARGET
 * this target bin name string
 */
#ifndef TARGET
#define TARGET		"hbn_camera_api"
#endif

/**
 * @def VERSION
 * this target bin version string
 */
#ifndef VERSION
#define VERSION		"0.0.1"
#endif

/**
 * global variables
 */
// TODO: add more.
camera_handle_t cam_hdl[512];
deserial_handle_t des_hdl[512];
txser_handle_t txs_hdl[512];
uint64_t vflow_hdl[64];
int32_t cam_run_log = 0;
struct embed_data_info_s embed_info_tocheck;
int32_t embed_tocheck;

typedef int32_t (*cam_api_test_func)(const char *args);
typedef struct cam_api_s {
	const char *name;
	cam_api_test_func test;
	int32_t stage;
} cam_api_t;
typedef struct cam_api_run_s {
	char *this;
	const cam_api_t *api;
	const char *args;
	int32_t loop;
	int32_t expect;
	int32_t result;
	int32_t error;
} cam_api_run_t;
#define CAM_API_ADD(s, n)	{ #n, test_##n, s }

const char *cam_case_list[128];
int32_t cam_case_type[128];
int32_t cam_case_count = 0;
cam_api_run_t cam_run_list[1024];
int32_t cam_run_count = 0;
int32_t cam_run_current = 0;
int32_t cam_run_loop_start = 0;
int32_t cam_run_loop_count = 0;

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief pring the version info of this program
 */
static void print_version(void)
{
	pr_raw("%s version %s\n", TARGET, VERSION);
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief pring the usage info of this program
 */
static void print_usage(void)
{
	pr_raw("Usage: %s [-c/-v/-p/-M/-t/-d/-s/-l/-r/-V/-h]\n", TARGET);
	// TODO: add more.
	pr_raw("  -f --case_file     api case file to test\n");
	pr_raw("  -a --api           test for hbn api\n");
	pr_raw("  -l --log           enable log debug show: b0-run,b1-parse,b2-time,b3-test\n");
	pr_raw("  -r --run_time      time second to run, 0 forever\n");
	pr_raw("  -V --version       get the version info\n");
	pr_raw("  -h --help          show this help tips\n");
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief parse the input opts from command
 *
 * @param[in] argc: the arg count to parse
 * @param[in] argv: the arg list to parse
 */
static void parse_opts(int32_t argc, char *argv[])
{
	int32_t cmd_ret;
	const char short_options[] =
		// TODO: add more.
		"f:a:l:"
		"r:Vh";
	const struct option long_options[] = {
		// TODO: add more.
		{"case_file", 1, 0, 'c'},
		{"api", 1, 0, 'a'},
		{"run_time", 1, 0, 'r'},
		{"version", 1, 0, 'V'},
		{"help", 1, 0, 'h'},
		{NULL, 0, 0, 0},
	};

	while (1) {
		cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
		if (cmd_ret == -1)
			break;

		switch (cmd_ret) {
		// TODO: add more.
		case 'f':
			if (cam_case_count < sizeof(cam_case_list)/sizeof(cam_case_list[0])) {
				cam_case_list[cam_case_count] = optarg;
				cam_case_type[cam_case_count] = 0;
				pr_info("case[%d:f] = %s\n", cam_case_count, cam_case_list[cam_case_count]);
				cam_case_count++;
			}
			break;
		case 'a':
			if (cam_case_count < sizeof(cam_case_list)/sizeof(cam_case_list[0])) {
				cam_case_list[cam_case_count] = optarg;
				cam_case_type[cam_case_count] = 1;
				pr_info("case[%d:a] = %s\n", cam_case_count, cam_case_list[cam_case_count]);
				cam_case_count++;
			}
			break;
		case 'l':
			cam_run_log = strtol(optarg, NULL, 0);
			pr_info("cam_run_log = 0x%x\n", cam_run_log);
			break;
		case 'V':
			print_version();
			exit(0);
			break;
		case 'h':
			print_usage();
			exit(0);
			break;
		default:
			print_usage();
			break;
		}
	}
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief time cost cal as us
 *
 * @return time cost ms
 */
static int32_t time_cost_us(struct timeval *start, struct timeval *end)
{
	int32_t time_us = -1;
	time_us = ((end->tv_sec * 1000000 + end->tv_usec) -
		(start->tv_sec * 1000000 + start->tv_usec));
	return time_us;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief get arg string from args
 *
 * @param[in] args: args string
 * @param[in] index: args index
 * @param[out] str: arg string to store
 * @param[out] size: arg string buffer size
 * @param[out] next: next args string
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_args_get_string(const char *args, int32_t index, char *str, int32_t size, char **next)
{
	int32_t n = 0, i = 0;
	const char *delim = "=(),:;";
	const char *c = args;

	if (c == NULL)
		return -1;

	while ((*c) && (n <= index)) {
		if (strchr(delim, *c)) {
			n++;
		} else if ((n == index) && (i < (size - 1))) {
			str[i] = *c;
			i++;
		}
		c++;
	}
	if (n < index)
		return -1;
	str[i] = '\0';
	if (next)
		*next = (char *)c;
	return i;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief get arg num from args
 *
 * @param[in] args: args string
 * @param[in] args: args index
 * @param[out] next: next args string
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_args_get_num(const char *args, int32_t index, char **next)
{
	char str[32] = { 0 };
	int32_t ret, num = 0;

	ret = test_args_get_string(args, index, str, sizeof(str), next);
	if (ret > 0)
		num = strtol(str, NULL, 0);

	return num;
}

static const cam_api_t* test_api_get(const char *name);
/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief parse api string to api run struct
 *
 * @param[in] str: the api string to parse
 * @param[out] run: the api to run test
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_case_parse_string(char *str, cam_api_run_t *run)
{
	char result[32] = { 0 };
	char name[100] = { 0 };
	int32_t i, ret;
	const cam_api_t *api = NULL;
	char *this, *s, *next;
	int32_t expect = 0, loop = 0, res = 0;

	if ((str == NULL) || (run == NULL))
		return -1;

	this = strdup(str);
	if (this == NULL) {
		pr_err("parse '%s' dup error\n", str);
		return -1;
	}
	s = (this[0] == '-') ? &this[1] : &this[0];
	if ((*s <= '9') && (*s >= '0')) {
		ret = test_args_get_string(this, 0, result, sizeof(result), &next);
		if (ret < 0) {
			pr_err("parse '%s' result error\n", this);
			free(this);
			return ret;
		}
	} else {
		next = this;
	}
	ret = test_args_get_string(next, 0, name, sizeof(name), &next);
	if (ret < 0) {
		pr_err("parse '%s' name error\n", this);
		free(this);
		return ret;
	}
	api = test_api_get(name);
	if (api == NULL) {
		pr_err("parse '%s' name %s not support\n", this, name);
		free(this);
		return -1;
	}
	memset(run, 0, sizeof(cam_api_run_t));
	s = strchr(result, '*');
	if (s) {
		*s = '\0';
		loop = strtol(result, NULL, 0);
		s++;
	} else {
		s = result;
	}
	if (*s != '\0') {
		expect = 1;
		res = strtol(s, NULL, 0);
	}
	run->this = this;
	run->api = api;
	run->args = next;
	run->loop = loop;
	run->expect = expect;
	run->result = res;
	run->error = 0;
	pr_debug(DBG_PARSE, "%d: loop %d %s %d %s(%s)\n", cam_run_count,
		run->loop, run->expect ? "expect" : "ignore", run->result,
		run->api->name, (run->args) ? run->args : "NULL");

	return 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief free case of api list
 */
static void test_case_free(void)
{
	int32_t i;

	for (i = 0; i < cam_run_count; i++) {
		if (cam_run_list[i].this)
			free(cam_run_list[i].this);
	}
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief parse case to api list
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_case_parse(void)
{
	int32_t i, l, ret = 0;
	FILE *fp;
	char line[2048];
	char *s;

	for (i = 0; i < cam_case_count; i++) {
		if (cam_case_type[i] == 0) {
			/* case file */
			fp = fopen(cam_case_list[i], "r");
			if (fp == NULL) {
				pr_err("case file '%s' open failed\n", cam_case_list[i]);
				test_case_free();
				return -1;
			}
			while(!feof(fp))
			{
				memset(line, 0, sizeof(line));
				if (fgets(line, sizeof(line), fp)) {
					/* clear line */
					s = line;
					while (*s == ' ' || *s == '\t')
						s++;
					if (s[0] == '\r' || s[0] == '\n'|| s[0] == '#')
						continue;
					l = strlen(line) - 1;
					while ((l >= 0) && (line[l] == '\r' || line[l] == '\n')) {
						line[l] = '\0';
						l--;
					}
					ret = test_case_parse_string(s, &cam_run_list[cam_run_count]);
					if (ret < 0) {
						test_case_free();
						fclose(fp);
						return ret;
					}
					cam_run_count++;
					if (cam_run_count >= sizeof(cam_run_list)/sizeof(cam_run_list[0]))
						break;
				}
			}
			fclose(fp);
		} else  {
			/* case string */
			ret = test_case_parse_string((char *)cam_case_list[i], &cam_run_list[cam_run_count]);
			if (ret < 0) {
				test_case_free();
				return ret;
			}
			cam_run_count++;
			if (cam_run_count >= sizeof(cam_run_list)/sizeof(cam_run_list[0]))
				break;
		}
	}

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief run case of api list
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_case_result(void)
{
	int32_t i, ret = 0;
	cam_api_run_t *run;

	for (i = 0; i < cam_run_count; i++) {
		run = &cam_run_list[i];
		ret -= run->error;
	}

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief run case of api list
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_case_run(void)
{
	int32_t j, ret = 0;
	cam_api_run_t *run;
	struct timeval run_start, start, end;
	int32_t cost;

	gettimeofday(&run_start, NULL);
	for (cam_run_current = 0; cam_run_current < cam_run_count; cam_run_current++) {
		run = &cam_run_list[cam_run_current];
		if ((run->api == NULL) || (run->api->test == NULL)) {
			pr_err("%s no test support\n", run->api->name);
			return -1;
		}
		j = 0;
		if (run->loop > 1) {
			if (run->api->stage < 3)
				pr_debug(DBG_RUN, "%s %d x %d ...\n",
					run->api->name, run->result, run->loop);
			else if (run->api->stage == 3)
				pr_debug(DBG_RUN, "%s %s x %d\n",
					run->api->name, run->args, run->loop);
		} else {
			if (run->api->stage < 3)
				pr_debug(DBG_RUN, "%s %d ...\n",
					run->api->name, run->result);
			else if (run->api->stage == 3)
				pr_debug(DBG_RUN, "%s %s\n", run->api->name, run->args);
		}
		do {
			gettimeofday(&start, NULL);
			ret = run->api->test(run->args);
			if ((run->expect) && (run->result != ret))
					run->error++;
			gettimeofday(&end, NULL);
			cost = time_cost_us(&start, &end);
			if (run->api->stage < 3)
				pr_debug(DBG_TIME, "%s = %d | %d.%03dms [%s]\n",
					run->api->name, ret,
					cost / 1000, cost % 1000,
					((run->expect) && (run->result != ret)) ? "FAILED" : "PASS");
			j++;
		} while (j < run->loop);
		if (run->api->stage < 3) {
			if (run->error == 0)
				pr_debug(DBG_RUN, "%s %d [PASS]\n", run->api->name, ret);
			else
				run_err("%s %d : %s [FAILED]\n", run->api->name, ret, run->this);
		}
	}

	ret = test_case_result();

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_create
 *
 * @param[in] args: port,sensor_name,sensor_addr,eeprom_addr,serial_addr,
 *			sensor_mode,fps,width,height,extra_mode,config_index,
 *			calib_lname,end_flag,
 *			mipi_en,rx_en,lane,phy,datatype,mipiclk,vc,end_flag,
 *			mipi_tx,lane,mipiclk,vpg,endflag,
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_create(const char *args)
{
	camera_config_t cam_cfg = { 0 };
	mipi_config_t mipi_cfg = { 0 };
	mipi_bypass_t bypass_cfg = { 0 };
	char *arg = (char *)args;
	int32_t ret, i, port, end_flag;
	int32_t mipi_en, rx_en, lane, phy, datatype, mipiclk, vc;
	int32_t mipi_tx, tx_lane, tx_mipiclk, vpg;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_camera_create(NULL, &cam_hdl[0]);
		return ret;
	}
	/* config test */
	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}
	ret = test_args_get_string(arg, 0, cam_cfg.name, sizeof(cam_cfg.name), &arg);
	if (ret <= 0) {
		test_err("get sensor_name error\n");
		return -1;
	}
	cam_cfg.addr = test_args_get_num(arg, 0, &arg);
	cam_cfg.eeprom_addr = test_args_get_num(arg, 0, &arg);
	cam_cfg.serial_addr = test_args_get_num(arg, 0, &arg);
	cam_cfg.sensor_mode = test_args_get_num(arg, 0, &arg);
	cam_cfg.fps = test_args_get_num(arg, 0, &arg);
	cam_cfg.width = test_args_get_num(arg, 0, &arg);
	cam_cfg.height = test_args_get_num(arg, 0, &arg);
	cam_cfg.extra_mode = test_args_get_num(arg, 0, &arg);
	cam_cfg.config_index = test_args_get_num(arg, 0, &arg);
	test_args_get_string(arg, 0, cam_cfg.calib_lname, sizeof(cam_cfg.calib_lname), &arg);
	end_flag = test_args_get_num(arg, 0, &arg);
	cam_cfg.end_flag = (end_flag == 0) ? CAMERA_CONFIG_END_FLAG : end_flag;

	mipi_en = test_args_get_num(arg, 0, &arg);
	if (mipi_en != 0) {
		rx_en = test_args_get_num(arg, 0, &arg);
		lane = test_args_get_num(arg, 0, &arg);
		phy = test_args_get_num(arg, 0, &arg);
		datatype = test_args_get_num(arg, 0, &arg);
		mipiclk = test_args_get_num(arg, 0, &arg);
		vc = test_args_get_num(arg, 0, &arg);
		end_flag = test_args_get_num(arg, 0, &arg);

		mipi_cfg.rx_enable = rx_en;
		mipi_cfg.rx_attr.phy = phy;
		mipi_cfg.rx_attr.datatype = datatype;
		mipi_cfg.rx_attr.mipiclk = mipiclk;
		mipi_cfg.rx_attr.width = cam_cfg.width;
		mipi_cfg.rx_attr.height = cam_cfg.height;
		mipi_cfg.rx_attr.channel_num = vc;
		for (i = 0; i < vc; i++)
			mipi_cfg.rx_attr.channel_sel[i] = i;
		mipi_cfg.end_flag = (end_flag == 0) ? MIPI_CONFIG_END_FLAG : end_flag;

		mipi_tx = test_args_get_num(arg, 0, &arg);
		tx_lane = test_args_get_num(arg, 0, &arg);
		tx_mipiclk = test_args_get_num(arg, 0, &arg);
		vpg = test_args_get_num(arg, 0, &arg);
		end_flag = test_args_get_num(arg, 0, &arg);

		if (mipi_tx != 0) {
			bypass_cfg.tx_index = mipi_tx - 1;
			bypass_cfg.tx_attr.lane = tx_lane;
			bypass_cfg.tx_attr.datatype = datatype;
			bypass_cfg.tx_attr.mipiclk = tx_mipiclk;
			bypass_cfg.tx_attr.width = mipi_cfg.rx_attr.width;
			bypass_cfg.tx_attr.height = mipi_cfg.rx_attr.height;
			bypass_cfg.tx_attr.vpg = vpg;
			bypass_cfg.tx_attr.channel_num = vc;
			for (i = 0; i < vc; i++)
				bypass_cfg.tx_attr.channel_sel[i] = i;
			bypass_cfg.end_flag = (end_flag == 0) ? MIPI_CONFIG_END_FLAG : end_flag;

			mipi_cfg.bypass = &bypass_cfg;
		}

		cam_cfg.mipi_cfg = &mipi_cfg;
	}

	ret = hbn_camera_create(&cam_cfg, &cam_hdl[port]);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_destroy
 *
 * @param[in] args: port
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_destroy(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, port;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}

	ret = hbn_camera_destroy(cam_hdl[port]);
	cam_hdl[port] = 0UL;

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_attach_to_vin
 *
 * @param[in] args: port,flow
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_attach_to_vin(const char *args)
{
	camera_config_t cam_cfg = { 0 };
	char *arg = (char *)args;
	int32_t ret, port, flow;
	uint64_t vflow_fd, vin_fd;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_camera_attach_to_vin(0UL, 0UL);
		return ret;
	}
	/* valid test */
	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}
	flow = test_args_get_num(arg, 0, &arg);
#ifndef CAMERA_NOVPF
	if (flow < 0) {
		test_err("get flow error\n");
		return -1;
	} else if (flow > sizeof(vflow_hdl)/sizeof(vflow_hdl[0])) {
		test_err("get flow %d over error\n", flow);
		return -1;
	}
	vflow_fd = vflow_hdl[flow];
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_VIN, 0);
#else
	vin_fd = (uint64_t)flow;
#endif

	ret = hbn_camera_attach_to_vin(cam_hdl[port], vin_fd);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_detach_from_vin
 *
 * @param[in] args: port
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_detach_from_vin(const char *args)
{
	camera_config_t cam_cfg = { 0 };
	char *arg = (char *)args;
	int32_t ret, port;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_camera_detach_from_vin(0UL);
		return ret;
	}
	/* valid test */
	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}

	ret = hbn_camera_detach_from_vin(cam_hdl[port]);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_attach_to_deserial
 *
 * @param[in] args: port,index,link
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_attach_to_deserial(const char *args)
{
	camera_config_t cam_cfg = { 0 };
	char *arg = (char *)args;
	int32_t ret, port, index, link;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_camera_attach_to_deserial(0UL, 0UL, 0);
		return ret;
	}
	/* valid test */
	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}
	index = test_args_get_num(arg, 0, &arg);
	if (index < 0) {
		test_err("get index error\n");
		return -1;
	} else if (index > sizeof(des_hdl)/sizeof(des_hdl[0])) {
		test_err("get index %d over error\n", index);
		return -1;
	}
	link = test_args_get_num(arg, 0, &arg);

	ret = hbn_camera_attach_to_deserial(cam_hdl[port], des_hdl[index], link);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_detach_from_deserial
 *
 * @param[in] args: port
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_detach_from_deserial(const char *args)
{
	camera_config_t cam_cfg = { 0 };
	char *arg = (char *)args;
	int32_t ret, port;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_camera_detach_from_deserial(0UL);
		return ret;
	}
	/* valid test */
	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}

	ret = hbn_camera_detach_from_deserial(cam_hdl[port]);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_start
 *
 * @param[in] args: port
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_start(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, port;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}

	ret = hbn_camera_start(cam_hdl[port]);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_stop
 *
 * @param[in] args: port
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_stop(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, port;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}

	ret = hbn_camera_stop(cam_hdl[port]);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_reset
 *
 * @param[in] args: port
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_reset(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, port;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}

	ret = hbn_camera_reset(cam_hdl[port]);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_change_fps
 *
 * @param[in] args: port,fps
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_change_fps(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, port, fps;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}
	fps = test_args_get_num(arg, 0, &arg);

	ret = hbn_camera_change_fps(cam_hdl[port], fps);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_read_register
 *
 * @param[in] args: port,type,addr
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_read_register(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, port, type, addr;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}
	type = test_args_get_num(arg, 0, &arg);
	addr = test_args_get_num(arg, 0, &arg);

	ret = hbn_camera_read_register(cam_hdl[port], type, (uint32_t)addr);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_parse_emb
 *
 * @param[in] args: port,emb_size(-2 no check,-1 to check,0 default),emb_data,...
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_parse_emb(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, port, emb_size, emb_data, i;
	char *embed_raw;
	struct embed_data_info_s embed_info = { 0 };

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}
	emb_size = test_args_get_num(arg, 0, &arg);
	if (emb_size < -1) {
		/* no check */
		embed_tocheck = 0;
		return 0;
	} else if (emb_size == -1) {
		/* to check as info:
		 * port,dev_port,frame_count,line0,line1,line2,line3,
		 * height,width,exposure,temperature,check_state,
		 * num_exp,exposures0,exposures1,exposures2,exposures3,
		 * num_temp,temperatures0,temperatures1,
		 * frame_id,time_stamp,
		 */
		embed_tocheck = 1;
		embed_info_tocheck.port = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.dev_port = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.frame_count = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.line[0] = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.line[1] = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.line[2] = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.line[3] = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.height = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.width = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.exposure = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.temperature = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.check_state = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.num_exp = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.exposures[0] = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.exposures[1] = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.exposures[2] = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.exposures[3] = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.num_temp = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.temperatures[0] = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.temperatures[1] = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.frame_id = test_args_get_num(arg, 0, &arg);
		embed_info_tocheck.time_stamp = test_args_get_num(arg, 0, &arg);
		return 0;
	} else if (emb_size == 0) {
		/* default add from emb_data */
		emb_size = 32 * 1024;
		embed_raw = malloc(emb_size);
		emb_data = test_args_get_num(arg, 0, &arg);
		if (embed_raw == NULL) {
			test_err("malloc embed_raw %d error\n", emb_size);
			return -1;
		}
		for (i = 0; i < emb_size; i++) {
			embed_raw[i] = emb_data + i;
		}
	} else {
		/* from emb_data */
		embed_raw = malloc(emb_size);
		if (embed_raw == NULL) {
			test_err("malloc embed_raw %d error\n", emb_size);
			return -1;
		}
		for (i = 0; i < emb_size; i++) {
			embed_raw[i] = test_args_get_num(arg, 0, &arg);
		}
	}

	ret = hbn_camera_parse_emb(cam_hdl[port], embed_raw, &embed_info);
	if (ret < 0)
		return ret;
	if (embed_tocheck) {
		#define EMBED_CHECK_PR(n) do { \
			if ((embed_info_tocheck.n == 0) || (embed_info_tocheck.n == embed_info.n)) { \
				pr_debug(DBG_TEST, "%s: %s = %ld(0x%lx)\n", __func__, #n, (long)embed_info.n, (long)embed_info.n); \
			} else { \
				test_err("%s: %s = %ld(0x%lx) != %ld error\n", __func__, #n, (long)embed_info.n, (long)embed_info.n, (long)embed_info_tocheck.n); \
				ret = -1; \
			} \
		} while(0)

		EMBED_CHECK_PR(port);
		EMBED_CHECK_PR(dev_port);
		EMBED_CHECK_PR(frame_count);
		EMBED_CHECK_PR(line[0]);
		EMBED_CHECK_PR(line[1]);
		EMBED_CHECK_PR(line[2]);
		EMBED_CHECK_PR(line[3]);
		EMBED_CHECK_PR(height);
		EMBED_CHECK_PR(width);
		EMBED_CHECK_PR(exposure);
		EMBED_CHECK_PR(temperature);
		EMBED_CHECK_PR(check_state);
		EMBED_CHECK_PR(num_exp);
		EMBED_CHECK_PR(exposures[0]);
		EMBED_CHECK_PR(exposures[1]);
		EMBED_CHECK_PR(exposures[2]);
		EMBED_CHECK_PR(exposures[3]);
		EMBED_CHECK_PR(num_temp);
		EMBED_CHECK_PR(temperatures[0]);
		EMBED_CHECK_PR(temperatures[1]);
		EMBED_CHECK_PR(frame_id);
		EMBED_CHECK_PR(time_stamp);
	} else {
		#define EMBED_PR(n) do { \
			pr_debug(DBG_TEST, "%s: %s = %ld(0x%lx)\n", __func__, #n, (long)embed_info.n, (long)embed_info.n); \
		} while(0)

		EMBED_PR(port);
		EMBED_PR(dev_port);
		EMBED_PR(frame_count);
		EMBED_PR(line[0]);
		EMBED_PR(line[1]);
		EMBED_PR(line[2]);
		EMBED_PR(line[3]);
		EMBED_PR(height);
		EMBED_PR(width);
		EMBED_PR(exposure);
		EMBED_PR(temperature);
		EMBED_PR(check_state);
		EMBED_PR(num_exp);
		EMBED_PR(exposures[0]);
		EMBED_PR(exposures[1]);
		EMBED_PR(exposures[2]);
		EMBED_PR(exposures[3]);
		EMBED_PR(num_temp);
		EMBED_PR(temperatures[0]);
		EMBED_PR(temperatures[1]);
		EMBED_PR(frame_id);
		EMBED_PR(time_stamp);
	}

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_update_ae_info
 *
 * @param[in] args: port,line,again,dgain
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_update_ae_info(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, port;
	camera_ae_info_t ae_info = { 0 };

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}
	ae_info.line = test_args_get_num(arg, 0, &arg);
	ae_info.again = test_args_get_num(arg, 0, &arg);
	ae_info.dgain = test_args_get_num(arg, 0, &arg);

	ret = hbn_camera_update_ae_info(cam_hdl[port], &ae_info);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_get_sns_info
 *
 * @param[in] args: port,type
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_get_sns_info(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, port, type;
	cam_parameter_t sp = { 0 };

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}
	type = test_args_get_num(arg, 0, &arg);

	ret = hbn_camera_get_sns_info(cam_hdl[port], type, &sp);
	if (ret == 0) {
		#define SNSP_PR(fmt, n) do { \
			pr_debug(DBG_TEST, "%s: %s = " fmt "\n", __func__, #n, \
				sp.sns_param.n); \
		} while(0)
		#define SNSIP_PR(fmt, n) do { \
			pr_debug(DBG_TEST, "%s: %s = " fmt "\n", __func__, #n, \
				sp.sns_intrinsic_param.n); \
		} while(0)


		if ((type == CAMERA_SENSOR_PARAM) || (type == CAMERA_EEPROM_FULL_PARAM)) {
			SNSP_PR("%u", frame_length);
			SNSP_PR("%u", line_length);
			SNSP_PR("%u", width);
			SNSP_PR("%u", height);
			SNSP_PR("%.2f", fps);
			SNSP_PR("%u", pclk);
			SNSP_PR("%u", exp_num);
			SNSP_PR("%u", lines_per_second);
			SNSP_PR("%s", version);
			SNSP_PR("%s", vendor);
			SNSP_PR("%s", sensor_name);
			SNSP_PR("%s", fov);
			SNSP_PR("%s", bayer_pattern);
			SNSP_PR("%s", calb_name);
			SNSP_PR("%s", sensor_hw_version);
		}
		if ((type == CAMERA_EEPROM_INTRI_PARAM) || (type == CAMERA_EEPROM_FULL_PARAM)) {
			SNSIP_PR("%u", major_version);
			SNSIP_PR("%u", minor_version);
			SNSIP_PR("%u", vendor_id);
			SNSIP_PR("%u", module_id);
			SNSIP_PR("%u", module_serial);
			SNSIP_PR("%u", year);
			SNSIP_PR("%u", month);
			SNSIP_PR("%u", day);
			SNSIP_PR("%u", cam_type);
			SNSIP_PR("%u", module_falg);
			SNSIP_PR("%u", efl_flag);
			SNSIP_PR("%u", cod_flag);
			SNSIP_PR("%u", pp_flag);
			SNSIP_PR("%u", distortion_flag);
			SNSIP_PR("%u", image_height);
			SNSIP_PR("%u", image_width);
			SNSIP_PR("0x%x", crc32_1);
			SNSIP_PR("0x%x", crc_group1);
			SNSIP_PR("%u", distort_params);
			SNSIP_PR("%u", distort_model_type);
			SNSIP_PR("%s", serial_num);
			SNSIP_PR("%.6f", pp_x);
			SNSIP_PR("%.6f", pp_y);
			SNSIP_PR("%.6f", cam_skew);
			SNSIP_PR("%.6f", focal_u);
			SNSIP_PR("%.6f", focal_v);
			SNSIP_PR("%.6f", center_u);
			SNSIP_PR("%.6f", center_v);
			SNSIP_PR("%.6f", hfov);
			SNSIP_PR("%.6f", k1);
			SNSIP_PR("%.6f", k2);
			SNSIP_PR("%.6f", p1);
			SNSIP_PR("%.6f", p2);
			SNSIP_PR("%.6f", k3);
			SNSIP_PR("%.6f", k4);
			SNSIP_PR("%.6f", k5);
			SNSIP_PR("%.6f", k6);
			SNSIP_PR("%.6f", k7);
			SNSIP_PR("%.6f", k8);
			SNSIP_PR("%.6f", k9);
			SNSIP_PR("%.6f", k10);
			SNSIP_PR("%.6f", k11);
			SNSIP_PR("%.6f", k12);
			SNSIP_PR("%.6f", k13);
			SNSIP_PR("%.6f", k14);
			SNSIP_PR("%.6f", focal_u_2);
			SNSIP_PR("%.6f", focal_v_2);
			SNSIP_PR("%.6f", center_u_2);
			SNSIP_PR("%.6f", center_v_2);
			SNSIP_PR("%.6f", k1_2);
			SNSIP_PR("%.6f", k2_2);
			SNSIP_PR("%.6f", k3_2);
			SNSIP_PR("%.6f", k4_2);
		}
	}

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_get_status
 *
 * @param[in] args: port,check,inited,started,diag_enable,recov_enable,link_status,recoving
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_get_status(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, port, check;
	camera_staus_t status = { 0 };
	camera_staus_t status_tocheck = { 0 };

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}
	check = test_args_get_num(arg, 0, &arg);
	if (check) {
		status_tocheck.inited = test_args_get_num(arg, 0, &arg);
		status_tocheck.started = test_args_get_num(arg, 0, &arg);
		status_tocheck.diag_enable = test_args_get_num(arg, 0, &arg);
		status_tocheck.recov_enable = test_args_get_num(arg, 0, &arg);
		status_tocheck.link_status = test_args_get_num(arg, 0, &arg);
		status_tocheck.recoving = test_args_get_num(arg, 0, &arg);
	}

	ret = hbn_camera_get_status(cam_hdl[port], &status);
	if (ret < 0)
		return ret;
	if (check) {
		#define STATUS_CHECK_PR(n) do { \
			if (status_tocheck.n == status.n) { \
				pr_debug(DBG_TEST, "%s: %s = %u\n", __func__, #n, status.n); \
			} else { \
				test_err("%s: %s = %u != %u error\n", __func__, #n, status.n, status_tocheck.n); \
				ret = -1; \
			} \
		} while(0)

		STATUS_CHECK_PR(inited);
		STATUS_CHECK_PR(started);
		STATUS_CHECK_PR(diag_enable);
		STATUS_CHECK_PR(recov_enable);
		STATUS_CHECK_PR(link_status);
		STATUS_CHECK_PR(recoving);
	} else {
		#define STATUS_PR(n) do { \
			pr_debug(DBG_TEST, "%s: %s = %u\n", __func__, #n, status.n); \
		} while(0)

		STATUS_PR(inited);
		STATUS_PR(started);
		STATUS_PR(diag_enable);
		STATUS_PR(recov_enable);
		STATUS_PR(link_status);
		STATUS_PR(recoving);
	}

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_get_version
 *
 * @param[in] args: port,type,check,name,version
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_get_version(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, port, type, check;
	char name[CAMERA_MODULE_NAME_LEN] = { 0 };
	char version[CAMERA_VERSON_LEN_MAX] = { 0 };
	char name_tocheck[CAMERA_MODULE_NAME_LEN] = { 0 };
	char version_tocheck[CAMERA_VERSON_LEN_MAX] = { 0 };

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	port = test_args_get_num(arg, 0, &arg);
	if (port < 0) {
		test_err("get port error\n");
		return -1;
	} else if (port > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get port %d over error\n", port);
		return -1;
	}
	type = test_args_get_num(arg, 0, &arg);
	check = test_args_get_num(arg, 0, &arg);
	if (check) {
		test_args_get_string(arg, 0, name_tocheck, sizeof(name_tocheck), &arg);
		test_args_get_string(arg, 0, version_tocheck, sizeof(version_tocheck), &arg);
	}

	ret = hbn_camera_get_version(cam_hdl[port], type, name, version);
	if (ret < 0)
		return ret;
	if (check) {
		#define VERSION_CHECK_PR(n) do { \
			if (strcmp(n, n##_tocheck) == 0) { \
				pr_debug(DBG_TEST, "%s: %s = %s\n", __func__, #n, n); \
			} else { \
				test_err("%s: %s = %s != %s error\n", __func__, #n, n, n##_tocheck); \
				ret = -1; \
			} \
		} while(0)

		VERSION_CHECK_PR(name);
		VERSION_CHECK_PR(version);
	} else {
		#define VERSION_PR(n) do { \
			pr_debug(DBG_TEST, "%s: %s = %s\n", __func__, #n, n); \
		} while(0)

		VERSION_PR(name);
		VERSION_PR(version);
	}

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_get_handle
 *
 * @param[in] args: flow,port
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_get_handle(const char *args)
{
	camera_config_t cam_cfg = { 0 };
	char *arg = (char *)args;
	int32_t ret, flow, port;
	uint64_t vflow_fd, vin_fd;
	camera_handle_t cam_fd;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_camera_get_handle(0UL, -1);
		return ret;
	}
	/* valid test */
	flow = test_args_get_num(arg, 0, &arg);
#ifndef CAMERA_NOVPF
	if (flow < 0) {
		vin_fd = 0UL;
	} else if (flow > sizeof(vflow_hdl)/sizeof(vflow_hdl[0])) {
		test_err("get flow %d over error\n", flow);
		return -1;
	} else {
		vflow_fd = vflow_hdl[flow];
		vin_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_VIN, 0);
	}
#else
	vin_fd = (uint64_t)flow;
#endif
	port = test_args_get_num(arg, 0, &arg);

	cam_fd = hbn_camera_get_handle(vin_fd, port);
	if (cam_fd != 0UL) {
		if (vin_fd != 0UL) {
			pr_debug(DBG_TEST, "%s flow %d get handle 0x%lx\n",
				__func__, flow, cam_fd);
			cam_hdl[flow] = cam_fd;
		} else {
			pr_debug(DBG_TEST, "%s port %d get handle 0x%lx\n",
				__func__, port, cam_fd);
			cam_hdl[port] = cam_fd;
		}
		ret = 0;
	} else {
		test_err("get flow %d port %d get handle error\n",
			flow, port);
		ret = -1;
	}

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_camera_init_cfg
 *
 * @param[in] args: cam_config
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_camera_init_cfg(const char *args)
{
	char *arg = (char *)args;
	char cam_config[512];
	int32_t ret, i;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_camera_init_cfg(NULL);
		return ret;
	}
	/* valid test */
	ret = test_args_get_string(arg, 0, cam_config, sizeof(cam_config), &arg);
	if (ret < 0) {
		test_err("get cam_config error\n");
		return -1;
	}

	ret = hbn_camera_init_cfg(cam_config);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_deserial_create
 *
 * @param[in] args: index,deserial_name,deserial_addr,link_map,
 *			poc_name,poc_addr,poc_map,poc_end_flag,
 *			link_desp0,link_desp1,link_desp2,link_desp3,
 *			trig_pin0,end_flag
 *			mipi_en,rx_en,lane,phy,datatype,mipiclk,vc,end_flag,
 *			mipi_tx,lane,mipiclk,vpg,endflag,
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_deserial_create(const char *args)
{
	deserial_config_t des_cfg = { 0 };
	poc_config_t poc_cfg = { 0 };
	mipi_config_t mipi_cfg = { 0 };
	mipi_bypass_t bypass_cfg = { 0 };
	char *arg = (char *)args;
	int32_t ret, i, index, end_flag;
	int32_t mipi_en, rx_en, lane, phy, datatype, mipiclk, vc;
	int32_t mipi_tx, tx_lane, tx_mipiclk, vpg;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_deserial_create(NULL, &des_hdl[0]);
		return ret;
	}
	/* config test */
	index = test_args_get_num(arg, 0, &arg);
	if (index < 0) {
		test_err("get index error\n");
		return -1;
	} else if (index > sizeof(des_hdl)/sizeof(des_hdl[0])) {
		test_err("get index %d over error\n", index);
		return -1;
	}
	ret = test_args_get_string(arg, 0, des_cfg.name, sizeof(des_cfg.name), &arg);
	if (ret <= 0) {
		test_err("get sensor_name error\n");
		return -1;
	}
	des_cfg.addr = test_args_get_num(arg, 0, &arg);
	des_cfg.link_map = test_args_get_num(arg, 0, &arg);

	test_args_get_string(arg, 0, poc_cfg.name, sizeof(poc_cfg.name), &arg);
	poc_cfg.addr = test_args_get_num(arg, 0, &arg);
	poc_cfg.poc_map = test_args_get_num(arg, 0, &arg);
	end_flag = test_args_get_num(arg, 0, &arg);
	poc_cfg.end_flag = (end_flag == 0) ? POC_CONFIG_END_FLAG : end_flag;
	des_cfg.poc_cfg = &poc_cfg;

	test_args_get_string(arg, 0, des_cfg.link_desp[0], CAMERA_DES_PORTDESP_LEN, &arg);
	test_args_get_string(arg, 0, des_cfg.link_desp[1], CAMERA_DES_PORTDESP_LEN, &arg);
	test_args_get_string(arg, 0, des_cfg.link_desp[2], CAMERA_DES_PORTDESP_LEN, &arg);
	test_args_get_string(arg, 0, des_cfg.link_desp[3], CAMERA_DES_PORTDESP_LEN, &arg);
	des_cfg.gpio_mfp[0] = test_args_get_num(arg, 0, &arg);
	end_flag = test_args_get_num(arg, 0, &arg);
	des_cfg.end_flag = (end_flag == 0) ? DESERIAL_CONFIG_END_FLAG : end_flag;

	mipi_en = test_args_get_num(arg, 0, &arg);
	if (mipi_en != 0) {
		rx_en = test_args_get_num(arg, 0, &arg);
		lane = test_args_get_num(arg, 0, &arg);
		phy = test_args_get_num(arg, 0, &arg);
		datatype = test_args_get_num(arg, 0, &arg);
		mipiclk = test_args_get_num(arg, 0, &arg);
		vc = test_args_get_num(arg, 0, &arg);
		end_flag = test_args_get_num(arg, 0, &arg);

		mipi_cfg.rx_enable = rx_en;
		mipi_cfg.rx_attr.phy = phy;
		mipi_cfg.rx_attr.datatype = datatype;
		mipi_cfg.rx_attr.mipiclk = mipiclk;
		mipi_cfg.rx_attr.channel_num = vc;
		for (i = 0; i < vc; i++)
			mipi_cfg.rx_attr.channel_sel[i] = i;
		mipi_cfg.end_flag = (end_flag == 0) ? MIPI_CONFIG_END_FLAG : end_flag;

		mipi_tx = test_args_get_num(arg, 0, &arg);
		tx_lane = test_args_get_num(arg, 0, &arg);
		tx_mipiclk = test_args_get_num(arg, 0, &arg);
		vpg = test_args_get_num(arg, 0, &arg);
		end_flag = test_args_get_num(arg, 0, &arg);

		if (mipi_tx != 0) {
			bypass_cfg.tx_index = mipi_tx - 1;
			bypass_cfg.tx_attr.lane = tx_lane;
			bypass_cfg.tx_attr.datatype = datatype;
			bypass_cfg.tx_attr.mipiclk = tx_mipiclk;
			bypass_cfg.tx_attr.vpg = vpg;
			bypass_cfg.tx_attr.channel_num = vc;
			for (i = 0; i < vc; i++)
				bypass_cfg.tx_attr.channel_sel[i] = i;
			bypass_cfg.end_flag = (end_flag == 0) ? MIPI_CONFIG_END_FLAG : end_flag;

			mipi_cfg.bypass = &bypass_cfg;
		}

		des_cfg.mipi_cfg = &mipi_cfg;
	}

	ret = hbn_deserial_create(&des_cfg, &des_hdl[index]);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_deserial_destroy
 *
 * @param[in] args: index
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_deserial_destroy(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, index;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	index = test_args_get_num(arg, 0, &arg);
	if (index < 0) {
		test_err("get index error\n");
		return -1;
	} else if (index > sizeof(des_hdl)/sizeof(des_hdl[0])) {
		test_err("get index %d over error\n", index);
		return -1;
	}

	ret = hbn_deserial_destroy(des_hdl[index]);
	des_hdl[index] = 0UL;

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_deserial_attach_to_vin
 *
 * @param[in] args: index,link,flow
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_deserial_attach_to_vin(const char *args)
{
	deserial_config_t cam_cfg = { 0 };
	char *arg = (char *)args;
	int32_t ret, index, link, flow;
	uint64_t vflow_fd, vin_fd;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_deserial_attach_to_vin(0UL, 0, 0UL);
		return ret;
	}
	/* valid test */
	index = test_args_get_num(arg, 0, &arg);
	if (index < 0) {
		test_err("get index error\n");
		return -1;
	} else if (index > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get index %d over error\n", index);
		return -1;
	}
	link = test_args_get_num(arg, 0, &arg);
	flow = test_args_get_num(arg, 0, &arg);
#ifndef CAMERA_NOVPF
	if (flow < 0) {
		test_err("get flow error\n");
		return -1;
	} else if (flow > sizeof(vflow_hdl)/sizeof(vflow_hdl[0])) {
		test_err("get flow %d over error\n", flow);
		return -1;
	}
	vflow_fd = vflow_hdl[flow];
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_VIN, 0);
#else
	vin_fd = (uint64_t)flow;
#endif

	ret = hbn_deserial_attach_to_vin(des_hdl[index], link, vin_fd);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_deserial_detach_from_vin
 *
 * @param[in] args: index,link
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_deserial_detach_from_vin(const char *args)
{
	deserial_config_t cam_cfg = { 0 };
	char *arg = (char *)args;
	int32_t ret, index, link;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_deserial_detach_from_vin(0UL, 0);
		return ret;
	}
	/* valid test */
	index = test_args_get_num(arg, 0, &arg);
	if (index < 0) {
		test_err("get index error\n");
		return -1;
	} else if (index > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get index %d over error\n", index);
		return -1;
	}
	link = test_args_get_num(arg, 0, &arg);

	ret = hbn_deserial_detach_from_vin(des_hdl[index], link);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_txser_create
 *
 * @param[in] args: index,txser_name,txser_addr,link_map,
 *			end_flag
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_txser_create(const char *args)
{
	txser_config_t txs_cfg = { 0 };
	char *arg = (char *)args;
	int32_t ret, index, end_flag;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_txser_create(NULL, &txs_hdl[0]);
		return ret;
	}
	/* config test */
	index = test_args_get_num(arg, 0, &arg);
	if (index < 0) {
		test_err("get index error\n");
		return -1;
	} else if (index > sizeof(txs_hdl)/sizeof(txs_hdl[0])) {
		test_err("get index %d over error\n", index);
		return -1;
	}
	ret = test_args_get_string(arg, 0, txs_cfg.name, sizeof(txs_cfg.name), &arg);
	if (ret <= 0) {
		test_err("get sensor_name error\n");
		return -1;
	}
	txs_cfg.addr = test_args_get_num(arg, 0, &arg);
	txs_cfg.link_map = test_args_get_num(arg, 0, &arg);
	end_flag = test_args_get_num(arg, 0, &arg);
	txs_cfg.end_flag = (end_flag == 0) ? TXSER_CONFIG_END_FLAG : end_flag;

	ret = hbn_txser_create(&txs_cfg, &txs_hdl[index]);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_txser_destroy
 *
 * @param[in] args: index
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_txser_destroy(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, index;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	index = test_args_get_num(arg, 0, &arg);
	if (index < 0) {
		test_err("get index error\n");
		return -1;
	} else if (index > sizeof(txs_hdl)/sizeof(txs_hdl[0])) {
		test_err("get index %d over error\n", index);
		return -1;
	}

	ret = hbn_txser_destroy(txs_hdl[index]);
	txs_hdl[index] = 0UL;

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_txser_attach_to_vin
 *
 * @param[in] args: index,csi,flow
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_txser_attach_to_vin(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, index, csi, flow;
	uint64_t vflow_fd, vin_fd;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_txser_attach_to_vin(0UL, 0, 0UL);
		return ret;
	}
	/* valid test */
	index = test_args_get_num(arg, 0, &arg);
	if (index < 0) {
		test_err("get index error\n");
		return -1;
	} else if (index > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get index %d over error\n", index);
		return -1;
	}
	csi = test_args_get_num(arg, 0, &arg);
	flow = test_args_get_num(arg, 0, &arg);
#ifndef CAMERA_NOVPF
	if (flow < 0) {
		test_err("get flow error\n");
		return -1;
	} else if (flow > sizeof(vflow_hdl)/sizeof(vflow_hdl[0])) {
		test_err("get flow %d over error\n", flow);
		return -1;
	}
	vflow_fd = vflow_hdl[flow];
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_VIN, 0);
#else
	vin_fd = (uint64_t)flow;
#endif

	ret = hbn_txser_attach_to_vin(txs_hdl[index], csi, vin_fd);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_txser_detach_from_vin
 *
 * @param[in] args: index,csi
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_txser_detach_from_vin(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, index, csi;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_txser_detach_from_vin(0UL, 0);
		return ret;
	}
	/* valid test */
	index = test_args_get_num(arg, 0, &arg);
	if (index < 0) {
		test_err("get index error\n");
		return -1;
	} else if (index > sizeof(cam_hdl)/sizeof(cam_hdl[0])) {
		test_err("get index %d over error\n", index);
		return -1;
	}
	csi = test_args_get_num(arg, 0, &arg);

	ret = hbn_txser_detach_from_vin(txs_hdl[index], csi);

	return ret;
}

#ifndef CAMERA_NOVPF
/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_vflow_create_cfg
 *
 * @param[in] args: vpm_config
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_vflow_create_cfg(const char *args)
{
	char *arg = (char *)args;
	char vpm_config[512];
	int32_t ret;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_vflow_create_cfg(NULL, vflow_hdl);
		return ret;
	}
	/* valid test */
	ret = test_args_get_string(arg, 0, vpm_config, sizeof(vpm_config), &arg);
	if (ret < 0) {
		test_err("get vpm_config error\n");
		return -1;
	}

	ret = hbn_vflow_create_cfg(vpm_config, vflow_hdl);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_vflow_destroy
 *
 * @param[in] args: flow(null for all)
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_vflow_destroy(const char *args)
{
	char *arg = (char *)args;
	int32_t i, flow;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* all test */
	if (arg[0] == '\0') {
		for (i = 0; i < sizeof(vflow_hdl)/sizeof(vflow_hdl[0]); i++) {
			if (vflow_hdl[i] != 0UL) {
				hbn_vflow_destroy(vflow_hdl[i]);
				vflow_hdl[i] = 0UL;
			}
		}
		return 0;
	}
	/* valid test */
	flow = test_args_get_num(arg, 0, &arg);
	if (flow < 0) {
		test_err("get flow error\n");
		return -1;
	} else if (flow > sizeof(vflow_hdl)/sizeof(vflow_hdl[0])) {
		test_err("get flow %d over error\n", flow);
		return -1;
	}

	hbn_vflow_destroy(vflow_hdl[flow]);

	return 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_vflow_start
 *
 * @param[in] args: flow(null for all)
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_vflow_start(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, i, flow;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* all test */
	if (arg[0] == '\0') {
		ret = 0;
		for (i = 0; i < sizeof(vflow_hdl)/sizeof(vflow_hdl[0]); i++) {
			if (vflow_hdl[i] != 0UL) {
				ret |= hbn_vflow_start(vflow_hdl[i]);
			}
		}
		return ret;
	}
	/* valid test */
	flow = test_args_get_num(arg, 0, &arg);
	if (flow < 0) {
		test_err("get flow error\n");
		return -1;
	} else if (flow > sizeof(vflow_hdl)/sizeof(vflow_hdl[0])) {
		test_err("get flow %d over error\n", flow);
		return -1;
	}

	ret = hbn_vflow_start(vflow_hdl[flow]);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_vflow_stop
 *
 * @param[in] args: flow(null for all)
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_vflow_stop(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, i, flow;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* all test */
	if (arg[0] == '\0') {
		ret = 0;
		for (i = 0; i < sizeof(vflow_hdl)/sizeof(vflow_hdl[0]); i++) {
			if (vflow_hdl[i] != 0UL) {
				ret |= hbn_vflow_stop(vflow_hdl[i]);
			}
		}
		return ret;
	}
	/* valid test */
	flow = test_args_get_num(arg, 0, &arg);
	if (flow < 0) {
		test_err("get flow error\n");
		return -1;
	} else if (flow > sizeof(vflow_hdl)/sizeof(vflow_hdl[0])) {
		test_err("get flow %d over error\n", flow);
		return -1;
	}

	ret = hbn_vflow_stop(vflow_hdl[flow]);

	return ret;
}

typedef struct test_vflow_img_s {
	hbn_vnode_image_t img;
	hbn_vnode_handle_t vnode_fd;
	int32_t flow_id;
	int32_t ochn;
	int32_t valid;
} test_vflow_img_t;
static test_vflow_img_t img[64];
/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_vnode_getframe
 *
 * @param[in] args: img_id,flow,node_type,node_index,ochn,img_type
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_vnode_getframe(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, i, flow, img_id, node_type, node_index, ochn, flow_type;
	hbn_vnode_handle_t vnode_fd;
	test_vflow_img_t *pimg;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* null test */
	if (arg[0] == '\0') {
		ret = hbn_vnode_getframe(0UL, 0, 0, NULL);
		return ret;
	}
	/* valid test */
	img_id = test_args_get_num(arg, 0, &arg);
	if (img_id < 0) {
		test_err("get img_id error\n");
		return -1;
	} else if (img_id > sizeof(img)/sizeof(img[0])) {
		test_err("get img_id %d over error\n", img_id);
		return -1;
	}
	pimg = &img[img_id];
	flow = test_args_get_num(arg, 0, &arg);
	if (flow < 0) {
		test_err("get flow error\n");
		return -1;
	} else if (flow > sizeof(vflow_hdl)/sizeof(vflow_hdl[0])) {
		test_err("get flow %d over error\n", flow);
		return -1;
	}
	node_type = test_args_get_num(arg, 0, &arg);
	node_index = test_args_get_num(arg, 0, &arg);
	ochn = test_args_get_num(arg, 0, &arg);
	flow_type = test_args_get_num(arg, 0, &arg);

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_hdl[flow], node_type, node_index);
	if (pimg->valid) {
		pr_debug(DBG_TEST, "%s img %d flow %d auto release\n",
			__func__, img_id, pimg->flow_id);
		hbn_vnode_releaseframe(pimg->vnode_fd, pimg->ochn, &pimg->img);
		memset(pimg, 0, sizeof(*pimg));
	}
	ret = hbn_vnode_getframe(vnode_fd, ochn, flow_type, &pimg->img);
	if (ret == 0) {
		pr_debug(DBG_TEST, "%s img %d flow %d get done\n",
			__func__, img_id, flow);
		pimg->vnode_fd = vnode_fd;
		pimg->flow_id = flow;
		pimg->ochn = ochn;
		pimg->valid = 1;
	}

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: hbn_vnode_releaseframe
 *
 * @param[in] args: img_id(null for all)
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_hbn_vnode_releaseframe(const char *args)
{
	char *arg = (char *)args;
	int32_t ret, img_id;
	hbn_vnode_handle_t vnode_fd;
	test_vflow_img_t *pimg;
	int32_t i;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* all test */
	if (arg[0] == '\0') {
		for (i = 0; i < sizeof(img)/sizeof(img[0]); i++) {
			pimg = &img[i];
			if (pimg->valid) {
				pr_debug(DBG_TEST, "%s flow %d img %d release\n",
						__func__, pimg->flow_id, i);
				hbn_vnode_releaseframe(pimg->vnode_fd, pimg->ochn, &pimg->img);
				memset(pimg, 0, sizeof(*pimg));
			}
		}
		return 0;
	}
	/* valid test */
	img_id = test_args_get_num(arg, 0, &arg);
	if (img_id < 0) {
		test_err("get img_id error\n");
		return -1;
	} else if (img_id > sizeof(img)/sizeof(img[0])) {
		test_err("get img_id %d over error\n", img_id);
		return -1;
	}
	pimg = &img[img_id];
	if (pimg->valid == 0) {
		test_err("the img %d not get error\n", img_id);
		return -1;
	}

	ret = hbn_vnode_releaseframe(pimg->vnode_fd, pimg->ochn, &pimg->img);
	if (ret == 0) {
		pr_debug(DBG_TEST, "%s img %d flow %d release\n",
				__func__, img_id, pimg->flow_id);
		memset(pimg, 0, sizeof(*pimg));
	}

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: frame_img_show
 *
 * @param[in] args: img_id(null for all)
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_frame_img_show(const char *args)
{
	char *arg = (char *)args;
	int32_t img_id;
	hbn_vnode_handle_t vnode_fd;
	test_vflow_img_t *pimg;
	hbn_vnode_image_t *vimg;
	hbn_frame_info_t *info;
	int32_t i;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* all test */
	if (arg[0] == '\0') {
		img_id = -1;
	} else {
		/* valid test */
		img_id = test_args_get_num(arg, 0, &arg);
		if (img_id < 0) {
			test_err("get img_id error\n");
			return -1;
		} else if (img_id > sizeof(img)/sizeof(img[0])) {
			test_err("get img_id %d over error\n", img_id);
			return -1;
		}
	}
	for (i = 0; i < sizeof(img)/sizeof(img[0]); i++) {
		pimg = &img[i];
		if (pimg->valid == 0)
			continue;
		if ((img_id < 0) || ((img_id >= 0) && (img_id == i))) {
			vimg = &pimg->img;
			info = &vimg->info;

			pr_info("|- [%ld.%06ld] img%d flow%d f%d: buf%d ts %lu.%06lu\n",
				info->tv.tv_sec, info->tv.tv_usec, i, pimg->flow_id,
				info->frame_id, info->bufferindex,
				info->timestamps / 1000000000UL, (info->timestamps % 1000000000UL) / 1000UL);
		}
	}

	return 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief the vpf img dump to file
 *
 * @param[in] filename: the file namt to dump to
 * @param[in] img: the img struct to dump from
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_img_dump(char *filename, hbn_vnode_image_t *img)
{
	FILE *fd;
	hb_mem_graphic_buf_t *buf;
	uint64_t size = 0U;
	char *buffer;
	uint32_t i;

	if (!img || !filename)
		return -1;
	buf = &img->buffer;

	for (i = 0; i < buf->plane_cnt; i++) {
		size += buf->size[i];
	}
	if (size == 0U) {
		return 0;
	}

	buffer = (char *)malloc(size);
	if (buffer == NULL) {
		pr_err("dump %s malloc fialed", filename);
		return -1;
	}

	fd = fopen(filename, "w+");
	if (fd == NULL) {
		pr_err("dump %s open fialed", filename);
		free(buffer);
		return -1;
	}

	size = 0;
	for (i = 0; i < buf->plane_cnt; i++) {
		memcpy(&buffer[size], buf->virt_addr[i], buf->size[i]);
		size += buf->size[i];
	}

	fflush(stdout);
	fwrite(buffer, 1, size, fd);
	fflush(fd);

	fclose(fd);
	free(buffer);

	pr_info("|- dump %s size %ld\n", filename, size);
	return 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api: frame_img_dump
 *
 * @param[in] args: img_id(null for all),dump_name
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_frame_img_dump(const char *args)
{
	char *arg = (char *)args;
	int32_t img_id;
	hbn_vnode_handle_t vnode_fd;
	test_vflow_img_t *pimg;
	hbn_vnode_image_t *vimg;
	hbn_frame_info_t *info;
	hb_mem_graphic_buf_t *buf;
	char dump_name[512] = { 0 };
	int32_t i, named = 0;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	/* all test */
	if (arg[0] == '\0') {
		img_id = -1;
	} else {
		/* valid test */
		img_id = test_args_get_num(arg, 0, &arg);
		if (img_id < 0) {
			test_err("get img_id error\n");
			return -1;
		} else if (img_id > sizeof(img)/sizeof(img[0])) {
			test_err("get img_id %d over error\n", img_id);
			return -1;
		}
	}
	test_args_get_string(arg, 0, dump_name, sizeof(dump_name), &arg);
	if (dump_name[0] != '\0')
		named = 1;
	for (i = 0; i < sizeof(img)/sizeof(img[0]); i++) {
		pimg = &img[i];
		if (pimg->valid == 0)
			continue;
		if ((img_id < 0) || ((img_id >= 0) && (img_id == i))) {
			vimg = &pimg->img;
			info = &vimg->info;
			buf = &vimg->buffer;

			if (named == 0)
				snprintf(dump_name, sizeof(dump_name), "%d_p%d_o%d_%dx%d_f%u_t%lu.img",
					i, pimg->flow_id, pimg->ochn, buf->width, buf->height,
					info->frame_id, info->timestamps);

			vflow_img_dump(dump_name, vimg);
		}
	}

	return 0;
}
#endif

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test func: loop_start
 *
 * @param[in] args: loop count(<=0 forever)
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_loop_start(const char *args)
{
	int32_t loop_count;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	cam_run_loop_start = cam_run_current;
	loop_count = test_args_get_num(args, 0, NULL);
	cam_run_loop_count = (loop_count) ? loop_count : -1;

	return 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test func: loop_end
 *
 * @param[in] args: null
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_loop_end(const char *args)
{
	pr_debug(DBG_TEST, "%s %d %s\n", __func__, cam_run_loop_count, args);

	if (cam_run_loop_count > 0)
		cam_run_loop_count--;
	if (cam_run_loop_count == 0)
		return 0;

	cam_run_current = cam_run_loop_start;

	return 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test func: sleep
 *
 * @param[in] args: s
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_sleep(const char *args)
{
	int32_t s;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	s = test_args_get_num(args, 0, NULL);
	sleep(s);

	return 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test func: msleep
 *
 * @param[in] args: ms
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_msleep(const char *args)
{
	int32_t ms;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	ms = test_args_get_num(args, 0, NULL);
	usleep(ms * 1000);

	return 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test func: usleep
 *
 * @param[in] args: us
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_usleep(const char *args)
{
	int32_t us;

	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	us = test_args_get_num(args, 0, NULL);
	usleep(us);

	return 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test func: echo
 *
 * @param[in] args: string
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test_echo(const char *args)
{
	pr_debug(DBG_TEST, "%s %s\n", __func__, args);

	pr_info("%s\n", args);

	return 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test func: _echo
 *
 * @param[in] args: string
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t test__echo(const char *args)
{
	pr_info("%s\n", args);

	return 0;
}

static const cam_api_t cam_api_list[] = {
	CAM_API_ADD(0, hbn_camera_create),
	CAM_API_ADD(2, hbn_camera_destroy),
	CAM_API_ADD(0, hbn_camera_attach_to_vin),
	CAM_API_ADD(2, hbn_camera_detach_from_vin),
	CAM_API_ADD(0, hbn_camera_attach_to_deserial),
	CAM_API_ADD(2, hbn_camera_detach_from_deserial),
	CAM_API_ADD(1, hbn_camera_start),
	CAM_API_ADD(1, hbn_camera_stop),
	CAM_API_ADD(1, hbn_camera_reset),
	CAM_API_ADD(1, hbn_camera_change_fps),
	CAM_API_ADD(1, hbn_camera_read_register),
	CAM_API_ADD(1, hbn_camera_parse_emb),
	CAM_API_ADD(1, hbn_camera_update_ae_info),
	CAM_API_ADD(1, hbn_camera_get_sns_info),
	CAM_API_ADD(1, hbn_camera_get_status),
	CAM_API_ADD(1, hbn_camera_get_version),
	CAM_API_ADD(1, hbn_camera_get_handle),
	CAM_API_ADD(0, hbn_camera_init_cfg),
	CAM_API_ADD(0, hbn_deserial_create),
	CAM_API_ADD(2, hbn_deserial_destroy),
	CAM_API_ADD(0, hbn_deserial_attach_to_vin),
	CAM_API_ADD(2, hbn_deserial_detach_from_vin),
	CAM_API_ADD(0, hbn_txser_create),
	CAM_API_ADD(2, hbn_txser_destroy),
	CAM_API_ADD(0, hbn_txser_attach_to_vin),
	CAM_API_ADD(2, hbn_txser_detach_from_vin),
#ifndef CAMERA_NOVPF
	CAM_API_ADD(0, hbn_vflow_create_cfg),
	CAM_API_ADD(2, hbn_vflow_destroy),
	CAM_API_ADD(0, hbn_vflow_start),
	CAM_API_ADD(2, hbn_vflow_stop),
	CAM_API_ADD(1, hbn_vnode_getframe),
	CAM_API_ADD(1, hbn_vnode_releaseframe),
	CAM_API_ADD(1, frame_img_show),
	CAM_API_ADD(1, frame_img_dump),
#endif
	CAM_API_ADD(3, loop_start),
	CAM_API_ADD(3, loop_end),
	CAM_API_ADD(3, sleep),
	CAM_API_ADD(3, msleep),
	CAM_API_ADD(3, usleep),
	CAM_API_ADD(3, echo),
	CAM_API_ADD(4, _echo),
};

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief test api struct get by name
 *
 * @param[in] name: api name string
 *
 * @return !NULL-api struct, NULL-not found
 */
static const cam_api_t* test_api_get(const char *name)
{
	int32_t i;
	const cam_api_t *api = NULL;

	for (i = 0; i < sizeof(cam_api_list)/sizeof(cam_api_list[0]); i++) {
		if (strcmp(cam_api_list[i].name, name) == 0) {
			api = &cam_api_list[i];
			break;
		}
	}
	return api;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief the SIGINT handle function
 *
 * @param[in] dummy: dummy param
 */
static void intHandler(int32_t dummy)
{
	int32_t ret = 0;

	pr_raw("\n");
	pr_err("signal %d\n", dummy);
	// TODO: do something here.

	exit(ret);
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief the main function entry
 *
 * @param[in] argc: the arg count to parse
 * @param[in] argv: the arg list to parse
 *
 * @return 0:Success, <0:Failure
 */
int32_t main(int32_t argc, char *argv[])
{
	int32_t ret = 0;

	parse_opts(argc, argv);

	ret = test_case_parse();
	if (ret < 0)
		return ret;

	// TODO: add more.
	pr_info("%s start %d\n", TARGET, cam_run_count);

	signal(SIGINT, intHandler);

	ret = test_case_run();
	test_case_free();

	pr_info("%s end %d --> [%s]\n", TARGET, ret, (ret) ? "FAILED" : "PASS");
	return ret;
}
