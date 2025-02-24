/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file hbn_camera_test.c
 *
 * @NO{S10E02}
 * @ASIL{B}
 */

#define pr_fmt(fmt)		"[hbn_camera_test]:" fmt

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <getopt.h>
#include <time.h>
#include <signal.h>
#include <string.h>
#include <pthread.h>
#include <poll.h>
#include <fcntl.h>
#include <sys/stat.h>
#ifdef __linux__
#include <sys/prctl.h>
#endif

#include "hb_camera_interface.h"
#include "cam_diag.h"
#ifndef CAMERA_NOVPF
#include "hbn_vpf_interface.h"
#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
#endif
#endif

/**
 * print macros.
 */
#define pr_raw(fmt, ...)	fprintf(stdout, fmt, ##__VA_ARGS__)
#define pr_info(fmt, ...)	fprintf(stdout, pr_fmt(fmt), ##__VA_ARGS__)
#define pr_err(fmt, ...)	fprintf(stderr, pr_fmt(fmt), ##__VA_ARGS__)

/**
 * @def TARGET
 * this target bin name string
 */
#ifndef TARGET
#define TARGET		"hbn_camera_test"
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
time_t run_time = -1;
time_t end_time = 0;
// TODO: add more.
const char *cam_cfg_file = "./hb_j6dev.json";
int32_t cam_resetmask = 0;
int32_t cam_reset_time = 1;
int32_t cam_reset_max = -1;
int32_t cam_goodmask = -1;
int32_t cam_loopmask = 0;
int32_t cam_looptype = 0;
int32_t cam_loopstart_time = 1;
int32_t cam_loopstop_time = 1;
int32_t cam_loopstop_type = 0;
typedef struct camrst_work_s {
	pthread_t reset_thid;
	int32_t th_create;
	int32_t reset_mask;
	int32_t reset_done;
} camrst_work_t;
camrst_work_t camrst_work = { 0 };
int32_t cam_diag_fifo_fd = 0;
int32_t cam_diag_run = 0;
int32_t cam_diag_event = 0;
int32_t cam_ver_info = 0;
char fifo_name[32];
char csvfile[256] = { 0 };
pthread_t camera_inj_thid;

#ifndef CAMERA_NOVPF
const char *vio_cfg_file = "./vpm_config.json";
int32_t vflow_pipe = 0;
int32_t vflow_mask = 0;
int32_t vflow_type = (0x1 << VIN_MAIN_FRAME);
int32_t vflow_timeout = 0;
int32_t vflow_dump = 0;
int32_t vflow_dmax = 0;
int32_t vflow_dadd = 0;
int32_t vflow_log = 1;

static int32_t camera_diag_inject_start(void);
static void camera_diag_inject_stop(void);

#define FPS_TIMER_MS (1000)
enum vflow_log_e {
	VFLOW_LOG_FPS,
	VFLOW_LOG_GET,
	VFLOW_LOG_INFO,
	VFLOW_LOG_DETAIL,
	VFLOW_LOG_SHOW,
};
typedef struct vflow_work_s {
	hbn_vnode_handle_t vin_fd;
	pthread_t flow_thid;
	int32_t th_create;
	int32_t flow_id;
	int32_t flow_type;
	int32_t flow_timeout;
	int32_t flow_dump;
	int32_t flow_dmax;
	int32_t flow_dadd;
	int32_t flow_log;
	int32_t flow_show;
	int32_t frame_cntall;
	int32_t frame_cntfps;
	int32_t frame_dump;
	int32_t frame_err;
	int64_t ts_last;
} vflow_work_t;
const char *vin_types[VIN_TYPE_INVALID] = {
	"MAIN",
	"ONLINE",
	"TOGHER",
	"EMB",
	"ROI",
};
const char *vin_filetypes[VIN_TYPE_INVALID] = {
	"raw",
	"null",
	"raw",
	"emb",
	"rio",
};
hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0UL };
vflow_work_t vflow_works[HBN_VFLOW_PIPELINE_MAX][VIN_TYPE_INVALID] = { 0 };

#ifdef ENABLE_HBPLAYER
int32_t vflow_show = 0;
int32_t vflow_show_port = 0;
tool_event_t *vflow_show_event;
#endif
#endif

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
	pr_raw("Usage: %s [-c/-o/-e/-v/-p/-M/-t/-d/-s/-l/-r/-I/-D/-E/-V/-h]\n", TARGET);
	// TODO: add more.
	pr_raw("  -c --cam_config    camera config json file path\n");
	pr_raw("  -o --cam_loopmask  camera loop start-stop mask,type,start_time,stop_time\n");
	pr_raw("  -e --cam_reset     camera reset enable with mask,loop_time\n");
#ifndef CAMERA_NOVPF
	pr_raw("  -v --vio_config    vio config json file path\n");
	pr_raw("  -p --vflow_pipe    vio pipe number, default auto\n");
	pr_raw("  -M --vflow_mask    vio pipe mask, default auto\n");
	pr_raw("  -t --type          enable datatype: b0-main,b2-toget,b3-emb,b4-rio\n");
	pr_raw("  -d --dump          enable dump: >0 as count, <0 as add\n");
	pr_raw("  -T --timeout       get_frame timeout as ms\n");
#ifdef ENABLE_HBPLAYER
	pr_raw("  -s --show          enable hbplayer show for frame: 1 for every\n");
	pr_raw("  -S --show_port     enable hbplayer show with port: 0 as default\n");
#endif
	pr_raw("  -l --log           enable log info show: b0-fps,b1-get,b2-info,b3-detail,b4-show\n");
#endif
	pr_raw("  -r --run_time      time second to run, 0 forever\n");
	pr_raw("  -I --ver_info      show version info after init\n");
	pr_raw("  -D --diag_camera   run camera inject thread\n");
	pr_raw("  -E --diag_event    set event callback of diag\n");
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
	char *s;
	const char short_options[] =
		// TODO: add more.
		"c:o:e:"
#ifndef CAMERA_NOVPF
		"v:p:M:t:d:T:"
#ifdef ENABLE_HBPLAYER
		"s:S:"
#endif
		"l:"
#endif
		"r:IDEVh";
	const struct option long_options[] = {
		// TODO: add more.
		{"cam_config", 1, 0, 'c'},
		{"cam_loopmask", 1, 0, 'o'},
		{"cam_reset", 1, 0, 'e'},
#ifndef CAMERA_NOVPF
		{"vio_config", 1, 0, 'v'},
		{"pipe", 1, 0, 'p'},
		{"mask", 1, 0, 'M'},
		{"type", 1, 0, 't'},
		{"dump", 1, 0, 'd'},
		{"timeout", 1, 0, 'T'},
#ifdef ENABLE_HBPLAYER
		{"show", 1, 0, 's'},
		{"show_port", 1, 0, 'S'},
#endif
		{"log", 1, 0, 'l'},
#endif
		{"run_time", 1, 0, 'r'},
		{"ver_info", 1, 0, 'I'},
		{"diag_camera", 1, 0, 'D'},
		{"diag_event", 1, 0, 'E'},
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
		case 'c':
			if (strlen(optarg) == 0 || optarg[0] == '#')
				cam_cfg_file = NULL;
			else
				cam_cfg_file = optarg;
			pr_info("cam_cfg_file = %s\n", cam_cfg_file);
			break;
		case 'o':
			cam_loopmask = strtol(optarg, &s, 0);
			if ((s != NULL) && (*s != '\0')) {
				cam_looptype = strtol(&s[1], &s, 0);
				if ((s != NULL) && (*s != '\0')) {
					cam_loopstart_time = strtol(&s[1], &s, 0);
					if ((s != NULL) && (*s != '\0')) {
						cam_loopstop_time = strtol(&s[1], &s, 0);
					}
				}
			}
			pr_info("cam_loopmask = 0x%x (%s:%d/%d)\n", cam_loopmask,
				(cam_looptype) ? "vpf" : "cam", cam_loopstop_time, cam_loopstop_time);
			break;
		case 'e':
			cam_resetmask = strtol(optarg, &s, 0);
			if ((s != NULL) && (*s != '\0')) {
				cam_reset_time = strtol(&s[1], &s, 0);
				if ((s != NULL) && (*s != '\0')) {
					cam_reset_max = strtol(&s[1], &s, 0);
				}
			}
			pr_info("cam_reset = 0x%x (%d/%d)\n", cam_resetmask, cam_reset_time, cam_reset_max);
			break;
#ifndef CAMERA_NOVPF
		case 'v':
			if (strlen(optarg) == 0 || optarg[0] == '#')
				vio_cfg_file = NULL;
			else
				vio_cfg_file = optarg;
			pr_info("vio_cfg_file = %s\n", vio_cfg_file);
			break;
		case 'p':
			vflow_pipe = strtol(optarg, NULL, 0);
			pr_info("vflow_pipe = %d\n", vflow_pipe);
			break;
		case 'M':
			vflow_mask = strtol(optarg, NULL, 0);
			pr_info("vflow_mask = 0x%x\n", vflow_mask);
			break;
		case 't':
			vflow_type = strtol(optarg, NULL, 0);
			pr_info("vflow_type = 0x%x\n", vflow_type);
			break;
		case 'd':
			vflow_dump = atoi(optarg);
			if (vflow_dump > 0) {
				vflow_dmax = vflow_dump;
				pr_info("vflow_dmax = %d\n", vflow_dmax);
			} else if (vflow_dump < 0) {
				vflow_dadd = -vflow_dump;
				pr_info("vflow_dadd = %d\n", vflow_dadd);
			}
			vflow_dump = (vflow_dump) ? 1 : 0;
			pr_info("vflow_dump = %d\n", vflow_dump);
			break;
		case 'T':
			vflow_timeout = strtol(optarg, NULL, 0);
			pr_info("vflow_timeout = %d\n", vflow_timeout);
			break;
#ifdef ENABLE_HBPLAYER
		case 's':
			vflow_show = atoi(optarg);
			pr_info("vflow_show = %d\n", vflow_show);
			break;
		case 'S':
			vflow_show_port = atoi(optarg);
			pr_info("vflow_show_port = %d\n", vflow_show_port);
			if (vflow_show == 0) {
				vflow_show = 1;
				pr_info("vflow_show = %d\n", vflow_show);
			}
			break;
#endif
		case 'l':
			vflow_log = strtol(optarg, NULL, 0);
			pr_info("vflow_log = 0x%x\n", vflow_log);
			break;
#endif
		case 'r':
			run_time = atoi(optarg);
			end_time = time(NULL) + run_time;
			pr_info("run_time = %ld\n", run_time);
			break;
		case 'I':
			cam_ver_info = 1;
			pr_info("cam_ver_info = 1\n");
			break;
		case 'D':
			cam_diag_run = 1;
			pr_info("cam_diag_run = 1\n");
			break;
		case 'E':
			cam_diag_event = 1;
			pr_info("cam_diag_event = 1\n");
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
 * @brief check if current time should end?
 *
 * @return 1:run continue, 0:should end
 */
static int32_t check_end(void)
{
	time_t now = time(NULL);
	return !((run_time < 0) || ((now > end_time) && (run_time > 0)));
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief time cost cal as ms
 *
 * @return time cost ms
 */
static int32_t time_cost_ms(struct timeval *start, struct timeval *end)
{
	int32_t time_ms = -1;
	time_ms = ((end->tv_sec * 1000 + end->tv_usec /1000) -
		(start->tv_sec * 1000 + start->tv_usec /1000));
	return time_ms;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow show with hbplayer tool init
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_show_init(void)
{
	int32_t ret = 0;

#ifdef ENABLE_HBPLAYER
	if (vflow_show != 0) {
		pr_info("hb_tool_start_transfer(%d:%d) ...\n",
			vflow_show_port, (vflow_show_port) ? vflow_show_port: DEFAULT_PORT);
		vflow_show_event = hb_tool_start_transfer(vflow_show_port);
		if (vflow_show_event != NULL) {
			hb_tool_event_setcb(vflow_show_event, NULL, NULL, NULL, NULL, NULL);
			ret = 0;
		} else {
			ret = -1;
		}
	}
#endif

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow show with hbplayer tool exit
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_show_exit(void)
{
	int32_t ret = 0;

#ifdef ENABLE_HBPLAYER
	if ((vflow_show != 0) && (vflow_show_event != NULL)) {
		hb_tool_stop_transfer(vflow_show_event);
	}
#endif

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow show with hbplayer tool exit
 *
 * @param[in] vfw: the vflow work struct
 * @param[in] img: the img struct to show info
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_show_img(vflow_work_t *vfw, hbn_vnode_image_t *img)
{
	int32_t ret = 0;

#ifdef ENABLE_HBPLAYER
	pic_info_t sinfo = { 0 };
	hbn_frame_info_t *info;
	hb_mem_graphic_buf_t *buf;
	const char *type = "unknown";
	uint32_t size;

	if ((vfw == NULL) || (img == NULL))
		return -1;
	if (vflow_show_event == NULL)
		return 0;
	info = &img->info;
	buf = &img->buffer;

	if (buf->format < MEM_PIX_FMT_YUV420P) {
		/* rgb not support */
		pr_err("%s flow%d format 0x%x rgb not support\n",
			__func__, vfw->flow_id, buf->format);
		return -1;
	}

	sinfo.pipe_id = vfw->flow_id;
	sinfo.frame_id = info->frame_id;
	sinfo.width = buf->width;
	sinfo.height = buf->height;
	sinfo.stride =  buf->stride;
	if (buf->format < MEM_PIX_FMT_RAW8) {
		/* yuv */
		sinfo.type = YUV_DATA;
		sinfo.frame_id = info->frame_id;
		switch (buf->format) {
		case MEM_PIX_FMT_NV16:
			/* YUV422 */
			sinfo.format = YUV422;
			type = "yuv422";
			break;
		case MEM_PIX_FMT_NV12:
			/* YUV420SP */
			sinfo.format = YUVNV12;
			type = "yuv420";
			break;
		default:
			pr_err("%s flow%d format 0x%x yuv not support\n",
				__func__, vfw->flow_id, buf->format);
			return -1;
		}

		if ((buf->plane_cnt < 2) ||
			(buf->virt_addr[0] == NULL) || (buf->virt_addr[1] == NULL) ||
			(buf->size[0] == 0) || (buf->size[1] == 0)) {
			pr_err("%s flow%d format 0x%x yuv frame %d buf error: %d plane: %p/0x%lx %p/0x%lx\n",
				__func__, vfw->flow_id, buf->format, info->frame_id, buf->plane_cnt,
				buf->virt_addr[0], buf->size[0], buf->virt_addr[1], buf->size[1]);
			return -1;
		}
		size = buf->size[0] + buf->size[1];
		ret = hb_tool_send_yuv_pic(vflow_show_event, &sinfo,
			buf->virt_addr[0], buf->size[0], buf->virt_addr[1], buf->size[1], NULL, 0);
	} else {
		/* raw */
		sinfo.type = RAW_DATA;
		switch (buf->format) {
		case MEM_PIX_FMT_RAW8:
			/* RAW8 */
			sinfo.format = RAW_8;
			type = "raw8";
			break;
		case MEM_PIX_FMT_RAW10:
			/* RAW10 */
			sinfo.format = RAW_10;
			type = "raw10";
			break;
		case MEM_PIX_FMT_RAW12:
			/* RAW12 */
			sinfo.format = RAW_12;
			type = "raw12";
			break;
		case MEM_PIX_FMT_RAW14:
			/* RAW14 */
			sinfo.format = RAW_14;
			type = "raw14";
			break;
		case MEM_PIX_FMT_RAW16:
			/* RAW16 */
			sinfo.format = RAW_16;
			type = "raw16";
			break;
		default:
			pr_err("%s flow%d format 0x%x raw not support\n",
				__func__, vfw->flow_id, buf->format);
			return -1;
		}

		if ((buf->plane_cnt < 1) ||
			(buf->virt_addr[0] == NULL) || (buf->size[0] == 0)) {
			pr_err("%s flow%d format 0x%x raw frame %d buf error: %d plane: %p/0x%lx\n",
				__func__, vfw->flow_id, buf->format, info->frame_id, buf->plane_cnt,
				buf->virt_addr[0], buf->size[0]);
			return -1;
		}
		size = buf->size[0];
		ret = hb_tool_send_raw_pic(vflow_show_event, &sinfo,
			buf->virt_addr[0], buf->size[0], NULL, 0);
	}

	if (vfw->flow_log & (0x1 << VFLOW_LOG_SHOW)) {
		if (ret == 0)
			pr_info("send %s flow%d f%d: %dx%d size %d\n",
				type, sinfo.pipe_id, sinfo.frame_id, sinfo.width, sinfo.height, size);
		else
			pr_err("send %s flow%d f%d: %dx%d size %d error %d\n",
				type, sinfo.pipe_id, sinfo.frame_id, sinfo.width, sinfo.height, size, ret);
	}
#endif

	return ret;
}

#ifndef CAMERA_NOVPF
/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow pipe valid mask get to vflow_mask
 */
static void vflow_mask_autoget(void)
{
	int32_t i;
	int32_t *vflow_id;

	if (vflow_mask != 0)
		return;
	if (vflow_pipe != 0) {
		vflow_mask = (0x1 << vflow_pipe) - 1;
		return;
	}
	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0UL) {
			vflow_pipe++;
			vflow_mask |= (0x1 << i);
		}
	}
	pr_info("  auto get %d pipe mask 0x%x\n", vflow_pipe, vflow_mask);
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow pipe is valid?
 *
 * @return 0:No, 1:Yes
 */
static int32_t vflow_pipe_isvalid(int32_t pipe)
{
	return ((vflow_fd[pipe] != 0U) && (vflow_mask & (0x1 << pipe))) ? 1 : 0;
}
#endif

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow init if vpf enable
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_init_all(void)
{
	int32_t ret = 0;

#ifndef CAMERA_NOVPF
	if (vio_cfg_file == NULL)
		return ret;

	pr_info("hbn_vflow_create_cfg(%s) ...\n", vio_cfg_file);
	ret = hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (ret < 0) {
		pr_err("hbn_vflow_create_cfg(%s) error %d\n", vio_cfg_file, ret);
		return ret;
	}
	/* auto get pipe mask after create */
	vflow_mask_autoget();
#endif
	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow destroy if vpf enable
 */
static void vflow_destroy_all(void)
{
#ifndef CAMERA_NOVPF
	int32_t i;

	if (vio_cfg_file == NULL)
		return;

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_pipe_isvalid(i)) {
			pr_info("hbn_vflow_destroy(%d: 0x%lx) ...\n", i, vflow_fd[i]);
			hbn_vflow_destroy(vflow_fd[i]);
		}
	}
#endif
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow pipe is good?
 *
 * @return 0:No, 1:Yes
 */
static int32_t vflow_pipe_isgood(int32_t pipe)
{
#ifndef CAMERA_NOVPF
	if (!vflow_pipe_isvalid(pipe))
		return 0;
#endif
	return ((cam_goodmask & (0x1 << pipe))) ? 1 : 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow start if vpf enable
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_start_all(void)
{
	int32_t ret = 0;

#ifndef CAMERA_NOVPF
	int32_t i;
	if (vio_cfg_file == NULL)
		return ret;

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_pipe_isgood(i)) {
			pr_info("hbn_vflow_start(%d: 0x%lx) ...\n", i, vflow_fd[i]);
			ret = hbn_vflow_start(vflow_fd[i]);
			if (ret < 0) {
				while (i > 0) {
					i--;
					if (vflow_pipe_isgood(i))
						hbn_vflow_stop(vflow_fd[i]);
				}
				break;
			}
		} else if (vflow_pipe_isvalid(i)) {
			pr_info("hbn_vflow_start(%d: 0x%lx) ignore not good\n", i, vflow_fd[i]);
		}
	}
#endif
	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow stop if vpf enable
 *
 * @return 0:Sucess, <0:Failure
 */
static void vflow_stop_all(void)
{
#ifndef CAMERA_NOVPF
	int32_t i;
	if (vio_cfg_file == NULL)
		return;

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_pipe_isgood(i)) {
			pr_info("hbn_vflow_stop(%d: 0x%lx) ...\n", i, vflow_fd[i]);
			hbn_vflow_stop(vflow_fd[i]);
		} else if (vflow_pipe_isvalid(i)) {
			pr_info("hbn_vflow_stop(%d: 0x%lx) ignore not good\n", i, vflow_fd[i]);
		}
	}
#endif
}

#ifndef CAMERA_NOVPF
#ifdef CAMERA_TS_AS_RTC
static inline uint64_t ts2rtc(uint64_t ts)
{
	return (((ts >> 16) * 32000ul) + (ts & 0xffff));
}
static inline uint64_t rtc2us(uint64_t rtc)
{
	return (rtc * 1000000ul / 32000ul);
}
static inline uint64_t ts2s(uint64_t ts)
{
	return (ts >> 16);
}
static inline uint64_t ts2us(uint64_t ts)
{
	return rtc2us(ts & 0xffff);
}
static int64_t ts_diff(uint64_t ts_a, uint64_t ts_b)
{
	return ((int64_t)ts2rtc(ts_b) - (int64_t)ts2rtc(ts_a));
}
#else
static inline uint64_t ts2s(uint64_t ts)
{
	return (ts / 1000000000UL);
}
static inline uint64_t ts2us(uint64_t ts)
{
	return ((ts % 1000000000UL) / 1000UL);
}
static inline uint64_t ts_diff(uint64_t ts_a, uint64_t ts_b)
{
	return (ts_b - ts_a);
}
#endif

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief the vpf img info to show
 *
 * @param[in] vfw: the vflow work struct
 * @param[in] img: the img struct to show info
 */
static void vflow_img_info(vflow_work_t *vfw, hbn_vnode_image_t *img)
{
	hbn_frame_info_t *info = &img->info;

	pr_info("[%ld.%06ld] flow%d:%s f%d: buffer %d done %d ts %lu.%03lu.%03lu\n",
		info->tv.tv_sec, info->tv.tv_usec, vfw->flow_id, vin_types[vfw->flow_type],
		info->frame_id, info->bufferindex, info->frame_done,
		ts2s(info->timestamps), ts2us(info->timestamps) % 1000UL, ts2us(info->timestamps) % 1000UL);
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief the vpf img detail to show
 *
 * @param[in] vfw: the vflow work struct
 * @param[in] img: the img struct to show info
 */
static void vflow_img_detail(vflow_work_t *vfw, hbn_vnode_image_t *img)
{
	int32_t i;
	hbn_frame_info_t *info = &img->info;
	hb_mem_graphic_buf_t *buf = &img->buffer;
	pr_info("    flow%d:%s f%d: %dx%d stride %dx%d froamt %d plane %d\n",
		vfw->flow_id, vin_types[vfw->flow_type],
		info->frame_id, buf->width, buf->height, buf->stride, buf->vstride,
		buf->format, buf->plane_cnt);
	for (i = 0; i < buf->plane_cnt; i++) {
		pr_info("    flow%d:%s f%d: plane %d: fd %d share %d size 0x%lx offset 0x%lx vaddr %p paddr 0x%lx\n",
			vfw->flow_id, vin_types[vfw->flow_type],
			info->frame_id, i, buf->fd[i], buf->share_id[i],
			buf->size[i], buf->offset[i], buf->virt_addr[i], buf->phys_addr[i]);
	}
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

	pr_info("dump %s size %ld done\n", filename, size);
	return 0;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief do camera reset to recov if enable
 *
 * @param[in] flow_id: the flow_id to reset
 *
 * @return 0:Sucess, <0:Failure
 */
static void camera_reset_do(int32_t flow_id)
{
	int32_t ret;
	camera_staus_t status = { 0 };

	if ((cam_resetmask & (0x1 << flow_id)) == 0)
		return;

	ret = hbn_camera_get_status(hbn_camera_get_handle(0UL, flow_id), &status);
	if (ret == 0) {
		pr_info("camera flow%d status: %s %s %s %s%s %s\n",
			flow_id, (status.inited) ? "inited" : "deinit",
			(status.started) ? "started" : "stoped",
			(status.diag_enable) ? "diag" : "no diag",
			(status.recov_enable) ? "recov" : "no recov",
			(status.recov_enable) ? ((status.link_status) ? " link up" : " link down") : "",
			(status.recov_enable && status.recoving) ? "recoving wait" : "reset");
		if (status.recov_enable && status.recoving)
			return;
		/* do reset */
		pr_info("hbn_camera_reset(%d) ...\n", flow_id);
		ret = hbn_camera_reset(hbn_camera_get_handle(0UL, flow_id));
		if (ret < 0) {
			pr_info("hbn_camera_reset(%d) ret %d\n", flow_id, ret);
		}
	}
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief the vpf frame work thread
 *
 * @param[in] vfw: the vflow work struct
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_frame_do(vflow_work_t *vfw)
{
	int32_t ret, dump = 0;
	hbn_vnode_handle_t vfd = vfw->vin_fd;
	hbn_vnode_image_t img = { 0 };
	hbn_frame_info_t *info = &img.info;
	hb_mem_graphic_buf_t *buf = &img.buffer;
	int32_t flow_id = vfw->flow_id;
	uint32_t ochn = (uint32_t)vfw->flow_type;
	uint32_t timeout = (uint32_t)vfw->flow_timeout;
	char dump_name[128];
	int32_t tsdiff = 0;
	int64_t tslast = 0UL;
	const char *ftype;

	/* get */
	ret = hbn_vnode_getframe(vfd, ochn, timeout, &img);
	if (ret < 0) {
		pr_err("hbn_vnode_getframe(%d:0x%lx, %d:%s, %dms) error %d\n",
			flow_id, vfd, ochn, vin_types[ochn], timeout, ret);
		vfw->frame_err++;
		camera_reset_do(vfw->flow_id);
		return ret;
	}
	vfw->frame_cntall++;
	vfw->frame_cntfps++;
	tslast = (vfw->ts_last) ? vfw->ts_last : info->timestamps;
	vfw->ts_last = info->timestamps;

	/* get show */
	if (vfw->flow_log & (0x1 << VFLOW_LOG_GET)) {
		tsdiff = ts_diff(tslast, info->timestamps);
		pr_info("camera flow%d:o%d-%s get b%d: ts %lu.%06lu (+%d %.3fms) id %d\n",
			flow_id, ochn, vin_types[ochn], info->bufferindex,
			ts2s(info->timestamps), ts2us(info->timestamps),
			tsdiff, (ts2us(tsdiff) / 1000.0), info->frame_id);
	}
	/* info show */
	if (vfw->flow_log & (0x1 << VFLOW_LOG_INFO)) {
		vflow_img_info(vfw, &img);
	}
	/* detail show */
	if (vfw->flow_log & (0x1 << VFLOW_LOG_DETAIL)) {
		vflow_img_detail(vfw, &img);
	}
	/* dump */
	if (vfw->flow_dump) {
		if ((vfw->flow_dadd) && ((vfw->frame_cntall % vfw->flow_dadd) == 0)) {
			dump = 1;
		}
		if ((vfw->flow_dmax) && (vfw->frame_dump < vfw->flow_dmax)) {
			dump = 1;
		}
		if (dump) {
			if (ochn == VIN_MAIN_FRAME) {
				if (buf->format < MEM_PIX_FMT_YUV420P)
					ftype = "rgb";
				else if (buf->format < MEM_PIX_FMT_RAW8)
					ftype = "yuv";
				else
					ftype = "raw";
			} else {
				ftype = vin_filetypes[ochn];
			}
			snprintf(dump_name, sizeof(dump_name), "p%d_vin_%s_%dx%d_d%d_f%u_t%lu.%lu.%s",
				vfw->flow_id, vin_types[ochn], buf->width, buf->height,
					vfw->frame_dump, info->frame_id, ts2s(info->timestamps), ts2us(info->timestamps), ftype);
			vflow_img_dump(dump_name, &img);
			vfw->frame_dump++;
		}
	}
	/* show */
	if (vfw->flow_show) {
		if ((vfw->frame_cntall % vfw->flow_show) == 0)
			vflow_show_img(vfw, &img);
	}
	/* free */
	ret = hbn_vnode_releaseframe(vfd, ochn, &img);

	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief the vpf frame work thread
 *
 * @param[in] arg: the vflow id
 */
static void *vflow_frame_thread(void *arg)
{
	int32_t ret, good = 1;
	float fps;
	struct timeval last, now;
	vflow_work_t *vfw = (vflow_work_t *)arg;
	char tname[32];

	if ((vfw == NULL) || (vfw->flow_id >= HBN_VFLOW_PIPELINE_MAX)) {
		return NULL;
	}

	vfw->vin_fd = hbn_vflow_get_vnode_handle(vflow_fd[vfw->flow_id], HB_VIN, 0);
	if (vfw->vin_fd <= 0U) {
		pr_err("hbn_vflow_get_vnode_handle(%d: 0x%lx) error\n", vfw->flow_id, vflow_fd[vfw->flow_id]);
		return NULL;
	}

	snprintf(tname, sizeof(tname), "cam%d:vflow", vfw->flow_id);
#if defined __linux__
	prctl(PR_SET_NAME, tname);
#else
	pthread_setname_np(0, tname);
#endif

	pr_info("thread %s work\n", tname);
	gettimeofday(&last, NULL);
	while (check_end() && (vfw->th_create <= 1)) {
		if (!vflow_pipe_isgood(vfw->flow_id)) {
			if (good == 1) {
				pr_info("camera flow%d:o%d-%s not good: break\n",
					vfw->flow_id, vfw->flow_type, vin_types[vfw->flow_type]);
				good = 0;
			}
			usleep(50 * 1000);
			continue;
		}
		if (good == 0) {
			pr_info("camera flow%d:o%d-%s as good: continue\n",
				vfw->flow_id, vfw->flow_type, vin_types[vfw->flow_type]);
			good = 1;
		}
		ret = vflow_frame_do(vfw);
		if (ret < 0) {
			usleep(1*1000);
			continue;
		}
		/* fps cal and show */
		gettimeofday(&now, NULL);
		if (time_cost_ms(&last, &now) >= (FPS_TIMER_MS - 1)) {
			memcpy(&last, &now, sizeof(struct timeval));
			fps = vfw->frame_cntfps / (FPS_TIMER_MS / 1000.0);
			vfw->frame_cntfps = 0;
			if (vfw->flow_log & (0x1 << VFLOW_LOG_FPS))
				pr_info("camera flow%d:o%d-%s frame %d: fps %.2f\n",
					vfw->flow_id, vfw->flow_type, vin_types[vfw->flow_type],
					vfw->frame_cntall, fps);
		}
	}

	vfw->th_create = 0;
	pr_info("thread %s exit\n", tname);

	return NULL;
}
#endif

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow run if vpf enable
 *
 * @return 0:Sucess, <0:Failure
 */
static void vflow_run_exit(void)
{
#ifndef CAMERA_NOVPF
	int32_t i, j;
	vflow_work_t *vfw;

	if ((vio_cfg_file == NULL) || (vflow_type == 0))
		return;

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (!vflow_pipe_isvalid(i))
			continue;
		for (j = 0; j < VIN_TYPE_INVALID; j++) {
			if ((j == VIN_ONLINE) || ((vflow_type & (0x1 << j)) == 0))
				continue;
			vfw = &vflow_works[i][j];
			if (vfw->th_create == 1) {
				vfw->th_create = 2;
				pthread_join(vfw->flow_thid, NULL);
			}
		}
	}
#endif
}


/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow run if vpf enable
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_run_init(void)
{
	int32_t ret = 0;
#ifndef CAMERA_NOVPF
	int32_t i, j;
	vflow_work_t *vfw;

	if ((vio_cfg_file == NULL) || (vflow_type == 0))
		return ret;

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (!vflow_pipe_isvalid(i))
			continue;
		for (j = 0; j < VIN_TYPE_INVALID; j++) {
			if ((j == VIN_ONLINE) || ((vflow_type & (0x1 << j)) == 0))
				continue;
			vfw = &vflow_works[i][j];
			vfw->flow_id = i;
			vfw->flow_type = j;
			vfw->flow_timeout = vflow_timeout;
			vfw->flow_dump = vflow_dump;
			vfw->flow_dmax = vflow_dmax;
			vfw->flow_dadd = vflow_dadd;
			vfw->flow_log = vflow_log;
#ifdef ENABLE_HBPLAYER
			vfw->flow_show = vflow_show;
#endif
			ret = pthread_create(&vfw->flow_thid, NULL,
				vflow_frame_thread, vfw);
			if (ret < 0) {
				vflow_run_exit();
				return ret;
			}
			vfw->th_create = 1;
		}
	}
#endif
	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief vflow run result get
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_run_result(void)
{
	int32_t ret = 0;
#ifndef CAMERA_NOVPF
	int32_t i, j;
	vflow_work_t *vfw;

	if ((vio_cfg_file == NULL) || (vflow_type == 0))
		return ret;

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (!vflow_pipe_isvalid(i))
			continue;
		if (!vflow_pipe_isgood(i)) {
			pr_err("camera flow%d not good by reset\n", i);
			ret--;
		}
		for (j = 0; j < VIN_TYPE_INVALID; j++) {
			if ((j == VIN_ONLINE) || ((vflow_type & (0x1 << j)) == 0))
				continue;
			vfw = &vflow_works[i][j];
			if (vfw->frame_err > 0) {
				pr_err("camera flow%d:o%d-%s error %d\n",
					i, j, vin_types[j], vfw->frame_err);
				ret--;
			}
		}
	}
#endif
	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief the camera reset thread
 *
 * @param[in] arg: the camera mask to reset call
 */
static void *camera_reset_thread(void *arg)
{
	int32_t ret, i, reset_do, cnt = 0;
	struct timeval last, now;
	camrst_work_t *rst = (camrst_work_t *)arg;
	char tname[32];

	snprintf(tname, sizeof(tname), "camrst:0x%x", rst->reset_mask);
#if defined __linux__
	prctl(PR_SET_NAME, tname);
#else
	pthread_setname_np(0, tname);
#endif

	pr_info("thread %s work\n", tname);
	gettimeofday(&last, NULL);
	reset_do = (rst->reset_mask & ~(rst->reset_done));
	while (check_end() && (rst->th_create <= 1) && (reset_do != 0) && ((cam_reset_max < 0) || (cnt < cam_reset_max))) {
		for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
			if ((reset_do & 0x1) != 0) {
				/* do reset */
				pr_info("hbn_camera_reset(%d) %d ...\n", i, cnt);
				ret = hbn_camera_reset(hbn_camera_get_handle(0UL, i));
				if (ret < 0) {
					pr_info("hbn_camera_reset(%d) %d ret %d\n", i, cnt, ret);
				} else {
#ifndef CAMERA_NOVPF
					pr_info("hbn_vflow_start(%d: 0x%lx) ...\n", i, vflow_fd[i]);
					ret = hbn_vflow_start(vflow_fd[i]);
					if (ret < 0)
						pr_info("hbn_vflow_start(%d: 0x%lx) ret %d\n", i, vflow_fd[i], ret);
#endif
				}
				if (ret == 0) {
					pr_info("hbn_camera_reset(%d) %d to good\n", i, cnt);
					rst->reset_done |= (0x1 << i);
					cam_goodmask |= (0x1 << i);
				}
			}
			reset_do >>= 1;
			if (reset_do == 0)
				break;
		}
		reset_do = (rst->reset_mask & ~(rst->reset_done));
		if (reset_do != 0)
			usleep(cam_reset_time * 1000 * 1000);
		cnt++;
	}

	rst->th_create = 0;
	pr_info("thread %s %d done 0x%x exit\n", tname, cnt, rst->reset_done);

	return NULL;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief camera reset run if good_mask
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t camera_reset_init(void)
{
	int32_t ret = 0;
	int32_t reset_mask;

	if (cam_resetmask == 0)
		return 0;

	if (cam_goodmask < 0)
		return 0;

	reset_mask = vflow_mask & (~cam_goodmask) & cam_resetmask;
	if (reset_mask == 0)
		return 0;

	camrst_work.reset_mask = reset_mask;
	camrst_work.reset_done = 0;
	ret = pthread_create(&camrst_work.reset_thid, NULL,
		camera_reset_thread, &camrst_work);
	if (ret < 0) {
		return ret;
	}
	camrst_work.th_create = 1;
	return ret;
}

/**
 * @NO{S10E02}
 * @ASIL{B}
 * @brief the camera reset exit
 */
static void camera_reset_exit(void)
{
	if (cam_resetmask == 0)
		return;

	if (camrst_work.th_create == 1) {
		camrst_work.th_create = 2;
		pthread_join(camrst_work.reset_thid, NULL);
	}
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

	vflow_run_exit();

	vflow_show_exit();

	if (cam_diag_run) {
		camera_diag_inject_stop();
	}

	vflow_stop_all();

	pr_info("hbn_camera_init_cfg(NULL) ...\n");
	hbn_camera_init_cfg(NULL);

	vflow_destroy_all();


	exit(ret);
}

#define CAM_FIFO_NAME "/tmp/cam_diag_test"
#define CAM_DIAG_INFO "/tmp/cam_diag_info"

static int camera_handle_key_value(char *line, char *key, char *sval, int *val)
{
	char *tmp = line;
	char sv[128], *pv, *pk = key;
	int32_t is_key = 0, vi = 0;

	if (!line || !pk)
		return -1;

	while (*tmp) {
		if (*tmp == ' ' || *tmp == '\t') {
			tmp++;
			continue;
		} else if (*tmp == '\r' || *tmp == '\n') {
			break;
		}
		if (*tmp == '=') {
			if (!is_key)
				is_key = 1;
			tmp++;
			continue;
		}
		if (!is_key) {
			*pk = *tmp;
			pk++;
		} else if (vi < (int)(sizeof(sv) - 1)) {
			sv[vi] = *tmp;
			vi++;
		}
		tmp++;
	}
	*pk = '\0';
	sv[vi] = '\0';
	pv = (is_key) ? sv : key;
	if (sval)
		strcpy(sval, pv);
	if (val) {
		if (pv[0] == '0' && (pv[1] == 'x' || pv[1] == 'X'))
			*val = strtol(pv, NULL, 16);
		else if (pv[0] >= '0' && pv[0] <= '9')
			*val = strtol(pv, NULL, 10);
	}
	return is_key;
}

#if 0
static int camera_diag_process_cmd(char *cmdline)
{
	char key[256];
	char sval[256];
	int32_t value = -1;
	int32_t ret;

	ret = camera_handle_key_value(cmdline, key, NULL, &value);
	if (ret > 0) {
		pr_info("ret %d ... key %s v 0x%X\n", ret, key, value);
		if (strncmp(key, "diag_id", 7) == 0) {
			cam_diag_fault_inject(value, 1);
		} else if (strncmp(key, "sdiag_id", 8) == 0) {
			cam_diag_soft_fault_inject(value, 1);
		} else if (strncmp(key, "diag_port", 9) == 0) {
			cam_diag_fault_inject_by_port(value, 1);
		} else if (strncmp(key, "diag_dtype", 10) == 0) {
			cam_diag_fault_inject_by_dtype(value, 1);
		} else if (strncmp(key, "clean_diag_id", 13) == 0) {
			cam_diag_fault_inject(value, 0);
		} else if (strncmp(key, "clean_sdiag_id", 14) == 0) {
			cam_diag_soft_fault_inject(value, 0);
		} else if (strncmp(key, "diag_show", 9) == 0) {
			cam_diag_show_node_info(value);
		} else if (strncmp(key, "dump", 9) == 0) {
			snprintf(sval, sizeof(sval), CAM_DIAG_INFO "%d.csv", getpid());
			//cam_diag_info_dump(sval);
		} else {
			pr_err("not support key %s v 0x%X\n", key, value);
		}
	} else {
		pr_info("help for cam diag inject:\n"
			       "echo \"diag_id=$VALUE\" > /tmp/cam_diag_test$PID\n"
			       "echo \"diag_port=$VALUE\" > /tmp/cam_diag_test$PID\n"
			       "echo \"diag_dtype=$VALUE\" > /tmp/cam_diag_test$PID\n"
			       "echo \"clean_diag_id=$VALUE\" > /tmp/cam_diag_test$PID\n");
		pr_info("current ret %d ... key %s v %d\n", ret, key, value);
	}
	return 0;
}
#endif

void cam_inj_thread(void *arg)
{
	int32_t ret, len;
	struct pollfd fdset[1];
	char buf[1024];

	snprintf(csvfile, sizeof(csvfile), CAM_DIAG_INFO "%d.csv", getpid());
	snprintf(fifo_name, sizeof(fifo_name), "%s%d", CAM_FIFO_NAME, getpid());
	mkfifo(fifo_name, 666);
	cam_diag_fifo_fd = open(fifo_name, O_RDWR | O_NONBLOCK);
	if (cam_diag_fifo_fd < 0) {
		pr_err("Open %s failed\n", fifo_name);
		pthread_exit(NULL);
		return;
	}

	fdset[0].fd = cam_diag_fifo_fd;
	fdset[0].events = POLLIN;
#if defined __linux__
	prctl(PR_SET_NAME, "cam_inj");
#else
	pthread_setname_np(0, "cam_inj");
#endif

	sleep(2);
	//cam_diag_soft_fault_inject(-1, 1);
	sleep(2);
	//cam_diag_info_dump(csvfile);
	//cam_diag_soft_fault_inject(-1, 0);
	sleep(2);
	//cam_diag_info_dump(csvfile);

	while (cam_diag_run) {
		ret = poll(fdset, 1, -1);
		if (ret == -1) {
			perror("poll");
			break;
		} else if (ret == 0) {
			pr_err("Timeout occured\n");
			continue;
		}

		if (fdset[0].revents & POLLIN) {
			len = read(cam_diag_fifo_fd, buf, sizeof(buf));
			if (len > 0) {
				pr_info("Received data: %s\n", buf);
				//camera_diag_process_cmd(buf);
			}
		} else if (fdset[0].revents & (POLLERR | POLLHUP | POLLNVAL)) {
			pr_info("Error occured on file descriptor events 0x%x\n", fdset[0].revents);
			continue;
		}
	}
	pthread_exit(NULL);
	return;
}

static int camera_diag_inject_start(void)
{
	int32_t ret;
	ret = pthread_create(&camera_inj_thid, NULL, (void *)cam_inj_thread, NULL); /*PRQA S ALL*/

	return ret;
}

static void camera_diag_inject_stop(void)
{
	cam_diag_run = 0;
	pr_info("cam_diag_run %d\n", cam_diag_run);

	if (camera_inj_thid) {
		close(cam_diag_fifo_fd);
		pr_info("unlink fifo_name %s\n", fifo_name);
		pr_info("remove csvfile %s\n", csvfile);
		unlink(fifo_name);
		remove(csvfile);
		pthread_kill(camera_inj_thid, SIGINT);
		pthread_join(camera_inj_thid, NULL);
	}
}

static void camera_ver_info_show(void)
{
	int32_t i, j, ret;
	int32_t cam_ver = 0, port_ver = 0;
	camera_handle_t cam_fd;
	char lib_name[CAMERA_MODULE_NAME_LEN];
	char lib_ver[CAMERA_VERSON_LEN_MAX];

	if (!cam_ver_info)
		return;

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (!vflow_pipe_isgood(i))
			continue;
		cam_fd = hbn_camera_get_handle(0UL, i);
		if (cam_fd <= 0U)
			continue;
		if (!cam_ver) {
			ret = hbn_camera_get_version(cam_fd, CAMERA_CAM_VERSION, lib_name, lib_ver);
			if (ret == 0) {
				pr_info("------------------------------\n");
				pr_info("\t%16s %s\n", lib_name, lib_ver);
				cam_ver = 1;
			}
		}
		port_ver = 0;
		for (j = CAMERA_SENSOR_VERSION; j < CAMERA_TXSER_VERSION; j++) {
			ret = hbn_camera_get_version(cam_fd, j, lib_name, lib_ver);
			if (ret == 0) {
				if (!port_ver) {
					pr_info("p%d:\t%16s %s\n", i, lib_name, lib_ver);
					port_ver = 1;
				} else {
					pr_info("\t%16s %s\n", lib_name, lib_ver);
				}
			}
		}
	}
	if (cam_ver)
		pr_info("------------------------------\n");
}

static void camera_diag_event_callback(cam_event_t* fault_info)
{
	if (fault_info == NULL) {
		pr_err("** camera event cb: fault_info NULL\n");
		return;
	}
	pr_info("** p%d %s event: module_id=0x%04x event_id=0x%04x status=%d\n",
		fault_info->port, (fault_info->event_type == HB_CAM_EVENT_DIAG) ? "diag" : "unknown",
		fault_info->module_id, fault_info->event_id, fault_info->status);
}

static int32_t camera_diag_event_cb_init(void)
{
	int32_t i, ret = 0;

	if (!cam_diag_event)
		return 0;

	pr_info("hbn_camera_set_event_callback() ...\n");
	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (!vflow_pipe_isgood(i))
			continue;
		ret = hbn_camera_set_event_callback(hbn_camera_get_handle(0UL, i), camera_diag_event_callback);
		if (ret < 0) {
			pr_err("hbn_camera_set_event_callback(%d) error %d\n", i, ret);
			return ret;
		}
	}

	return ret;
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
	int32_t i, loop_do;
	int32_t loop_state = 0, loop_start_cnt = 0, loop_stop_cnt = 0;
	const char *loop_desp;

	parse_opts(argc, argv);

	// TODO: add more.
	pr_info("%s start\n", TARGET);

	ret = vflow_init_all();
	if (ret < 0) {
		pr_err("vflow_init_all() error %d\n", ret);
		return ret;
	}

	pr_info("hbn_camera_init_cfg(%s) ...\n", cam_cfg_file);
	ret = hbn_camera_init_cfg(cam_cfg_file);
	if (ret < 0) {
		pr_err("hbn_camera_init_cfg(%s) error %d\n", cam_cfg_file, ret);
		vflow_destroy_all();
		return ret;
	} else if (ret > 0) {
		pr_info("hbn_camera_init_cfg(%s) good 0x%x\n", cam_cfg_file, ret);
		cam_goodmask = ret;
	}

	ret = camera_diag_event_cb_init();
	if (ret < 0) {
		pr_err("camera_diag_event_cb_init() error %d\n", ret);
		hbn_camera_init_cfg(NULL);
		vflow_destroy_all();
		return ret;
	}

	camera_ver_info_show();

	ret = vflow_start_all();
	if (ret < 0) {
		pr_err("vflow_start_all() error %d\n", ret);
		hbn_camera_init_cfg(NULL);
		vflow_destroy_all();
		return ret;
	}

	if (cam_diag_run) {
		camera_diag_inject_start();
	}

	ret = vflow_show_init();
	if (ret < 0) {
		pr_err("vflow_show_init() error %d\n", ret);
		vflow_stop_all();
		hbn_camera_init_cfg(NULL);
		vflow_destroy_all();
		return ret;
	}

	ret = vflow_run_init();
	if (ret < 0) {
		pr_err("vflow_run_init() error %d\n", ret);
		vflow_show_exit();
		vflow_stop_all();
		hbn_camera_init_cfg(NULL);
		vflow_destroy_all();
		return ret;
	}

	ret = camera_reset_init();
	if (ret < 0) {
		pr_err("camera_reset_init() error %d\n", ret);
		vflow_run_exit();
		vflow_show_exit();
		vflow_stop_all();
		hbn_camera_init_cfg(NULL);
		vflow_destroy_all();
		return ret;
	}

	/* signal init */
	signal(SIGINT, intHandler);

	/* sleep for run_time */
	while (check_end()) {
		/* loop start-stop test if need */
		if (cam_loopmask != 0) {
			loop_do = 0;
			if (loop_state == 0) {
				loop_stop_cnt++;
				if (loop_stop_cnt > cam_loopstop_time) {
					loop_stop_cnt = 0;
					loop_do = 1;
				}
			} else {
				loop_start_cnt++;
				if (loop_start_cnt > cam_loopstart_time) {
					loop_start_cnt = 0;
					loop_do = 1;
				}
			}
			if (loop_do != 0) {
				for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
					if (!vflow_pipe_isgood(i))
						continue;
					if ((cam_loopmask & (0x1 << i)) == 0)
						continue;
					if (loop_state == 0) {
						loop_desp = (cam_looptype) ? "hbn_vflow_stop" : "hbn_camera_stop";
						pr_info("%s(%d) ...\n", loop_desp, i);
						if (cam_looptype)
							ret = hbn_vflow_stop(vflow_fd[i]);
						else
							ret = hbn_camera_stop(hbn_camera_get_handle(0UL, i));
					} else {
						loop_desp = (cam_looptype) ? "hbn_vflow_start" : "hbn_camera_start";
						pr_info("%s(%d) ...\n", loop_desp, i);
						if (cam_looptype)
							ret = hbn_vflow_start(vflow_fd[i]);
						else
							ret = hbn_camera_start(hbn_camera_get_handle(0UL, i));
					}
					if (ret < 0) {
						pr_info("%s(%d) ret %d\n", loop_desp, i, ret);
					}
				}
				loop_state = (1 - loop_state);
				if (((loop_state == 0) && (cam_loopstop_time ==0)) ||
					((loop_state == 1) && (cam_loopstart_time ==0)))
					continue;
			}
		}
		sleep(1);
	}

	camera_reset_exit();

	vflow_run_exit();

	vflow_show_exit();

	if (cam_diag_run) {
		camera_diag_inject_stop();
	}

	vflow_stop_all();

	pr_info("hbn_camera_init_cfg(NULL) ...\n");
	hbn_camera_init_cfg(NULL);

	vflow_destroy_all();

	ret = vflow_run_result();

	pr_info("%s end %d --> %s\n", TARGET, ret, (ret) ? "FAILED" : "PASS");
	return ret;
}
