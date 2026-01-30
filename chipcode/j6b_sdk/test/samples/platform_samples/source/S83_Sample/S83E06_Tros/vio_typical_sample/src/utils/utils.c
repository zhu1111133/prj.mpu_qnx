#include "utils.h"
#include "cJSON.h"
#include "log.h"
#include "logging.h"
#include <ctype.h>
#include <errno.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define VIO_TEST_TIME_CALCULATE_UNIT_1000 1000
#define VIO_TEST_TIME_CALCULATE_UNIT_1000000 1000000
#define VIO_TEST_TIME_CALCULATE_UNIT_FLOAT_1000000 1000000.0f
#define MAX_VIO_TEST_PRINT_LENGTH 512
#define MAX_VIO_TEST_LARGE_PRINT_LENGTH 1024

#define GET_JSON_VALUE(n, f)                                                   \
  ((node = cJSON_GetObjectItem(n, #f)) == NULL) ? 0 : node->valueint

#define GET_JSON_STRING(n, f)                                                  \
  ((node = cJSON_GetObjectItem(n, #f)) == NULL) ? 0 : node->valuestring

#define STRCPY_JSON_STRING(n, f, out)                                          \
  ((node = cJSON_GetObjectItem(n, #f)) == NULL)                                \
      ? 0                                                                      \
      : strcpy(out, node->valuestring)

#define vio_test_pr_fmt(fmt)                                                   \
  "[VIO TEST UIIL COMM]:[%s][%d]" fmt, __func__, __LINE__

static pthread_mutex_t ion_lock = PTHREAD_MUTEX_INITIALIZER; /*PRQA S 3004*/
static uint32_t g_ion_opened = 0;
static int32_t m_ionClient = -1;

int64_t time_cost_ms(struct timeval *start, struct timeval *end) {
  int64_t time_ms = -1;
  time_ms = (int64_t)((end->tv_sec * 1000 + end->tv_usec / 1000) -
                      (start->tv_sec * 1000 + start->tv_usec / 1000));
  return time_ms;
}

uint64_t vio_test_gettime_us(void) {
  struct timespec tp;
  uint64_t timeTmp;

#ifdef __QNX__
  (void)clock_gettime(CLOCK_MONOTONIC, &tp);
#else
	(void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp);
#endif

  timeTmp =
      (((uint64_t)tp.tv_sec * (uint64_t)VIO_TEST_TIME_CALCULATE_UNIT_1000000) +
       ((uint64_t)tp.tv_nsec / (uint64_t)VIO_TEST_TIME_CALCULATE_UNIT_1000));

  return timeTmp;
}

static inline int32_t vio_test_get_loglevel(void) {
  char *loglevel_env = NULL;
  int32_t loglevel_value = ALOG_INFO_LEVEL;

  loglevel_env = getenv(LOGLEVEL_ENV);

  if (loglevel_env != NULL) {
    loglevel_value = atoi(loglevel_env);
    /* loglevel value should in the configuration area */
    if (((loglevel_value >= ALOG_ERROR_LEVEL) &&
         (loglevel_value <= ALOG_DEBUG_LEVEL)))
      return loglevel_value;
  }

  /* default log level */
  loglevel_value = ALOG_INFO_LEVEL;

  return loglevel_value;
}

static inline int32_t vio_test_loglevel_check(vio_test_log_level_e level) {
  int32_t loglevel = vio_test_get_loglevel();

  // print only in alog rang
  if (((int32_t)level <= loglevel) && (loglevel >= VIO_TEST_ERR) &&
      (loglevel <= VIO_TEST_DEBUG)) {
    return 0;
  } else {
    return -1;
  }
}

void vio_test_utils_log_warpper(vio_test_log_level_e level, const char *format,
                                ...) {
  va_list ptr;
  char logBuf[MAX_VIO_TEST_LARGE_PRINT_LENGTH] = {0};
  char secPrefix[MAX_VIO_TEST_PRINT_LENGTH] = {0};

  if (level >= MAX_VIO_TEST_LOG_LEVEL || (vio_test_loglevel_check(level) == -1))
    return;

  (void)snprintf(
      secPrefix, MAX_VIO_TEST_PRINT_LENGTH, "[%.6lf]",
      (float)vio_test_gettime_us() /
          VIO_TEST_TIME_CALCULATE_UNIT_FLOAT_1000000); /*PRQA S 5209*/

  va_start(ptr, format); /*PRQA S 0315*/
  (void)vsnprintf(logBuf, MAX_VIO_TEST_LARGE_PRINT_LENGTH, format, ptr);
  va_end(ptr);

  switch (level) {
  case VIO_TEST_INFO:
    (void)android_printLog_info("%s%s", secPrefix, logBuf);
    break;
  case VIO_TEST_ERR:
    (void)android_printLog_err("%s%s", secPrefix, logBuf);
    break;
  case VIO_TEST_DEBUG:
    (void)android_printLog_dbg("%s%s", secPrefix, logBuf);
    break;
  case VIO_TEST_WARN:
    (void)android_printLog_warn("%s%s", secPrefix, logBuf);
    break;
  default:
    (void)android_printLog_dbg("%s%s", secPrefix, logBuf);
    break;
  }
}

static inline void get_cfg_string(char *dst, char *src) {
  if (src == NULL)
    return;
  strcpy(dst, src);
}

int32_t load_file_2_buff(const char *path, char *filebuff, int32_t size) {
  FILE *file = NULL;
  struct stat statbuf;
  uint32_t size_read = 0;
  int32_t ret = 0;
  file = fopen(path, "r");
  if (NULL == file) {
    printf("file %s open failed\n", path);
    return -1;
  }
  ret = stat(path, &statbuf);
  if (0 == statbuf.st_size || ret < 0) {
    printf("read file size is zero:%s, %ld, %d\n", path, statbuf.st_size, size);
    fclose(file);
    return -1;
  }
  size_read = fread(filebuff, 1, size, file);
  fclose(file);
  return size_read;
}

int32_t vpm_hb_mem_init(void) {
  uint32_t v_major, V_minor, v_patch;

  pthread_mutex_lock(&ion_lock);
  if (g_ion_opened == 0u) {
    m_ionClient = hb_mem_module_open();
    if (m_ionClient < 0) {
      vio_test_err("hb_mem_module_open failed ret %d\n", m_ionClient);
      m_ionClient = -1;
      g_ion_opened = 0;
      pthread_mutex_unlock(&ion_lock);
      return -1;
    }
    hb_mem_get_version(&v_major, &V_minor, &v_patch);
    vio_test_dbg("hb_mem_module_open success version: %u.%u.%u\n", v_major,
                 V_minor, v_patch);
    g_ion_opened = 1;
  } else {
    g_ion_opened++;
    vio_test_dbg("skip hb mem open count %d.\n", g_ion_opened);
  }
  pthread_mutex_unlock(&ion_lock);
  return 0;
}
void vpm_hb_mem_deinit(void) {
  int32_t ret;

  pthread_mutex_lock(&ion_lock);
  if (g_ion_opened > 0u) {
    g_ion_opened--;
    vio_test_dbg("Try release hb mem  open count %d.\n", g_ion_opened);
  }

  if ((g_ion_opened == 0u) && (m_ionClient == 0)) {
    ret = hb_mem_module_close();
    if (ret < 0) {
      vio_test_dbg("hb_mem_module_close failed ret %d\n", ret);
    } else {
      vio_test_dbg("vpm release hb mem done.\n");
    }
    m_ionClient = -1;
    g_ion_opened = 0;
  }
  pthread_mutex_unlock(&ion_lock);
  return;
}

int32_t alloc_com_buffer(hb_mem_common_buf_t *buf, uint32_t size,
                         uint32_t cached) {
  int32_t ret;
  int64_t alloc_flags = 0;

  alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED |
                HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
                HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

  memset(buf, 0, sizeof(hb_mem_common_buf_t));
  if (cached == 1)
    alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

  ret = hb_mem_alloc_com_buf(size, alloc_flags, buf);
  if (ret < 0) {
    vio_test_err("hb_mem_alloc_com_buf size %u failed \n", size);
    return ret;
  }

  vio_test_info("vpm_hb_mem_alloc_phy alloc cached buffer 0x%llx\n",
                buf->phys_addr);

  return ret;
}

int32_t alloc_graphic_buffer(hbn_vnode_image_t *img, uint32_t width,
                             uint32_t height, uint32_t cached, int32_t format) {
  int32_t ret;
  int64_t alloc_flags = 0;
  int32_t stride;
  /* int32_t format = MEM_PIX_FMT_NV12; */

  alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED |
                HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
                HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

  memset(img, 0, sizeof(hbn_vnode_image_t));
  if (cached == 1)
    alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

  switch (format) {
  case MEM_PIX_FMT_RAW24:
    stride = width * 3;
    break;
  case MEM_PIX_FMT_RAW16:
    stride = width * 2;
    break;
  case MEM_PIX_FMT_RAW12:
    stride = width * 3 / 2;
    break;
  case MEM_PIX_FMT_RAW8:
    stride = width;
    break;
  default:
    stride = width;
    break;
  }
  ret = hb_mem_alloc_graph_buf(width, height, format, alloc_flags, stride,
                               height, &img->buffer);
  if (ret < 0) {
    vio_test_err("hb_mem_alloc_graph_buf ret %d failed \n", ret);
    return ret;
  }

  return ret;
}

int dumpToFile(char *filename, char *srcBuf, unsigned int size)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		vio_test_dbg("ERRopen(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size);

	if (buffer == NULL) {
		vio_test_dbg(":malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);

	fflush(stdout);

	fwrite(buffer, 1, size, yuvFd);

	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer)
		free(buffer);

	vio_test_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		vio_test_dbg("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);

	if (buffer == NULL) {
		vio_test_dbg("ERR:malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);
	memcpy(buffer + size, srcBuf1, size1);

	fflush(stdout);

	fwrite(buffer, 1, size + size1, yuvFd);

	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer)
		free(buffer);

	vio_test_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

void dump_pym_buf(uint32_t pipe_id, uint32_t pym_id, pym_buffer_v3_t *pym_buf, int count)
{
	if (pym_buf == NULL) {
		vio_test_dbg("dump_pym_buf buf null.\n");
		return;
	}
	char file_name[256];
	int size;
	int32_t loop_count = count;

	for (int32_t i = 0; i < 6; i++) {
		snprintf(file_name, sizeof(file_name), "%dx%d_pipe%u_pym_ds%d_f%u_roi_%d.yuv",
			 pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height, pipe_id, i,
			 pym_buf->pym_img_info.frame_id, loop_count);
		size = pym_buf->ds_out[i].height * pym_buf->ds_out[i].stride_size;
		if (pym_buf->ds_out[i].addr[0] != NULL) {
			if (pym_buf->ds_out[i].addr[1] != NULL) {
				dumpToFile2plane(file_name, pym_buf->ds_out[i].addr[0], pym_buf->ds_out[i].addr[1],
						 size, size / 2);
			} else {
				dumpToFile(file_name, pym_buf->ds_out[i].addr[0], size);
			}
			vio_test_dbg("ds%d w%dxh%d %s\n", i, pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height,
				      file_name);
		}
	}
}