#include "vio_typical_sample.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_data_info.h"
#include <dirent.h>
#include <fcntl.h>
#include <getopt.h>
#include <limits.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>

#include "hb_camera_interface.h"
#include "hb_mem_mgr.h"
#include "hbn_idu_cfg.h"
#include "hbn_vpf_interface.h"
#include "idu_interface.h"
#include "stitch_process.h"
#include "utils.h"
#include "dp_worker.h"

char g_idu_config[PATH_MAX]= "no input idu json";
char g_cam_config[PATH_MAX] = "no input cam json";
char g_vpm_config[PATH_MAX] = "no input vpm json";
char g_bpu_hbm[PATH_MAX] = "no input bpu hbm file";
int g_pym_save = 0;
int g_codec_save = 0;
uint64_t g_port_mask = 0;
int g_bpu_enable_mask = 0;
int g_codec_enable_mask = 0;
int g_loop_count = INT_MAX;
int g_exec_time = INT_MAX;
int g_pym_show_layer = -1;
hb_mem_common_buf_t gdc_config_buf[HB_VIO_PIPELINE_MAX];
buf_trans_controler *g_src_buf_ctl[HB_VIO_PIPELINE_MAX];
// const char *g_stitch_cfg_file = NULL;
stitch_resource_t g_stitch_res;
char g_stitch_config[PATH_MAX] = "no input stitch json";
const char *g_full_res_path =
    "/app/sample/S83_Sample/S83E06_Tros/vio_typical_sample/res";
static int g_process_status = 1;
struct timeval start_time;
#define vio_test_pr_fmt(fmt) "[GDC STITCH]:[%s][%d]" fmt, __func__, __LINE__
pthread_mutex_t g_stitchTest_lock;
sem_t g_idu_sem;

#ifdef ENABLE_HBPLAYER
#include "buf_info_convert.h"
#include "hb_tool_server.h"
tool_event_t *vio_typical_sample_event;
#endif

#ifdef ENABLE_BPU
#include "bpu_dnn.h"
#include "buf_info_convert.h"
static pthread_mutex_t g_pym_lock = PTHREAD_MUTEX_INITIALIZER;
#endif

#ifdef ENABLE_MULTI_MEDIA
#include "codec_process.h"
char g_inputfilename[255];
char g_outputfilename[255];
int g_codec_width = 512;
int g_codec_height = 512;
#endif

const char *vnode_cfg = NULL;
char *pattern = NULL;
uint32_t idu_idx = 2; // bit 1 mask,id 1

typedef struct disp_sample_params_s {
  uint32_t idu_id;
  uint32_t run_time;
  uint32_t loop_cnt;
  uint32_t work_cnt;
  uint32_t pipe_id;
  uint32_t loop_flow_id;
  hbn_vnode_handle_t vin_fd;
  hbn_vflow_handle_t loop_vflow_fd;
  pthread_t loop_thread_id;
  uint32_t flow_end;
  uint32_t flow_ready;
  char golden[200];
  char pattern[200];
  uint32_t set_pattern;
  char vnode_cfg[256];
  pthread_t thread_id;
  uint32_t dump;
  int32_t ret;
} disp_sample_params_t;

typedef struct disp_sample_camera_param_s {
  hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX];
  pthread_t camera_start_thread_id;
  disp_sample_params_t param[MAX_DISP_NUM];
  int32_t ret;
} disp_sample_camera_param_t;

disp_sample_camera_param_t *g_camera_param = NULL;

static void get_exit_signal(int signal) {
  if (signal == SIGINT) {
    vio_print_info("\nCtrl+C Exit pym test...\n");
    g_process_status = 0;
    g_loop_count = 0;
  }
}

static void start_timer() { gettimeofday(&start_time, NULL); }

static int elapsed_time() {
  struct timeval current_time;
  gettimeofday(&current_time, NULL);
  return (current_time.tv_sec - start_time.tv_sec) * 1000 +
         (current_time.tv_usec - start_time.tv_usec) / 1000;
}

static void print_opts(const char *prog) {
  printf("\n**********************show help**********************\n");
  printf("Usage: %s \n", prog);
  puts(
      "  -v --vpm_config_file		  vpm.json\n"
      "  -c --cam_config_file		  hb_j6dev.json\n"
      "  -m --port_mask				every bit corresponds pipe "
      "id(ex: 3 means pipe 0 and pipe 1)\n"
      "  -l --loop_count			   loop count for every pipe "
      "running\n"
      "  -s --save_to_yuvfile		  0: off, 1: save 1 yuv file\n"
      "  -t --exec_time				execution time in "
      "milliseconds(ms)\n"
      "  -e --show_layer		   hbplayer show: -1: off; > 0: layer\n"
      "  -a --stitch_config_file		   stitch.json\n"
      "Example: \n"
      "   ./vio_typical_sample -v vpm_config.json -c hb_j6dev.json-i "
      "idu_config.json -a stitch_four_in_one_1080p.json -m 15 -l 10000 -e 0\n");
  printf("********************show help end********************\n");
  exit(1);
}

int get_opts_for_vio(int argc, char *argv[]) {
  int ret = 0;

  if (argc < 2) {
    print_opts(argv[0]);
    return -1;
  }

  while (1) {
    static const char short_options[] = "v:c:O:i:m:o:j:l:s:f:t:e:a:";
    static const struct option long_options[] = {
        {"vpm_config_file", 1, 0, 'v'},    {"cam_config_file", 1, 0, 'c'},
        {"bpu_hbm_file", 1, 0, 'O'},       {"idu_config_file", 1, 0, 'i'},
        {"port_mask", 1, 0, 'm'},          {"bpu_enable_mask", 1, 0, 'o'},
        {"codec_enable_mask", 1, 0, 'j'},  {"loop_count", 1, 0, 'l'},
        {"save_to_yuvfile", 1, 0, 's'},    {"save_to_codecfile", 1, 0, 'f'},
        {"exec_time", 1, 0, 't'},          {"pym_show_layer", 1, 0, 'e'},
        {"stitch_config_file", 1, 0, 'a'}, {NULL, 0, 0, 0},
    };

    int cmd_ret;
    cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
    if (cmd_ret == -1) {
      break;
    }

    switch (cmd_ret) {
    case 'v':
      realpath(optarg, g_vpm_config);
      // printf("vpm_config_file = %s\n", g_vpm_config);
      break;
    case 'c':
      realpath(optarg, g_cam_config);
      // printf("cam_config_file = %s\n", g_vpm_config);
      break;
    case 'O':
      realpath(optarg, g_bpu_hbm);
      // printf("bpu_hbm_file = %s\n", g_bpu_hbm);
      break;
    case 'i':
      realpath(optarg, g_idu_config);
      // printf("g_idu_config = %s\n", g_idu_config);
      break;
    case 's':
      g_pym_save = atoi(optarg);
      // printf("save_to_yuvfile = %d\n", g_pym_save);
      break;
    case 'f':
      g_codec_save = atoi(optarg);
      // printf("save_to_codecfile = %d\n", g_codec_save);
      break;
    case 'm':
      g_port_mask = atoi(optarg);
      // printf("g_port_mask = %d\n", g_port_mask);
      break;
    case 'o':
      g_bpu_enable_mask = atoi(optarg);
      // printf("g_bpu_enable_mask = %d\n", g_bpu_enable_mask);
      break;
    case 'j':
      g_codec_enable_mask = atoi(optarg);
      // printf("g_codec_enable_mask = %d\n", g_codec_enable_mask);
      break;
    case 'l':
      g_loop_count = atoi(optarg);
      // printf("g_loop_count = %d\n", g_loop_count);
      break;
    case 't':
      g_exec_time = atoi(optarg);
      // printf("g_exec_time = %d\n", g_exec_time);
      break;
    case 'e':
      g_pym_show_layer = atoi(optarg);
      // printf("g_pym_show_layer = %d\n", g_pym_show_layer);
      break;
    case 'a':
      realpath(optarg, g_stitch_config);
      // printf("g_stitch_config = %s\n", g_stitch_config);
      break;
    default:
      print_opts(argv[0]);
      break;
    }
  }

  return ret;
}

int read_yuv420_file(const char *filename, char *addr0, char *addr1,
                     uint32_t y_size) {
  if (filename == NULL || addr0 == NULL || y_size == 0) {
    vio_print_err("ERR(%s):null param.\n", __func__);
    return -1;
  }

  FILE *Fd = NULL;
  Fd = fopen(filename, "r");
  char *buffer = NULL;

  if (Fd == NULL) {
    vio_print_err("ERR(%s):open(%s) fail\n", __func__, filename);
    return -1;
  }

  buffer = (char *)malloc(y_size + y_size / 2);

  if (buffer == NULL) {
    fclose(Fd);
    vio_print_err("ERR(%s):no memory\n", __func__);
    return -1;
  }

  if (fread(buffer, 1, y_size, Fd) != y_size) {
    fclose(Fd);
    free(buffer);
    vio_print_err("read bin(%s) to addr fail #1\n", filename);
    return -1;
  }

  if (fread(buffer + y_size, 1, y_size / 2, Fd) != y_size / 2) {
    fclose(Fd);
    free(buffer);
    vio_print_err("read bin(%s) to addr fail #2\n", filename);
    return -1;
  }

  memcpy(addr0, buffer, y_size);
  memcpy(addr1, buffer + y_size, y_size / 2);

  fflush(Fd);

  if (Fd)
    fclose(Fd);
  if (buffer)
    free(buffer);

  vio_print_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
  return 0;
}


#ifdef ENABLE_MULTI_MEDIA
int codec_encoding() {
  mc_video_codec_enc_params_t *params;
  media_codec_context_t *context;
  MediaCodecTestContext ctx;

  context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t));
  if (context == NULL) {
    printf("malloc media_codec_context_t failed\n");
    return -1;
  }

  memset(context, 0x00, sizeof(media_codec_context_t));
  context->codec_id = MEDIA_CODEC_ID_H265;
  context->encoder = TRUE;
  params = &context->video_enc_params;
  params->width = g_codec_width;
  params->height = g_codec_height;
  params->pix_fmt = MC_PIXEL_FORMAT_NV12;
  params->frame_buf_count = 5;
  params->external_frame_buf = FALSE;
  params->bitstream_buf_count = 5;
  params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
  get_rc_params(context, &params->rc_params);

  params->gop_params.decoding_refresh_type = 2;
  params->gop_params.gop_preset_idx = 2;
  params->rot_degree = MC_CCW_0;
  params->mir_direction = MC_DIRECTION_NONE;
  params->frame_cropping_flag = FALSE;

  memset(&ctx, 0x00, sizeof(ctx));
  ctx.context = context;
  ctx.inputFileName = g_inputfilename;
  ctx.outputFileName = g_outputfilename;

  do_sync_encoding(&ctx);
  free(context);

  return 0;
}

void dump_pym_buf_for_codec(uint32_t pipe_id, pym_buffer_v3_t *pym_buf) {
  int size;

  if (pym_buf == NULL) {
    vio_print_err("dump_pym_buf buf null.\n");
    return;
  }

  for (int32_t i = 0; i < 6; i++) {
    size = pym_buf->ds_out[i].height * pym_buf->ds_out[i].stride_size;
    if (pym_buf->ds_out[i].addr[0] != NULL) {
      if (pym_buf->ds_out[i].addr[1] != NULL) {
        snprintf(g_inputfilename, sizeof(g_inputfilename),
                 "%dx%d_pipe%u_pym_ds%d_latest_frame.yuv",
                 pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height,
                 pipe_id, i);
        snprintf(g_outputfilename, sizeof(g_outputfilename),
                 "%dx%d_pipe%d_pym_ds%d_total.h265", g_codec_width,
                 g_codec_height, pipe_id, i);
        dumpToFile2plane(g_inputfilename, pym_buf->ds_out[i].addr[0],
                         pym_buf->ds_out[i].addr[1], size, size / 2);
        codec_encoding();
      } else {
        snprintf(g_inputfilename, sizeof(g_inputfilename),
                 "%dx%d_pipe%u_pym_ds%d_latest_frame.yuv",
                 pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height,
                 pipe_id, i);
        snprintf(g_outputfilename, sizeof(g_outputfilename),
                 "%dx%d_pipe%d_pym_ds%d_total.h265", g_codec_width,
                 g_codec_height, pipe_id, i);
        dumpToFile(g_inputfilename, pym_buf->ds_out[i].addr[0], size);
        codec_encoding();
      }
      vio_print_dbg("ds%d w%dxh%d %s\n", i, pym_buf->ds_out[i].stride_size,
                    pym_buf->ds_out[i].height, g_inputfilename);
    }
  }
}
#endif
#ifdef __linux__
void dump_pym_buf(uint32_t pipe_id, pym_buffer_v3_t *pym_buf, int count) {
  char file_name[128];
  int size;
  int32_t loop_count = count;

  if (pym_buf == NULL) {
    vio_print_err("dump_pym_buf buf null.\n");
    return;
  }

  for (int32_t i = 0; i < 6; i++) {
    snprintf(file_name, sizeof(file_name),
             "%dx%d_pipe%u_pym_ds%d_f%u_roi_%d.yuv",
             pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height, pipe_id,
             i, pym_buf->pym_img_info.frame_id, loop_count);
    size = pym_buf->ds_out[i].height * pym_buf->ds_out[i].stride_size;
    if (pym_buf->ds_out[i].addr[0] != NULL) {
      if (pym_buf->ds_out[i].addr[1] != NULL) {
        dumpToFile2plane(file_name, pym_buf->ds_out[i].addr[0],
                         pym_buf->ds_out[i].addr[1], size, size / 2);
      } else {
        dumpToFile(file_name, pym_buf->ds_out[i].addr[0], size);
      }
      vio_print_dbg("ds%d w%dxh%d %s\n", i, pym_buf->ds_out[i].stride_size,
                    pym_buf->ds_out[i].height, file_name);
    }
  }
}
#endif

int vio_worker_func(uint32_t pipe_id, int loop_count) {
  int ret = 0;
  pym_buffer_v3_t pym_buf;
  VIO_DATA_TYPE_E pym_data_type;
  pym_data_type = HB_VIO_PYM_DATA_V3;

  ret = hb_vio_get_data(pipe_id, pym_data_type, &pym_buf);
  if (ret < 0) {
    vio_print_err("Pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n", pipe_id);
    goto err;
  }

#ifdef ENABLE_BPU
  if (((g_bpu_enable_mask >> pipe_id) & 0x0001) != 0) {
    address_info_t img_info_bpu;
    memset(&img_info_bpu, 0, sizeof(address_info_t));
    ret = pym_layer_img_info_attach(&pym_buf, (PYM_LAYER_TYPE)g_pym_show_layer,
                                    &img_info_bpu);
    if (ret < 0) {
      vio_print_err("pipe(%u)pym frame%d buf%d attch failed.\n", pipe_id,
                    pym_buf.pym_img_info.frame_id,
                    pym_buf.pym_img_info.buf_index);
      goto err;
    }
    pthread_mutex_lock(&g_pym_lock);
    bpu_dnn_process(pipe_id, img_info_bpu.addr[0], img_info_bpu.width,
                    img_info_bpu.height);
    pthread_mutex_unlock(&g_pym_lock);
    vio_print_info("pipe(%u) bpu process done\n", pipe_id);
  }
#endif

#ifdef ENABLE_HBPLAYER
  if (g_pym_show_layer >= PYM_DS0_DATA && g_pym_show_layer < PYM_INVAILD_DATA) {
    pym_img_hbplayer_show((void *)vio_typical_sample_event, &pym_buf,
                          (PYM_LAYER_TYPE)g_pym_show_layer);
  }
#endif

  if (g_pym_save >= loop_count) {
#ifdef __linux__
    dump_pym_buf(pipe_id, &pym_buf, loop_count);
#elif defined(__QNX__)
		dump_pym_buf(pipe_id, 0, &pym_buf, loop_count);
#endif
	}

#ifdef ENABLE_MULTI_MEDIA
  if (g_codec_save >= loop_count)
    dump_pym_buf_for_codec(pipe_id, &pym_buf);
#endif

  ret = hb_vio_free_pymbuf(pipe_id, pym_data_type, &pym_buf);
  if (ret < 0) {
    vio_print_err("pipe(%u)pym frame%d buf%d free failed.\n", pipe_id,
                  pym_buf.pym_img_info.frame_id,
                  pym_buf.pym_img_info.buf_index);
    goto err;
  }

err:
  return ret;
}

static int gdc_process_4Stitch(uint32_t pipe_id, hb_vio_buffer_t *data_buf) {
  int ret = 0;
  if (data_buf == NULL) {
    vio_test_dbg("invaild param in gdc_process_4Stitch.");
    return -1;
  }

  hb_vio_buffer_t *buf = data_buf;
  hb_vio_buffer_t dst_buf;

  buf_trans_controler *buf_ctl = g_src_buf_ctl[pipe_id];
  if (buf_ctl == NULL) {
    vio_test_dbg("gdc trans ctl was null, check.\n");
    return -1;
  }

  vio_test_dbg("STITCH: pipe(%u)file read done, gdc_process start\n", pipe_id);

  // if there done buf after stitch, free it
  // free -> gdc process -> ready -> stitch -> Done -> free
  buf_ctl_en_lock(buf_ctl);
  if (!vio_test_list_empty(&buf_ctl->buf_queue[DONE])) {
    queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, DONE);
    if (buf_node != NULL) {
      dst_buf = buf_node->normal_buf;
      hb_vio_free_gdcbuf(pipe_id, &dst_buf);
      push_queue(buf_ctl, &(buf_node->node), FREE);

      vio_test_dbg("STITCH: GDC DONE trans to FREE Pipe(%d)type(%d)frame(%d)"
                   "buf_idx(%d) w x h(%dx%d) addr0 %p addr1 %p pddr0 %lx pddr1 "
                   "%lx (FREE_Q %d READY_Q %d DONE_Q %d)\n",
                   dst_buf.img_info.pipeline_id, dst_buf.img_info.data_type,
                   dst_buf.img_info.frame_id, dst_buf.img_info.buf_index,
                   dst_buf.img_addr.width, dst_buf.img_addr.height,
                   dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
                   dst_buf.img_addr.paddr[0], dst_buf.img_addr.paddr[1],
                   buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
                   buf_ctl->queued_count[DONE]);
    }
  }
  buf_ctl_un_lock(buf_ctl);

  pthread_mutex_lock(&g_stitchTest_lock);
  vio_test_dbg("Pipe(%u) Try to run :: hb_vio_run_gdc.\n", pipe_id);
  ret = hb_vio_run_gdc(pipe_id, buf, &dst_buf, 0);
  pthread_mutex_unlock(&g_stitchTest_lock);

  if (ret < 0) {
    buf_ctl_en_lock(buf_ctl);
    vio_test_dbg("STITCH: hb_vio_gdc_process failed. Free src buf.gdc "
                 "ctl(FREE_Q %d READY_Q %d DONE_Q %d)\n",
                 buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
                 buf_ctl->queued_count[DONE]);
    buf_ctl_un_lock(buf_ctl);
    return -1;
  }

  buf_ctl_en_lock(buf_ctl);
  if (buf_ctl->queued_count[READY] < 2) {
    queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, FREE);
    if (buf_node != NULL) {
      buf_node->normal_buf = dst_buf;
      push_queue(buf_ctl, &(buf_node->node), READY);
      vio_test_dbg("STITCH: GDC FREE trans to READY pipe(%d)type(%d)frame(%d)"
                   "buf_idx(%d) w x h(%dx%d) addr0 %p addr1 %p pddr0 %lx pddr1 "
                   "%lx(FREE_Q %d READY_Q %d DONE_Q %d)\n",
                   pipe_id, dst_buf.img_info.data_type,
                   dst_buf.img_info.frame_id, dst_buf.img_info.buf_index,
                   dst_buf.img_addr.width, dst_buf.img_addr.height,
                   dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
                   dst_buf.img_addr.paddr[0], dst_buf.img_addr.paddr[1],
                   buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
                   buf_ctl->queued_count[DONE]);
    } else {
      buf_ctl_un_lock(buf_ctl);
      vio_test_dbg(
          "STITCH: gdc trans free node was null, release dst buf. retry !!!\n");
      hb_vio_free_gdcbuf(pipe_id, &dst_buf);
      return 0;
    }
  } else {
    vio_test_dbg("STITCH: Pipe(%u)Gdc READY buf >= 2, release the new "
                 "buf.(FREE_Q %d READY_Q %d DONE_Q %d)\n",
                 pipe_id, buf_ctl->queued_count[FREE],
                 buf_ctl->queued_count[READY], buf_ctl->queued_count[DONE]);
    hb_vio_free_gdcbuf(pipe_id, &dst_buf);
  }
  buf_ctl_un_lock(buf_ctl);
  vio_test_dbg("STITCH: pipe(%d) Gdc process and push to stitch done \n",
               pipe_id);
  return 0;
}

int vio_cim_gdc_worker_func(uint32_t pipe_id) {

  int ret;
  hb_vio_buffer_t temp_buf;

  ret = hb_cam_get_data(pipe_id, HB_CAM_YUV_DATA, &temp_buf);
  if (ret < 0) {
    vio_test_dbg("hb_vio_get_data HB_VIO_PYM_DATA_V3 error!\n");
    return -1;
  }
  temp_buf.img_addr.stride_size = temp_buf.img_addr.width;

  ret = gdc_process_4Stitch(pipe_id, &temp_buf);
  if (ret < 0) {
    vio_test_dbg("gdc_process_4Stitch in pym_gdc_4Stitch failed\n");
  }

  ret = hb_cam_free_data(pipe_id, HB_CAM_YUV_DATA, &temp_buf);
  if (ret < 0) {
    vio_test_dbg("err:pipe(%u)free cim dma data type(%d) failed.\n", pipe_id,
                 HB_CAM_YUV_DATA);
    return -1;
  }
  vio_test_dbg("Pipe(%u)cim dma free data type %d done.\n", pipe_id,
               HB_CAM_YUV_DATA);

  return ret;
}

void *vio_worker_thread(void *arg) {
  int32_t ret;
  uint32_t pipe_id;
	struct sched_param s_parm;

	memset(&s_parm, 0, sizeof(s_parm));
	s_parm.sched_priority = 60;
	pthread_setschedparam(pthread_self(), SCHED_FIFO, &s_parm);

  pipe_id = *(int32_t *)arg;
  vio_print_dbg("pipe(%u) pym feedback worker_thread Ready !\n", pipe_id);
  while (g_stitch_res.running == 1) {
    ret = vio_cim_gdc_worker_func(pipe_id);
    if (ret < 0) {
      vio_print_err("pipe(%u) pym_feedback_worker faild\n", pipe_id);
      break;
    }
    usleep(100);
  }
  vio_print_dbg("pipe(%u) gdc feedback worker thread quit !\n", pipe_id);

  return NULL;
}

int read_yuv420sp_file(const char *filename, uint8_t *addr0, uint8_t *addr1,
                       uint32_t y_size) {
  if (filename == NULL || addr0 == NULL || y_size == 0) {
    vio_print_dbg("ERR(%s):null param.\n", __func__);
    return -1;
  }

  FILE *Fd = NULL;
  Fd = fopen(filename, "r");

  if (Fd == NULL) {
    vio_print_err("ERR(%s):open(%s) fail\n", __func__, filename);
    return -1;
  }

  if (fread(addr0, 1, y_size, Fd) != y_size) {
    vio_print_err("read bin(%s) to addr fail #1\n", filename);
    fclose(Fd);
    return -1;
  }

  if (fread(addr1, 1, y_size / 2, Fd) != y_size / 2) {
    vio_print_err("read bin(%s) to addr fail #2\n", filename);
    fclose(Fd);
    return -1;
  }

  fflush(Fd);

  if (Fd)
    fclose(Fd);

  vio_print_dbg("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
  return 0;
}

int32_t hbn_alloc_graphic_buffer(hbn_vnode_image_t *img, uint32_t width,
                                 uint32_t height, uint32_t cached,
                                 int32_t format) {
  int32_t ret;
  int64_t alloc_flags = 0;

  alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED |
                HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
                HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
                HB_MEM_USAGE_HW_DISPLAY | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;

  memset(img, 0, sizeof(hbn_vnode_image_t));
  if (cached == 1)
    alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

  ret = hb_mem_alloc_graph_buf(width, height, format, alloc_flags, 0, 0,
                               &img->buffer);
  if (ret < 0) {
    vio_print_err("hb_mem_alloc_graph_buf ret %d failed \n", ret);
    return ret;
  }

  vio_print_dbg("%s alloc buffer\n", __func__);

  return ret;
}

void *idu_feedback_loopback_work_func(void *data) {

  static channel_base_cfg_t ichn_cfg[IDU_ICHN_NUM] = {
      0,
  };
  static output_cfg_t output_cfg = {0};
  static struct hb_mem_graphic_buf_t out_buf = {0};
  hbn_vnode_image_t img[IDU_ICHN_NUM] = {
      0,
  };
  uint32_t frame_cnt = 0;
  uint32_t i = 0;
  int32_t disp_done = 0;
  uint32_t bpp, stride, vstride;
  disp_sample_params_t *param = (disp_sample_params_t *)data;
  int32_t ret = 0;
  param->flow_end = 0;
  param->flow_ready = 0;
  hb_vio_buffer_t dst_buf = {0};
  queue_node_t *stitch_dst_node = NULL;
  result_addr_t *result_addr;
  dp_info_t dump_info = {0};
  memset(ichn_cfg, 0, sizeof(ichn_cfg));
  memset(&output_cfg, 0, sizeof(output_cfg_t));

  for (i = 0; i < IDU_ICHN_NUM; i++) {
    memset(&ichn_cfg[i], 0, sizeof(channel_base_cfg_t));
    ret = hb_disp_get_channel_cfg_id(i, &ichn_cfg[i], param->idu_id);

    if (ret) {
      param->ret = ret;
      vio_print_err("disp failed to get channel%d config[%d]\n", i, ret);
      return NULL;
    }
    vio_test_info("check channel%d buffer wxh=%dx%d\n", i, ichn_cfg[i].width,
                  ichn_cfg[i].height);
    if (ichn_cfg[i].enable != 1) {
      continue;
    }
    bpp = 12;
    stride = bpp * ichn_cfg[i].width;
    vstride = ichn_cfg[i].height;

    ret = hbn_alloc_graphic_buffer(&img[i], ichn_cfg[i].width,
                                   ichn_cfg[i].height, 0, ichn_cfg[i].format);
    if (ret) {
      param->ret = ret;
      vio_print_err("failed to alloc channel%d input buffer[%d]\n", i, ret);
      goto err_idu_loopback;
    }

    ret = hb_disp_check_video_bufaddr_valid_id(stride * vstride, i,
                                               param->idu_id);
    if (ret) {
      param->ret = ret;
      vio_print_err("idu %d,failed to check channel%d buffer vaild[%d]\n",
                    param->idu_id, i, ret);
      goto err_idu_loopback;
    }
  }

  ret = hb_disp_get_output_cfg_id(&output_cfg, param->idu_id);
  if (ret) {
    param->ret = ret;
    vio_print_err("failed to get idu%d output config[%d]\n", param->idu_id,
                  ret);
    goto err_idu_loopback;
  }

  if ((output_cfg.csi_tx_cfg.enable || output_cfg.dsi_cfg.enable)) {
    if (output_cfg.enable) {
      if (output_cfg.wb_cfg.enable)
        param->flow_ready = 1;
      while (param->flow_end == 0 && (int)frame_cnt < g_loop_count && elapsed_time() < g_exec_time) {
        sem_wait(&g_idu_sem);
        if (param->flow_ready != 1)
          break;
        for (i = 0; i < IDU_ICHN_NUM; i++) {
          if (ichn_cfg[i].enable != 1) {
            continue;
          }
          buf_ctl_en_lock(g_stitch_res.dst_buf_ctl);
          stitch_dst_node =
              (queue_node_t *)pop_queue(g_stitch_res.dst_buf_ctl, DONE);
          result_addr = &(stitch_dst_node->result_addr);
          vio_test_info("STITCH: stitch_dst_node get done -> (FREE_Q %d READY_Q "
                       "%d DONE_Q %d)\n",
                       g_stitch_res.dst_buf_ctl->queued_count[FREE],
                       g_stitch_res.dst_buf_ctl->queued_count[READY],
                       g_stitch_res.dst_buf_ctl->queued_count[DONE]);
          buf_ctl_un_lock(g_stitch_res.dst_buf_ctl);

          vio_test_info("[L%d] setvideo buffer i=%d, addr0 = %p\n", frame_cnt,
                        i, result_addr->virt_img[0]);
          ret = hb_disp_set_video_bufaddr_id(param->idu_id, i,
                                             result_addr->virt_img[0],
                                             result_addr->virt_img[1]);
          if (ret) {
            param->ret = ret;
            vio_print_err("failed to set channel%d buffer[%d]\n", i, ret);
            goto err_idu_loopback;
          }
        }

        if (frame_cnt == 0) {
          ret = hb_disp_start_id(param->idu_id);
          if (ret) {
            param->ret = ret;
            vio_print_err("failed to start idu%d [%d]\n", param->idu_id, ret);
            goto err_idu_loopback;
          }
        }
        if (output_cfg.wb_cfg.enable) {
          vio_test_dbg("[L%d]try get capture buffer\n", frame_cnt);
          ret = hb_disp_get_capture_buf_id(param->idu_id, 30000, &out_buf);
          if (ret) {
            param->ret = ret;
            vio_print_err("failed to get idu%d output buffer[%d]\n",
                          param->idu_id, ret);
            goto err_idu_loopback;
          }

          buf_ctl_en_lock(g_stitch_res.dst_buf_ctl);
          push_queue(g_stitch_res.dst_buf_ctl, &(stitch_dst_node->node), FREE);
          vio_test_info("STITCH: stitch_dst_node done to free -> (FREE_Q %d "
                       "READY_Q %d DONE_Q %d)\n",
                       g_stitch_res.dst_buf_ctl->queued_count[FREE],
                       g_stitch_res.dst_buf_ctl->queued_count[READY],
                       g_stitch_res.dst_buf_ctl->queued_count[DONE]);
          buf_ctl_un_lock(g_stitch_res.dst_buf_ctl);

          vio_test_info("[L%d] get idu%d output buffer[%p]\n", frame_cnt,
                        param->idu_id, (char *)out_buf.virt_addr[0]);
          ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)out_buf.virt_addr[0],
                                                 out_buf.size[0]);
          if (ret < 0) {
            vio_test_err("idu invalid dst 0 failed\n");
          }
          ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)out_buf.virt_addr[1],
                                                 out_buf.size[1]);
          if (ret < 0) {
            vio_test_err("idu invalid dst 1 failed\n");
          }
		  if (g_pym_save > (int)frame_cnt) {
			//worker thread dump
			dump_info.pipe_id = 0;
			dump_info.enable = NORMAL_BUF_DUMP;
		    dst_buf.img_addr.stride_size = ichn_cfg[0].width;
            dst_buf.img_addr.width = ichn_cfg[0].width;
            dst_buf.img_addr.height = ichn_cfg[0].height;
            dst_buf.img_info.pipeline_id = 0;
            dst_buf.img_info.frame_id = frame_cnt;
            dst_buf.img_addr.addr[0] = (char *)out_buf.virt_addr[0];
            dst_buf.img_addr.addr[1] = (char *)out_buf.virt_addr[1];
            dst_buf.img_info.img_format = HB_YUV420SP;
            dst_buf.img_info.size[0] = out_buf.size[0];
            dst_buf.img_info.size[1] = out_buf.size[1];
			memcpy(&dump_info.buf, &dst_buf, sizeof(hb_vio_buffer_t));
			dp_worker_data_process(&dump_info);
		  }

#ifdef ENABLE_HBPLAYER
          if (g_pym_show_layer >= PYM_DS0_DATA &&
              g_pym_show_layer < PYM_INVAILD_DATA) {

            dst_buf.img_addr.stride_size = ichn_cfg[0].width;
            dst_buf.img_addr.width = ichn_cfg[0].width;
            dst_buf.img_addr.height = ichn_cfg[0].height;
            dst_buf.img_info.pipeline_id = 0;
            // dst_buf.img_info.buf_index = ;
            dst_buf.img_info.frame_id = frame_cnt;
            dst_buf.img_addr.addr[0] = (char *)out_buf.virt_addr[0];
            dst_buf.img_addr.addr[1] = (char *)out_buf.virt_addr[1];
            dst_buf.img_info.img_format = HB_YUV420SP;
            dst_buf.img_info.size[0] = out_buf.size[0];
            dst_buf.img_info.size[1] = out_buf.size[1];
            normal_img_hbplayer_show((void *)vio_typical_sample_event,
                                     &dst_buf);
          }
#endif

          ret = hb_disp_release_capture_buf_id(param->idu_id, &out_buf);
          if (ret) {
            param->ret = ret;
            vio_print_err("failed to release idu%d output buffer[%d]\n",
                          param->idu_id, ret);
            goto err_idu_loopback;
          }

        } else {
          if (output_cfg.oneshot_en) {
            ret = hb_disp_set_disp_oneshot_trigger_id(param->idu_id);
            if (ret) {
              param->ret = ret;
              vio_print_err("failed to set idu%d oneshot[%d]\n", i, ret);
              goto err_idu_loopback;
            }
            do {
              disp_done = hb_disp_get_display_done_id(param->idu_id);
            } while (disp_done == 0);

            if (disp_done < 0) {
              param->ret = disp_done;
              vio_print_err("failed to get idu%d oneshot done[%d]\n",
                            param->idu_id, disp_done);
              goto err_idu_loopback;
            }
            param->flow_ready = 1;
            vio_print_dbg("get idu%d oneshot done[%d]\n", param->idu_id,
                          disp_done);
          } else {
            ret = hb_disp_get_disp_done_sync_id(param->idu_id, 1);
            if (ret) {
              param->ret = ret;
              vio_print_err("failed to wait idu%d vsync [%d]\n", param->idu_id,
                            ret);
              goto err_idu_loopback;
            }
            param->flow_ready = 1; // wait for dphy start
          }
        }

        frame_cnt++;
        usleep(100);
      }

	  if ((int)frame_cnt == g_loop_count) {
	    vio_print_dbg("Reach maximum loops: %d\n", g_loop_count);
	  } else if (g_loop_count != 0) {
	    vio_print_dbg("Reach maximum execution time: %dms.\n", g_exec_time);
	  }
	  g_stitch_res.running = 0;

    } else {
      ret = hb_disp_start_id(param->idu_id);
      if (ret) {
        param->ret = ret;
        vio_print_err("failed to start idu%d [%d]\n", param->idu_id, ret);
        goto err_idu_loopback;
      }
      do {
        usleep(1000);
      } while (param->flow_end == 0);
    }
  } else {

    vio_print_err("loopback case should't disable csi or dsi\n");
  }

  ret = hb_disp_stop_id(param->idu_id);
  if (ret) {
    param->ret = ret;
    vio_print_err("failed to stop idu%d [%d]\n", param->idu_id, ret);
    goto err_idu_loopback;
  }

err_idu_loopback:
  for (i = 0; i < IDU_ICHN_NUM; i++) {
    if (ichn_cfg[i].enable != 1) {
      continue;
    }
    hb_mem_free_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0]);
  }

  return NULL;
}

int32_t disp_init(void) {

  vio_print_info("disp_init start\n");
  disp_sample_params_t params[MAX_DISP_NUM] = {{0}, {0}};
  int32_t ret;
  uint32_t i;

  g_camera_param =
      (disp_sample_camera_param_t *)malloc(sizeof(disp_sample_camera_param_t));

  if (g_camera_param == NULL) {
    vio_print_err("no memory\n");
    return -1;
  }

  hb_mem_module_open();

  // display test params check
  for (i = 0; i < MAX_DISP_NUM; i++) {
    if ((idu_idx & (i + 1))) {
      memcpy(g_camera_param->param[i].vnode_cfg, g_idu_config, 256);
      g_camera_param->param[i].idu_id = i;
      g_camera_param->param[i].ret = 0;
      vio_print_info("IDU%d config %s\n", i, params[i].vnode_cfg);
      ret = hb_disp_init_dev_cfg(i, g_camera_param->param[i].vnode_cfg);
      if (ret < 0) {
        return ret;
      }
    }
  }

  // idu feedback thread
  for (i = 0; i < MAX_DISP_NUM; i++) {
    if ((idu_idx & (i + 1))) {
      ret = pthread_create(&g_camera_param->param[i].thread_id, NULL,
                           idu_feedback_loopback_work_func,
                           (void *)(&g_camera_param->param[i]));
#ifdef __linux__
      vio_print_dbg("disp init thread id =%ld\n",
                    g_camera_param->param[i].thread_id);
#elif defined(__QNX__)
      vio_print_dbg("disp init thread id =%d\n",
                    g_camera_param->param[i].thread_id);
#endif
      if (ret < 0)
        return ret;
    }
  }
  sem_init(&g_idu_sem, 0, 0);
  vio_print_info("disp_init end\n");
  return 0;
}

int32_t disp_deinit(void) {

  int32_t ret = 0;
  if (g_camera_param == NULL) {
    vio_print_err("g_camera_param is NULL\n");
    return -1;
  }
  for (uint32_t i = 0; i < MAX_DISP_NUM; i++) {
    if (idu_idx & (i + 1)) {
      g_camera_param->param[i].flow_ready = 0;
    }
  }
  sem_post(&g_idu_sem);
  vio_print_dbg("disp_deinit start\n");
  for (uint32_t i = 0; i < MAX_DISP_NUM; i++) {
    if (idu_idx & (i + 1)) {
      g_camera_param->param[i].flow_end = 1;
      pthread_join(g_camera_param->param[i].thread_id, NULL);
      ret |= hb_disp_close_id(g_camera_param->param[i].idu_id);
    }
  }
  free((void *)g_camera_param);
  g_camera_param = NULL;
  if (ret < 0) {
    vio_print_err("disp_deinit\n");
  }
  sem_destroy(&g_idu_sem);
  vio_print_dbg("disp_deinit end\n");
  return ret;
}

int32_t wait_idu_tx_flow_ready(void) {
  uint32_t i;
  uint32_t wait_cnt = 400;
  if (g_camera_param == NULL) {
    vio_print_err("g_camera_param is NULL\n");
    return -1;
  }

  for (i = 0; i < MAX_DISP_NUM; i++) {
    if (!(idu_idx & (i + 1))) {
      continue;
    }
    vio_print_info("waiting idu tx flow(%d:) ...\n", i);
    do {
      usleep(1000 * 10);
      wait_cnt--;
    } while (g_camera_param->param[i].flow_ready == 0 && wait_cnt);
    if (wait_cnt == 0) {
      vio_print_err("wait tx flow ready timeout\n");
      return -1;
    } else {
      vio_print_info("wait idu tx flow(%d:) done\n", i);
    }
  }
  return 0;
}

int stitch_inner_process(stitch_resource_t *stitch_res) {
  int ret;
  if (stitch_res == NULL) {
    vio_test_dbg("stitch_inner_process stitch_res NULL.\n");
    return -1;
  }

  if (stitch_res->dst_buf_ctl == NULL) {
    vio_test_dbg("stitch_inner_process dst_buf_ctl NULL.\n");
    return -1;
  }

  uint32_t stitch_out_w = stitch_res->out_w;
  uint32_t stitch_out_h = stitch_res->out_h;

  if (stitch_out_w > 3840 || stitch_out_h > 2160 || stitch_out_w == 0 ||
      stitch_out_h == 0) {
    vio_test_dbg("stitch_inner_process invaild stitch out size %d x %d\n",
                 stitch_out_w, stitch_out_h);
    return -1;
  }

  uint32_t roinum = stitch_res->roi_num;
  roi_cfg_t *roi_cfg = stitch_res->roi_cfg;

  cgp_addr_t *cgp_addr = &(stitch_res->cgp_addr);
  lut_table_t *lut_table = &(stitch_res->lut_table);
  vio_test_dbg(
      "STITCH: stitch_inner_process roinum %d cgp_addr %lx, lut_table %lx\n",
      roinum, (uintptr_t)cgp_addr, (uintptr_t)lut_table);

  result_addr_t *result_addr = NULL;
  queue_node_t *stitch_src_node[STITCH_SRC_IMAGE_CH] = {NULL, NULL, NULL, NULL};
  frameinfo_t frameinfo;

  // dst buf
  buf_ctl_en_lock(stitch_res->dst_buf_ctl);
  queue_node_t *stitch_dst_node =
      (queue_node_t *)pop_queue(stitch_res->dst_buf_ctl, FREE);

  if (stitch_dst_node != NULL) {
    result_addr = &(stitch_dst_node->result_addr);
    vio_test_info("STITCH: stitch_dst_node get free -> buf %d vaddr0 %p vaddr1 "
                  "%p pddr0 %lx pddr1 %lx(FREE_Q %d READY_Q %d DONE_Q %d)\n",
                  stitch_dst_node->node_id, result_addr->virt_img[0],
                  result_addr->virt_img[1], result_addr->pa_img[0],
                  result_addr->pa_img[1],
                  stitch_res->dst_buf_ctl->queued_count[FREE],
                  stitch_res->dst_buf_ctl->queued_count[READY],
                  stitch_res->dst_buf_ctl->queued_count[DONE]);
    buf_ctl_un_lock(stitch_res->dst_buf_ctl);
  } else {
    vio_test_dbg("stitch_dst_node null failed.\n");
    buf_ctl_un_lock(stitch_res->dst_buf_ctl);
    return -1;
  }

  // try to get src buf in a limit time
  struct timeval time_now;
  struct timeval time_update;

  int64_t time_start_ms;
  int64_t time_update_ms;
  int64_t timeout = 500;

  uint32_t frame_all_ready = 0;
  uint32_t frame_state[STITCH_SRC_IMAGE_CH] = {0, 0, 0, 0};

  gettimeofday(&time_now, NULL);
  time_start_ms = time_now.tv_sec * 1000 + time_now.tv_usec / 1000;
  gettimeofday(&time_update, NULL);
  time_update_ms = time_update.tv_sec * 1000 + time_update.tv_usec / 1000;

  while ((time_update_ms - time_start_ms < timeout)) {
    for (uint32_t i = 0; i < STITCH_SRC_IMAGE_CH; i++) {
      if (stitch_src_node[i] == NULL) {
        buf_ctl_en_lock(stitch_res->src_buf_ctl[i]);
        stitch_src_node[i] =
            (queue_node_t *)pop_queue(stitch_res->src_buf_ctl[i], READY);
        buf_ctl_un_lock(stitch_res->src_buf_ctl[i]);
      }
      if (stitch_src_node[i] != NULL && frame_state[i] == 0) {
        frame_state[i] = 1;
        frame_all_ready++;
        vio_test_dbg("STITCH: check Total %d  Ready SRC chn %d. buf %d addr0 "
                     "%p addr1 %p pddr0 %lx pddr1 %lx\n",
                     frame_all_ready, i,
                     stitch_src_node[i]->normal_buf.img_info.buf_index,
                     stitch_src_node[i]->normal_buf.img_addr.addr[0],
                     stitch_src_node[i]->normal_buf.img_addr.addr[1],
                     stitch_src_node[i]->normal_buf.img_addr.paddr[0],
                     stitch_src_node[i]->normal_buf.img_addr.paddr[1]);
      }
      usleep(500);
      gettimeofday(&time_update, NULL);
      time_update_ms = time_update.tv_sec * 1000 + time_update.tv_usec / 1000;
    }
    if (frame_all_ready == STITCH_SRC_IMAGE_CH && frame_state[0] == 1 &&
        frame_state[1] == 1 && frame_state[2] == 1 && frame_state[3] == 1) {
      vio_test_dbg("STITCH: Total %u Ready SRC chn[0] = %d chn[1] = %d chn[2] "
                   "= %d chn[3] = %d in %llu ms\n",
                   frame_all_ready, frame_state[0], frame_state[1],
                   frame_state[2], frame_state[3],
                   time_update_ms - time_start_ms);
      break;
    }
  }

  // frame missing, push back
  if (frame_all_ready != STITCH_SRC_IMAGE_CH) {
    for (uint32_t i = 0; i < STITCH_SRC_IMAGE_CH; i++) {
      if (stitch_src_node[i] != NULL) {
        buf_ctl_en_lock(stitch_res->src_buf_ctl[i]);
        push_queue(stitch_res->src_buf_ctl[i], &(stitch_src_node[i]->node),
                   DONE); // Push to done for free real gdc buf
        vio_test_dbg("STITCH: Frame missing -> stitch_src_node %d push "
                     "buf_index %d  back to FREE. addr0 %p addr1 %p pddr0 %lx "
                     "pddr1 %lx(FREE_Q %d READY_Q %d DONE_Q %d)\n",
                     i, stitch_src_node[i]->normal_buf.img_info.buf_index,
                     stitch_src_node[i]->normal_buf.img_addr.addr[0],
                     stitch_src_node[i]->normal_buf.img_addr.addr[1],
                     stitch_src_node[i]->normal_buf.img_addr.paddr[0],
                     stitch_src_node[i]->normal_buf.img_addr.paddr[1],
                     stitch_res->dst_buf_ctl->queued_count[FREE],
                     stitch_res->dst_buf_ctl->queued_count[READY],
                     stitch_res->dst_buf_ctl->queued_count[DONE]);
        buf_ctl_un_lock(stitch_res->src_buf_ctl[i]);
      }
    }

    buf_ctl_en_lock(stitch_res->dst_buf_ctl);
    push_queue(stitch_res->dst_buf_ctl, &(stitch_dst_node->node),
               FREE); // stitch dst node include the real buf, just push to free
    vio_test_dbg("STITCH: Frame missing -> stitch_dst push buf_index %d back "
                 "to FREE.addr0 %p addr1 %p pddr0 %lx pddr1 %lx(FREE_Q %d "
                 "READY_Q %d DONE_Q %d)\n",
                 stitch_dst_node->node_id,
                 stitch_dst_node->result_addr.virt_img[0],
                 stitch_dst_node->result_addr.virt_img[1],
                 stitch_dst_node->result_addr.pa_img[0],
                 stitch_dst_node->result_addr.pa_img[1],
                 stitch_res->dst_buf_ctl->queued_count[FREE],
                 stitch_res->dst_buf_ctl->queued_count[READY],
                 stitch_res->dst_buf_ctl->queued_count[DONE]);
    buf_ctl_un_lock(stitch_res->dst_buf_ctl);
    return -1;
  }
  // TODO judge the relate buf time

  frameinfo.frame_num = PIC_ID_ALL;
  frameinfo.frame_ready = PIC_ID_ALL;
  for (uint32_t i = 0; i < STITCH_SRC_IMAGE_CH; i++) {
    frameinfo.frame[i].pic_id = i;
    frameinfo.frame[i].buf_index =
        stitch_src_node[i]->normal_buf.img_info.buf_index;
    frameinfo.frame[i].height = stitch_src_node[i]->normal_buf.img_addr.height;
    frameinfo.frame[i].width = stitch_src_node[i]->normal_buf.img_addr.width;
    frameinfo.frame[i].y_stride =
        stitch_src_node[i]->normal_buf.img_addr.stride_size;
    frameinfo.frame[i].y_size = stitch_src_node[i]->normal_buf.img_info.size[0];
    frameinfo.frame[i].uv_stride =
        stitch_src_node[i]->normal_buf.img_addr.stride_size;
    frameinfo.frame[i].uv_size =
        stitch_src_node[i]->normal_buf.img_info.size[1];
    frameinfo.frame[i].phy_y_addr =
        stitch_src_node[i]->normal_buf.img_addr.paddr[0];
    frameinfo.frame[i].phy_uv_addr =
        stitch_src_node[i]->normal_buf.img_addr.paddr[1];
    frameinfo.frame[i].virt_y_addr =
        stitch_src_node[i]->normal_buf.img_addr.addr[0];
    frameinfo.frame[i].virt_uv_addr =
        stitch_src_node[i]->normal_buf.img_addr.addr[1];
    vio_test_dbg("STITCH: Stitch src node %d buf%d w x h = %d x %d stride %d, "
                 "vaddr0 %p vaddr1 %p paddr0 %lx paddr1 %lx\n",
                 i, stitch_src_node[i]->normal_buf.img_info.buf_index,
                 stitch_src_node[i]->normal_buf.img_addr.width,
                 stitch_src_node[i]->normal_buf.img_addr.height,
                 stitch_src_node[i]->normal_buf.img_addr.stride_size,
                 stitch_src_node[i]->normal_buf.img_addr.addr[0],
                 stitch_src_node[i]->normal_buf.img_addr.addr[1],
                 stitch_src_node[i]->normal_buf.img_addr.paddr[0],
                 stitch_src_node[i]->normal_buf.img_addr.paddr[1]);
  }

  struct timeval before_stitch_run_time;
  gettimeofday(&before_stitch_run_time, NULL);

  frame_t dst_frame;
  sth_mode_ctrl_t mode_ctrl;
  mode_ctrl.working_mode = 0;
  mode_ctrl.obuf_num = 0;

  dst_frame.buf_index = 0;
  dst_frame.virt_y_addr = result_addr->virt_img[0];
  dst_frame.virt_uv_addr = result_addr->virt_img[1];

  ret = hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL);
  if (ret < 0) {
    printf("set_cfg error: ret = %d\n", ret);
  } else {
    ret = hb_videostitch_blending_process(frameinfo.frame_num, frameinfo.frame,
                                          &dst_frame);
    if (ret < 0) {
      printf("process error: ret = %d\n", ret);
    }
  }

  struct timeval after_stitch_run_time;
  gettimeofday(&after_stitch_run_time, NULL);

  vio_test_info("STITCH: hb_videostitch_process Cost %lu ms\n",
                time_cost_ms(&before_stitch_run_time, &after_stitch_run_time));

  static int loop_stitch = 0;
  if (ret == 0) {
    vio_test_dbg("STITCH: stitch process sucess. Dst buf %d out w x h %d x %d "
                 "add0 %p size0 %d addr1 %p size1 %d\n",
                 stitch_dst_node->node_id, stitch_out_w, stitch_out_h,
                 result_addr->virt_img[0], result_addr->size[0],
                 result_addr->virt_img[1], result_addr->size[1]);

    uint64_t vaddr = (uint64_t)result_addr->virt_img[0];
    uint64_t size = result_addr->size[0];

    ret = hb_mem_invalidate_buf_with_vaddr(vaddr, size);
    if (ret < 0) {
      vio_test_err("stitch invalid dst 0 failed\n");
    }

    vaddr = (uint64_t)result_addr->virt_img[1];
    size = result_addr->size[1];

    ret = hb_mem_invalidate_buf_with_vaddr(vaddr, size);
    if (ret < 0) {
      vio_test_err("stitch invalid dst 1 failed\n");
    }

    buf_ctl_en_lock(stitch_res->dst_buf_ctl);
    push_queue(stitch_res->dst_buf_ctl, &(stitch_dst_node->node), DONE);
    vio_test_info("STITCH: stitch_dst_node push done -> (FREE_Q %d READY_Q %d "
                  "DONE_Q %d)\n",
                  g_stitch_res.dst_buf_ctl->queued_count[FREE],
                  g_stitch_res.dst_buf_ctl->queued_count[READY],
                  g_stitch_res.dst_buf_ctl->queued_count[DONE]);
    buf_ctl_un_lock(stitch_res->dst_buf_ctl);
    sem_post(&g_idu_sem);

  } else {
    vio_test_dbg("STITCH: stitch hb_videostitch_process failed.\n");
  }
  loop_stitch++;

  for (uint32_t i = 0; i < STITCH_SRC_IMAGE_CH; i++) {
    buf_ctl_en_lock(stitch_res->src_buf_ctl[i]);
    push_queue(stitch_res->src_buf_ctl[i], &(stitch_src_node[i]->node), DONE);
    vio_test_dbg(
        "STITCH: stitch_src_node %d push buf_index %d  back to DONE. addr0 %p "
        "addr1 %p pddr0 %lx pddr1 %lx(FREE_Q %d READY_Q %d DONE_Q %d)\n",
        i, stitch_src_node[i]->normal_buf.img_info.buf_index,
        stitch_src_node[i]->normal_buf.img_addr.addr[0],
        stitch_src_node[i]->normal_buf.img_addr.addr[1],
        stitch_src_node[i]->normal_buf.img_addr.paddr[0],
        stitch_src_node[i]->normal_buf.img_addr.paddr[1],
        stitch_res->dst_buf_ctl->queued_count[FREE],
        stitch_res->dst_buf_ctl->queued_count[READY],
        stitch_res->dst_buf_ctl->queued_count[DONE]);
    buf_ctl_un_lock(stitch_res->src_buf_ctl[i]);
  }

  if (ret) {
    vio_test_dbg("STITCH: hb_videostitch_process failed.\n");
    return -1;
  }
  return 0;
}

void *stitch_inner_process_worker_thread(void *arg) {
  int32_t ret;
  int32_t err_num = 0;
  stitch_resource_t *resource = (stitch_resource_t *)arg;
  vio_print_dbg("Stitch_inner_process Ready !\n");
  while (resource->running == 1) {
    ret = stitch_inner_process(resource);
    if (ret < 0) {
      err_num++;
      vio_test_dbg("Test stitch_inner_process faild, total err %d \n", err_num);
    }
    usleep(100);
  }
  return NULL;
}

int32_t init_gdc(uint32_t pipeline_id, char *filename) {
  int32_t ret = 0;
  struct stat fileStat;

  if (stat(filename, &fileStat) != 0) {
    printf("Failed to get file stats. cfg file = %s\n", filename);
    return -1;
  }
  for (uint32_t i = 0; i < HB_VIO_PIPELINE_MAX; i++) {
    memset(&gdc_config_buf[i], 0, sizeof(hb_mem_common_buf_t));
  }

  ret = hb_mem_alloc_com_buf(
      fileStat.st_size,
      HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
          HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
          HB_MEM_USAGE_CACHED,
      &gdc_config_buf[pipeline_id]);
  if (ret < 0) {
    printf("hb_mem_alloc_com_buf alpha_lut faild, ret = %d\n", ret);
    return -1;
  }
  ret = load_file_2_buff(filename, (char *)gdc_config_buf[pipeline_id].virt_addr,
                   fileStat.st_size);
  if (ret < 0) {
    return -1;
  }
  hb_mem_flush_buf_with_vaddr((uint64_t)gdc_config_buf[pipeline_id].virt_addr,
                              fileStat.st_size);
  ret = hb_vio_start_pipeline(pipeline_id);
  if (ret < 0) {
    (void)hb_mem_free_buf(gdc_config_buf[pipeline_id].fd);
    printf("vpm start %d err!, ret = %d\n", pipeline_id, ret);
    return -1;
  }
  ret = hb_vio_set_gdc_cfg(pipeline_id,
                           (uint32_t *)gdc_config_buf[pipeline_id].virt_addr,
                           fileStat.st_size);
  if (ret < 0) {
    hb_vio_stop_pipeline(pipeline_id);
    (void)hb_mem_free_buf(gdc_config_buf[pipeline_id].fd);
    printf("gdc_cfg_bin_update err\n");
    return -1;
  }
  return 0;
}

void deinit_gdc(uint32_t pipeline_id) {
  if (gdc_config_buf[pipeline_id].virt_addr != NULL) {
    hb_mem_free_buf_with_vaddr((uint64_t)gdc_config_buf[pipeline_id].virt_addr);
    gdc_config_buf[pipeline_id].virt_addr = NULL;
  }
}

int init_gdc_stitch(void) {
  int ret = 0;
  char res_file_name[128] = {0};

  // init gdc
  for (uint32_t i = 0; i < HB_VIO_PIPELINE_MAX; i++) {
    g_src_buf_ctl[i] = NULL;
    if (((g_port_mask >> i) & 0x0001) == 0)
      continue;
    memset(res_file_name, 0, sizeof(res_file_name));
    sprintf(res_file_name, "%s/%s", g_full_res_path, "gdc.bin");
    ret = init_gdc(i, res_file_name);
    g_src_buf_ctl[i] = buf_trans_controler_init(i, HB_VIO_GDC_DATA, 8);
    if (ret < 0) {
      for (uint32_t j = 0; j < i; j++) {
        if (((g_port_mask >> j) & 0x0001) == 0)
          continue;
        buf_trans_controler_deinit(g_src_buf_ctl[j]);
        deinit_gdc(j);
      }
      hb_vio_deinit();
      return -1;
    }
  }
  // init stitch
  const char *alpha_file = "/app/sample/S83_Sample/S83E06_Tros/"
                           "vio_typical_sample/res/alpha_2000_2000.bin";
  const char *beta_file = "/app/sample/S83_Sample/S83E06_Tros/"
                          "vio_typical_sample/res/beta_2000_2000.bin";
  char stitch_cfg_file[255] =
      "/app/sample/S83_Sample/S83E06_Tros/vio_typical_sample/cfg/"
      "stitch_four_in_one_1080p.json";

  const char *stitch_roi_file = stitch_cfg_file;
  stitch_roi_file = g_stitch_config;

  ret = stitch_cfg_parser(stitch_roi_file, &g_stitch_res);
  if (ret < 0) {
    printf("stitch_cfg_parser fail\n");
    return -1;
  }
  ret = stitch_init(alpha_file, beta_file, &g_stitch_res);
  if (ret < 0) {
    printf("stitch_init fail\n");
    return -1;
  }

  uint32_t stitch_src_ctl_id = 0;
  for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
    if (((g_port_mask >> id) & 0x0001) == 0)
      continue;
    // Limit Max 4 src chn for stitch
    if (stitch_src_ctl_id >= STITCH_SRC_IMAGE_CH) {
      printf("stitch_src_ctl_id %d is invalid\n", stitch_src_ctl_id);
      return -1;
    }
    g_stitch_res.src_buf_ctl[stitch_src_ctl_id] = g_src_buf_ctl[id];
    if (g_stitch_res.src_buf_ctl[stitch_src_ctl_id] == NULL) {
      printf("stitch_src_ctl is null\n");
      return -1;
    }
    stitch_src_ctl_id++;
  }
  pthread_mutex_init(&g_stitchTest_lock, NULL);
  return 0;
}

int deinit_gdc_stitch() {
  int ret = 0;
  for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
    if (((g_port_mask >> id) & 0x0001) == 0)
      continue;
    if (g_src_buf_ctl[id] != NULL) {
      buf_trans_controler_deinit(g_src_buf_ctl[id]);
    }
  }
  stitch_deinit(&g_stitch_res);

  if (ret < 0) {
    vio_print_err("deinit_stitch err!\n");
    return -1;
  }
  for (uint32_t i = 0; i < HB_VIO_PIPELINE_MAX; i++) {
    if (((g_port_mask >> i) & 0x0001) == 0)
      continue;
    deinit_gdc(i);
  }
  pthread_mutex_destroy(&g_stitchTest_lock);
  return 0;
}

int main(int argc, char *argv[]) {
  int ret = 0;
  pthread_t thid[HB_VIO_PIPELINE_MAX];
  uint32_t pipe_id[HB_VIO_PIPELINE_MAX];
  pthread_t stitch_worker_thid;

  signal(SIGINT, get_exit_signal);

  // get opts
  ret = get_opts_for_vio(argc, argv);
  if (ret < 0) {
    vio_print_err("get opts err!\n");
    return -1;
  }
  dp_worker_init();
  start_timer();
#ifdef ENABLE_BPU
  if (g_bpu_enable_mask > 0) {
    ret = bpu_dnn_init(g_bpu_hbm);
    if (ret < 0) {
      vio_print_err("bpu_hbm_init\n");
      goto err;
    }
  }
#endif

  ret = disp_init();
  if (ret < 0) {
    vio_print_err("disp_init\n");
    goto err;
  }
  ret = hb_vio_init(g_vpm_config);
  if (ret < 0) {
    vio_print_err("hb_vio_init\n");
    goto err;
  }

  ret = hb_cam_init(0, g_cam_config);
  if (ret < 0) {
    hb_vio_deinit();
    vio_print_err("hb_cam_init\n");
    goto err;
  }

  ret = init_gdc_stitch();
  if (ret < 0) {
    vio_print_err("hb_gdc_stitch_init\n");
    goto err;
  }

#ifdef ENABLE_HBPLAYER
  vio_typical_sample_event = hb_tool_start_transfer(0);
  if (vio_typical_sample_event != NULL) {
    hb_tool_event_setcb(vio_typical_sample_event, NULL, NULL, NULL, NULL, NULL);
  } else {
    vio_print_err("vio_typical_sample_event is NULL\n");
    ret = -1;
    goto err;
  }
#endif

#ifdef ENABLE_LOOPBACK
  ret = wait_idu_tx_flow_ready();
  if (ret < 0) {
    hb_cam_deinit(0);
    hb_vio_deinit();
    disp_deinit();
    vio_print_err("wait_idu_tx_flow_ready\n");
    goto err;
  }
#endif

  for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
    if (((g_port_mask >> id) & 0x0001) == 0)
      continue;

    ret = hb_vio_start_pipeline(id);
    if (ret < 0) {
      hb_cam_deinit(0);
      hb_vio_deinit();
      vio_print_err("hb_vio_start_pipeline\n");
      goto err;
    } else {
      vio_print_info("hb_vio_start_pipeline done\n");
    }
    ret = hb_cam_start(id);
    if (ret < 0) {
      hb_vio_stop_pipeline(id);
      hb_cam_deinit(0);
      hb_vio_deinit();
      vio_print_err("hb_cam_start\n");
      goto err;
    }

    pipe_id[id] = id;
	g_stitch_res.running = 1;
    ret = pthread_create(&thid[id], NULL, vio_worker_thread,
                         (void *)(&pipe_id[id]));
    if (ret != 0) {
      vio_print_err("vio_worker_thread thread create failed\n");
      return ret;
    }

    vio_print_dbg("pipe(%d)Test vio work thread---running.\n", id);
  }

  ret = pthread_create(&stitch_worker_thid, NULL,
                       stitch_inner_process_worker_thread,
                       (void *)(&g_stitch_res));
  if (ret != 0) {
    vio_print_err("stitch_inner_process_worker_thread thread create failed\n");
    return ret;
  }
#ifdef __linux__
  printf("Test stitch_inner_process wosrk thread %lu---running.\n",
         stitch_worker_thid);
#elif defined(__QNX__)
  printf("Test stitch_inner_process wosrk thread %d---running.\n",
         stitch_worker_thid);
#endif
  pthread_join(stitch_worker_thid, NULL);

  for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
    if (((g_port_mask >> id) & 0x0001) == 0)
      continue;
    pthread_join(thid[id], NULL);
    vio_print_dbg("pipe(%d)Test vio work thread---join done.\n", id);
  }

  dp_worker_deinit();

  vio_test_info("disp_deinit start\n");
  ret |= disp_deinit();

  for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
    if (((g_port_mask >> id) & 0x0001) == 0)
      continue;

    ret = hb_cam_stop(id);
    if (ret < 0) {
      hb_vio_stop_pipeline(id);
      hb_cam_deinit(0);
      hb_vio_deinit();
      vio_print_err("hb_cam_stop\n");
      goto err;
    }
    ret = hb_vio_stop_pipeline(id);
    if (ret < 0) {
      hb_cam_deinit(0);
      hb_vio_deinit();
      vio_print_err("hb_vio_stop_pipeline\n");
      goto err;
    }
  }


#ifdef ENABLE_BPU
  if (g_bpu_enable_mask > 0) {
    bpu_dnn_deinit();
  }
#endif


  vio_test_info("deinit_gdc_stitch start\n");
  ret |= deinit_gdc_stitch();
  vio_test_info("deinit_gdc_stitch end\n");
  ret |= hb_cam_deinit(0);
  vio_test_info("hb_vio_deinit start\n");
  ret |= hb_vio_deinit();

err:
  return ret;
}
