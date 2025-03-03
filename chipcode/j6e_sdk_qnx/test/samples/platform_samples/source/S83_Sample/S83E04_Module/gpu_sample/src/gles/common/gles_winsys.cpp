/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <algorithm>
#include <chrono>
#include <iostream>
#include <istream>
#include <sstream>
#include <string.h>

#include "gles_winsys.hpp"
#include "gles_debug.hpp"
#include "gpu_sample_log.hpp"

namespace gpus
{

namespace glesc
{

DummySwapChain::DummySwapChain(gpuc::GPUSample &gpu_sample, int32_t image_num, uint64_t per_image_size)
	: m_gpu_sample_(gpu_sample)
	, m_should_stop_(false)
	, m_displaying_image_index_(-1)
	, m_displayed_image_index_(-1)
	, m_image_num_(image_num)
	, m_per_image_size_(per_image_size)
{}

DummySwapChain::Status DummySwapChain::init()
{
	int32_t ret = 0;
	int64_t hb_alloc_flags = HB_MEM_USAGE_CPU_READ_OFTEN |
				 HB_MEM_USAGE_CPU_WRITE_OFTEN |
				 HB_MEM_USAGE_CACHED;

	ret = hb_mem_module_open();
	if (ret != 0) {
		SAMPLE_LOG_ERROR("hb_mem_module_open failed, ret: %d", ret);

		return Status::INITIALIZATION_FAILED;
	}

	m_hb_cbufs = new(std::nothrow) hb_mem_common_buf_t[m_image_num_]();
	if (m_hb_cbufs == nullptr) {
		SAMPLE_LOG_ERROR("Alloc hb_mem_common_buf_t failed");

		return Status::INITIALIZATION_FAILED;
	}

	for (int32_t buf_index = 0; buf_index < m_image_num_; ++buf_index) {
		ret = hb_mem_alloc_com_buf(m_per_image_size_, hb_alloc_flags, &m_hb_cbufs[buf_index]);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("hb_mem_alloc_com_buf failed, ret: %d, size: %d", ret, m_per_image_size_);

			return Status::INITIALIZATION_FAILED;
		}

		m_buf_queue_.push(buf_index);
	}

	m_swapchain_thread_ = std::thread(&DummySwapChain::dummySwapChainFunc, this);

	return Status::SUCCESS;
}

void DummySwapChain::deInit()
{
	int32_t ret = 0;

	if (m_swapchain_thread_.joinable()) {
		m_lock_.lock();
		m_should_stop_ = true;
		m_cond_.notify_all();
		m_lock_.unlock();
		m_swapchain_thread_.join();
	}

	for (int32_t buf_index = 0; buf_index < m_image_num_; ++buf_index) {
		hb_mem_free_buf(m_hb_cbufs[buf_index].fd);
	}

	ret = hb_mem_module_close();
	if (ret != 0) {
		SAMPLE_LOG_ERROR("hb_mem_module_close failed, ret: %d", ret);
	}
}

int32_t DummySwapChain::acquire()
{
	int32_t front;

	std::unique_lock<std::mutex> lock{m_lock_};
	m_cond_.wait(lock, [this] { return !m_buf_queue_.empty(); });
	front = m_buf_queue_.front();
	m_buf_queue_.pop();
	return front;
}

void DummySwapChain::present(int32_t image_index)
{
	if (image_index < 0 || image_index >= m_image_num_) {
		SAMPLE_LOG_ERROR("image_index is out of range, image_index: %d", image_index);

		return;
	}

	std::unique_lock<std::mutex> lock{m_lock_};
	m_ready_to_display_.push(image_index);
	m_cond_.notify_all();
}

void DummySwapChain::dump(int32_t buf_index)
{
	int32_t dump_type = std::get<std::int32_t>(m_gpu_sample_.m_options.getOptionValue("--dump_image").value());
	std::filesystem::path dump_out_image_path(std::string("gpu_sample_dumped_out_image_") + std::to_string(m_gpu_sample_.m_total_frames) + ".raw");

	switch (dump_type) {
	case 0:
		break;
	case 1:
		m_gpu_sample_.m_filesystem.saveFile(dump_out_image_path,
						    m_hb_cbufs[buf_index].size,
						    m_hb_cbufs[buf_index].virt_addr);
		break;
	default:
		SAMPLE_LOG_ERROR("Invalid dump_image value: %d", dump_type);
		break;
	}

	return;
}

void DummySwapChain::dummySwapChainFunc()
{
	int32_t displayed_image_index = 0;

	std::unique_lock<std::mutex> lock{m_lock_};

	while (m_should_stop_ == false) {

		m_cond_.wait(lock, [this] { return !m_ready_to_display_.empty() || m_should_stop_; });

		if (m_should_stop_) {
			break;
		}

		m_displaying_image_index_ = m_ready_to_display_.front();
		m_ready_to_display_.pop();
		if (m_displayed_image_index_ >= 0) {
			m_buf_queue_.push(m_displayed_image_index_);
		}

		dump(m_displaying_image_index_);

		m_displayed_image_index_ = m_displaying_image_index_;
	}
}

uint64_t EGLScreenWinsys::ImageInfo::size()
{
	switch (fourcc) {
	case DRM_FORMAT_NV12 :
		return width * height * 3 / 2;
	case DRM_FORMAT_RGBA8888 :
		return width * height * 4;
	default:
		SAMPLE_LOG_ERROR("Unsupported fourcc: " FOURCC_PARAMS, FOURCC_ARGS(fourcc));
		return 0;
	}

	return 0;
};

EGLScreenWinsys::EGLScreenWinsys(gpuc::GPUSample &gpu_sample)
	: glEGLImageTargetTexture2DOES(nullptr)
	, m_swapchain(nullptr)
	, m_gpu_sample_(gpu_sample)
	, m_egl_display(EGL_NO_DISPLAY)
	, m_egl_context(EGL_NO_CONTEXT)
	, m_egl_extension_str_()
	, m_dummy_swapchain_image_num_(3)
{
	m_fbos.reset(new FBO[m_dummy_swapchain_image_num_]());
}

EGLScreenWinsys::Status EGLScreenWinsys::init()
{
	if (initImageInfo() != Status::SUCCESS) {

		SAMPLE_LOG_ERROR("Initialize image info failed.");

		return Status::EGL_INITIALIZATION_FAILED;
	}

	if (initEGL() != Status::SUCCESS) {

		SAMPLE_LOG_ERROR("Initialize EGL failed.");

		return Status::EGL_INITIALIZATION_FAILED;
	}

	m_swapchain.reset(new DummySwapChain(m_gpu_sample_, m_dummy_swapchain_image_num_, m_image_info.size()));

	if (m_swapchain->init() != DummySwapChain::Status::SUCCESS) {
		SAMPLE_LOG_ERROR("Initialize DummySwapChain failed.");

		return Status::EGL_INITIALIZATION_FAILED;
	}

	if (createFBO() != Status::SUCCESS) {
		SAMPLE_LOG_ERROR("createFBO failed.");

		return Status::EGL_INITIALIZATION_FAILED;
	}

	return Status::SUCCESS;
}

void EGLScreenWinsys::deInit()
{
	int32_t ret = 0;

	if (eglMakeCurrent(m_egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, m_egl_context) != EGL_TRUE) {
		eglCheckError();
	}

	for (uint32_t image_index = 0; image_index < m_dummy_swapchain_image_num_; ++image_index) {
		glDeleteFramebuffers(1, &m_fbos[image_index].gl_fbo);
		glDeleteTextures(1, &m_fbos[image_index].m_gl_tex_);
		eglDestroyImage(m_egl_display, m_fbos[image_index].m_egl_image_);
		eglCheckError();
		screen_destroy_buffer(m_fbos[image_index].screen_pixmap_buf);
		screen_destroy_pixmap_buffer(m_fbos[image_index].screen_pixmap);

	}

	m_swapchain->deInit();

	if (m_egl_display != EGL_NO_DISPLAY) {
		if (EGL_TRUE != eglMakeCurrent(m_egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT))
			SAMPLE_LOG_ERROR("eglMakeCurrent failed.");
		eglCheckError();
	}

	if (m_egl_display != EGL_NO_DISPLAY && m_egl_context != EGL_NO_CONTEXT) {
		if (EGL_TRUE != eglDestroyContext(m_egl_display, m_egl_context))
			SAMPLE_LOG_ERROR("eglDestroyContext failed.");
		eglCheckError();
	}

	if (m_egl_display != EGL_NO_DISPLAY) {
		if (EGL_TRUE != eglTerminate(m_egl_display))
			SAMPLE_LOG_ERROR("eglTerminate failed.");
		eglCheckError();
	}

	if (m_screen_ctx_) {
		screen_destroy_context(m_screen_ctx_);
	}

	eglReleaseThread();

}

EGLScreenWinsys::Status EGLScreenWinsys::initImageInfo()
{

	m_image_info.fourcc = std::get<std::int32_t>(m_gpu_sample_.m_options.getOptionValue("--winsys_out_type").value());
	m_image_info.width = std::get<std::int32_t>(m_gpu_sample_.m_options.getOptionValue("--win_width").value());
	m_image_info.height = std::get<std::int32_t>(m_gpu_sample_.m_options.getOptionValue("--win_height").value());

	switch (m_image_info.fourcc) {
	case 0:
		m_image_info.fourcc = DRM_FORMAT_NV12;
		break;
	case 1:
		m_image_info.fourcc = DRM_FORMAT_RGBA8888;
		break;
	default:
		SAMPLE_LOG_ERROR("Got an invalid --winsys_out_type: %d", m_image_info.fourcc);
		return Status::EGL_INITIALIZATION_FAILED;
	}

	return Status::SUCCESS;
}

EGLScreenWinsys::Status EGLScreenWinsys::initEGL()
{
	const EGLint context_attribs[5] =
	{
		EGL_CONTEXT_CLIENT_VERSION, 3,
		EGL_CONTEXT_OPENGL_DEBUG, EGL_TRUE,
		EGL_NONE
	};
	int32_t flags;
	int32_t winsys_out_type;
	int32_t ret;

	m_egl_display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
	if (m_egl_display == EGL_NO_DISPLAY) {
		eglCheckError();

		return Status::EGL_INITIALIZATION_FAILED;
	}

	if (eglInitialize(m_egl_display, nullptr, nullptr) != EGL_TRUE) {
		eglCheckError();

		return Status::EGL_INITIALIZATION_FAILED;
	}

	ret = screen_create_context(&m_screen_ctx_, (SCREEN_APPLICATION_CONTEXT | SCREEN_BUFFER_PROVIDER_CONTEXT));
	if (ret) {
		SAMPLE_LOG_ERROR("screen_create_context failed, ret: %d.", ret);

		return Status::EGL_INITIALIZATION_FAILED;
	}

	m_egl_extension_str_ = std::string(eglQueryString(m_egl_display, EGL_EXTENSIONS));

	if (m_egl_extension_str_.find("EGL_KHR_no_config_context") == std::string::npos) {
		SAMPLE_LOG_ERROR("EGL_KHR_no_config_context not supported");

		return Status::EGL_INITIALIZATION_FAILED;
	}

	if (m_egl_extension_str_.find("EGL_KHR_image") == std::string::npos) {
		SAMPLE_LOG_ERROR("EGL_KHR_image not supported");

		return Status::EGL_INITIALIZATION_FAILED;
	}

	eglBindAPI(EGL_OPENGL_ES_API);

	m_egl_context = eglCreateContext(m_egl_display, EGL_NO_CONFIG_KHR, EGL_NO_CONTEXT, context_attribs);
	if (m_egl_context == EGL_NO_CONTEXT) {
		eglCheckError();

		return Status::EGL_INITIALIZATION_FAILED;
	}

	if (eglMakeCurrent(m_egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, m_egl_context) != EGL_TRUE) {
		eglCheckError();

		return Status::EGL_INITIALIZATION_FAILED;
	}

	m_gl_extension_str_ = std::string((char *)glGetString(GL_EXTENSIONS));
	if (m_gl_extension_str_.find("GL_OES_EGL_image") == std::string::npos) {
		SAMPLE_LOG_ERROR("GL_OES_EGL_image not supported");

		return Status::EGL_INITIALIZATION_FAILED;
	}

	glEGLImageTargetTexture2DOES = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");
	if (glEGLImageTargetTexture2DOES == nullptr) {
		SAMPLE_LOG_ERROR("Failed to get glEGLImageTargetTexture2DOES function ptr");

		return Status::EGL_INITIALIZATION_FAILED;
	}

	if (std::get<std::int32_t>(m_gpu_sample_.m_options.getOptionValue("--debug_context").value()) == 1) {
		glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
		if (flags & GL_CONTEXT_FLAG_DEBUG_BIT) {
			glEnable(GL_DEBUG_OUTPUT);
			glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
			glDebugMessageCallback(glDebugContexOutput, nullptr);
			glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
		} else {
			SAMPLE_LOG_ERROR("Failed to set gles debug context!");

			return Status::EGL_INITIALIZATION_FAILED;
		}
	}

	return Status::SUCCESS;
}

EGLScreenWinsys::Status EGLScreenWinsys::createFBO()
{
	GLuint gl_tex_bind_type = m_image_info.fourcc == DRM_FORMAT_NV12 ? GL_TEXTURE_EXTERNAL_OES : GL_TEXTURE_2D;
	int32_t ret;
	int32_t screen_format = m_image_info.fourcc == DRM_FORMAT_NV12 ? SCREEN_FORMAT_NV12 : SCREEN_FORMAT_RGBA8888;

	for (int32_t image_index = 0; image_index < m_dummy_swapchain_image_num_; ++image_index)
	{
		const int size[2] = {m_image_info.width, m_image_info.height};
		const int stride = m_image_info.width * (m_image_info.fourcc == DRM_FORMAT_NV12 ? 1 : 4);

		ret = screen_create_buffer(&m_fbos[image_index].screen_pixmap_buf);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_create_buffer failed, ret: %d, errno: %d.", ret, errno);
			return Status::EGL_INITIALIZATION_FAILED;
		}
		ret = screen_set_buffer_property_iv(m_fbos[image_index].screen_pixmap_buf, SCREEN_PROPERTY_FORMAT, reinterpret_cast<const int32_t*>(&screen_format));
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
			return Status::EGL_INITIALIZATION_FAILED;
		}
		ret = screen_set_buffer_property_iv(m_fbos[image_index].screen_pixmap_buf, SCREEN_PROPERTY_BUFFER_SIZE, size);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
			return Status::EGL_INITIALIZATION_FAILED;
		}
		ret = screen_set_buffer_property_iv(m_fbos[image_index].screen_pixmap_buf, SCREEN_PROPERTY_SIZE, reinterpret_cast<const int32_t*>(&m_swapchain->m_hb_cbufs[image_index].size));
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
			return Status::EGL_INITIALIZATION_FAILED;
		}
		ret = screen_set_buffer_property_iv(m_fbos[image_index].screen_pixmap_buf, SCREEN_PROPERTY_STRIDE, &stride);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
			return Status::EGL_INITIALIZATION_FAILED;
		}
		if (m_image_info.fourcc == DRM_FORMAT_NV12) {
			const int plane_offset[3] = {0, m_image_info.width * m_image_info.height, -1};
			ret = screen_set_buffer_property_iv(m_fbos[image_index].screen_pixmap_buf, SCREEN_PROPERTY_PLANAR_OFFSETS, plane_offset);
			if (ret != 0) {
				SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
				return Status::EGL_INITIALIZATION_FAILED;
			}
		}

		ret = screen_set_buffer_property_pv(m_fbos[image_index].screen_pixmap_buf, SCREEN_PROPERTY_POINTER, (void **)&m_swapchain->m_hb_cbufs[image_index].virt_addr);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_set_buffer_property_pv failed, ret: %d, errno: %d.", ret, errno);
			return Status::EGL_INITIALIZATION_FAILED;
		}

		ret = screen_create_pixmap(&m_fbos[image_index].screen_pixmap, m_screen_ctx_);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
			return Status::EGL_INITIALIZATION_FAILED;
		}

		ret = screen_set_pixmap_property_iv(m_fbos[image_index].screen_pixmap, SCREEN_PROPERTY_FORMAT, &screen_format);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_set_pixmap_property_iv failed, ret: %d, errno: %d.", ret, errno);
			return Status::EGL_INITIALIZATION_FAILED;
		}

		ret = screen_set_pixmap_property_iv(m_fbos[image_index].screen_pixmap, SCREEN_PROPERTY_BUFFER_SIZE, size);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_set_pixmap_property_iv failed, ret: %d, errno: %d.", ret, errno);
			return Status::EGL_INITIALIZATION_FAILED;
		}

		const int pixmap_usage = SCREEN_USAGE_NATIVE | SCREEN_USAGE_READ | SCREEN_USAGE_WRITE | SCREEN_USAGE_OPENGL_ES3 | SCREEN_USAGE_OPENGL_ES2;
		ret = screen_set_pixmap_property_iv(m_fbos[image_index].screen_pixmap, SCREEN_PROPERTY_USAGE, &pixmap_usage);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_set_pixmap_property_iv failed, ret: %d, errno: %d.", ret, errno);
			return Status::EGL_INITIALIZATION_FAILED;
		}

		ret = screen_attach_pixmap_buffer(m_fbos[image_index].screen_pixmap, m_fbos[image_index].screen_pixmap_buf);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("screen_attach_pixmap_buffer failed, ret: %d, errno: %d.", ret, errno);
			return Status::EGL_INITIALIZATION_FAILED;
		}

		m_fbos[image_index].m_egl_image_ = eglCreateImage(m_egl_display, EGL_NO_CONTEXT, EGL_NATIVE_PIXMAP_KHR, (EGLNativePixmapType)m_fbos[image_index].screen_pixmap, NULL);
		eglCheckError();
		if (m_fbos[image_index].m_egl_image_ == EGL_NO_IMAGE) {
			SAMPLE_LOG_ERROR("eglCreateImage failed.");
			return Status::EGL_INITIALIZATION_FAILED;
		}

		glGenTextures(1, &m_fbos[image_index].m_gl_tex_);
		glBindTexture(gl_tex_bind_type, m_fbos[image_index].m_gl_tex_);
		glTexParameteri(gl_tex_bind_type, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(gl_tex_bind_type, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(gl_tex_bind_type, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(gl_tex_bind_type, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

		glEGLImageTargetTexture2DOES(gl_tex_bind_type, m_fbos[image_index].m_egl_image_);

		glGenFramebuffers(1, &m_fbos[image_index].gl_fbo);
		glBindFramebuffer(GL_FRAMEBUFFER, m_fbos[image_index].gl_fbo);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, gl_tex_bind_type, m_fbos[image_index].m_gl_tex_, 0);
		if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
			SAMPLE_LOG_ERROR("FBO creation failed.");
			return Status::EGL_INITIALIZATION_FAILED;
		}
	}

	glViewport(0, 0, m_image_info.width, m_image_info.height);

	return Status::SUCCESS;
}

}
}
