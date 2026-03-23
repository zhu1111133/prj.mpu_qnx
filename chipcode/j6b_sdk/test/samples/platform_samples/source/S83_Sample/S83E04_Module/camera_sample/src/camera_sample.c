/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_sample.c
 *
 * @NO{S83E04}
 * @ASIL{B}
 */

#define pr_fmt(fmt)		"[camera_sample]:" fmt

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <getopt.h>
#include <time.h>
#include <signal.h>
#include <string.h>
#include <pthread.h>
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vpm_common.h"
#include "hb_vio_interface.h"
#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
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
#define TARGET		"camera_sample"
#endif

/**
 * @def VERSION
 * this target bin version string
 */
#ifndef VERSION
#define VERSION		"0.0.1"
#endif
#define HB_CAM_PIPELINE_MAX 24u

/**
 * global variables
 */
time_t run_time = -1;
time_t end_time = 0;
const char *cam_cfg_file = "./hb_j6dev.json";
int32_t cam_resetmask = 0;
int32_t cam_reset_time = 1;
int32_t cam_reset_max = -1;
int32_t cam_goodmask = -1;
typedef struct camrst_work_s {
	pthread_t reset_thid;
	int32_t th_create;
	int32_t reset_mask;
	int32_t reset_done;
} camrst_work_t;
camrst_work_t camrst_work = { 0 };
int32_t cam_diag_event = 0;
const char *vio_cfg_file = "./vpm_config.json";
int32_t vflow_pipe = 0;
int32_t vflow_mask = 0;
int32_t vflow_tbit = 0;
int32_t vflow_type = (0x1 << HB_VIO_CIM_RAW_DATA);
int32_t vflow_type_pipe[HB_CAM_PIPELINE_MAX] = { 0 };
int32_t vflow_timeout = 0;
int32_t vflow_dump = 0;
int32_t vflow_dmax = 0;
int32_t vflow_dadd = 0;
int32_t vflow_log = 1;

#define FPS_TIMER_MS (1000)

enum vflow_log_e {
	VFLOW_LOG_FPS,
	VFLOW_LOG_GET,
	VFLOW_LOG_INFO,
	VFLOW_LOG_DETAIL,
	VFLOW_LOG_SHOW,
};
typedef struct vflow_work_s {
	pthread_t flow_thid;
	int32_t th_create;
	int32_t flow_id;
	int32_t flow_type;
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
const char *vio_types[HB_VIO_DATA_TYPE_MAX] = {
	"DS0",
	"DS1",
	"DS2",
	"DS3",
	"DS4",
	"US",
	"PYM_FB",
	"PYM_DATA",
	"SIF_DATA",
	"SIF_RAW",
	"SIF_YUV",
	"ISP_YUV",
	"GDC",
	"GDC1",
	"IARWB",
	"GDC_FB",
	"GDC1_FB",
	"PYM_LAYER",
	"MD_DATA",
	"ISP_RAW",
	"PYM_COMM",
	"PYM_DATA_V2",
	"PYM_DATA_V3",
	"CIM_FB",
	"CIM_RAW",
	"CIM_YUV",
	"CIM_ROI",
	"EMBED_DATA",
	"EMBED_INFO",
};
const CAM_DATA_TYPE_E cam_type[] = {
	HB_CAM_RAW_DATA,
	HB_CAM_YUV_DATA,
	HB_CAM_ROI_DATA,
	HB_CAM_EMB_DATA,
	HB_CAM_EMB_INFO,
};
const char *vio_filetypes[HB_VIO_DATA_TYPE_MAX] = {
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"raw",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"raw",
	"yuv",
	"yuv",
	"yuv",
	"yuv",
	"raw",
	"yuv",
	"roi",
	"emb",
	"einfo",
};
vflow_work_t vflow_works[HB_CAM_PIPELINE_MAX][HB_VIO_DATA_TYPE_MAX] = { 0 };
typedef union vflow_data_s {
	hb_vio_buffer_t vio_buf;
	pym_buffer_v3_t pym_v3_buf;
	embed_data_info_t embed_info;
} vflow_data_t;
typedef union vflow_img_s {
	vflow_data_t data;
	uint32_t type;
} vflow_img_t;

#ifdef ENABLE_HBPLAYER
int32_t vflow_show = 0;
int32_t vflow_show_port = 0;
tool_event_t *vflow_show_event;
#endif

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief pring the version info of this program
 */
static void print_version(void)
{
	pr_raw("%s version %s\n", TARGET, VERSION);
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief pring the usage info of this program
 */
static void print_usage(void)
{
	pr_raw("Usage: %s [-c/-v/-p/-M/-t/-d/-s/-l/-r/-E/-V/-h]\n", TARGET);
	pr_raw("  -c --cam_config    camera config json file path\n");
	pr_raw("  -e --cam_reset     camera reset enable with mask,loop_time\n");
	pr_raw("  -v --vio_config    vio config json file path\n");
	pr_raw("  -p --vflow_pipe    vio pipe number, default auto\n");
	pr_raw("  -M --vflow_mask    vio pipe mask, default auto\n");
	pr_raw("  -t --type          enable datatype: #/b#/#p#/b#p#, b-bit, p-pipe\n");
	pr_raw("  -d --dump          enable dump: >0 as count, <0 as add\n");
#ifdef ENABLE_HBPLAYER
	pr_raw("  -s --show          enable hbplayer show for frame: 1 for every\n");
	pr_raw("  -S --show_port     enable hbplayer show with port: 0 as default\n");
#endif
	pr_raw("  -l --log           enable log info show: b0-fps,b1-get,b2-info,b3-detail,b4-show\n");
	pr_raw("  -r --run_time      time second to run, 0 forever\n");
	pr_raw("  -E --diag_event    set event callback of diag\n");
	pr_raw("  -V --version       get the version info\n");
	pr_raw("  -h --help          show this help tips\n");
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief parse the input opts from command
 *
 * @param[in] argc: the arg count to parse
 * @param[in] argv: the arg list to parse
 */
static void parse_opts(int32_t argc, char *argv[])
{
	int32_t cmd_ret;
	int32_t s_pipe = 0, e_pipe = 0, s_bit, e_bit, m_bit, i;
        char *p_pipe, *p_bit, *p_next;
	char *s;
	const char short_options[] =
		"c:e:"
		"v:p:M:t:d:"
#ifdef ENABLE_HBPLAYER
		"s:S:"
#endif
		"l:"
		"r:EVh";
	const struct option long_options[] = {
		{"cam_config", 1, 0, 'c'},
		{"cam_reset", 1, 0, 'e'},
		{"vio_config", 1, 0, 'v'},
		{"pipe", 1, 0, 'p'},
		{"mask", 1, 0, 'M'},
		{"type", 1, 0, 't'},
		{"dump", 1, 0, 'd'},
#ifdef ENABLE_HBPLAYER
		{"show", 1, 0, 's'},
		{"show_port", 1, 0, 'S'},
#endif
		{"log", 1, 0, 'l'},
		{"run_time", 1, 0, 'r'},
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
		case 'c':
			if (strlen(optarg) == 0 || optarg[0] == '#')
				cam_cfg_file = NULL;
			else
				cam_cfg_file = optarg;
			pr_info("cam_cfg_file = %s\n", cam_cfg_file);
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
			p_pipe = strchr(optarg, 'p');
			p_bit = strchr(optarg, 'b');
			if (p_pipe != NULL) {
				s_pipe = strtol(&p_pipe[1], &p_next, 0);
				if ((p_next != NULL) && (*p_next == '-')) {
					e_pipe = strtol(&p_next[1], NULL, 0);
					if ((e_pipe == 0) || (e_pipe >= (int32_t)HB_CAM_PIPELINE_MAX))
						e_pipe = HB_CAM_PIPELINE_MAX - 1;
				} else {
					e_pipe = s_pipe;
				}
			}
			if (p_bit != NULL) {
				s_bit = strtol(&p_bit[1], &p_next, 0);
				if ((p_next != NULL) && (*p_next == '-')) {
					e_bit = strtol(&p_next[1], NULL, 0);
					if ((e_bit == 0) || (e_bit >= HB_VIO_DATA_TYPE_MAX))
						e_bit = HB_VIO_DATA_TYPE_MAX - 1;
				} else {
					e_bit = s_bit;
				}
				m_bit = 0;
				for (i = s_bit; i <= e_bit; i++)
					m_bit = (0x1 << i);
			}
			if ((p_pipe == NULL) && (p_bit == NULL)) {
				vflow_type = strtol(optarg, NULL, 0);
				pr_info("vflow_type = 0x%x\n", vflow_type);
			} else if ((p_pipe != NULL) && (p_bit != NULL)) {
				for (i = s_pipe; i <= e_pipe; i++) {
					vflow_type_pipe[i] |= m_bit;
					pr_info("vflow_type_pipe[%d]|0x%x = 0x%x\n", i, m_bit, vflow_type_pipe[i]);
				}
			} else if (p_pipe != NULL) {
				for (i = s_pipe; i <= e_pipe; i++) {
					vflow_type_pipe[i] = strtol(optarg, NULL, 0);
					pr_info("vflow_type_pipe[%d] = 0x%x\n", i, vflow_type_pipe[i]);
				}
			} else  {
				if (vflow_tbit == 0) {
					vflow_type = m_bit;
					vflow_tbit = 1;
					pr_info("vflow_type = 0x%x\n", vflow_type);
				} else {
					vflow_type |= m_bit;
					pr_info("vflow_type|0x%x = 0x%x\n", m_bit, vflow_type);
				}
			}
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
		case 'r':
			run_time = atoi(optarg);
			end_time = time(NULL) + run_time;
			pr_info("run_time = %ld\n", run_time);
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
 * @NO{S83E04}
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
 * @NO{S83E04}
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
 * @NO{S83E04}
 * @ASIL{B}
 * @brief check if the type of pipe is enable?
 *
 * @return 1:enable to run, 0:disable
 */
static int32_t vflow_pipe_type_isenable(int32_t pipe, int32_t type)
{
	int32_t i;

	if (pipe < 0) {
		if (vflow_type != 0)
			return 1;
		for (i = 0; i < (int32_t)HB_CAM_PIPELINE_MAX; i++) {
			if (vflow_type_pipe[i] != 0)
				return 1;
		}
		return 0;
	}

	if (pipe < (int32_t)HB_CAM_PIPELINE_MAX) {
		if (vflow_type_pipe[pipe] != 0)
			return  ((vflow_type_pipe[pipe] & (0x1 << type)) != 0) ? 1 : 0;
		else
			return  ((vflow_type & (0x1 << type)) != 0) ? 1 : 0;
	}
	return 0;
}

/**
 * @NO{S83E04}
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
 * @NO{S83E04}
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
 * @NO{S83E04}
 * @ASIL{B}
 * @brief vflow show with hbplayer tool exit
 *
 * @param[in] vfw: the vflow work struct
 * @param[in] img: the img struct to show info
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_show_img(vflow_work_t *vfw, vflow_img_t *img)
{
	int32_t ret = 0;

#ifdef ENABLE_HBPLAYER
	pic_info_t sinfo = { 0 };
	const char *ntype = "unknown";
	uint64_t size = 0;
	image_info_t *info;
	address_info_t *addr;
	uint32_t plane_cnt, i;
	void *plane_addr[HB_VIO_BUFFER_MAX_PLANES];
	uint64_t plane_size[HB_VIO_BUFFER_MAX_PLANES];

	if ((vfw == NULL) || (img == NULL))
		return -1;
	if (vflow_show_event == NULL)
		return 0;

	uint32_t type = img->type;

	if (type == HB_VIO_EMBED_INFO) {
		return 0;
	} else {
		if (type == HB_VIO_PYM_DATA_V3) {
			info = &img->data.pym_v3_buf.pym_img_info;
			addr = &img->data.pym_v3_buf.ds_out[0];
		} else {
			info = &img->data.vio_buf.img_info;
			addr = &img->data.vio_buf.img_addr;
		}
		plane_cnt = info->planeCount;
		for (i = 0u; i < info->planeCount; i++) {
			plane_addr[i] = addr->addr[i];
			plane_size[i] = (uint64_t)addr->stride_size * (uint64_t)addr->height;
			if (i > 0)
				plane_size[i] = plane_size[i] / 2;
			size += plane_size[i];
		}
	}
	if (size == 0u) {
		return 0;
	}

	sinfo.pipe_id = vfw->flow_id;
	sinfo.frame_id = info->frame_id;
	sinfo.width = addr->width;
	sinfo.height = addr->height;
	sinfo.stride =  addr->stride_size;
	if (strcmp(vio_filetypes[type], "yuv") == 0) {
		/* yuv */
		sinfo.type = YUV_DATA;
		sinfo.frame_id = info->frame_id;
		sinfo.format = YUVNV12;
		ntype = "yuv420";

		if ((plane_cnt < 2) ||
			(plane_addr[0] == NULL) || (plane_addr[1] == NULL) ||
			(plane_size[0] == 0) || (plane_size[1] == 0)) {
			pr_err("%s flow%d format 0x%x yuv frame %d buf error: %d plane: %p/0x%lx %p/0x%lx\n",
				__func__, vfw->flow_id, info->img_format, info->frame_id, plane_cnt,
				plane_addr[0], plane_size[0], plane_addr[1], plane_size[1]);
			return -1;
		}
		size = plane_size[0] + plane_size[1];
		ret = hb_tool_send_yuv_pic(vflow_show_event, &sinfo,
			plane_addr[0], plane_size[0], plane_addr[1], plane_size[1], NULL, 0);
	} else {
		/* raw */
		sinfo.type = RAW_DATA;
		sinfo.format = RAW_12;
		ntype = "raw12";

		if ((plane_cnt < 1) ||
			(plane_addr[0] == NULL) || (plane_size[0] == 0)) {
			pr_err("%s flow%d format 0x%x raw frame %d buf error: %d plane: %p/0x%lx\n",
				__func__, vfw->flow_id, info->img_format, info->frame_id, plane_cnt,
				plane_addr[0], plane_size[0]);
			return -1;
		}
		size = plane_size[0];
		ret = hb_tool_send_raw_pic(vflow_show_event, &sinfo,
			plane_addr[0], plane_size[0], NULL, 0);
	}

	if (vfw->flow_log & (0x1 << VFLOW_LOG_SHOW)) {
		if (ret == 0)
			pr_info("send %s flow%d f%d: %dx%d size %lu\n",
				ntype, sinfo.pipe_id, sinfo.frame_id, sinfo.width, sinfo.height, size);
		else
			pr_err("send %s flow%d f%d: %dx%d size %lu error %d\n",
				ntype, sinfo.pipe_id, sinfo.frame_id, sinfo.width, sinfo.height, size, ret);
	}
#endif

	return ret;
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief vflow pipe valid mask get to vflow_mask
 */
static void vflow_mask_autoget(void)
{
	uint32_t i;

	if (vflow_mask != 0)
		return;
	if (vflow_pipe != 0) {
		vflow_mask = (0x1 << vflow_pipe) - 1;
		return;
	}

	/**
	 * Note: prohibition of use in app.
	 *       only for convenient use of sample test use.
	 **/
	extern void* g_pipeline[HB_CAM_PIPELINE_MAX];
	for (i = 0u; i < HB_CAM_PIPELINE_MAX; i++) {
		if (g_pipeline[i] != NULL) {
			vflow_pipe++;
			vflow_mask |= (0x1 << i);
		}
	}
	if (cam_goodmask) {
		pr_info("  auto get %d pipe mask 0x%x good 0x%x\n", vflow_pipe, vflow_mask, cam_goodmask);
		//vflow_mask &= cam_goodmask;
	} else {
		pr_info("  auto get %d pipe mask 0x%x\n", vflow_pipe, vflow_mask);
	}
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief vflow pipe is valid?
 *
 * @return 0:No, 1:Yes
 */
static int32_t vflow_pipe_isvalid(int32_t pipe)
{
	if (cam_goodmask != -1)
		return ((cam_goodmask & (0x1 << pipe))) ? 1 : 0;
	else
		return (vflow_mask & (0x1 << pipe)) ? 1 : 0;
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief vflow pipe is valid?
 *
 * @return 0:No, 1:Yes
 */
static int32_t vflow_pipe_good(int32_t pipe)
{
	return (vflow_mask & (0x1 << pipe)) ? 1 : 0;
}


/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief vflow start
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_start_all(void)
{
	int32_t ret = 0;
	uint32_t i;

	if (vio_cfg_file == NULL)
		return ret;

	for (i = 0; i < HB_CAM_PIPELINE_MAX; i++) {
		if (vflow_pipe_isvalid(i)) {
			pr_info("hb_vio_start_pipeline(%d) ...\n", i);
			ret = hb_vio_start_pipeline(i);
			if (ret < 0) {
				while (i > 0) {
					i--;
					if (vflow_pipe_isvalid(i))
						(void)hb_vio_stop_pipeline(i);
				}
				break;
			}
		}
	}
	return ret;
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief vflow stop
 *
 * @return 0:Sucess, <0:Failure
 */
static void vflow_stop_all(void)
{
	uint32_t i;
	if (vio_cfg_file == NULL)
		return;

	for (i = 0; i < HB_CAM_PIPELINE_MAX; i++) {
		if (vflow_pipe_isvalid(i)) {
			pr_info("hb_vio_stop_pipeline(%d) ...\n", i);
			(void)hb_vio_stop_pipeline(i);
		}
	}
}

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
	return (ts / 1000000000ul);
}
static inline uint64_t ts2us(uint64_t ts)
{
	return ((ts % 1000000000ul) / 1000ul);
}
static inline uint64_t ts_diff(uint64_t ts_a, uint64_t ts_b)
{
	return (ts_b - ts_a);
}
#endif

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief the vio img info to get
 *
 * @param[in] vfw: the vflow work struct
 * @param[in] img: the img struct to show info
 */
static int32_t vflow_img_get(vflow_work_t *vfw, vflow_img_t *img)
{
	int32_t ret;
	int32_t flow_id = vfw->flow_id;
	uint32_t type = (uint32_t)vfw->flow_type;
	const char *gfun_name;

	if (type >= HB_VIO_CIM_RAW_DATA && type <= HB_VIO_EMBED_INFO) {
		gfun_name = "hb_cam_get_data";
		ret = hb_cam_get_data(flow_id, cam_type[type - HB_VIO_CIM_RAW_DATA], &img->data);
	} else if (type < HB_VIO_DATA_TYPE_MAX){
		gfun_name = "hb_vio_get_data";
		ret = hb_vio_get_data(flow_id, (VIO_DATA_TYPE_E)type, &img->data);
	} else {
		pr_err("flow %d,error vio type%d\n", flow_id, type);
		vfw->frame_err++;
		return -HB_VIO_INVALID_DATATYPE;
	}
	if (ret < 0) {
		pr_err("%s(%d, %d:%s) error %d\n", gfun_name, flow_id, type, vio_types[type], ret);
		vfw->frame_err++;
		return ret;
	}
	img->type = type;

	return ret;
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief the vio img info to free
 *
 * @param[in] vfw: the vflow work struct
 * @param[in] img: the img struct to show info
 */
static void vflow_img_free(vflow_work_t *vfw, vflow_img_t *img)
{
	int32_t flow_id = vfw->flow_id;
	uint32_t type = img->type;

	if (type >= HB_VIO_CIM_RAW_DATA && type <= HB_VIO_EMBED_INFO) {
		(void)hb_cam_free_data(flow_id, cam_type[type - HB_VIO_CIM_RAW_DATA], &img->data);
	} else if (type <= HB_VIO_IPU_US_DATA) {
		(void)hb_vio_free_ipubuf(flow_id, &img->data.vio_buf);
	} else {
		switch (type) {
		case HB_VIO_ISP_YUV_DATA:
		case HB_VIO_ISP_RAW_DATA:
			(void)hb_vio_free_ispbuf(flow_id, &img->data.vio_buf);
			break;
		case HB_VIO_GDC_DATA:
		case HB_VIO_GDC1_DATA:
		case HB_VIO_GDC_FEEDBACK_SRC_DATA:
		case HB_VIO_GDC1_FEEDBACK_SRC_DATA:
			(void)hb_vio_free_gdcbuf(flow_id, &img->data.vio_buf);
			break;
		case HB_VIO_PYM_FEEDBACK_SRC_DATA:
		case HB_VIO_PYM_DATA:
		case HB_VIO_PYM_LAYER_DATA:
		case HB_VIO_PYM_COMMON_DATA:
		case HB_VIO_PYM_DATA_V2:
		case HB_VIO_PYM_DATA_V3:
		default:
			(void)hb_vio_free_pymbuf(flow_id, (VIO_DATA_TYPE_E)type, &img->data);
		}
	}
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief the vio img info to show
 *
 * @param[in] vfw: the vflow work struct
 * @param[in] img: the img struct to show info
 * @param[out] id: the img frame id to store
 * @param[out] ts: the img frame timestamp to store
 * @param[out] w: the img frame width to store
 * @param[out] h: the img frame height to store
 */
static void vflow_img_baseinfo(vflow_work_t *vfw, vflow_img_t *img, uint32_t *id, uint64_t *ts, uint32_t *w, uint32_t *h)
{
	uint32_t type = img->type;

	if (type == HB_VIO_EMBED_INFO) {
		*id = img->data.embed_info.frame_id;
		*ts = img->data.embed_info.time_stamp;
		*w = img->data.embed_info.width;
		*h = img->data.embed_info.height;
	} else if (type == HB_VIO_PYM_DATA_V3) {
		*id = img->data.pym_v3_buf.pym_img_info.frame_id;
		*ts = img->data.pym_v3_buf.pym_img_info.time_stamp;
		*w = img->data.pym_v3_buf.ds_out[0].width;
		*h = img->data.pym_v3_buf.ds_out[0].height;
	} else {
		*id = img->data.vio_buf.img_info.frame_id;
		*ts = img->data.vio_buf.img_info.time_stamp;
		*w = img->data.vio_buf.img_addr.width;
		*h = img->data.vio_buf.img_addr.height;
	}
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief the vio img info to show
 *
 * @param[in] vfw: the vflow work struct
 * @param[in] img: the img struct to show info
 */
static void vflow_img_info(vflow_work_t *vfw, vflow_img_t *img)
{
	uint32_t type = img->type;
	image_info_t *info;
	embed_data_info_t *einfo;

	if (type == HB_VIO_EMBED_INFO) {
		einfo = &img->data.embed_info;
		pr_info("[%ld.%06ld] flow%d:%s f%d: exp %d temp %d ts %lu.%03lu.%03lu\n",
		einfo->tv.tv_sec, einfo->tv.tv_usec, vfw->flow_id, vio_types[vfw->flow_type],
		einfo->frame_count, einfo->exposure, einfo->temperature,
		ts2s(einfo->time_stamp), ts2us(einfo->time_stamp) / 1000UL, ts2us(einfo->time_stamp) % 1000UL);
		return;
	}

	if (type == HB_VIO_PYM_DATA_V3)
		info = &img->data.pym_v3_buf.pym_img_info;
	else
		info = &img->data.vio_buf.img_info;
	pr_info("[%ld.%06d] flow%d:%s f%d: buffer %d format %d ts %lu.%03lu.%03lu\n",
		info->tv.tv_sec, info->tv.tv_usec, vfw->flow_id, vio_types[vfw->flow_type],
		info->frame_id, info->buf_index, info->img_format,
		ts2s(info->time_stamp), ts2us(info->time_stamp) / 1000UL, ts2us(info->time_stamp) % 1000UL);
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief the vio img detail to show
 *
 * @param[in] vfw: the vflow work struct
 * @param[in] img: the img struct to show info
 */
static void vflow_img_detail(vflow_work_t *vfw, vflow_img_t *img)
{
	uint32_t i;
	uint32_t type = img->type;
	image_info_t *info;
	embed_data_info_t *einfo;
	address_info_t *addr;

	if (type == HB_VIO_EMBED_INFO) {
		einfo = &img->data.embed_info;
		pr_info("    flow%d:%s f%d: %dx%d exp %d temp %d state %d\n",
			vfw->flow_id, vio_types[vfw->flow_type],
			einfo->frame_count, einfo->width, einfo->height, einfo->exposure, einfo->temperature,
			einfo->check_state);
		for (i = 0u; i < einfo->num_exp; i++) {
			pr_info("    flow%d:%s f%d: exp %d: %d\n",
				vfw->flow_id, vio_types[vfw->flow_type], einfo->frame_count, i, einfo->exposures[i]);
		}
		for (i = 0u; i < einfo->num_temp; i++) {
			pr_info("    flow%d:%s f%d: temp %d: %d\n",
				vfw->flow_id, vio_types[vfw->flow_type], einfo->frame_count, i, einfo->temperatures[i]);
		}
		return;
	}

	if (type == HB_VIO_PYM_DATA_V3) {
		info = &img->data.pym_v3_buf.pym_img_info;
		addr = &img->data.pym_v3_buf.ds_out[0];
	} else {
		info = &img->data.vio_buf.img_info;
		addr = &img->data.vio_buf.img_addr;
	}

	pr_info("    flow%d:%s f%d: %dx%d stride %d froamt %d plane %d\n",
		vfw->flow_id, vio_types[vfw->flow_type],
		info->frame_id, addr->width, addr->height, addr->stride_size,
		info->img_format, info->planeCount);
	for (i = 0u; i < info->planeCount; i++) {
		pr_info("    flow%d:%s f%d: plane %d: fd %d vaddr %p paddr 0x%lx\n",
			vfw->flow_id, vio_types[vfw->flow_type],
			info->frame_id, i, addr->fd[i],
			addr->addr[i], addr->paddr[i]);
	}
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief the vio img dump to file
 *
 * @param[in] filename: the file namt to dump to
 * @param[in] img: the img struct to dump from
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_img_dump(char *filename, vflow_img_t *img)
{
	FILE *fd;
	uint64_t size = 0u;
	char *buffer;
	uint32_t i;
	image_info_t *info;
	embed_data_info_t *einfo;
	address_info_t *addr;
	uint32_t plane_cnt;
	void *plane_addr[HB_VIO_BUFFER_MAX_PLANES];
	uint32_t plane_size[HB_VIO_BUFFER_MAX_PLANES];

	if (!img || !filename)
		return -1;

	uint32_t type = img->type;

	if (type == HB_VIO_EMBED_INFO) {
		einfo = &img->data.embed_info;
		plane_cnt = 1u;
		plane_addr[0] = einfo;
		plane_size[0] = sizeof(embed_data_info_t);
		size = plane_size[0];
	} else {
		if (type == HB_VIO_PYM_DATA_V3) {
			info = &img->data.pym_v3_buf.pym_img_info;
			addr = &img->data.pym_v3_buf.ds_out[0];
		} else {
			info = &img->data.vio_buf.img_info;
			addr = &img->data.vio_buf.img_addr;
		}
		plane_cnt = info->planeCount;
		for (i = 0u; i < info->planeCount; i++) {
			plane_addr[i] = addr->addr[i];
			plane_size[i] = addr->stride_size * addr->height;
			if (i > 0)
				plane_size[i] = plane_size[i] / 2;
			size += plane_size[i];
		}
	}

	if ((plane_cnt == 0u) || (size == 0u))
		return 0;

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
	for (i = 0u; i < plane_cnt; i++) {
		memcpy(&buffer[size], plane_addr[i], plane_size[i]);
		size += plane_size[i];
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

	ret = hb_cam_get_status(flow_id, &status);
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
		ret = hb_cam_reset(flow_id);
		if (ret < 0) {
			pr_info("hbn_camera_reset(%d) ret %d\n", flow_id, ret);
		}
	}
}


/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief the vio frame work thread
 *
 * @param[in] vfw: the vflow work struct
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_frame_do(vflow_work_t *vfw)
{
	int32_t ret, dump = 0;
	vflow_img_t img = { 0 };
	int32_t flow_id = vfw->flow_id;
	uint32_t type = (uint32_t)vfw->flow_type;
	char dump_name[128];
	int32_t tsdiff = 0;
	uint32_t id = 0u, w = 0u, h = 0u;
	uint64_t tslast = 0ul, ts = 0ul;

	/* get */
	ret = vflow_img_get(vfw, &img);
	if (ret < 0) {
		vfw->frame_err++;
		camera_reset_do(vfw->flow_id);
		return ret;
	}

	/* base info */
	vflow_img_baseinfo(vfw, &img, &id, &ts, &w, &h);
	vfw->frame_cntall++;
	vfw->frame_cntfps++;
	tslast = (vfw->ts_last) ? vfw->ts_last : ts;
	vfw->ts_last = ts;

	/* get show */
	if (vfw->flow_log & (0x1 << VFLOW_LOG_GET)) {
		tsdiff = ts_diff(tslast, ts);
		pr_info("camera flow%d:t%d-%s get: ts %lu.%06lu (+%d %.3fms) id %d\n",
			flow_id, type, vio_types[type], ts2s(ts), ts2us(ts),
			tsdiff, (ts2us(tsdiff) / 1000.0), id);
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
			snprintf(dump_name, sizeof(dump_name), "p%d_cam_%s_%dx%d_d%d_f%u_t%lu.%lu.%s",
				vfw->flow_id, vio_types[type], w, h,
				vfw->frame_dump, id, ts2s(ts), ts2us(ts), vio_filetypes[type]);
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
	vflow_img_free(vfw, &img);

	return ret;
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief the vio frame work thread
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

	if ((vfw == NULL) || ((uint32_t)vfw->flow_id >= HB_CAM_PIPELINE_MAX)) {
		return NULL;
	}

	snprintf(tname, sizeof(tname), "cam%d:%s", vfw->flow_id, vio_types[vfw->flow_type]);

	pthread_setname_np(0, tname);

	pr_info("thread %s work\n", tname);
	gettimeofday(&last, NULL);
	while (check_end() && (vfw->th_create <= 1)) {
		if (!vflow_pipe_isvalid(vfw->flow_id)) {
			if (good == 1) {
				pr_info("camera flow%d:o%d-%s not good: break\n",
					vfw->flow_id, vfw->flow_type, vio_types[vfw->flow_type]);
				good = 0;
			}
			usleep(50 * 1000);
			continue;
		}
		if (good == 0) {
			pr_info("camera flow%d:o%d-%s as good: continue\n",
				vfw->flow_id, vfw->flow_type, vio_types[vfw->flow_type]);
			good = 1;
		}
		ret = vflow_frame_do(vfw);
		if (ret < 0) {
			/* exit if type is not support */
			if ((ret == (-HB_VIO_VIN_TYPE_MISSMATCH)) || (ret == (-HB_VIO_INVALID_DATATYPE))) {
				pr_err("camera flow%d:t%d-%s type mismatch\n",
					vfw->flow_id, vfw->flow_type, vio_types[vfw->flow_type]);
				break;
			}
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
				pr_info("camera flow%d:t%d-%s frame %d: fps %.2f\n",
					vfw->flow_id, vfw->flow_type, vio_types[vfw->flow_type],
					vfw->frame_cntall, fps);
		}
	}

	vfw->th_create = 0;
	pr_info("thread %s exit\n", tname);

	return NULL;
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief vflow run if vio enable
 *
 * @return 0:Sucess, <0:Failure
 */
static void vflow_run_exit(void)
{
	uint32_t i, j;
	vflow_work_t *vfw;

	if ((vio_cfg_file == NULL) || (!vflow_pipe_type_isenable(-1, 0)))
		return;

	for (i = 0u; i < HB_CAM_PIPELINE_MAX; i++) {
		if (!vflow_pipe_isvalid(i))
			continue;
		for (j = 0; j < HB_VIO_DATA_TYPE_MAX; j++) {
			if (!vflow_pipe_type_isenable(i, j))
				continue;
			vfw = &vflow_works[i][j];
			if (vfw->th_create == 1) {
				vfw->th_create = 2;
				pthread_join(vfw->flow_thid, NULL);
			}
		}
	}
}


/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief vflow run if vio enable
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_run_init(void)
{
	int32_t ret = 0;
	uint32_t i, j;
	vflow_work_t *vfw;

	if ((vio_cfg_file == NULL) || (!vflow_pipe_type_isenable(-1, 0)))
		return ret;

	for (i = 0u; i < HB_CAM_PIPELINE_MAX; i++) {
		if (!vflow_pipe_good(i))
			continue;
		for (j = 0; j < HB_VIO_DATA_TYPE_MAX; j++) {
			if (!vflow_pipe_type_isenable(i, j))
				continue;
			vfw = &vflow_works[i][j];
			vfw->flow_id = i;
			vfw->flow_type = j;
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
	return ret;
}

/**
 * @NO{S83E04}
 * @ASIL{B}
 * @brief vflow run result get
 *
 * @return 0:Sucess, <0:Failure
 */
static int32_t vflow_run_result(void)
{
	int32_t ret = 0;
	uint32_t i, j;
	vflow_work_t *vfw;

	if ((vio_cfg_file == NULL) || (!vflow_pipe_type_isenable(-1, 0)))
		return ret;

	for (i = 0u; i < HB_CAM_PIPELINE_MAX; i++) {
		if (!vflow_pipe_isvalid(i))
			continue;
		for (j = 0; j < HB_VIO_DATA_TYPE_MAX; j++) {
			if (!vflow_pipe_type_isenable(i, j))
				continue;
			vfw = &vflow_works[i][j];
			if (vfw->frame_err > 0) {
				pr_err("camera flow%d:t%d-%s error %d\n",
					i, j, vio_types[j], vfw->frame_err);
				ret--;
			}
		}
	}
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
	int32_t ret, reset_do, cnt = 0;
	uint32_t i;
	struct timeval last;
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
	pr_info("thread %s work, reset_do = %#x, cam_reset_max = %d\n", tname, reset_do, cam_reset_max);
	while (check_end() && (rst->th_create <= 1) && (reset_do != 0) && ((cam_reset_max < 0) || (cnt < cam_reset_max))) {
		for (i = 0; i < HB_CAM_PIPELINE_MAX; i++) {
			if ((reset_do & 0x1) != 0) {
				/* do reset */
				pr_info("hb_cam_reset(%d) %d ...\n", i, cnt);
				ret = hb_cam_reset(i);
				if (ret < 0) {
					pr_info("hb_cam_reset(%d) %d ret %d\n", i, cnt, ret);
				} else {
					pr_info("hb_vio_start_pipeline(%d) ...\n", i);
					ret = hb_vio_start_pipeline(i);
					if (ret < 0)
						pr_info("hb_vio_start_pipeline(%d) ret %d\n", i, ret);
				}
				if (ret == 0) {
					pr_info("hb_cam_reset(%d) %d to good\n", i, cnt);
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
	int32_t reset_mask = 0;

	pr_info("1 vflow_mask = %#x...cam_goodmask = %#x, cam_resetmask = %#x,reset_mask = %d\n",
		vflow_mask, cam_goodmask, cam_resetmask, reset_mask);
	if (cam_resetmask == 0)
		return 0;

	if (cam_goodmask < 0)
		return 0;

	reset_mask = vflow_mask & (~cam_goodmask) & cam_resetmask;
	if (reset_mask == 0)
		return 0;
	pr_info("vflow_mask = %#x...cam_goodmask = %#x, cam_resetmask = %#x,reset_mask = %d\n",
		vflow_mask, cam_goodmask, cam_resetmask, reset_mask);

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
	int32_t ret = 0;
	uint32_t i;

	if (!cam_diag_event)
		return 0;

	pr_info("hb_cam_set_event_callback() ...\n");
	for (i = 0; i < HB_CAM_PIPELINE_MAX; i++) {
		if (!vflow_pipe_isvalid(i))
			continue;
		ret = hb_cam_set_event_callback(i, camera_diag_event_callback);
		if (ret < 0) {
			pr_err("hb_cam_set_event_callback(%d) error %d\n", i, ret);
			return ret;
		}
	}

	return ret;
}

/**
 * @NO{S83E04}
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

	camera_reset_exit();

	vflow_run_exit();

	vflow_show_exit();

	vflow_stop_all();

	pr_info("hb_cam_deinit() ...\n");
	(void)hb_cam_deinit(0);

	pr_info("hb_vio_deinit() ...\n");
	(void)hb_vio_deinit();

	exit(ret);
}

/**
 * @NO{S83E04}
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

	pr_info("%s start\n", TARGET);

	pr_info("hb_vio_init(%s) ...\n", vio_cfg_file);
	ret = hb_vio_init(vio_cfg_file);
	if (ret < 0) {
		pr_err("hb_vio_init () error %d\n", ret);
		return ret;
	}

	pr_info("hb_cam_init(0, %s) ...\n", cam_cfg_file);
	ret = hb_cam_init(0, cam_cfg_file);
	if (ret < 0) {
		pr_err("hb_cam_init(%s) error %d\n", cam_cfg_file, ret);
		(void)hb_vio_deinit();
		return ret;
	} else if (ret > 0) {
		pr_info("hb_cam_init(%s) good 0x%x\n", cam_cfg_file, ret);
		cam_goodmask = ret;
	}

	vflow_mask_autoget();

	ret = camera_diag_event_cb_init();
	if (ret < 0) {
		pr_err("- camera_diag_event_cb_init() error %d\n", ret);
		(void)hb_cam_deinit(0);
		(void)hb_vio_deinit();
		return ret;
	}

	ret = vflow_start_all();
	if (ret < 0) {
		pr_err("- vflow_start_all() error %d\n", ret);
		(void)hb_cam_deinit(0);
		(void)hb_vio_deinit();
		return ret;
	}

	ret = vflow_show_init();
	if (ret < 0) {
		pr_err("vflow_show_init() error %d\n", ret);
		vflow_stop_all();
		(void)hb_cam_deinit(0);
		(void)hb_vio_deinit();
		return ret;
	}

	ret = vflow_run_init();
	if (ret < 0) {
		pr_err("vflow_run_init() error %d\n", ret);
		vflow_show_exit();
		vflow_stop_all();
		(void)hb_cam_deinit(0);
		(void)hb_vio_deinit();
		return ret;
	}

	ret = camera_reset_init();
	if (ret < 0) {
		vflow_show_exit();
		vflow_stop_all();
		(void)hb_cam_deinit(0);
		(void)hb_vio_deinit();
		return ret;
	}

	/* signal init */
	signal(SIGINT, intHandler);

	/* sleep for run_time */
	while (check_end()) {
		sleep(1);
	}

	camera_reset_exit();

	vflow_run_exit();

	vflow_show_exit();

	vflow_stop_all();

	pr_info("hb_cam_deinit() ...\n");
	(void)hb_cam_deinit(0);

	pr_info("hb_vio_deinit() ...\n");
	(void)hb_vio_deinit();

	ret = vflow_run_result();

	pr_info("%s end %d --> %s\n", TARGET, ret, (ret) ? "FAILED" : "PASS");
	return ret;
}
