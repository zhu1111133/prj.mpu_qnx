/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include "buf_import.hpp"

namespace gpus
{
namespace buf_import
{

BufImportSample::BufImportSample(int32_t argc, char* argv[])
	: glesc::GLESSample(argc, argv, false)
	, m_viocam_(60)
{
	m_program_.vert_shader_name = (gpuc::FileSystem::get()->m_bin_dir / "shader.vert").string();

	m_utils.m_options.insertOption(
		gpuc::CustomOptionParser::shared_data(
			new gpuc::CustomOptionParser::Data("--use_1v_camera_as_input",
							   "--use_1v_camera_as_input=[0,1], you can chose to use 1v camera ouput as gpu sample input.",
							   gpuc::CustomOptionParser::DATA_TYPE_INT,
							   0)));
	m_utils.m_options.insertOption(
		gpuc::CustomOptionParser::shared_data(
			new gpuc::CustomOptionParser::Data("--use_nv12_image_as_input",
							   "--use_nv12_image_as_input=[0,1], you can chose to use nv12 image as gpu sample input.",
							   gpuc::CustomOptionParser::DATA_TYPE_INT,
							   0)));
	m_utils.init();
	m_use_1v_camera_as_input_ = static_cast<bool>(std::get<std::int32_t>(m_utils.m_options.getOptionValue("--use_1v_camera_as_input").value()));
	m_use_nv12_image_as_input_ = static_cast<bool>(std::get<std::int32_t>(m_utils.m_options.getOptionValue("--use_nv12_image_as_input").value()));

	if (m_use_1v_camera_as_input_ || m_use_nv12_image_as_input_) {
		if (m_use_1v_camera_as_input_) {
			m_utils.m_options.setOptionValue("--use_nv12_image_as_input", 0);
			m_use_nv12_image_as_input_ = false;
			m_viocam_.init();
		}
		m_imported_texs_.reserve(static_cast<uint32_t>(FormatPlaneNum::TWO));
		m_imported_texs_.resize(static_cast<uint32_t>(FormatPlaneNum::TWO));

		m_program_.frag_shader_name = (gpuc::FileSystem::get()->m_bin_dir / "nv12_wa.frag").string();

		m_imported_texs_[0].image_source_rpath = "stitch_4v_3m/image_surrounding_1920x1080_nv12_1.yuv";
		m_imported_texs_[0].offset = 0;
		m_imported_texs_[0].image_create_info.image_info.width = 1920;
		m_imported_texs_[0].image_create_info.image_info.height = 1080;
		m_imported_texs_[0].image_create_info.image_info.screen_format = SCREEN_FORMAT_BYTE;
		m_imported_texs_[1].image_source_rpath = "stitch_4v_3m/image_surrounding_1920x1080_nv12_1.yuv";
		m_imported_texs_[1].offset = m_imported_texs_[0].image_create_info.image_info.width * m_imported_texs_[0].image_create_info.image_info.height;
		m_imported_texs_[1].image_create_info.image_info.width = 1920 / 2;
		m_imported_texs_[1].image_create_info.image_info.height = 1080 / 2;
		m_imported_texs_[1].image_create_info.image_info.screen_format = SCREEN_FORMAT_RGBA4444;
	} else {
		m_imported_texs_.reserve(static_cast<uint32_t>(FormatPlaneNum::ONE));
		m_imported_texs_.resize(static_cast<uint32_t>(FormatPlaneNum::ONE));

		m_program_.frag_shader_name = (gpuc::FileSystem::get()->m_bin_dir / "shader.frag").string();

		m_imported_texs_[0].image_source_rpath = "image_surrounding_1920x1080_rgba8888.rgb";
		m_imported_texs_[0].offset = 0;
		m_imported_texs_[0].image_create_info.image_info.width = 1920;
		m_imported_texs_[0].image_create_info.image_info.height = 1080;
		m_imported_texs_[0].image_create_info.image_info.screen_format = SCREEN_FORMAT_RGBA8888;
	}

}

void BufImportSample::deInit()
{
	for (auto &imported_tex : m_imported_texs_) {
		m_winsys_.m_egl_image_factory.release(&imported_tex.image_create_info);
		hb_mem_free_buf_with_vaddr((uint64_t)imported_tex.hb_cbuf.virt_addr);
	}

	if (m_use_1v_camera_as_input_) {
		m_winsys_.m_egl_image_factory.releaseInternalRes();
		m_viocam_.deInit();
	}
}

BufImportSample::Status BufImportSample::initMem()
{
	int32_t ret = 0;
	int64_t hb_alloc_flags = HB_MEM_USAGE_CPU_READ_OFTEN |
				 HB_MEM_USAGE_CPU_WRITE_OFTEN |
				 HB_MEM_USAGE_CACHED |
				 HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;

	if (m_use_1v_camera_as_input_) {
		return Status::SUCCESS;
	}

	for (auto &imported_tex : m_imported_texs_) {
		ret = hb_mem_alloc_com_buf(imported_tex.image_create_info.image_info.size(),
					   hb_alloc_flags,
					   &imported_tex.hb_cbuf);
		if (ret != 0) {
			SAMPLE_LOG_ERROR("hb_mem_alloc_graph_buf failed, ret: %d\n", ret);
			return Status::INITIALIZATION_FAILED;
		}

		imported_tex.image_create_info.virt_addr = imported_tex.hb_cbuf.virt_addr;

		std::error_code err_code = gpuc::FileSystem::get()->readFile(imported_tex.image_source_rpath,
									     imported_tex.offset,
									     imported_tex.image_create_info.image_info.size(),
									     imported_tex.hb_cbuf.virt_addr);
		if (err_code) {
			SAMPLE_LOG_ERROR("readFile failed, ret: %d, message: %s\n", ret, err_code.message().c_str());
			return Status::INITIALIZATION_FAILED;
		}

		if (m_winsys_.m_egl_image_factory.create(&imported_tex.image_create_info) != glesc::EGLIMAGEFactory::Status::SUCCESS) {
			SAMPLE_LOG_ERROR("EGL image create failed.");
			return Status::INITIALIZATION_FAILED;
		}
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

	for (uint32_t image_index = 0; image_index < m_imported_texs_.size(); ++image_index) {
		glActiveTexture(GL_TEXTURE0 + image_index);
		glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_imported_texs_[image_index].image_create_info.gl_tex);
	}
	glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture_y"), 0);
	glUniform1i(glGetUniformLocation(m_program_.gl_program_id, "m_texture_uv"), 1);

	return Status::SUCCESS;
}

BufImportSample::Status BufImportSample::onDraw()
{
	int32_t cur_fbo_index = 0;
	const GLushort indices[] = {0, 1, 2, 0, 2, 3};

	glBindFramebuffer(GL_FRAMEBUFFER, dynamic_cast<glesc::DummySwapChain*>(m_winsys_.m_swapchain.get())->getCurGLFrameTex());

	if (m_use_1v_camera_as_input_) {
		pym_buffer_v3_t *pym_buf_ptr = m_viocam_.getVIOV3Buffer(0);
		glesc::EGLIMAGEFactory::ImageCreateInfo image_create_info0 = {
			.image_info = {
				.width = pym_buf_ptr->ds_out[0].width,
				.height = pym_buf_ptr->ds_out[0].height,
				.screen_format = SCREEN_FORMAT_BYTE,
			},
			.virt_addr = reinterpret_cast<uint8_t *>(pym_buf_ptr->ds_out[0].addr[0])
		};
		glActiveTexture(GL_TEXTURE0);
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
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_winsys_.m_egl_image_factory.getGLtex(image_create_info1));
	}

	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);

	return Status::SUCCESS;
}

}

namespace glesc
{

std::unique_ptr<GLESSample> createSample(int32_t argc, char* argv[])
{
	return std::make_unique<buf_import::BufImportSample>(argc, argv);
}
}

}
