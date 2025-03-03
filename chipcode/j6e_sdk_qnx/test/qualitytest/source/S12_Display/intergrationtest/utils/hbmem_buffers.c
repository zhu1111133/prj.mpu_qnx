#include <string.h>
#include <pthread.h>
#include <sys/types.h>
#include <test_log_utils.h>
#include <hbmem_buffers.h>

static pthread_mutex_t g_ion_lock = PTHREAD_MUTEX_INITIALIZER;
static uint32_t g_ion_opened = 0;
static int32_t g_ionClient = -1;

int32_t disp_hb_mem_init(void)
{
	uint32_t v_major, v_minor, v_patch;

	pthread_mutex_lock(&g_ion_lock);
	if (g_ion_opened == 0u) {
		g_ionClient = hb_mem_module_open();
		if (g_ionClient < 0) {
			disp_gtest_err("hb_mem_module_open failed ret %d\n", g_ionClient);
			g_ionClient = -1;
			g_ion_opened = 0;
			pthread_mutex_unlock(&g_ion_lock);
			return -1;
		}
		hb_mem_get_version(&v_major, &v_minor, &v_patch);
		disp_gtest_dbg("hb_mem_module_open success version: %u.%u.%u\n", v_major, v_minor, v_patch);
		g_ion_opened = 1;
	} else {
		g_ion_opened++;
		disp_gtest_dbg("skip hb mem open count %d.\n", g_ion_opened);
	}
	pthread_mutex_unlock(&g_ion_lock);
	return 0;
}

int32_t hbn_alloc_graphic_buffer(hbn_vnode_image_t *img, uint32_t width, uint32_t height, uint32_t cached, int32_t format)
{
	int32_t ret;
	int64_t alloc_flags = 0;

	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_HW_DISPLAY | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;

	memset(img, 0, sizeof(hbn_vnode_image_t));
	if (cached == 1)
		alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

	ret = hb_mem_alloc_graph_buf(width, height, format, alloc_flags, 0, 0, &img->buffer);
	if (ret < 0) {
		disp_gtest_err("hb_mem_alloc_graph_buf ret %d failed \n", ret);
		return ret;
	}

	disp_gtest_info("%s alloc buffer\n", __func__);

	return ret;
}

int32_t hbmem_alloc_display_buffer(hb_mem_graphic_buf_t * buf, uint32_t width, uint32_t height, uint32_t cached, int32_t format)
{
	int32_t ret;
	int64_t alloc_flags = 0;

	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_HW_DISPLAY;

	memset(buf, 0, sizeof(hb_mem_graphic_buf_t));
	if (cached == 1)
		alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

	ret = hb_mem_alloc_graph_buf(width, height, format, alloc_flags, 0, 0, buf);
	if (ret < 0) {
		disp_gtest_err("hb_mem_alloc_graph_buf ret %d failed \n", ret);
		return ret;
	}

	disp_gtest_info("%s alloc buffer, stride[%d]\n", __func__, buf->stride);

	return ret;

}

int32_t hbn_fill_image_pattern(hbn_vnode_image_t *img, enum util_fill_pattern pattern)
{
	int32_t i;
	uint32_t format;
	void *planes[3] = { 0, };

	if (img == NULL) {
		disp_gtest_err("Invalied vnode image\n");
		return -1;
	}
	hb_mem_graphic_buf_t *buf = &img->buffer;

	for(i = 0; i < buf->plane_cnt; i++) {
		planes[i] = buf->virt_addr[i];
	}

	format = hbmem_format_to_fourcc(buf->format);
	if (format == 0) {
		disp_gtest_err("Invalied image format\n");
		return -1;
	}

	util_fill_pattern(format, pattern, planes, buf->width, buf->height, buf->stride);

	return 0;
}

