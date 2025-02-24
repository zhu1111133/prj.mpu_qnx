/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <iostream>
#include <hb_mem_mgr.h>
#include <gbm/gbm.h>
#include <libdrm/drm_fourcc.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <fcntl.h>

#include "common.hpp"

namespace gbmTest {

class gbm_import_somke_test : public ::testing::Test {
	protected:
	virtual void SetUp(void)
	{
		drm_fd = open(default_drm_device, O_RDWR);
		ASSERT_GT(drm_fd, -1);

		buffer_data = new char[bufferReadSize];
		ASSERT_NE(buffer_data, nullptr);
		memset(buffer_data, bufferContent, bufferReadSize);

		gbm = gbm_create_device(drm_fd);
		ASSERT_NE(gbm, nullptr);
		ASSERT_EQ(hb_mem_module_open(), 0);
	}
	virtual void TearDown(void)
	{
		if (gbm != nullptr) {
			gbm_device_destroy(gbm);
		}
		if (0 != com_buf.fd) {
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		}
		if (0 != graph_buf.fd[0]) {
			ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		}
		if (NULL != buffer_data) {
			delete [] buffer_data;
		}
		ASSERT_EQ(hb_mem_module_close(), 0);

		if (drm_fd >= 0) {
			close(drm_fd);
			drm_fd = -1;
		}
	}

	void allocCommonBuffer(void)
	{
		ASSERT_EQ(hb_mem_alloc_com_buf(size, commonBufferFlags, &com_buf), 0);
		for (uint32_t i = 0; i < bufferReadSize; ++i) {
			com_buf.virt_addr[i] = bufferContent;
		}
		ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, com_buf.size), (int32_t)0);

		for (uint32_t i = 0; i < bufferReadSize; ++i) {
			ASSERT_EQ(com_buf.virt_addr[i], bufferContent);
		}
	}
	void allocRgbGraphicBuffer(void)
	{
		uint8_t tmp_buffer_content = 1;
		ASSERT_EQ(hb_mem_alloc_graph_buf(width, height, graphic_buffer_format1,
				graphicBufferFlags, stride, height, &graph_buf), (int32_t)0);
		for (uint32_t i = 0; i < stride * height; ++i) {
			graph_buf.virt_addr[0][i] = tmp_buffer_content;
		}
		ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, graph_buf.size[0]), (int32_t)0);

		for (uint32_t i = 0; i < stride * height; ++i) {
			ASSERT_EQ(graph_buf.virt_addr[0][i], tmp_buffer_content);
		}
	}
	void allocYuvGraphicBuffer(void)
	{
		uint8_t tmp_buffer_content = 1;
		ASSERT_EQ(hb_mem_alloc_graph_buf(width, height, graphic_buffer_format2,
				graphicBufferFlags, stride, height, &graph_buf), (int32_t)0);
		for (uint32_t i = 0; i < stride * height; ++i) {
			graph_buf.virt_addr[0][i] = tmp_buffer_content;
			graph_buf.virt_addr[1][i] = tmp_buffer_content;
		}
		ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, graph_buf.size[0]), (int32_t)0);
		ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[1], offset, graph_buf.size[1]), (int32_t)0);

		for (uint32_t i = 0; i < stride * height; ++i) {
			ASSERT_EQ(graph_buf.virt_addr[0][i], tmp_buffer_content);
			ASSERT_EQ(graph_buf.virt_addr[1][i], tmp_buffer_content);
		}
	}

	public:
	char * buffer_data = NULL;

	int32_t drm_fd = -1;
	struct gbm_device * gbm = NULL;
	struct gbm_bo * bo = NULL;

	uint64_t size = 1024 * 4; // 4k
	uint32_t width = 30;
	uint32_t height = 30;
	uint32_t stride = 36;
	uint64_t offset = 0;
	uint8_t bufferContent = 55;
	uint64_t bufferReadSize = stride * height;
	int64_t commonBufferFlags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	int64_t graphicBufferFlags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	uint32_t common_buffer_format = DRM_FORMAT_RGB565;
	int32_t graphic_buffer_format1 = MEM_PIX_FMT_RGB565;
	int32_t graphic_buffer_format2 = MEM_PIX_FMT_NV12;
	uint32_t graphic_buffer_drm_format1 = DRM_FORMAT_RGB565;
	uint32_t graphic_buffer_drm_format2 = DRM_FORMAT_NV12;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
};

TEST_F(gbm_import_somke_test, hb_common_buffer_test) {
	struct gbm_import_fd_data *gbm_import_data = nullptr;
	void *tmp_map_data = NULL;
	char *map_addr = nullptr;

	allocCommonBuffer();

	gbm_import_data = (struct gbm_import_fd_data *)malloc(sizeof(struct gbm_import_fd_data));
	gbm_import_data->fd = com_buf.fd;
	gbm_import_data->width = width;
	gbm_import_data->height = height;
	gbm_import_data->stride = stride;
	gbm_import_data->format = common_buffer_format;

	bo = gbm_bo_import(gbm, GBM_BO_IMPORT_HBMEM_COMMON, gbm_import_data, 0);
	ASSERT_NE(bo, nullptr);

	ASSERT_EQ(gbm_bo_write(bo, buffer_data, bufferReadSize), 0);

	map_addr = (char *)gbm_bo_map(bo, 0, 0, width, height, 0, &stride, &tmp_map_data);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, com_buf.size), (int32_t)0);
	for (uint64_t i = 0; i < bufferReadSize; ++i) {
		ASSERT_EQ(map_addr[i], buffer_data[i]);
	}

	gbm_bo_unmap(bo, tmp_map_data);
	free(gbm_import_data);
}

TEST_F(gbm_import_somke_test, hb_graphic_rgb_buffer_test) {
	uint32_t num_planes = 1;
	struct gbm_import_fd_modifier_data gbm_import_data = {0, };
	void *tmp_map_data = NULL;
	char *map_addr = nullptr;

	allocRgbGraphicBuffer();

	gbm_import_data.num_fds = num_planes;
	gbm_import_data.width = width;
	gbm_import_data.height = height;
	for (uint32_t i = 0; i < num_planes; ++i) {
		gbm_import_data.fds[i] = graph_buf.fd[i];
		gbm_import_data.strides[i] = stride;
		gbm_import_data.offsets[i] = 0;
	}
	gbm_import_data.format = graphic_buffer_drm_format1;

	bo = gbm_bo_import(gbm, GBM_BO_IMPORT_HBMEM_GRAPHIC, (void *)&gbm_import_data, 0);
	ASSERT_NE(bo, nullptr);

	ASSERT_EQ(gbm_bo_write(bo, buffer_data, bufferReadSize), 0);

	map_addr = (char *)gbm_bo_map(bo, 0, 0, width, height, 0, &stride, &tmp_map_data);
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, graph_buf.size[0]), (int32_t)0);
	for (uint64_t i = 0; i < bufferReadSize; ++i) {
		ASSERT_EQ(map_addr[i], buffer_data[i]);
	}

	gbm_bo_unmap(bo, tmp_map_data);
}

TEST_F(gbm_import_somke_test, hb_graphic_yuv_buffer_test) {
	uint32_t num_planes = 2;
	struct gbm_import_fd_modifier_data gbm_import_data = {0, };

	allocYuvGraphicBuffer();

	gbm_import_data.num_fds = num_planes;
	gbm_import_data.width = width;
	gbm_import_data.height = height;
	for (uint32_t i = 0; i < num_planes; ++i) {
		gbm_import_data.fds[i] = graph_buf.fd[i];
		gbm_import_data.strides[i] = stride;
		gbm_import_data.offsets[i] = 0;
	}
	gbm_import_data.format = graphic_buffer_drm_format2;

	bo = gbm_bo_import(gbm, GBM_BO_IMPORT_HBMEM_GRAPHIC, (void *)&gbm_import_data, 0);
	ASSERT_NE(bo, nullptr);
}

TEST_F(gbm_import_somke_test, hb_common_buffer_get_test) {
	struct gbm_import_fd_data *gbm_import_data = nullptr;
	int32_t bo_fd = -1;
	hb_mem_common_buf_t info = {};

	allocCommonBuffer();

	gbm_import_data = (struct gbm_import_fd_data *)malloc(sizeof(struct gbm_import_fd_data));
	gbm_import_data->fd = com_buf.fd;
	gbm_import_data->width = width;
	gbm_import_data->height = height;
	gbm_import_data->stride = stride;
	gbm_import_data->format = common_buffer_format;

	bo = gbm_bo_import(gbm, GBM_BO_IMPORT_HBMEM_COMMON, gbm_import_data, 0);
	ASSERT_NE(bo, nullptr);

	bo_fd = gbm_bo_get_fd(bo);
	ASSERT_EQ(hb_mem_get_com_buf(bo_fd, &info), 0);

	EXPECT_EQ(gbm_bo_get_width(bo), width);
	EXPECT_EQ(gbm_bo_get_height(bo), height);
	EXPECT_EQ(gbm_bo_get_stride(bo), stride);
	EXPECT_EQ(gbm_bo_get_format(bo), common_buffer_format);

	free(gbm_import_data);
}

TEST_F(gbm_import_somke_test, hb_graphic_yuv_buffer_get_test) {
	uint32_t num_planes = 2;
	struct gbm_import_fd_modifier_data gbm_import_data = {0, };
	int32_t plane_cnt;
	int32_t bo_fd = -1;
	int32_t ret;
	hb_mem_graphic_buf_t info;
	const uint8_t unique_value_for_plane1 = 1;
	const uint8_t unique_value_for_plane2 = 7;
	uint32_t map_size = 1;
	uint8_t *mmap_ptr;

	allocYuvGraphicBuffer();

	gbm_import_data.num_fds = num_planes;
	gbm_import_data.width = width;
	gbm_import_data.height = height;
	for (uint32_t i = 0; i < num_planes; ++i) {
		gbm_import_data.fds[i] = graph_buf.fd[i];
		gbm_import_data.strides[i] = stride;
		gbm_import_data.offsets[i] = 0;
	}
	gbm_import_data.format = graphic_buffer_drm_format2;

	*(graph_buf.virt_addr[0]) = unique_value_for_plane1;
	*(graph_buf.virt_addr[1]) = unique_value_for_plane2;

	bo = gbm_bo_import(gbm, GBM_BO_IMPORT_HBMEM_GRAPHIC, (void *)&gbm_import_data, 0);
	ASSERT_NE(bo, nullptr);

	EXPECT_EQ(gbm_bo_get_width(bo), width);
	EXPECT_EQ(gbm_bo_get_height(bo), height);
	EXPECT_EQ(gbm_bo_get_format(bo), graphic_buffer_drm_format2);

	plane_cnt = gbm_bo_get_plane_count(bo);
	EXPECT_EQ((uint32_t)plane_cnt, num_planes);
	ASSERT_TRUE(plane_cnt > 0);

	for (int32_t plane_index = 0; plane_index < plane_cnt; ++plane_index) {
		EXPECT_EQ(gbm_bo_get_stride_for_plane(bo, plane_index), stride);
		bo_fd = gbm_bo_get_fd_for_plane(bo, plane_index);
		ASSERT_TRUE(bo_fd >= 0);

		ret = hb_mem_get_graph_buf(bo_fd, &info);
		ASSERT_EQ(ret, 0);

		mmap_ptr = (uint8_t *)mmap(NULL, map_size, PROT_READ, MAP_SHARED, bo_fd, 0);
		EXPECT_EQ(*mmap_ptr, plane_index <= 0 ? unique_value_for_plane1 : unique_value_for_plane2);
		munmap(mmap_ptr, map_size);
	}
}

TEST_F(gbm_import_somke_test, hb_graphic_multi_plane_single_fd_import) {
	uint32_t num_planes = 2;
	struct gbm_import_fd_modifier_data gbm_import_data = {0, };
	int32_t plane_cnt;
	int32_t bo_fd = -1;
	int32_t ret;
	hb_mem_graphic_buf_t info;

	graphicBufferFlags = graphicBufferFlags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(width, height, graphic_buffer_format2,
		  graphicBufferFlags, stride, height, &graph_buf), (int32_t)0);

	gbm_import_data.num_fds = num_planes;
	gbm_import_data.width = width;
	gbm_import_data.height = height;
	for (uint32_t i = 0; i < num_planes; ++i) {
		gbm_import_data.fds[i] = graph_buf.fd[i];
		gbm_import_data.strides[i] = stride;
		gbm_import_data.offsets[i] = 0;
	}
	gbm_import_data.format = graphic_buffer_drm_format2;

	bo = gbm_bo_import(gbm, GBM_BO_IMPORT_HBMEM_GRAPHIC, (void *)&gbm_import_data, 0);
	ASSERT_NE(bo, nullptr);

	plane_cnt = gbm_bo_get_plane_count(bo);
	EXPECT_EQ((uint32_t)plane_cnt, num_planes);
	ASSERT_TRUE(plane_cnt > 0);

	EXPECT_EQ(gbm_bo_get_width(bo), width);
	EXPECT_EQ(gbm_bo_get_height(bo), height);
	EXPECT_EQ(gbm_bo_get_format(bo), graphic_buffer_drm_format2);

	for (int32_t plane_index = 0; plane_index < plane_cnt; ++plane_index) {
		EXPECT_EQ(gbm_bo_get_stride_for_plane(bo, plane_index), stride);
		bo_fd = gbm_bo_get_fd_for_plane(bo, plane_index);
		ASSERT_TRUE(bo_fd >= 0);

		ret = hb_mem_get_graph_buf(bo_fd, &info);
		ASSERT_EQ(ret, 0);
	}
}

}