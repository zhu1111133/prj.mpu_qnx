/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#pragma once

#include <cstdint>
#include <vector>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>

#include "hb_mem_mgr.h"

#include "utils/vio_camera_utils.hpp"
#include "gpu_sample.hpp"
#include "gles_debug.hpp"
#include "gles_winsys.hpp"
#include "gpu_sample_log.hpp"
#include "gles_shader.hpp"
#include "gles_helper.hpp"
#include "gles_sample.hpp"

namespace gpus
{
namespace buf_import
{

class BufImportSample : public glesc::GLESSample
{
public:
	struct ImportedTex
	{
		std::string image_source_rpath;
		int32_t offset;
		glesc::EGLIMAGEFactory::ImageCreateInfo image_create_info;
		hb_mem_common_buf_t hb_cbuf;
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

        void deInit() override;

private:

	enum class FormatPlaneNum {
		ONE = 1,
		TWO
	};

	Status initMem() override;
	Status initGLES() override;
	Status onDraw() override;

	const int32_t nv12_plane_num_ = 2;
	std::vector<ImportedTex> m_imported_texs_;
	Vertex m_vert_;
	GLSLProgram m_program_;
	bool m_use_1v_camera_as_input_;
	bool m_use_nv12_image_as_input_;
	gpuc::VIOCAM4VSrc m_viocam_;
};

}
}