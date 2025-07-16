/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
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

#include "gpu_sample.hpp"
#include "gles_helper.hpp"
#include "utils/idu_utils.hpp"

namespace gpus
{

namespace glesc
{

class SwapChain
{
public:
	enum class Status {
		SUCCESS,
		INITIALIZATION_FAILED,
		RUN_FAILED,
	};

	EGLint window_config_attribs[static_cast<uint8_t>(gpuc::WinSysOutType::WIN_OUT_TYPE_NUM)][22] = {
		{
			EGL_SURFACE_TYPE,              EGL_WINDOW_BIT,
			EGL_RENDERABLE_TYPE,           EGL_OPENGL_ES3_BIT,
			EGL_COLOR_BUFFER_TYPE,         EGL_YUV_BUFFER_EXT,
			EGL_YUV_SUBSAMPLE_EXT,         EGL_YUV_SUBSAMPLE_4_2_0_EXT,
			EGL_YUV_NUMBER_OF_PLANES_EXT,  2,
			EGL_YUV_ORDER_EXT,             EGL_YUV_ORDER_YUV_EXT,
			EGL_YUV_DEPTH_RANGE_EXT,       EGL_YUV_DEPTH_RANGE_FULL_EXT,
			EGL_YUV_PLANE_BPP_EXT,         EGL_YUV_PLANE_BPP_8_EXT,
			EGL_YUV_CSC_STANDARD_EXT,      EGL_YUV_CSC_STANDARD_709_EXT,
			EGL_NATIVE_VISUAL_ID,	       SCREEN_FORMAT_NV12,
			EGL_NONE
		},
		{
			EGL_SURFACE_TYPE,		EGL_WINDOW_BIT,
			EGL_RENDERABLE_TYPE,		EGL_OPENGL_ES3_BIT,
			EGL_RED_SIZE,			8,
			EGL_GREEN_SIZE,			8,
			EGL_BLUE_SIZE,			8,
			EGL_ALPHA_SIZE,			8,
			EGL_NATIVE_VISUAL_ID,		SCREEN_FORMAT_RGBA8888,
			EGL_NONE
		}
	};

	SwapChain(gpuc::GPUSample &gpu_sample, int32_t image_num, ImageInfo &image_info, EGLIMAGEFactory &egl_image_factory);
	virtual ~SwapChain();

	virtual Status init() = 0;
	virtual void deInit() = 0;
	virtual Status preSwap();
	virtual void swap() = 0;

	virtual EGLConfig getEGLConfig();

	hb_mem_graphic_buf_t *m_hb_gbufs;

protected:
	void dump(int32_t buf_index);

	gpuc::GPUSample &m_gpu_sample_;
	ImageInfo &m_image_info_;
	EGLIMAGEFactory &m_egl_image_factory;
	const int32_t m_image_num_;
	EGLConfig m_egl_config_;
	std::unique_ptr<gpuc::IDUout> m_idu_out_ptr_;
};

class WinSwapChain : public SwapChain
{
public:
	WinSwapChain(gpuc::GPUSample &gpu_sample, int32_t image_num, ImageInfo &image_info, EGLIMAGEFactory &egl_image_factory);

	Status init() override;
	Status setScreenWin();
	void deInit() override;
	void swap() override;

private:
	int32_t m_interval_;
	screen_window_t m_screen_win_;
	EGLSurface m_egl_surface_;
	std::unordered_map<screen_buffer_t, int32_t> m_screen_buf_map_;
	std::unique_ptr<EGLIMAGEFactory::ImageCreateInfo[]> m_image_buf_;
};

class DummySwapChain : public SwapChain
{
public:
	class FBO
	{
	public:
		EGLIMAGEFactory::ImageCreateInfo image_create_info;
		GLuint gl_fbo;
		GLuint m_gl_tex_;
	};

	DummySwapChain(gpuc::GPUSample &gpu_sample, int32_t image_num, ImageInfo &image_info, EGLIMAGEFactory &egl_image_factory);
	~DummySwapChain();

	Status init() override;
	void deInit() override;
	Status preSwap() override;
	void swap() override;
	EGLConfig getEGLConfig() override;
	GLuint getCurGLFrameTex();

private:
	Status createFBO();
	void dummySwapChainFunc();

	std::thread m_swapchain_thread_;
	std::condition_variable m_cond_;
	std::mutex m_lock_;
	bool m_should_stop_;
	std::queue<uint32_t> m_buf_queue_;
	std::queue<uint32_t> m_ready_to_display_;
	std::unique_ptr<FBO[]> m_fbos;
	int32_t m_front_image_index_;
	int32_t m_displaying_image_index_;
	int32_t m_displayed_image_index_;
};

class EGLScreenWinsys
{
public:
	enum class Status {
		SUCCESS,
		EGL_INITIALIZATION_FAILED,
		DUMMY_SWAPCHAIN_INITIALIZATION_FAILED,
	};

	EGLScreenWinsys(gpuc::GPUSample &gpu_sample);
	Status init(void);
	void deInit(void);
	inline int32_t getSwapchainImageNum() { return m_dummy_swapchain_image_num_; }

	struct ImageInfo m_image_info;
	PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOES;
	std::unique_ptr<SwapChain> m_swapchain;
	EGLIMAGEFactory m_egl_image_factory;
	screen_context_t m_screen_ctx;
	EGLDisplay m_egl_display;
	EGLContext m_egl_context;

private:
	Status initEGL();
	Status initImageInfo();

	gpuc::GPUSample &m_gpu_sample_;
	std::string m_egl_extension_str_;
	std::string m_gl_extension_str_;
	const int32_t m_dummy_swapchain_image_num_;
};

}
}

#endif