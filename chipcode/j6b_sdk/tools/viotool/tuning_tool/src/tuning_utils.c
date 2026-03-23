#include "hb_mem_mgr.h"
#include "tuning_tool.h"
void pauser(const char *str)
{
	int32_t start = 0;
	tuning_log("pause: %s, press  to start", str);
	while (1) {
		(void)scanf("%d", &start);
		if (start)
			break;
	}
}

uint64_t tuning_gettime_us(void)
{
	struct timespec tp;
	uint64_t timeTmp;
#ifdef __linux__
	(void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp);
#elif defined(__QNX__)
	(void)clock_gettime(CLOCK_MONOTONIC, &tp);
#endif
	timeTmp = (((uint64_t)tp.tv_sec * 1000000) +
		   ((uint64_t)tp.tv_nsec / 1000));

	return timeTmp;
}

void  tuning_utils_log_warpper(const char *format, ...)
{
	va_list ptr;
	char logBuf[1024] = { 0 };
	char secPrefix[512] = { 0 };

	(void)snprintf(secPrefix, 512, "[%.6lf]",
		       (float)tuning_gettime_us() / 1000000.0);

	va_start(ptr, format);
	(void)vsnprintf(logBuf, 1024, format, ptr);
	va_end(ptr);
	(void)printf("%s%s", secPrefix, logBuf);
}

static int32_t raw_filter(const struct dirent *entry)
{
	char *ext = strrchr(entry->d_name, '.');
	return (ext && strcmp(ext, ".raw") == 0);
}

static int32_t ctx_filter(const struct dirent *entry)
{
	char *ext = strrchr(entry->d_name, '.');
	return (ext && strcmp(ext, ".ctx") == 0);
}

int32_t get_raw_files(const char *dir_path, char file_list[][MAX_PATH])
{
	struct dirent **namelist;
	int count;

	if (dir_path == NULL) {
		tuning_log("dirtrory path is NULL");
		return -1;
	}

	count = scandir(dir_path, &namelist, raw_filter, alphasort);
	if (count < 0) {
		perror("scandir");
		return -1;
	}

	if (count > MAX_FILES) {
		tuning_log("Too many files in directory!");
		count = MAX_FILES;
	}

	for (int i = 0; i < count; i++) {
		snprintf(file_list[i], MAX_PATH, "%s/%s", dir_path, namelist[i]->d_name);
		free(namelist[i]);
	}
	free(namelist);
	return count;
}

int32_t get_ctx_files(const char *dir_path, char file_list[][MAX_PATH])
{
	struct dirent **namelist;
	int count;

	if (dir_path == NULL) {
		tuning_log("dirtrory path is NULL");
		return -1;
	}

	count = scandir(dir_path, &namelist, ctx_filter, alphasort);
	if (count < 0) {
		perror("scandir");
		return -1;
	}

	if (count > MAX_FILES) {
		tuning_log("Too many files in directory!");
		count = MAX_FILES;
	}

	for (int i = 0; i < count; i++) {
		snprintf(file_list[i], MAX_PATH, "%s/%s", dir_path, namelist[i]->d_name);
		free(namelist[i]);
	}
	free(namelist);
	return count;
}

int32_t dumpToFile2plane(char *filename, char *srcBuf1, char *srcBuf2, unsigned int size1, unsigned int size2)
{
	FILE *fp = NULL;
	size_t written;

	fp = fopen(filename, "wb");
	if (fp == NULL) {
		tuning_log("open(%s) fail", filename);
		return -1;
	}

	written = fwrite(srcBuf1, size1, 1, fp);
	if (written != 1) {
		tuning_log("Failed to write srcBuf1 to file %s.", filename);
		fclose(fp);
		return -1;
	}

	written = fwrite(srcBuf2, size2, 1, fp);
	if (written != 1) {
		tuning_log("Failed to write srcBuf2 to file %s.", filename);
		fclose(fp);
		return -1;
	}

	fflush(fp);
	fclose(fp);
	tuning_log("Filedump(%s, size(%d) is successed", filename, size1 + size2);
	return 0;
}

int32_t dumpToFile(char *filename, char *srcBuf, unsigned int size)
{
	FILE *fp = NULL;
	size_t written;

	fp = fopen(filename, "wb");
	if (fp == NULL) {
		tuning_log("open(%s) fail", filename);
		return -1;
	}

	written = fwrite(srcBuf, size, 1, fp);
	if (written != 1) {
		tuning_log("Failed to write srcBuf to file %s, written = %ld, size = %d", filename, written, size);
		perror("fwrite");
		fclose(fp);
		return -1;
	}

	fflush(fp);
	fclose(fp);
	tuning_log("Filedump(%s, size(%d) is successed", filename, size);
	return 0;
}

int32_t dumpToFileAppend(char *filename, char *srcBuf, unsigned int size)
{
	FILE *fp = NULL;
	size_t written;

	fp = fopen(filename, "ab");
	if (fp == NULL) {
		tuning_log("open(%s) fail", filename);
		return -1;
	}

	written = fwrite(srcBuf, 1, size, fp);
	if (written != size) {
		tuning_log("Failed to write srcBuf to file %s.", filename);
		fclose(fp);
		return -1;
	}

	fflush(fp);
	fclose(fp);
	tuning_log("Filedump(%s, size(%d) is successed", filename, size);
	return 0;
}

int32_t time_cost_ms(struct timeval *start, struct timeval *end)
{
	int32_t time_ms = -1;
	time_ms = ((end->tv_sec * 1000 + end->tv_usec / 1000) - (start->tv_sec * 1000 + start->tv_usec / 1000));
	// tuning_log("time cost %d ms ", time_ms);
	return time_ms;
}

int32_t tuning_hbn_ynr_hbplayer_show(void* event, uint32_t pipe_id, hbn_vnode_image_group_t* img_group)
{
#ifdef ENABLE_HBPLAYER
	pic_info_t info_yuv = {0};
	char *plane0_addr = NULL;
	char *plane1_addr = NULL;
	uint32_t plane_size[HBN_VIO_BUFFER_MAX_PLANES] = {0};

	info_yuv.type = YUV_DATA;
	info_yuv.frame_id = img_group->info.frame_id;
	info_yuv.width = img_group->buf_group.graph_group[0].width;
	info_yuv.height = img_group->buf_group.graph_group[0].height;
	info_yuv.stride =  img_group->buf_group.graph_group[0].stride;
	info_yuv.chn_id = 0;
	info_yuv.pipe_id = pipe_id;
	plane0_addr = (char*)img_group->buf_group.graph_group[0].virt_addr[0];
	plane1_addr = (char*)img_group->buf_group.graph_group[0].virt_addr[1];
	plane_size[0] = img_group->buf_group.graph_group[0].size[0];
	plane_size[1] = img_group->buf_group.graph_group[0].size[1];

	hb_tool_send_yuv_pic((tool_event_t *)event, &info_yuv, (void *)plane0_addr, plane_size[0],
				     (void *)(plane1_addr), plane_size[1], 0, 0);
#endif
	return 0;
}
int32_t tuning_hbn_isp_hbplayer_show(void *event, uint32_t pipe_id, hbn_vnode_image_group_t* img_group, void* tuning_data)
{
#ifdef ENABLE_HBPLAYER
	pic_info_t info_yuv = {0};
	pic_info_t info_raw = {0};
	char *plane0_addr = NULL;
	char *plane1_addr = NULL;
	char *plane2_addr = NULL;
	uint32_t plane_size[HBN_VIO_BUFFER_MAX_PLANES] = {0};

	info_yuv.type = YUV_DATA;
	info_yuv.frame_id = img_group->info.frame_id;
	info_yuv.width = img_group->buf_group.graph_group[0].width;
	info_yuv.height = img_group->buf_group.graph_group[0].height;
	info_yuv.stride =  img_group->buf_group.graph_group[0].stride;
	info_yuv.chn_id = 0;
	info_yuv.pipe_id = pipe_id;
	plane0_addr = (char*)img_group->buf_group.graph_group[0].virt_addr[0];
	plane1_addr = (char*)img_group->buf_group.graph_group[0].virt_addr[1];
	plane_size[0] = img_group->buf_group.graph_group[0].size[0];
	plane_size[1] = img_group->buf_group.graph_group[0].size[1];

	info_raw.type = RAW_DATA;
	info_raw.frame_id = img_group->info.frame_id;
	info_raw.width = img_group->buf_group.graph_group[1].width;
	info_raw.height = img_group->buf_group.graph_group[1].height;
	info_raw.stride =  img_group->buf_group.graph_group[1].stride;
	info_raw.chn_id = 0;
	info_raw.pipe_id = pipe_id;
	plane2_addr = (char*)img_group->buf_group.graph_group[1].virt_addr[0];
	plane_size[2] = img_group->buf_group.graph_group[1].size[0];
	switch (img_group->buf_group.graph_group[1].format) {
		case MEM_PIX_FMT_RAW12:
			info_raw.format = RAW_12;
			break;
		case MEM_PIX_FMT_RAW16:
			info_raw.format = RAW_16;
			break;
		default:
			break;
	}

	if (img_group->buf_group.bit_map >> 1 != 0) {
		if (tuning_data != NULL) {
			hb_tool_send_raw_pic((tool_event_t *)event, &info_raw, (void *)plane2_addr, plane_size[2],
					     tuning_data, info_raw.stride);
		} else {
			hb_tool_send_raw_pic((tool_event_t *)event, &info_raw, (void *)plane2_addr, plane_size[2], 0,
					     0);
		}
	}

	if (tuning_data != NULL) {
		hb_tool_send_yuv_pic((tool_event_t *)event, &info_yuv, (void *)plane0_addr, plane_size[0],
				     (void *)(plane1_addr), plane_size[1], tuning_data, info_yuv.stride);
	} else {
		hb_tool_send_yuv_pic((tool_event_t *)event, &info_yuv, (void *)plane0_addr, plane_size[0],
				     (void *)(plane1_addr), plane_size[1], 0, 0);
	}
#endif
	return 0;
}

int32_t tuning_isp_hbplayer_show(void *event, const hb_vio_buffer_t *normal_buf, void* tuning_data)
{
#ifdef ENABLE_HBPLAYER
	uint32_t pipe_id;
	uint32_t size;
	char *plane0_addr = NULL;
	char *plane1_addr = NULL;
	char *plane2_addr = NULL;
	uint32_t plane_size[HBN_VIO_BUFFER_MAX_PLANES] = {0};
	pic_info_t info_yuv = {0};
	pic_info_t info_raw = {0};

	if(normal_buf == NULL) {
		tuning_log("NULL param set, err.");
		return -1;
	}
	pipe_id = normal_buf->img_info.pipeline_id;

	plane0_addr = normal_buf->img_addr.addr[0];
	plane1_addr = normal_buf->img_addr.addr[1];
	plane2_addr = normal_buf->img_addr.addr[2];

	info_yuv.type = YUV_DATA;
	info_yuv.frame_id = normal_buf->img_info.frame_id;
	info_yuv.width = normal_buf->img_addr.width;
	info_yuv.height = normal_buf->img_addr.height;
	info_yuv.stride =  normal_buf->img_addr.stride_size;
	info_yuv.chn_id = 0;
	info_yuv.pipe_id = pipe_id;

	info_raw.type = RAW_DATA;
	info_raw.frame_id = normal_buf->img_info.frame_id;
	info_raw.width = normal_buf->img_addr.width;
	info_raw.height = normal_buf->img_addr.height;
	info_raw.stride =  normal_buf->img_addr.stride_size;
	info_raw.chn_id = 0;
	info_raw.pipe_id = pipe_id;

	size = info_yuv.height * info_yuv.width;
	switch (normal_buf->img_info.img_format) {
	case HB_YUV422:
		info_yuv.format = YUV422;
		plane_size[0] = size;
		plane_size[1] = size;
		break;
	case HB_YUV422_RAW12:
		info_yuv.format = YUV422;
		plane_size[0] = size;
		plane_size[1] = size;
		info_raw.format = RAW_12;
		info_raw.stride = normal_buf->img_addr.width *3 /2;
		plane_size[2] = size * 3 / 2;
		break;
	case HB_YUV422_RAW16:
		info_yuv.format = YUV422;
		plane_size[0] = size;
		plane_size[1] = size;
		info_raw.format = RAW_16;
		info_raw.stride = normal_buf->img_addr.width * 2;
		plane_size[2] = size * 2;
		break;
	case HB_YUV420SP:
		info_yuv.format = YUVNV12;
		plane_size[0] = size;
		plane_size[1] = size/2;
		break;
	case HB_YUV420SP_RAW12:
		info_yuv.format = YUVNV12;
		plane_size[0] = size;
		plane_size[1] = size/2;
		info_raw.format = RAW_12;
		info_raw.stride = normal_buf->img_addr.width * 3 / 2;
		plane_size[2] = size * 3 / 2;
		break;
	case HB_YUV420SP_RAW16:
		info_yuv.format = YUVNV12;
		plane_size[0] = size;
		plane_size[1] = size/2;
		info_raw.format = RAW_16;
		info_raw.stride = normal_buf->img_addr.width * 2;
		plane_size[2] = size * 2;
		break;
	default:
		tuning_log("invaild image format %d\n", (int32_t)normal_buf->img_info.img_format);
		return -1;
	}

	if (plane2_addr != NULL && plane_size[2] != 0) {
		// tuning_log("pipe %d chn %d send raw frame_id %d", pipe_id, info_raw.chn_id, info_raw.frame_id);
		if (tuning_data != NULL) {
			hb_tool_send_raw_pic((tool_event_t *)event, &info_raw, (void *)plane2_addr, plane_size[2],
					     tuning_data, info_raw.stride);
		} else {
			hb_tool_send_raw_pic((tool_event_t *)event, &info_raw, (void *)plane2_addr, plane_size[2], 0,
					     0);
		}

	}

	if (size == 0 || plane0_addr == NULL || plane1_addr == NULL) {
		tuning_log("Pipe(%u) invaild frame %d size w x h = %d x %d stride %d, skip send hbplayer\n", pipe_id,
			   info_yuv.frame_id, info_yuv.width, info_yuv.height, info_yuv.stride);
		return -1;
	} else {
		// tuning_log("pipe %d chn %d send yuv frame_id %d", pipe_id, info_yuv.chn_id, info_yuv.frame_id);
		if (tuning_data != NULL) {
			hb_tool_send_yuv_pic((tool_event_t *)event, &info_yuv, (void *)plane0_addr, plane_size[0],
					     (void *)(plane1_addr), plane_size[1], tuning_data, info_yuv.stride);
		} else {
			hb_tool_send_yuv_pic((tool_event_t *)event, &info_yuv, (void *)plane0_addr, plane_size[0],
					     (void *)(plane1_addr), plane_size[1], 0, 0);
		}
	}
#endif
	return 0;
}

int32_t tuning_pym_hbplayer_show(void *event, const pym_buffer_v3_t *pym_buf, PYM_LAYER_TYPE_E enable_layer)
{
	uint32_t pipe_id;
	uint32_t img_width = 0;
	uint32_t img_height = 0;
	uint32_t img_stride_size = 0;
	char	*plane0_addr = NULL;
	char	*plane1_addr = NULL;
	uint32_t type_index = 0;

	if (pym_buf == NULL || enable_layer >= PYM_INVAILD_DATA) {
		tuning_log("invaild param set, err.");
		return -1;
	}
	pipe_id = pym_buf->pym_img_info.pipeline_id;
	int buf_index = pym_buf->pym_img_info.buf_index;

#ifdef ENABLE_HBPLAYER
	pic_info_t hbplayer_info = {0};

	hbplayer_info.type = YUV_DATA;
	hbplayer_info.format = YUVNV12;
	hbplayer_info.frame_id = pym_buf->pym_img_info.frame_id;
	hbplayer_info.pipe_id = pipe_id;
	hbplayer_info.chn_id = enable_layer;

	if (enable_layer >= PYM_DS0_DATA && enable_layer <= PYM_DS5_DATA) {
		type_index = (uint32_t)(enable_layer);
		img_width = pym_buf->ds_out[type_index].width;
		img_height = pym_buf->ds_out[type_index].height;
		img_stride_size = pym_buf->ds_out[type_index].stride_size;
		plane0_addr = pym_buf->ds_out[type_index].addr[0];
		plane1_addr = pym_buf->ds_out[type_index].addr[1];
	}

	hbplayer_info.width = img_width;
	hbplayer_info.height = img_height;
	hbplayer_info.stride = img_stride_size;

	uint32_t size = img_stride_size * img_height;
	if (size == 0 || plane0_addr == NULL || plane1_addr == NULL) {
		tuning_log(
			"Pipe(%u)layer type %d off %d invaild frame %d buf%d size w x h = %d x %d stride %d, skip send hbplayer",
			pipe_id, enable_layer, type_index,
			hbplayer_info.frame_id, buf_index, hbplayer_info.width,
			hbplayer_info.height, hbplayer_info.stride);
		return -1;
	}
	hb_tool_send_yuv_pic(event, &hbplayer_info, (void *)plane0_addr,
			     size, (void *)(plane1_addr), size / 2, 0, 0);
	// tuning_log(
	// 	"Pipe(%u)layer type %d off %d  Send to Hbplayer frame %d buf%d size w x h = %d x %d stride %d plane size %d add0 %p add1 %p",
	// 	pipe_id, enable_layer, type_index, hbplayer_info.frame_id, buf_index, hbplayer_info.width,
	// 	hbplayer_info.height, hbplayer_info.stride, size, plane0_addr, plane1_addr);
#endif
	return 0;
}
