/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef GLES_WINSYS_HPP
#define GLES_WINSYS_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <queue>
#include <thread>
#include <condition_variable>
#include <mutex>
#include <memory>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/keycodes.h>
#include <screen/screen.h>
#include <libdrm/drm_fourcc.h>

#include "hb_mem_mgr.h"

#include "gpu_sample.hpp"

namespace gpus
{

namespace glesc
{

class DummySwapChain
{
public:
	enum class Status {
		SUCCESS,
		INITIALIZATION_FAILED,
	};

	DummySwapChain(gpuc::GPUSample &gpu_sample, int32_t image_num, uint64_t per_image_size);

	Status init();
	void deInit();
	int32_t acquire();
	void present(int32_t image_index);

	hb_mem_common_buf_t *m_hb_cbufs;
private:
	void dump(int32_t buf_index);
	void dummySwapChainFunc();

	gpuc::GPUSample &m_gpu_sample_;
	std::thread m_swapchain_thread_;
	std::condition_variable m_cond_;
	std::mutex m_lock_;
	bool m_should_stop_;
	std::queue<uint32_t> m_buf_queue_;
	std::queue<uint32_t> m_ready_to_display_;
	int32_t m_displaying_image_index_;
	int32_t m_displayed_image_index_;
	const int32_t m_image_num_;
	uint64_t m_per_image_size_;
};

class EGLScreenWinsys
{
public:
	enum class Status {
		SUCCESS,
		EGL_INITIALIZATION_FAILED,
		DUMMY_SWAPCHAIN_INITIALIZATION_FAILED,
	};

	struct ImageInfo {
		int32_t width = 0;
		int32_t height = 0;
		uint32_t fourcc = 0;

		uint64_t size();
	} m_image_info;

	class FBO
	{
	public:
		GLuint gl_fbo;
		screen_pixmap_t screen_pixmap;
		screen_buffer_t screen_pixmap_buf;
		EGLImage m_egl_image_;
		GLuint m_gl_tex_;
	};

	EGLScreenWinsys(gpuc::GPUSample &gpu_sample);
	Status init(void);
	void deInit(void);
	inline int32_t getSwapchainImageNum() { return m_dummy_swapchain_image_num_; }

	PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOES;
	std::unique_ptr<DummySwapChain> m_swapchain;
	std::unique_ptr<FBO[]> m_fbos;
	screen_context_t m_screen_ctx_;
	EGLDisplay m_egl_display;
	EGLContext m_egl_context;

private:
	Status initEGL();
	Status initImageInfo();
	Status createFBO();

	gpuc::GPUSample &m_gpu_sample_;
	std::string m_egl_extension_str_;
	std::string m_gl_extension_str_;
	const int32_t m_dummy_swapchain_image_num_;
};

}
}

#endif