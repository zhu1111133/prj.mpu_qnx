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
namespace stitch_4v_3m_instanced_draw
{
class Simple4VAVM : public glesc::GLESSample
{
public:
	enum PictureIndex {
		PICTURE0,
		PICTURE1,
		PICTURE2,
		PICTURE3,
		CAMERA_INPUT_NUM,
		PICTURE4 = CAMERA_INPUT_NUM,
		PICTURE_NUM
	};

	struct ImportedTex
	{
		std::string image_source_rpath;
		glesc::EGLIMAGEFactory::ImageCreateInfo image_create_info;
		hb_mem_graphic_buf_t hb_gbuf;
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

	Simple4VAVM(int32_t argc, char* argv[]);
	void deInit() override;
	void testCameraOut();

private:
	Status initMem() override;
	Status initGLES() override;
	Status onDraw() override;

	std::vector<ImportedTex> m_imported_texs_;
	Vertex m_vert_;
	GLSLProgram m_program_;
	bool m_use_4v_camera_as_input_;
	bool m_use_4v_camera_as_input_wa_;
	gpuc::VIOCAM4VSrc m_viocam_;
};
}
}