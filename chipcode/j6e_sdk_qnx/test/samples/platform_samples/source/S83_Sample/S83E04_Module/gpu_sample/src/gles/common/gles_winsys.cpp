/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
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

SwapChain::SwapChain(gpuc::GPUSample &gpu_sample, int32_t image_num, ImageInfo &image_info, EGLIMAGEFactory &egl_image_factory)
	: m_gpu_sample_(gpu_sample)
	, m_image_info_(image_info)
	, m_egl_image_factory(egl_image_factory)
	, m_image_num_(image_num)
	, m_egl_config_(EGL_NO_CONFIG_KHR)
{
	int32_t ret = 0;
	int64_t hb_alloc_flags = HB_MEM_USAGE_CPU_READ_OFTEN |
				 HB_MEM_USAGE_CPU_WRITE_OFTEN |
				 HB_MEM_USAGE_CACHED |
				 HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;

	ret = hb_mem_module_open();
	if (ret != 0) {
		SAMPLE_LOG_ERROR("hb_mem_module_open failed, ret: %d", ret);

		return;
	}

	m_hb_gbufs = new(std::nothrow) hb_mem_graphic_buf_t[m_image_num_]();
	if (m_hb_gbufs == nullptr) {
		SAMPLE_LOG_ERROR("Alloc hb_mem_common_buf_t failed");

		return;
	}

	for (int32_t buf_index = 0; buf_index < m_image_num_; ++buf_index) {
		ret = hb_mem_alloc_graph_buf(m_image_info_.width,
					     m_image_info_.height,
					     m_image_info_.hbmem_format(),
					     hb_alloc_flags, 0, 0, &m_hb_gbufs[buf_index]);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("hb_mem_alloc_graph_buf failed, ret: %d,"
					 "width: %d, "
					 "height: %d, "
					 "hbmem_format: %d",
					 ret, m_image_info_.width,
					 m_image_info_.height,
					 m_image_info_.hbmem_format());

			return;
		}
	}
}

SwapChain::~SwapChain()
{}

SwapChain::Status SwapChain::preSwap()
{
	return Status::SUCCESS;
}

EGLConfig SwapChain::getEGLConfig()
{
	EGLint *config_ptr;
	EGLint num_configs;
	EGLBoolean res;

	switch (m_image_info_.screen_format) {
	case SCREEN_FORMAT_NV12 :
		config_ptr = reinterpret_cast<EGLint *>(window_config_attribs[static_cast<int32_t>(gpuc::WinSysOutType::WIN_OUT_NV12)]);
		break;
	case SCREEN_FORMAT_RGBA8888 :
		config_ptr = reinterpret_cast<EGLint *>(window_config_attribs[static_cast<int32_t>(gpuc::WinSysOutType::WIN_OUT_RGBA8888)]);
		break;
	default:
		config_ptr = nullptr;
	}

	res = eglChooseConfig(m_egl_image_factory.m_egl_display, config_ptr, &m_egl_config_, 1, &num_configs);
	if (res != EGL_TRUE || num_configs < 1) {
		SAMPLE_LOG_ERROR("eglChooseConfig failed, res: %d, num_configs: %d.", res, num_configs);
		eglCheckError();
		return static_cast<EGLint *>(EGL_NO_CONFIG_KHR);
	}

	return m_egl_config_;
}

void SwapChain::dump(int32_t buf_index)
{
	std::stringstream ss;
	int32_t num_str_length = 5;
	std::string file_suffix;

	if (std::to_string(m_gpu_sample_.m_total_frames).length() > num_str_length) {
		num_str_length = std::to_string(m_gpu_sample_.m_total_frames).length();
	}

	ss << std::setw(num_str_length) << std::setfill('0') << m_gpu_sample_.m_total_frames;

	switch (m_image_info_.screen_format) {
	case SCREEN_FORMAT_NV12:
		file_suffix = "_nv12.yuv";
		break;
	case SCREEN_FORMAT_RGBA8888:
		file_suffix = "_rgba8888.rgba";
		break;
	default:
		SAMPLE_LOG_ERROR("Invalid dump_image screen format: %d", m_image_info_.screen_format);
		break;
	}

	std::filesystem::path dump_out_image_path(std::string("gpu_sample_dumped_out_image_") + ss.str() + file_suffix);

	gpuc::DumpType dump_type = static_cast<gpuc::DumpType>(std::get<std::int32_t>(m_gpu_sample_.m_options.getOptionValue("--dump_image").value()));

	switch (dump_type) {
	case gpuc::DumpType::DUMP_NO_DUMP:
		break;
	case gpuc::DumpType::DUMP_TO_FILE:
		gpuc::FileSystem::get()->saveFile(dump_out_image_path,
						  m_image_info_.size(false),
						  m_hb_gbufs[buf_index].virt_addr[0]);
		break;
	case gpuc::DumpType::DUMP_TO_IDU:
		if (m_idu_out_ptr_.get() == nullptr) {
			m_idu_out_ptr_.reset(new gpuc::IDUout(gpuc::IDUout::IDUIndex::INDEX0,
							      gpuc::IDUout::IDULayerIndex::INVALIDE_INDEX,
							      "/app/sample/S83_Sample/S83E04_Module/gpu_sample/res/cfg/idu_config.json"));
			m_idu_out_ptr_->init(gpuc::IDUout::IDUIndex::INDEX0,
					     m_idu_out_ptr_->hbmemFormat2IDULayer(m_image_info_.hbmem_format()));
		}

		m_idu_out_ptr_->run(m_hb_gbufs[buf_index].virt_addr[0]);
		break;
	default:
		SAMPLE_LOG_ERROR("Invalid dump_image value: %d", dump_type);
		break;
	}

	return;
}

WinSwapChain::WinSwapChain(gpuc::GPUSample &gpu_sample, int32_t image_num, ImageInfo &image_info, EGLIMAGEFactory &egl_image_factory)
	: SwapChain(gpu_sample, image_num, image_info, egl_image_factory)
	, m_interval_(0)
	, m_screen_win_(NULL)
	, m_egl_surface_(EGL_NO_SURFACE)
{
	m_image_buf_.reset(new EGLIMAGEFactory::ImageCreateInfo[m_image_num_]());
}

SwapChain::Status WinSwapChain::init()
{
	for (int32_t image_index = 0; image_index < m_image_num_; ++image_index) {
		m_image_buf_[image_index].image_info = m_image_info_;
		m_image_buf_[image_index].virt_addr = m_hb_gbufs[image_index].virt_addr[0];

		if (m_egl_image_factory.createScreenBuf(&m_image_buf_[image_index]) != EGLIMAGEFactory::Status::SUCCESS) {
			SAMPLE_LOG_ERROR("EGL image create failed.");
			return Status::INITIALIZATION_FAILED;
		}
		m_screen_buf_map_[m_image_buf_[image_index].screen_buf] = image_index;
	}

	if (setScreenWin() != SwapChain::Status::SUCCESS) {
		SAMPLE_LOG_ERROR("setScreenWin failed.");
	}

	m_egl_surface_ = eglCreateWindowSurface(m_egl_image_factory.m_egl_display, getEGLConfig(), (EGLNativeWindowType)m_screen_win_, NULL);
	if (m_egl_surface_ == EGL_NO_SURFACE) {
		eglCheckError();
		SAMPLE_LOG_ERROR("eglCreateWindowSurface failed.");
		return Status::INITIALIZATION_FAILED;
	}

	eglMakeCurrent(m_egl_image_factory.m_egl_display, m_egl_surface_, m_egl_surface_, m_egl_image_factory.m_egl_ctx);
	eglSwapInterval(m_egl_image_factory.m_egl_display, m_interval_);
	glViewport(0, 0, m_image_info_.width, m_image_info_.height);

	return Status::SUCCESS;
}

SwapChain::Status WinSwapChain::setScreenWin()
{
	int32_t ret;

	ret = screen_create_window(&m_screen_win_, m_egl_image_factory.m_screen_ctx);
	if (ret) {
		SAMPLE_LOG_ERROR("screen_create_window failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	int32_t zorder = 0;
	ret = screen_set_window_property_iv(m_screen_win_, SCREEN_PROPERTY_ZORDER, &zorder);
	if (ret) {
		SAMPLE_LOG_ERROR("screen_set_window_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	ret = screen_set_window_property_iv(m_screen_win_, SCREEN_PROPERTY_FORMAT, &m_image_info_.screen_format);
	if (ret) {
		SAMPLE_LOG_ERROR("screen_set_window_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	int32_t usage = SCREEN_USAGE_OPENGL_ES3 | SCREEN_USAGE_OPENGL_ES2;
	ret = screen_set_window_property_iv(m_screen_win_, SCREEN_PROPERTY_USAGE, &usage);
	if (ret) {
		SAMPLE_LOG_ERROR("screen_set_window_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	int32_t screen_win_size[2] = {m_image_info_.width, m_image_info_.height};
	ret = screen_set_window_property_iv(m_screen_win_, SCREEN_PROPERTY_SIZE, screen_win_size);
	if (ret) {
		SAMPLE_LOG_ERROR("screen_set_window_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	int32_t transp = SCREEN_TRANSPARENCY_NONE;
	ret = screen_set_window_property_iv(m_screen_win_, SCREEN_PROPERTY_TRANSPARENCY, &transp);
	if (ret) {
		SAMPLE_LOG_ERROR("screen_set_window_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	ret = screen_set_window_property_iv(m_screen_win_, SCREEN_PROPERTY_SWAP_INTERVAL, &m_interval_);
	if (ret) {
		SAMPLE_LOG_ERROR("screen_set_window_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	const char *idstr = "gles-sample";
	screen_set_window_property_cv(m_screen_win_, SCREEN_PROPERTY_ID_STRING, strlen(idstr), idstr);

	screen_buffer_t screen_buf[m_image_num_];
	for (int32_t buf_index = 0; buf_index < m_image_num_; ++buf_index) {
		screen_buf[buf_index] = m_image_buf_[buf_index].screen_buf;
	}

	ret = screen_attach_window_buffers(m_screen_win_, m_image_num_, screen_buf);
	if (ret) {
		SAMPLE_LOG_ERROR("screen_set_window_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	return Status::SUCCESS;
}

void WinSwapChain::deInit()
{
	for (int32_t image_index = 0; image_index < m_image_num_; ++image_index) {
		m_egl_image_factory.releaseScreenBuf(&m_image_buf_[image_index]);
	}

	eglDestroySurface(m_egl_image_factory.m_egl_display, m_egl_surface_);
}

void WinSwapChain::swap()
{
	screen_buffer_t screen_buf;
	int32_t ret;

	eglSwapBuffers(m_egl_image_factory.m_egl_display, m_egl_surface_);

	ret = screen_get_window_property_pv(m_screen_win_, SCREEN_PROPERTY_FRONT_BUFFER, (void **)&screen_buf);
	if (ret) {
		SAMPLE_LOG_ERROR("screen_get_window_property_pv failed, ret: %d, errno: %d.", ret, errno);
		return;
	}

	// There is no direct way to lock this memory.
	// We have tried the screen_dequeue_window_render_buffer to dequeue the front buffer out of the renderable buffer queue,
	// and the function call simply failed.
	// The WinSwapChain only provides one error demonstration,
	// which indicates that it is not useful to use eglSwapBuffers in Windows Surface when egl is not connected to idu.
	// In addition, the screen buffer handle obtained from screen_get_window_property_pv does not match the handle when
	// the screen buffer was created, resulting in no one-to-one correspondence.

	ret = screen_dequeue_window_render_buffer(&screen_buf, m_screen_win_, SCREEN_WAIT_IDLE);
	if (ret) {
		SAMPLE_LOG_ERROR("screen_get_window_property_pv failed, ret: %d, errno: %d.", ret, errno);
		return;
	}
}

DummySwapChain::DummySwapChain(gpuc::GPUSample &gpu_sample, int32_t image_num, ImageInfo &image_info, EGLIMAGEFactory &egl_image_factory)
	: SwapChain(gpu_sample, image_num, image_info, egl_image_factory)
	, m_should_stop_(false)
	, m_displaying_image_index_(-1)
	, m_displayed_image_index_(-1)
{
	m_fbos.reset(new FBO[m_image_num_]());
}

DummySwapChain::~DummySwapChain()
{
	m_should_stop_ = true;
}

DummySwapChain::Status DummySwapChain::init()
{
	for (int32_t buf_index = 0; buf_index < m_image_num_; ++buf_index) {
		m_buf_queue_.push(buf_index);
	}

	if (createFBO() != Status::SUCCESS) {
		SAMPLE_LOG_ERROR("createFBO failed.");

		return Status::INITIALIZATION_FAILED;
	}

	m_swapchain_thread_ = std::thread(&DummySwapChain::dummySwapChainFunc, this);

	return Status::SUCCESS;
}

void DummySwapChain::deInit()
{
	int32_t ret = 0;

	for (uint32_t image_index = 0; image_index < m_image_num_; ++image_index) {
		glDeleteFramebuffers(1, &m_fbos[image_index].gl_fbo);
		m_egl_image_factory.release(&m_fbos[image_index].image_create_info);
	}

	if (m_swapchain_thread_.joinable()) {
		m_lock_.lock();
		m_should_stop_ = true;
		m_cond_.notify_all();
		m_lock_.unlock();
		m_swapchain_thread_.join();
	}

	if (m_idu_out_ptr_.get() != nullptr) {
		m_idu_out_ptr_->deInit();
	}

	for (int32_t buf_index = 0; buf_index < m_image_num_; ++buf_index) {
		hb_mem_free_buf(m_hb_gbufs[buf_index].fd[0]);
	}

	ret = hb_mem_module_close();
	if (ret != 0) {
		SAMPLE_LOG_ERROR("hb_mem_module_close failed, ret: %d", ret);
	}
}

SwapChain::Status DummySwapChain::preSwap()
{
	std::unique_lock<std::mutex> lock{m_lock_};
	m_cond_.wait(lock, [this] { return !m_buf_queue_.empty(); });
	m_front_image_index_ = m_buf_queue_.front();
	m_buf_queue_.pop();

	if (m_front_image_index_ < 0 || m_front_image_index_ >= m_image_num_) {
		SAMPLE_LOG_ERROR("m_front_image_index_ is out of range, m_front_image_index_: %d", m_front_image_index_);

		return Status::RUN_FAILED;
	}

	return Status::SUCCESS;
}

void DummySwapChain::swap()
{
	if (m_front_image_index_ < 0 || m_front_image_index_ >= m_image_num_) {
		SAMPLE_LOG_ERROR("m_front_image_index_ is out of range, m_front_image_index_: %d", m_front_image_index_);

		return;
	}

	glFinish();

	std::unique_lock<std::mutex> lock{m_lock_};
	m_ready_to_display_.push(m_front_image_index_);
	m_cond_.notify_all();
}

EGLConfig DummySwapChain::getEGLConfig()
{
	return EGL_NO_CONFIG_KHR;
}

GLuint DummySwapChain::getCurGLFrameTex()
{
	if (m_front_image_index_ < 0 || m_front_image_index_ > m_image_num_) {
		SAMPLE_LOG_ERROR("m_front_image_index_: %d is not in a propriate range. m_image_num_: %d.", m_front_image_index_, m_image_num_);
		return 0;
	}

	return m_fbos[m_front_image_index_].gl_fbo;
}

DummySwapChain::Status DummySwapChain::createFBO()
{
	int32_t ret;

	for (int32_t image_index = 0; image_index < m_image_num_; ++image_index)
	{
		m_fbos[image_index].image_create_info.image_info = m_image_info_;
		m_fbos[image_index].image_create_info.virt_addr = m_hb_gbufs[image_index].virt_addr[0];

		if (m_egl_image_factory.create(&m_fbos[image_index].image_create_info) != EGLIMAGEFactory::Status::SUCCESS) {
			SAMPLE_LOG_ERROR("EGL image create failed.");
			return Status::INITIALIZATION_FAILED;
		}

		glGenFramebuffers(1, &m_fbos[image_index].gl_fbo);
		glBindFramebuffer(GL_FRAMEBUFFER, m_fbos[image_index].gl_fbo);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_EXTERNAL_OES, m_fbos[image_index].image_create_info.gl_tex, 0);
		if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
			SAMPLE_LOG_ERROR("FBO create failed.");
			return Status::INITIALIZATION_FAILED;
		}
	}

	glViewport(0, 0, m_image_info_.width, m_image_info_.height);

	return Status::SUCCESS;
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

EGLScreenWinsys::EGLScreenWinsys(gpuc::GPUSample &gpu_sample)
	: glEGLImageTargetTexture2DOES(nullptr)
	, m_swapchain(nullptr)
	, m_egl_image_factory()
	, m_gpu_sample_(gpu_sample)
	, m_egl_display(EGL_NO_DISPLAY)
	, m_egl_context(EGL_NO_CONTEXT)
	, m_egl_extension_str_()
	, m_dummy_swapchain_image_num_(3)
{}

EGLScreenWinsys::Status EGLScreenWinsys::init()
{
	if (initImageInfo() != Status::SUCCESS) {

		SAMPLE_LOG_ERROR("Initialize image info failed.");

		return Status::EGL_INITIALIZATION_FAILED;
	}

	m_swapchain.reset(new DummySwapChain(m_gpu_sample_, m_dummy_swapchain_image_num_, m_image_info, m_egl_image_factory));
	// m_swapchain.reset(new WinSwapChain(m_gpu_sample_, m_dummy_swapchain_image_num_, m_image_info, m_egl_image_factory));

	if (initEGL() != Status::SUCCESS) {

		SAMPLE_LOG_ERROR("Initialize EGL failed.");

		return Status::EGL_INITIALIZATION_FAILED;
	}

	if (m_swapchain->init() != SwapChain::Status::SUCCESS) {
		SAMPLE_LOG_ERROR("Initialize DummySwapChain failed.");

		return Status::EGL_INITIALIZATION_FAILED;
	}

	return Status::SUCCESS;
}

void EGLScreenWinsys::deInit()
{
	int32_t ret = 0;

	if (m_egl_display != EGL_NO_DISPLAY) {
		if (EGL_TRUE != eglMakeCurrent(m_egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT))
			SAMPLE_LOG_ERROR("eglMakeCurrent failed.");
		eglCheckError();
	}

	m_swapchain->deInit();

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

	if (m_screen_ctx) {
		screen_destroy_context(m_screen_ctx);
	}

	eglReleaseThread();

}

EGLScreenWinsys::Status EGLScreenWinsys::initImageInfo()
{

	m_image_info.screen_format = std::get<std::int32_t>(m_gpu_sample_.m_options.getOptionValue("--winsys_out_type").value());
	m_image_info.width = std::get<std::int32_t>(m_gpu_sample_.m_options.getOptionValue("--win_width").value());
	m_image_info.height = std::get<std::int32_t>(m_gpu_sample_.m_options.getOptionValue("--win_height").value());

	switch (static_cast<gpuc::WinSysOutType>(m_image_info.screen_format)) {
	case gpuc::WinSysOutType::WIN_OUT_NV12:
		m_image_info.screen_format = SCREEN_FORMAT_NV12;
		break;
	case gpuc::WinSysOutType::WIN_OUT_RGBA8888:
		m_image_info.screen_format = SCREEN_FORMAT_RGBA8888;
		break;
	default:
		SAMPLE_LOG_ERROR("Got an invalid --winsys_out_type: %d", m_image_info.screen_format);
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

	m_egl_image_factory.m_egl_display = m_egl_display;

	if (eglInitialize(m_egl_display, nullptr, nullptr) != EGL_TRUE) {
		eglCheckError();

		return Status::EGL_INITIALIZATION_FAILED;
	}

	ret = screen_create_context(&m_screen_ctx, (SCREEN_APPLICATION_CONTEXT | SCREEN_BUFFER_PROVIDER_CONTEXT));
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

	m_egl_context = eglCreateContext(m_egl_display, m_swapchain->getEGLConfig(), EGL_NO_CONTEXT, context_attribs);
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

	m_egl_image_factory.m_screen_ctx = m_screen_ctx;
	m_egl_image_factory.m_egl_ctx = m_egl_context;
	m_egl_image_factory.glEGLImageTargetTexture2DOES = glEGLImageTargetTexture2DOES;

	return Status::SUCCESS;
}

}
}
