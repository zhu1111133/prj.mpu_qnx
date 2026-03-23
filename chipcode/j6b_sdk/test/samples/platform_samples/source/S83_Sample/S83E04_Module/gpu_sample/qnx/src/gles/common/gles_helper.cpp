/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "gles_helper.hpp"
#include "gles_debug.hpp"
#include "gpu_sample_log.hpp"

namespace gpus
{
namespace glesc
{

uint64_t ImageInfo::size(bool aligned_size)
{
#define PAGE_MASK ((1 << 12) - 1)
	int32_t size = 0;

	switch (screen_format) {
	case SCREEN_FORMAT_NV12 :
		size = width * height * 3 / 2;
		break;
	case SCREEN_FORMAT_BYTE :
		size = width * height;
		break;
	case SCREEN_FORMAT_RGBA4444 :
		size = width * height * 2;
		break;
	case SCREEN_FORMAT_RGBA8888 :
		size = width * height * 4;
		break;
	default:
		SAMPLE_LOG_ERROR("Unsupported screen_format: %d", screen_format);
		size = 0;
	}

	if (aligned_size) {
		size = (size + PAGE_MASK) & (~0 - PAGE_MASK);
	}
#undef PAGE_MASK

	return size;
};

int32_t ImageInfo::stride()
{
	switch (screen_format) {
	case SCREEN_FORMAT_NV12 :
	case SCREEN_FORMAT_BYTE :
		return width;
	case SCREEN_FORMAT_RGBA4444 :
		return width * 2;
	case SCREEN_FORMAT_RGBA8888 :
		return width * 4;
	default:
		SAMPLE_LOG_ERROR("Unsupported screen_format: %d", screen_format);
		return 0;
	}

	return 0;
}

mem_pixel_format_t ImageInfo::hbmem_format()
{
	switch (screen_format) {
	case SCREEN_FORMAT_NV12 :
		return MEM_PIX_FMT_NV12;
	case SCREEN_FORMAT_RGBA8888 :
		return MEM_PIX_FMT_RGBA;
	default:
		SAMPLE_LOG_ERROR("Unsupported screen_format: %d", screen_format);
		return MEM_PIX_FMT_NONE;
	}

	return MEM_PIX_FMT_NONE;
}

EGLIMAGEFactory::Status EGLIMAGEFactory::createScreenBuf(ImageCreateInfo *image_create_info)
{
	int32_t ret;
	const int screen_size[2] = {image_create_info->image_info.width, image_create_info->image_info.height};

	ret = screen_create_buffer(&image_create_info->screen_buf);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_create_buffer failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}
	ret = screen_set_buffer_property_iv(image_create_info->screen_buf, SCREEN_PROPERTY_FORMAT, reinterpret_cast<const int32_t*>(&image_create_info->image_info.screen_format));
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}
	ret = screen_set_buffer_property_iv(image_create_info->screen_buf, SCREEN_PROPERTY_BUFFER_SIZE, screen_size);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}
	int32_t screen_buffer_size = image_create_info->image_info.size();
	ret = screen_set_buffer_property_iv(image_create_info->screen_buf, SCREEN_PROPERTY_SIZE, &screen_buffer_size);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}
	int32_t stride = image_create_info->image_info.stride();
	ret = screen_set_buffer_property_iv(image_create_info->screen_buf, SCREEN_PROPERTY_STRIDE, &stride);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}
	if (image_create_info->image_info.screen_format == SCREEN_FORMAT_NV12) {
		const int plane_offset[3] = {0, image_create_info->image_info.width * image_create_info->image_info.height, -1};
		ret = screen_set_buffer_property_iv(image_create_info->screen_buf, SCREEN_PROPERTY_PLANAR_OFFSETS, plane_offset);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
			return Status::FAILED;
		}
	}

	ret = screen_set_buffer_property_pv(image_create_info->screen_buf, SCREEN_PROPERTY_POINTER, (void **)&image_create_info->virt_addr);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_pv failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}

	return Status::SUCCESS;
}

EGLIMAGEFactory::Status EGLIMAGEFactory::create(ImageCreateInfo *image_create_info)
{
	int32_t ret;
	const int screen_size[2] = {image_create_info->image_info.width, image_create_info->image_info.height};

	if (createScreenBuf(image_create_info) != Status::SUCCESS) {
		SAMPLE_LOG_ERROR("createScreenBuf failed.");
		return Status::FAILED;
	}

	ret = screen_create_pixmap(&image_create_info->screen_pixmap, m_screen_ctx);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}

	ret = screen_set_pixmap_property_iv(image_create_info->screen_pixmap, SCREEN_PROPERTY_FORMAT, &image_create_info->image_info.screen_format);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_pixmap_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}

	ret = screen_set_pixmap_property_iv(image_create_info->screen_pixmap, SCREEN_PROPERTY_BUFFER_SIZE, screen_size);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_pixmap_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}

	const int pixmap_usage = SCREEN_USAGE_NATIVE | SCREEN_USAGE_READ | SCREEN_USAGE_WRITE | SCREEN_USAGE_OPENGL_ES3 | SCREEN_USAGE_OPENGL_ES2;
	ret = screen_set_pixmap_property_iv(image_create_info->screen_pixmap, SCREEN_PROPERTY_USAGE, &pixmap_usage);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_pixmap_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}

	ret = screen_attach_pixmap_buffer(image_create_info->screen_pixmap, image_create_info->screen_buf);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_attach_pixmap_buffer failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}

	image_create_info->egl_image = eglCreateImage(m_egl_display, EGL_NO_CONTEXT, EGL_NATIVE_PIXMAP_KHR, (EGLClientBuffer)image_create_info->screen_pixmap, NULL);
	eglCheckError();
	if (image_create_info->egl_image == EGL_NO_IMAGE) {
		SAMPLE_LOG_ERROR("eglCreateImage failed.");
		return Status::FAILED;
	}

	glGenTextures(1, &image_create_info->gl_tex);
	glBindTexture(GL_TEXTURE_EXTERNAL_OES, image_create_info->gl_tex);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	glEGLImageTargetTexture2DOES(GL_TEXTURE_EXTERNAL_OES, image_create_info->egl_image);

	return Status::SUCCESS;
}

EGLIMAGEFactory::Status EGLIMAGEFactory::releaseScreenBuf(ImageCreateInfo *image_create_info)
{
	int32_t ret;

	ret = screen_destroy_buffer(image_create_info->screen_buf);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_destroy_buffer failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}
	image_create_info->screen_buf = NULL;

	return Status::SUCCESS;
}

EGLIMAGEFactory::Status EGLIMAGEFactory::release(ImageCreateInfo *image_create_info)
{
	int32_t ret;

	glDeleteTextures(1, &image_create_info->gl_tex);
	eglDestroyImage(m_egl_display, image_create_info->egl_image);
	eglCheckError();

	if (releaseScreenBuf(image_create_info) != Status::SUCCESS) {
		SAMPLE_LOG_ERROR("releaseScreenBuf failed.");
		return Status::FAILED;
	}

	ret = screen_destroy_pixmap_buffer(image_create_info->screen_pixmap);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_destroy_pixmap_buffer failed, ret: %d, errno: %d.", ret, errno);
		return Status::FAILED;
	}
	image_create_info->screen_pixmap = NULL;

	return Status::SUCCESS;
}

GLuint EGLIMAGEFactory::getGLtex(ImageCreateInfo &image_info)
{
	if (m_virtaddr_to_image_map_.find(image_info.virt_addr) == m_virtaddr_to_image_map_.end()) {
		create(&image_info);
		m_virtaddr_to_image_map_[image_info.virt_addr] = image_info;
	}

	return m_virtaddr_to_image_map_[image_info.virt_addr].gl_tex;
}

EGLIMAGEFactory::Status EGLIMAGEFactory::releaseInternalRes(void)
{
	for (auto &image_item : m_virtaddr_to_image_map_) {
		if (release(&image_item.second) != Status::SUCCESS) {
			return Status::FAILED;
		}
	}

	m_virtaddr_to_image_map_.clear();

	return Status::SUCCESS;
}

}
}