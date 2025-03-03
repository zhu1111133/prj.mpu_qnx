
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <gtest/gtest.h>
#include <getopt.h>

#include "display_drm_test.h"
#include "format.h"
#include "drm_modetest.h"
#include "test_log_utils.h"


using namespace ::testing;

struct pipe_arg *pipe_args = NULL;
struct plane_arg *plane_args = NULL;
uint32_t pip_count = 0;
uint32_t plane_count = 0;
uint32_t time_ms = 10;
uint32_t loop = 1;
char version[10];
ArgConfigPtr arg_config_ptr = NULL;
static int parse_name(ArgConfigPtr ptr, char *arg);

static const char short_options[] ="vt:s:p:l:d:";

static const struct option long_options[] = {
			{ "version", 0, 0, 'v' },
			{ "test time", 0, 0, 't' },
			{ "set pipe config", 0, 0, 's' },
			{ "set plane config", 0, 0, 'p' },
			{ "loop", 0, 0, 'l' },
			{ "device name", 0, 0, 'd'},
		};

void print_usage(const char *prog)
{
	disp_gtest_dbg("Usage: %s \n", prog);
	puts("  -v --version   Display test case version\n");
	puts("  -t --time      test time(ms)\n");
	puts("  -s --set       set pipe\n");
	puts("  -p --plane     set plane\n");
	puts("  -l --loop     set loop\n");
	puts("                 plane_id@crtc_id:WxH+x+y#roix,roiy:roiWxroiH*scale@format\n");

	exit(1);
}

#define min(a, b)	((a) < (b) ? (a) : (b))

static int parse_plane(struct plane_arg *plane, char *p)
{
	char *end;

	plane->plane_id = strtoul(p, &end, 10);
	if (*end != '@')
		return -EINVAL;

	p = end + 1;
	plane->crtc_id = strtoul(p, &end, 10);
	if (*end != ':')
		return -EINVAL;

	p = end + 1;
	plane->w = strtoul(p, &end, 10);
	if (*end != 'x')
		return -EINVAL;

	p = end + 1;
	plane->h = strtoul(p, &end, 10);

	if (*end == '+' || *end == '-') {
		plane->x = strtol(end, &end, 10);
		if (*end != '+' && *end != '-')
			return -EINVAL;
		plane->y = strtol(end, &end, 10);

		plane->has_position = true;
	}
	if (*end == '#') {
		p = end + 1;
		plane->roi_x = strtol(p, &end, 10);
		if (*end != ',')
			return -EINVAL;
		p = end + 1;
		plane->roi_y = strtol(p, &end, 10);
		if (*end == ':') {
			p = end + 1;
			plane->roi_w = strtol(p, &end, 10);
			if (*end != 'x')
				return -EINVAL;
			p = end + 1;
			plane->roi_h = strtol(p, &end, 10);
		} else {
			plane->roi_w = plane->w;
			plane->roi_h = plane->h;
		}
	}
	if (*end == '*') {
		p = end + 1;
		plane->scale = strtod(p, &end);
		if (plane->scale <= 0.0)
			return -EINVAL;
	} else {
		plane->scale = 1.0;
	}

	if (*end == '@') {
		strncpy(plane->format_str, end + 1, 4);
		plane->format_str[4] = '\0';
	} else {
		strcpy(plane->format_str, "XR24");
	}

	plane->fourcc = util_format_fourcc(plane->format_str);
	if (plane->fourcc == 0) {
		fprintf(stderr, "unknown format %s\n", plane->format_str);
		return -EINVAL;
	}

	return 0;
}

static int parse_connector(struct pipe_arg *pipe, char *arg)
{
	unsigned int len;
	unsigned int i;
	char *p;
	char *endp;

	pipe->vrefresh = 0;
	pipe->crtc_id = (uint32_t)-1;
	strcpy(pipe->format_str, "XR24");

	disp_gtest_info("mode set: %s", arg);

	/* Count the number of connectors and allocate them. */
	pipe->num_cons = 1;
	for (p = arg; *p && *p != ':' && *p != '@'; ++p) {
		if (*p == ',')
			pipe->num_cons++;
	}

	pipe->con_ids = (uint32_t *)calloc(pipe->num_cons, sizeof(*pipe->con_ids));
	pipe->cons = (char **)calloc(pipe->num_cons, sizeof(*pipe->cons));
	if (pipe->con_ids == NULL || pipe->cons == NULL)
		return -1;

	/* Parse the connectors. */
	for (i = 0, p = arg; i < pipe->num_cons; ++i, p = endp + 1) {
		endp = strpbrk(p, ",@:");
		if (!endp)
			break;

		pipe->cons[i] = strndup(p, endp - p);

		if (*endp != ',')
			break;
	}

	if (i != pipe->num_cons - 1)
		return -1;

	/* Parse the remaining parameters. */
	if (!endp)
		return -1;
	if (*endp == '@') {
		arg = endp + 1;
		pipe->crtc_id = strtoul(arg, &endp, 10);
	}
	if (*endp != ':')
		return -1;

	arg = endp + 1;

	/* Search for the vertical refresh or the format. */
	p = strpbrk(arg, "-@");
	if (p == NULL)
		p = arg + strlen(arg);
	len = min(sizeof pipe->mode_str - 1, (unsigned int)(p - arg));
	strncpy(pipe->mode_str, arg, len);
	pipe->mode_str[len] = '\0';

	if (*p == '-') {
		pipe->vrefresh = strtof(p + 1, &endp);
		p = endp;
	}

	if (*p == '@') {
		strncpy(pipe->format_str, p + 1, 4);
		pipe->format_str[4] = '\0';
	}

	pipe->fourcc = util_format_fourcc(pipe->format_str);
	if (pipe->fourcc == 0)  {
		fprintf(stderr, "unknown format %s\n", pipe->format_str);
		return -1;
	}

	return 0;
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
		case  'p':
			plane_args = (struct plane_arg *)realloc(plane_args,
					 (plane_count + 1) * sizeof *plane_args);
			if (plane_args == NULL) {
				exit(1);
			}
			memset(&plane_args[plane_count], 0, sizeof(*plane_args));

			if (parse_plane(&plane_args[plane_count], optarg) < 0)
				exit(1);

			plane_count++;
			break;
		case 's':
			pipe_args = (struct pipe_arg *)realloc(pipe_args,
					    (pip_count + 1) * sizeof *pipe_args);
			if (pipe_args == NULL) {
				exit(1);
			}
			memset(&pipe_args[pip_count], 0, sizeof(*pipe_args));

			if (parse_connector(&pipe_args[pip_count], optarg) < 0)
				exit(1);

			pip_count++;
			break;
		case 't':
			time_ms = atoi(optarg);;
			break;
		case 'l':
			loop = atoi(optarg);;
			break;
		case 'd':
			if (parse_name(arg_config_ptr, optarg) < 0)
				exit(1);
			break;
		default:
			print_usage(argv[0]);
			break;
		}
	}
}


int main(int argc, char** argv) {
	int32_t ret;

	testing::InitGoogleTest(&argc, argv);
	parse_opts(argc, argv);
	if (argc < 1) {
		print_usage(argv[0]);
		disp_gtest_info("Exit Display DRM Test.");
		exit(1);
	}
	ret = RUN_ALL_TESTS();
	disp_gtest_info("Exit Display DRM Test[%d].", ret);

	return ret;
}


static int parse_name(ArgConfigPtr ptr, char *arg)
{
	if (!ptr) {
		disp_gtest_err("ArgConfigPtr invalid.");
		return -EINVAL;
	}

	strcpy(ptr->dev_name, arg);
	strcpy(ptr->object_name, arg);
	disp_gtest_dbg("parse_name with dev_name [%s] & obj_name [%s]",
			ptr->dev_name, ptr->object_name);

	return 0;
}