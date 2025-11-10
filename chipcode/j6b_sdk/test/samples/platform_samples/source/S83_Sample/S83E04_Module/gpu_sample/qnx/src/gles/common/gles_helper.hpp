/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#pragma once

#include <map>
#include <cstdint>
#include <errno.h>

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include <screen/screen.h>

#include "hb_mem_mgr.h"

namespace gpus
{
namespace glesc
{
struct ImageInfo {
	int32_t width = 0;
	int32_t height = 0;
	int32_t screen_format = 0;

	uint64_t size(bool aligned_size = true);
	int32_t stride();
	mem_pixel_format_t hbmem_format();
};

class EGLIMAGEFactory
{
public:
	enum class Status {
		SUCCESS,
		FAILED,
	};

	struct ImageCreateInfo {
		ImageInfo image_info;
		uint8_t *virt_addr;
		screen_pixmap_t screen_pixmap;
		screen_buffer_t screen_buf;
		EGLImage egl_image;
		GLuint gl_tex;
	};

	EGLIMAGEFactory(screen_context_t screen_ctx = NULL, EGLDisplay egl_display = NULL, PFNGLEGLIMAGETARGETTEXTURE2DOESPROC func_ptr = NULL)
		: m_screen_ctx(screen_ctx)
		, m_egl_display(egl_display)
		, m_egl_ctx(EGL_NO_CONTEXT)
		, glEGLImageTargetTexture2DOES(func_ptr)
	{}

	Status createScreenBuf(ImageCreateInfo *image_create_info);
	Status create(ImageCreateInfo *image_create_info);
	Status releaseScreenBuf(ImageCreateInfo *image_create_info);
	Status release(ImageCreateInfo *image_create_info);
	GLuint getGLtex(ImageCreateInfo &image_info);
	Status releaseInternalRes(void);

	screen_context_t m_screen_ctx;
	EGLDisplay m_egl_display;
	EGLContext m_egl_ctx;
	PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOES;
	std::map<uint8_t *, ImageCreateInfo> m_virtaddr_to_image_map_;
};

}
}