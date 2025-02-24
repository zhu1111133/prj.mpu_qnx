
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
uint32_t need_dump = 0;

static const char short_options[] ="vl:V:t:D:d:";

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
		};

void print_usage(const char *prog)
{
	disp_gtest_dbg("Usage: %s \n", prog);
	puts("  -v --version       Display test case version\n"
		"  -l --loop       Excute count\n"
		"  -V --vnode_cfg  vnode config file\n"
		"  -t --time  test time(ms)\n"
		"  -D --dump  enable dump flag\n"
		"  -d --device  idu hw device id\n");
	exit(1);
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
		case  'd':
			idu_idx = atoi(optarg);
			disp_gtest_info("idu device index = %x", idu_idx);
			break;
			break;
		case 'p':
			pattern = optarg;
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
	if (argc < 1) {
		print_usage(argv[0]);
		disp_gtest_info("Exit Display Test.");
		exit(1);
	}
	ret = RUN_ALL_TESTS();
	disp_gtest_info("Exit Display Test[%d].", ret);

	return ret;
}
