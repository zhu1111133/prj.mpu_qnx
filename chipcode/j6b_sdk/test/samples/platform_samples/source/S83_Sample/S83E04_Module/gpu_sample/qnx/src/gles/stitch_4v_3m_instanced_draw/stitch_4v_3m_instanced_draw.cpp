/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include "stitch_4v_3m_instanced_draw.hpp"

namespace gpus
{
namespace stitch_4v_3m_instanced_draw
{
Simple4VAVM::Simple4VAVM(int32_t argc, char* argv[])
	: glesc::GLESSample(argc, argv, false)
	, m_use_4v_camera_as_input_(false)
	, m_use_4v_camera_as_input_wa_(false)
	, m_viocam_(-1)
{
	m_utils.m_options.insertOption(
		gpuc::CustomOptionParser::shared_data(
			new gpuc::CustomOptionParser::Data("--use_4v_camera_as_input",
							   "--use_4v_camera_as_input=[0,1], you can chose to use 4v camera ouput as gpu sample input.",
							   gpuc::CustomOptionParser::DATA_TYPE_INT,
							   0)));

	m_utils.m_options.insertOption(
		gpuc::CustomOptionParser::shared_data(
			new gpuc::CustomOptionParser::Data("--use_4v_camera_as_input_wa",
							   "--use_4v_camera_as_input_wa=[0,1], the difference against use_4v_camera_as_input is "
							   "output format is rgba8888, camera input is split into two plane(SCREEN_FORMAT_BYTE, SCREEN_FORMAT_RGBA4444).",
							   gpuc::CustomOptionParser::DATA_TYPE_INT,
							   0)));
	m_utils.init();

	m_use_4v_camera_as_input_ = static_cast<bool>(std::get<std::int32_t>(m_utils.m_options.getOptionValue("--use_4v_camera_as_input").value()));
	m_use_4v_camera_as_input_wa_ = static_cast<bool>(std::get<std::int32_t>(m_utils.m_options.getOptionValue("--use_4v_camera_as_input_wa").value()));

	if (m_use_4v_camera_as_input_ || m_use_4v_camera_as_input_wa_) {
		if (m_use_4v_camera_as_input_) {
			m_utils.m_options.setOptionValue("--winsys_out_type", static_cast<int32_t>(gpuc::WinSysOutType::WIN_OUT_NV12));
		}
		m_utils.m_options.printValue();
		m_imported_texs_.reserve(CAMERA_INPUT_NUM);
		m_imported_texs_.resize(CAMERA_INPUT_NUM);
		m_viocam_.init();
	} else {
		m_imported_texs_.reserve(PICTURE_NUM);
		m_imported_texs_.resize(PICTURE_NUM);
	}

	std::string shader_vert_name, shader_frag_name;
	gpuc::WinSysOutType win_sys_out_type = static_cast<gpuc::WinSysOutType>(std::get<std::int32_t>(m_utils.m_options.getOptionValue("--winsys_out_type").value()));

	shader_vert_name = (gpuc::FileSystem::get()->m_bin_dir / "shader.vert").string();

	switch (win_sys_out_type) {
	case gpuc::WinSysOutType::WIN_OUT_RGBA8888:
		shader_frag_name = (gpuc::FileSystem::get()->m_bin_dir / "rgba8888.frag").string();

		if (!m_use_4v_camera_as_input_ && !m_use_4v_camera_as_input_wa_) {
			m_imported_texs_[PICTURE0].image_source_rpath = "stitch_4v_3m/image_surrounding_1920x1080_rgba8888_1.rgb";
			m_imported_texs_[PICTURE1].image_source_rpath = "stitch_4v_3m/image_surrounding_1920x1080_rgba8888_2.rgb";
			m_imported_texs_[PICTURE2].image_source_rpath = "stitch_4v_3m/image_surrounding_1920x1080_rgba8888_3.rgb";
			m_imported_texs_[PICTURE3].image_source_rpath = "stitch_4v_3m/image_surrounding_1920x1080_rgba8888_4.rgb";
			m_imported_texs_[PICTURE4].image_source_rpath = "stitch_4v_3m/image_car_1920x1080_rgba8888.rgb";
		}

		for (auto &imported_tex : m_imported_texs_) {
			imported_tex.image_create_info.image_info.width = 1920;
			imported_tex.image_create_info.image_info.height = 1080;
			imported_tex.image_create_info.image_info.screen_format = SCREEN_FORMAT_RGBA8888;
		}

		break;
	case gpuc::WinSysOutType::WIN_OUT_NV12:
		shader_frag_name = (gpuc::FileSystem::get()->m_bin_dir / "nv12.frag").string();

		if (!m_use_4v_camera_as_input_ && !m_use_4v_camera_as_input_wa_) {
			m_imported_texs_[PICTURE0].image_source_rpath = "stitch_4v_3m/image_surrounding_1920x1080_nv12_1.yuv";
			m_imported_texs_[PICTURE1].image_source_rpath = "stitch_4v_3m/image_surrounding_1920x1080_nv12_2.yuv";
			m_imported_texs_[PICTURE2].image_source_rpath = "stitch_4v_3m/image_surrounding_1920x1080_nv12_3.yuv";
			m_imported_texs_[PICTURE3].image_source_rpath = "stitch_4v_3m/image_surrounding_1920x1080_nv12_4.yuv";
			m_imported_texs_[PICTURE4].image_source_rpath = "stitch_4v_3m/image_car_1920x1080_nv12.yuv";
		}

		for (auto &imported_tex : m_imported_texs_) {
			imported_tex.image_create_info.image_info.width = 1920;
			imported_tex.image_create_info.image_info.height = 1080;
			imported_tex.image_create_info.image_info.screen_format = SCREEN_FORMAT_NV12;
		}

		break;
	default:
		SAMPLE_LOG_ERROR("Invalid win_sys_out_type: %d", win_sys_out_type);
		break;
	}

	m_program_.vert_shader_name = shader_vert_name;
	m_program_.frag_shader_name = shader_frag_name;
	if (m_use_4v_camera_as_input_wa_) {
		m_program_.frag_shader_name = (gpuc::FileSystem::get()->m_bin_dir / "nv12_wa.frag").string();
	}
}

void Simple4VAVM::deInit()
{
	for (auto &imported_tex : m_imported_texs_) {
		if (m_use_4v_camera_as_input_ || m_use_4v_camera_as_input_wa_) {
			m_winsys_.m_egl_image_factory.releaseInternalRes();
			m_viocam_.deInit();
		} else {
			m_winsys_.m_egl_image_factory.release(&imported_tex.image_create_info);
			hb_mem_free_buf_with_vaddr((uint64_t)imported_tex.hb_gbuf.virt_addr[0]);
		}
	}
}

Simple4VAVM::Status Simple4VAVM::initMem()
{
	int32_t ret = 0;
	int64_t hb_alloc_flags = HB_MEM_USAGE_CPU_READ_OFTEN |
				 HB_MEM_USAGE_CPU_WRITE_OFTEN |
				 HB_MEM_USAGE_CACHED |
				 HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;

	if (!m_use_4v_camera_as_input_ && !m_use_4v_camera_as_input_wa_) {
		for (auto &imported_tex : m_imported_texs_) {
			ret = hb_mem_alloc_graph_buf(imported_tex.image_create_info.image_info.width,
						imported_tex.image_create_info.image_info.height,
						imported_tex.image_create_info.image_info.hbmem_format(),
						hb_alloc_flags,
						0,
						0,
						&imported_tex.hb_gbuf);
			if (ret != 0) {
				SAMPLE_LOG_ERROR("hb_mem_alloc_com_buf failed, ret: %d\n", ret);
				return Status::INITIALIZATION_FAILED;
			}

			imported_tex.image_create_info.virt_addr = imported_tex.hb_gbuf.virt_addr[0];

			std::error_code err_code = gpuc::FileSystem::get()->readFile(imported_tex.image_source_rpath,
										     0,
										     imported_tex.image_create_info.image_info.size(),
										     imported_tex.hb_gbuf.virt_addr[0]);
			if (err_code) {
				SAMPLE_LOG_ERROR("readFile failed, ret: %d, message: %s\n", ret, err_code.message().c_str());
				return Status::INITIALIZATION_FAILED;
			}

			if (m_winsys_.m_egl_image_factory.create(&imported_tex.image_create_info) != glesc::EGLIMAGEFactory::Status::SUCCESS) {
				SAMPLE_LOG_ERROR("EGL image create failed.");
				return Status::INITIALIZATION_FAILED;
			}
		}
	}

	return Status::SUCCESS;
}

Simple4VAVM::Status Simple4VAVM::initGLES()
{
	m_vert_.data = {
		// up_left_vertices
		-1.0f,  1.0f, 0.0f, 0.0f, 1.0f,  // Position 0 TexCoord 0
		-1.0f,  0.0f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
		 0.0f,  0.0f, 0.0f, 1.0f, 0.0f,  // Position 2 TexCoord 2
		 0.0f,  1.0f, 0.0f, 1.0f, 1.0f,    // Position4 TexCoord 3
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
	if (m_use_4v_camera_as_input_wa_) {
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture00"), 0);
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture01"), 1);
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture10"), 2);
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture11"), 3);
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture20"), 4);
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture21"), 5);
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture30"), 6);
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture31"), 7);
	} else {
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture0"), PICTURE0);
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture1"), PICTURE1);
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture2"), PICTURE2);
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture3"), PICTURE3);
		glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture4"), PICTURE4);
	}

	if (!m_use_4v_camera_as_input_ && !m_use_4v_camera_as_input_wa_) {
		for (int32_t image_index = 0; image_index < PICTURE_NUM; ++image_index) {
			glActiveTexture(GL_TEXTURE0 + image_index);
			glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_imported_texs_[image_index].image_create_info.gl_tex);
		}
	}

	return Status::SUCCESS;
}

Simple4VAVM::Status Simple4VAVM::onDraw()
{
	int32_t cur_fbo_index = 0;
	const GLushort indices[] = {0, 1, 2, 0, 2, 3};

	glBindFramebuffer(GL_FRAMEBUFFER, dynamic_cast<glesc::DummySwapChain*>(m_winsys_.m_swapchain.get())->getCurGLFrameTex());

	if (m_use_4v_camera_as_input_) {
		for (int32_t image_index = 0; image_index < CAMERA_INPUT_NUM; ++image_index) {
			pym_buffer_v3_t *pym_buf_ptr = m_viocam_.getVIOV3Buffer(image_index);
			glesc::EGLIMAGEFactory::ImageCreateInfo image_create_info = {
				.image_info = {
					.width = pym_buf_ptr->ds_out[0].width,
					.height = pym_buf_ptr->ds_out[0].height,
					.screen_format = SCREEN_FORMAT_NV12,
				},
				.virt_addr = reinterpret_cast<uint8_t *>(pym_buf_ptr->ds_out[0].addr[0])
			};
			glActiveTexture(GL_TEXTURE0 + image_index);
			glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_winsys_.m_egl_image_factory.getGLtex(image_create_info));
		}
	} else if (m_use_4v_camera_as_input_wa_) {
		for (int32_t image_index = 0; image_index < CAMERA_INPUT_NUM; ++image_index) {
			pym_buffer_v3_t *pym_buf_ptr = m_viocam_.getVIOV3Buffer(image_index);
			glesc::EGLIMAGEFactory::ImageCreateInfo image_create_info0 = {
				.image_info = {
					.width = pym_buf_ptr->ds_out[0].width,
					.height = pym_buf_ptr->ds_out[0].height,
					.screen_format = SCREEN_FORMAT_BYTE,
				},
				.virt_addr = reinterpret_cast<uint8_t *>(pym_buf_ptr->ds_out[0].addr[0])
			};
			glActiveTexture(GL_TEXTURE0 + image_index * 2);
			glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_winsys_.m_egl_image_factory.getGLtex(image_create_info0));
			glesc::EGLIMAGEFactory::ImageCreateInfo image_create_info1 = {
				.image_info = {
					.width = pym_buf_ptr->ds_out[0].width / 2,
					.height = pym_buf_ptr->ds_out[0].height / 2,
					.screen_format = SCREEN_FORMAT_RGBA4444,
				},
				.virt_addr = reinterpret_cast<uint8_t *>(pym_buf_ptr->ds_out[0].addr[0] +
									 pym_buf_ptr->ds_out[0].width *
									 pym_buf_ptr->ds_out[0].height)
			};
			glActiveTexture(GL_TEXTURE0 + image_index * 2 + 1);
			glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_winsys_.m_egl_image_factory.getGLtex(image_create_info1));
		}
	}

	glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices, m_imported_texs_.size());

	return Status::SUCCESS;
}

void Simple4VAVM::testCameraOut()
{
	m_utils.wait();

	for (int32_t image_index = 0; image_index < CAMERA_INPUT_NUM; ++image_index) {
		m_viocam_.getVIOV3Buffer(image_index, true);
	}
}

}

namespace glesc
{

std::unique_ptr<GLESSample> createSample(int32_t argc, char* argv[])
{
	return std::make_unique<stitch_4v_3m_instanced_draw::Simple4VAVM>(argc, argv);
}
}

}
