
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <gtest/gtest.h>
#include <getopt.h>

#include "test_log_utils.h"
#include "check.h"
#include "display_vnode_test.h"


using namespace ::testing;

char version[10];
uint32_t loop = 1;
const char *vnode_cfg = NULL;
char *pattern = NULL;
uint32_t time_ms=1000;
uint32_t idu_idx;
uint32_t check_md5 = 0;
uint32_t check_crc = 0;
uint32_t need_dump = 0;
uint32_t loop_back = 0;
uint32_t pipe_mask = 0;
std::string extra_str;
disp_camera_param_t *camera_param;

static const char short_options[] ="vl:V:t:D:d:P:p:M:L:C:e:";

struct plane_arg {
	uint32_t plane_id;  /* the id of plane to use */
	uint32_t idu_id;  /* the id of CRTC to bind to */
	bool has_position;
	uint32_t x, y;
	uint32_t w, h;
	double scale;
	uint32_t format;
};

static const struct option long_options[] = {
			{ "version", 0, 0, 'v' },
			{ "loop", 1, 0, 'l' },
			{ "vnode_cfg", 1, 0, 'V' },
			{ "test time", 1, 0, 't' },
			{ "enable output dump", 1, 0, 'D' },
			{ "idu hw device id", 1, 0, 'd' },
			{ "Plane config", 1, 0, 'P' },
			{ "Pattern path", 1, 0, 'p' },
			{ "MD5 check", 1, 0, 'M' },
			{ "CRC check", 1, 0, 'C' },
			{ "loop back", 1, 0, 'L' },
			{ "extra string", 1, 0, 'e' },
			{ "pipeline mask", 1, 0, 'm' },
		};

void print_usage(const char *prog)
{
	puts(	"Usage:"
		"  -v --version       Display test case version\n"
		"  -l --loop       Excute count\n"
		"  -V --vnode_cfg  vnode config file\n"
		"  -t --time  test time(ms)\n"
		"  -D --dump  enable dump flag\n"
		"  -d --device  idu hw device id\n"
		"  -p --Pattern  pattern path\n"
		"  -M --MD5  check md5\n"
		"  -C --CRC  check crc\n"
		"  -m --pipe_mask pipeline mask\n"
		"  -L --loop_back  loop back\n"
		"  -e --ext-str    extra string\n"
	);
	exit(1);
}

void check_display_test_params(disp_test_params_t *param)
{
	char *endptr;

	if (loop > 0) {
		param->loop_cnt = loop;
	}
	if (vnode_cfg != NULL) {
		snprintf(param->vnode_cfg, sizeof(param->vnode_cfg), "%s/idu_config.json", vnode_cfg);
		disp_gtest_info("param->vnode_cfg = %s", param->vnode_cfg);
		if (loop_back == 1) {
			snprintf(camera_param->camera_cfg, sizeof(camera_param->camera_cfg), "%s/hb_j6dev.json", vnode_cfg);
			disp_gtest_info("param->camera_cfg = %s", camera_param->camera_cfg);
			snprintf(camera_param->vpm_cfg, sizeof(camera_param->vpm_cfg), "%s/vpm_config.json", vnode_cfg);
			disp_gtest_info("param->vpm_cfg = %s", camera_param->vpm_cfg);
		}
	}
	if (pattern != NULL) {
		snprintf(param->pattern, sizeof(param->pattern), "%s", pattern);
		param->set_pattern = 1;
	}
	if (check_md5 || check_crc) {
		param->check_md5 = check_md5;
		param->check_crc = check_crc;
		snprintf(param->golden, sizeof(param->golden), "%s/golden/golden.json", vnode_cfg);
		disp_read_golden(param->golden, param->md5, param->crc0, param->crc1);
		param->golden_crc[0] = strtol(param->crc0, &endptr, 16);
		param->golden_crc[1] = strtol(param->crc1, &endptr, 16);
		// disp_check_md5(param->golden, param->md5);
	}
	param->dump = need_dump;
	param->extra_str = extra_str;
	disp_gtest_info("param->dump = %d", param->dump);
	disp_gtest_info("param->extra_str = %s", param->extra_str.c_str());

}

void parse_opts(int argc, char *argv[])
{

	while (1) {
		int cmd_ret;

		cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);

		if (cmd_ret == -1)
			break;

		switch (cmd_ret) {
		case 'v':
			strncpy(version, "0.0.0", sizeof(version));
			printf("displayTest %s\n", version);
			break;
		case 'l':
			loop = atoi(optarg);
			disp_gtest_info("loop = %d", loop);
			break;
		case  'V':
			vnode_cfg = optarg;
			disp_gtest_info("vnode cfg = %s", vnode_cfg);
			break;
		case  't':
			time_ms = atoi(optarg);
			disp_gtest_info("test time = %d", time_ms);
			break;
		case  'D':
			need_dump = atoi(optarg);
			disp_gtest_info("dump flag = %x", need_dump);
			break;
		case  'd':
			idu_idx = atoi(optarg);
			disp_gtest_info("idu device index = %x", idu_idx);
			break;
		case 'p':
			pattern = optarg;
			break;
		case 'M':
			check_md5 = atoi(optarg);
			break;
		case 'L':
			loop_back = atoi(optarg);
			break;
		case 'C':
			check_crc = atoi(optarg);
			break;
		case 'e':
			extra_str = optarg;
			break;
		case 'm':
			pipe_mask = atoi(optarg);
			break;
		default:
			print_usage(argv[0]);
			break;
		}
	}
}


int main(int argc, char** argv) {
	::testing::InitGoogleTest(&argc, argv);

	int32_t ret;

	parse_opts(argc, argv);
	if (argc < 2) {
		print_usage(argv[0]);
		disp_gtest_info("Exit Display Test.");
		exit(1);
	}
	ret = RUN_ALL_TESTS();
	disp_gtest_info("Exit Display Test[%d].", ret);

	return ret;
}
