/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include <cstdint>
#include <vector>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>

#include "hb_mem_mgr.h"

#include "gpu_sample.hpp"
#include "gles_debug.hpp"
#include "gles_winsys.hpp"
#include "gpu_sample_log.hpp"
#include "gles_shader.hpp"

namespace gpus
{
namespace buf_import
{

class BufImportSample
{
public:
	enum Status {
		SUCCESS,
		INITIALIZATION_FAILED,
		RUN_FAILED,
	};

	struct ImportedTex
	{
		int32_t width;
		int32_t height;
		int32_t stride;
		uint32_t size;
		int32_t screen_size[2];
		uint32_t fourcc;
		int32_t screen_format;
		hb_mem_common_buf_t hb_com_buf;
		screen_pixmap_t screen_pixmap;
		screen_buffer_t screen_pixmap_buf;
		EGLImage egl_image;
		GLuint gl_tex_id;
	};

	struct Vertex
	{
		std::vector<GLfloat> data;
		GLuint vbo_id;
		GLuint vao_id;
	};

	struct GLSLProgram
	{
		std::string vert_shader_name;
		std::string frag_shader_name;
		GLuint gl_program_id;
	};

	BufImportSample(int32_t argc, char* argv[]);
	~BufImportSample();

	Status init();
	Status run();

	gpus::gpuc::GPUSample m_utils;

private:
	Status initMem();
	Status initGLES();

	const int32_t max_plane_num_ = 2;
	gpus::glesc::EGLScreenWinsys m_winsys_;
	ImportedTex m_imported_tex_;
	Vertex m_vert_;
	GLSLProgram m_program_;
};

BufImportSample::BufImportSample(int32_t argc, char* argv[])
	: m_utils(argc, const_cast<const char**>(argv))
	, m_winsys_(m_utils)
{
	m_imported_tex_.width = 1920;
	m_imported_tex_.height = 1080;
	m_imported_tex_.stride = m_imported_tex_.width * 4;
	m_imported_tex_.fourcc = DRM_FORMAT_RGBA8888;
	m_imported_tex_.screen_format = SCREEN_FORMAT_RGBA8888;
	m_imported_tex_.size = m_imported_tex_.width * m_imported_tex_.height * 4;
	m_imported_tex_.screen_size[0] = m_imported_tex_.width;
	m_imported_tex_.screen_size[1] = m_imported_tex_.height;

	m_program_.vert_shader_name = (m_utils.m_filesystem.m_bin_dir / "shader.vert").string();
	m_program_.frag_shader_name = (m_utils.m_filesystem.m_bin_dir / "shader.frag").string();
}

BufImportSample::~BufImportSample()
{
	glDeleteTextures(1, &m_imported_tex_.gl_tex_id);

	eglDestroyImage(m_winsys_.m_egl_display, m_imported_tex_.egl_image);

	screen_destroy_buffer(m_imported_tex_.screen_pixmap_buf);
	screen_destroy_pixmap_buffer(m_imported_tex_.screen_pixmap);

	m_winsys_.deInit();
}

BufImportSample::Status BufImportSample::init()
{
	if (m_winsys_.init() != gpus::glesc::EGLScreenWinsys::Status::SUCCESS) {
		SAMPLE_LOG_ERROR("Winsys initialization failed");
		return Status::INITIALIZATION_FAILED;
	}

	if (initMem() != SUCCESS) {
		SAMPLE_LOG_ERROR("Mem initialization failed");
		return Status::INITIALIZATION_FAILED;
	}

	if (initGLES() != SUCCESS) {
		SAMPLE_LOG_ERROR("GLES initialization failed");
		return Status::INITIALIZATION_FAILED;
	}

	hb_mem_free_buf_with_vaddr((uint64_t)m_imported_tex_.hb_com_buf.virt_addr);

	return Status::SUCCESS;
}

BufImportSample::Status BufImportSample::initMem()
{
	int32_t ret = 0;
	int64_t hb_alloc_flags = HB_MEM_USAGE_CPU_READ_OFTEN |
				 HB_MEM_USAGE_CPU_WRITE_OFTEN |
				 HB_MEM_USAGE_CACHED;
	std::filesystem::path image_file = "image_surrounding_1920x1080_rgba8888.rgba";

	ret = hb_mem_alloc_com_buf(m_imported_tex_.size, hb_alloc_flags, &m_imported_tex_.hb_com_buf);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("hb_mem_alloc_com_buf failed, ret: %d, size: %d\n", ret, m_imported_tex_.size);
		return Status::INITIALIZATION_FAILED;
	}

	// Import hbmem as screen image, so that we can create an egl_image
	ret = screen_create_buffer(&m_imported_tex_.screen_pixmap_buf);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_create_buffer failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}
	ret = screen_set_buffer_property_iv(m_imported_tex_.screen_pixmap_buf, SCREEN_PROPERTY_FORMAT, reinterpret_cast<const int32_t*>(&m_imported_tex_.screen_format));
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}
	ret = screen_set_buffer_property_iv(m_imported_tex_.screen_pixmap_buf, SCREEN_PROPERTY_BUFFER_SIZE, reinterpret_cast<const int32_t*>(m_imported_tex_.screen_size));
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}
	ret = screen_set_buffer_property_iv(m_imported_tex_.screen_pixmap_buf, SCREEN_PROPERTY_SIZE, reinterpret_cast<const int32_t*>(&m_imported_tex_.hb_com_buf.size));
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}
	ret = screen_set_buffer_property_iv(m_imported_tex_.screen_pixmap_buf, SCREEN_PROPERTY_STRIDE, &m_imported_tex_.stride);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	ret = screen_set_buffer_property_pv(m_imported_tex_.screen_pixmap_buf, SCREEN_PROPERTY_POINTER, (void **)&m_imported_tex_.hb_com_buf.virt_addr);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_pv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	ret = screen_create_pixmap(&m_imported_tex_.screen_pixmap, m_winsys_.m_screen_ctx_);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_buffer_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	ret = screen_set_pixmap_property_iv(m_imported_tex_.screen_pixmap, SCREEN_PROPERTY_FORMAT, &m_imported_tex_.screen_format);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_pixmap_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	ret = screen_set_pixmap_property_iv(m_imported_tex_.screen_pixmap, SCREEN_PROPERTY_BUFFER_SIZE, m_imported_tex_.screen_size);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_pixmap_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	const int pixmap_usage = SCREEN_USAGE_NATIVE | SCREEN_USAGE_READ | SCREEN_USAGE_WRITE | SCREEN_USAGE_OPENGL_ES3 | SCREEN_USAGE_OPENGL_ES2;
	ret = screen_set_pixmap_property_iv(m_imported_tex_.screen_pixmap, SCREEN_PROPERTY_USAGE, &pixmap_usage);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_set_pixmap_property_iv failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	ret = screen_attach_pixmap_buffer(m_imported_tex_.screen_pixmap, m_imported_tex_.screen_pixmap_buf);
	if (ret != 0) {
		SAMPLE_LOG_ERROR("screen_attach_pixmap_buffer failed, ret: %d, errno: %d.", ret, errno);
		return Status::INITIALIZATION_FAILED;
	}

	m_imported_tex_.egl_image = eglCreateImage(m_winsys_.m_egl_display, EGL_NO_CONTEXT, EGL_NATIVE_PIXMAP_KHR, (EGLNativePixmapType)m_imported_tex_.screen_pixmap, NULL);
	eglCheckError();
	if (m_imported_tex_.egl_image == EGL_NO_IMAGE) {
		SAMPLE_LOG_ERROR("eglCreateImage failed.");
		return Status::INITIALIZATION_FAILED;
	}

	glGenTextures(1, &m_imported_tex_.gl_tex_id);
	glBindTexture(GL_TEXTURE_2D, m_imported_tex_.gl_tex_id);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	m_winsys_.glEGLImageTargetTexture2DOES(GL_TEXTURE_2D, m_imported_tex_.egl_image);

	std::error_code err_code = m_utils.m_filesystem.readFile(image_file, 0, m_imported_tex_.size, m_imported_tex_.hb_com_buf.virt_addr);
	if (err_code) {
		SAMPLE_LOG_ERROR("readFile failed, ret: %d, message: %s\n", ret, err_code.message().c_str());
		return Status::INITIALIZATION_FAILED;
	}

	return Status::SUCCESS;
}

BufImportSample::Status BufImportSample::initGLES()
{
	m_vert_.data = {
		-1.0f,  1.0f, 0.0f, 0.0f, 1.0f,  // Position 0 TexCoord 0
		-1.0f, -1.0f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
		 1.0f, -1.0f, 0.0f, 1.0f, 0.0f,  // Position 2 TexCoord 2
		 1.0f,  1.0f, 0.0f, 1.0f, 1.0f,    // Position4 TexCoord 3
	};

	glClearColor(1.0f, 0.0f, 0.0f, 1.0f);

	glGenVertexArrays(1, &m_vert_.vao_id);
	glGenBuffers(1, &m_vert_.vbo_id);

	glBindVertexArray(m_vert_.vao_id);
	glBindBuffer(GL_ARRAY_BUFFER, m_vert_.vbo_id);
	glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * m_vert_.data.size(),
		     m_vert_.data.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void *)(0 * sizeof(GLfloat)));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void *)(3 * sizeof(GLfloat)));
	glEnableVertexAttribArray(1);

	m_program_.gl_program_id = create_program(m_program_.vert_shader_name.c_str(), m_program_.frag_shader_name.c_str());
	glUseProgram(m_program_.gl_program_id);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, m_imported_tex_.gl_tex_id);
	glUseProgram(m_program_.gl_program_id);
	glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture"), 0);

	return Status::SUCCESS;
}

BufImportSample::Status BufImportSample::run()
{
	int32_t cur_fbo_index = 0;
	const GLushort indices[] = {0, 1, 2, 0, 2, 3};

	m_utils.wait();

	cur_fbo_index = m_winsys_.m_swapchain->acquire();

	glBindFramebuffer(GL_FRAMEBUFFER, m_winsys_.m_fbos[cur_fbo_index].gl_fbo);

	glClear(GL_COLOR_BUFFER_BIT);

	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);

	glFinish();

	m_winsys_.m_swapchain->present(cur_fbo_index);

	return Status::SUCCESS;
}

}
}

int main(int argc, char* argv[])
{
	gpus::buf_import::BufImportSample sample(argc, argv);

	if (sample.init() != gpus::buf_import::BufImportSample::SUCCESS) {
		std::cerr << "Sample initialization failed." << std::endl;
		return EXIT_FAILURE;
	}

	do {
		sample.run();
	} while (!sample.m_utils.sampleShouldStop());

	return EXIT_SUCCESS;
}
