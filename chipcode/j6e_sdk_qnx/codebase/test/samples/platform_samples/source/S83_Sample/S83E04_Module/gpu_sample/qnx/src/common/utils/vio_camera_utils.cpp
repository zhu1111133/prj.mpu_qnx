/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include <sstream>
#include "vio_camera_utils.hpp"

namespace gpus
{

namespace gpuc
{

VIOCAM4VSrc::VIOCAM4VSrc(int32_t max_fps)
	: m_max_fps_(max_fps)
	, m_inited_(false)
	, m_vio_thread_should_stop_(false)
	, m_vio_data_ready_(false)
{
	m_vpm_config_file_ = "/app/sample/S83_Sample/S83E04_Module/vio_scenario_sample/cfg/Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_sample/vpm_config.json";
	m_cam_config_file_ = "/app/sample/S83_Sample/S83E04_Module/vio_scenario_sample/cfg/case_matrix/4V_4xOVX3C_SYNC_RX1/hb_j6dev.json";

	for (auto &status : m_pipelines_inited_) {
		status = false;
	}

	m_pipeline_mask_ = 0xF;
	for (uint32_t pipeline_index = 0; pipeline_index < HB_VIO_PIPELINE_MAX; ++pipeline_index) {
		if ((m_pipeline_mask_ >> pipeline_index & 0x01u) == 0)
			continue;
		memset(&m_pipelinebuf_map_[pipeline_index], 0, sizeof(pym_buffer_v3_t));
	}
}

VIOCAM4VSrc::Status VIOCAM4VSrc::init()
{
	int32_t ret;

	ret = hb_vio_init(m_vpm_config_file_.c_str());
	if (ret < 0) {
		SAMPLE_LOG_ERROR("hb_vio_init failed, ret: %d", ret);
		return VIOCAM4VSrc::Status::INIT_FAILED;
	}

	ret = hb_cam_init(0, m_cam_config_file_.c_str());
	if (ret < 0) {
		SAMPLE_LOG_ERROR("hb_cam_init failed, ret: %d", ret);
		return VIOCAM4VSrc::Status::INIT_FAILED;
	}

	for (uint32_t pipeline_index = 0; pipeline_index < HB_VIO_PIPELINE_MAX; ++pipeline_index) {
		if ((m_pipeline_mask_ >> pipeline_index & 0x01u) == 0)
			continue;
		ret = hb_vio_start_pipeline(pipeline_index);
		if (ret < 0) {
			SAMPLE_LOG_ERROR("hb_vio_start_pipeline failed, ret: %d", ret);
			return VIOCAM4VSrc::Status::INIT_FAILED;
		}
		m_pipelines_inited_[pipeline_index] = true;
	}

	m_vio_thread_ = std::thread(&VIOCAM4VSrc::VIOthreadFunc, this);

	m_inited_ = true;

	return VIOCAM4VSrc::Status::SUCCESS;
}

VIOCAM4VSrc::~VIOCAM4VSrc()
{
	if (m_inited_) {
		deInit();
	}
}

VIOCAM4VSrc::Status VIOCAM4VSrc::deInit()
{
	int32_t ret = 0;

	if (!m_inited_) {
		return VIOCAM4VSrc::Status::SUCCESS;
	}

	if (m_vio_thread_.joinable()) {
		m_vio_thread_should_stop_ = true;
		m_vio_thread_.join();
	}

	for (uint32_t pipeline_index = 0; pipeline_index < HB_VIO_PIPELINE_MAX; ++pipeline_index) {
		if ((m_pipeline_mask_ >> pipeline_index & 0x01u) == 0 ||
		     m_pipelines_inited_[pipeline_index] == false)
			continue;

		ret = hb_vio_stop_pipeline(pipeline_index);
		if (ret < 0) {
			SAMPLE_LOG_ERROR("hb_vio_stop_pipeline failed, ret: %d", ret);
		}

	}

	ret = hb_cam_deinit(0);
	if (ret < 0) {
		SAMPLE_LOG_ERROR("hb_cam_deinit failed, ret: %d", ret);
	}
	ret = hb_vio_deinit();
	if (ret < 0) {
		SAMPLE_LOG_ERROR("hb_vio_deinit failed, ret: %d", ret);
	}

	m_inited_ = false;

	return VIOCAM4VSrc::Status::SUCCESS;
}

pym_buffer_v3_t *VIOCAM4VSrc::getVIOV3Buffer(uint32_t pipe_id, bool debug)
{
	while (!m_vio_data_ready_);

	if ((m_pipeline_mask_ >> pipe_id & 0x01u) == 0) {
		SAMPLE_LOG_ERROR("Got an invalid pipe_id: %d, current pipeline_mask: %d", pipe_id, m_pipeline_mask_);
		return nullptr;
	}

	if (debug) {
		static uint32_t camera_out_frame_index[HB_VIO_PIPELINE_MAX] = {};
		std::stringstream ss;
		int32_t num_str_length = 5;

		if (std::to_string(camera_out_frame_index[pipe_id]).length() > num_str_length) {
			num_str_length = std::to_string(camera_out_frame_index[pipe_id]).length();
		}

		ss << std::setw(num_str_length) << std::setfill('0') << camera_out_frame_index[pipe_id];

		std::filesystem::path dump_out_image("camera_" +
						     std::to_string(pipe_id) +
						     "_out_frame_" +
						     ss.str() +
						     ".yuv");

		FileSystem::get()->saveFile(dump_out_image,
					    m_pipelinebuf_map_[pipe_id].ds_out[0].width * m_pipelinebuf_map_[pipe_id].ds_out[0].height * 3 / 2,
					    reinterpret_cast<uint8_t *>(m_pipelinebuf_map_[pipe_id].ds_out[0].addr[0]));
		++camera_out_frame_index[pipe_id];
	}

	return &m_pipelinebuf_map_[pipe_id];
}

void VIOCAM4VSrc::VIOthreadFunc()
{
	int32_t ret = 0;

	while (!m_vio_thread_should_stop_) {
		for (uint32_t pipeline_index = 0; pipeline_index < HB_VIO_PIPELINE_MAX; ++pipeline_index) {
			if ((m_pipeline_mask_ >> pipeline_index & 0x01u) == 0 ||
			     m_pipelines_inited_[pipeline_index] == false)
				continue;

			ret = hb_vio_get_data(pipeline_index, HB_VIO_PYM_DATA_V3, &m_pipelinebuf_map_[pipeline_index]);
			if (ret < 0) {
				SAMPLE_LOG_ERROR("hb_vio_get_data failed, ret: %d, pipeline_index: %d", ret, pipeline_index);
			}

			ret = hb_vio_free_pymbuf(pipeline_index, HB_VIO_PYM_DATA_V3, &m_pipelinebuf_map_[pipeline_index]);
			if (ret < 0) {
				SAMPLE_LOG_ERROR("hb_vio_free_pymbuf failed, ret: %d, pipeline_index: %d", ret, pipeline_index);
			}
		}

		m_vio_data_ready_ = true;

		if (m_max_fps_ > 0)
			std::this_thread::sleep_for(std::chrono::nanoseconds(static_cast<uint64_t>(second_to_nonasecond_ / m_max_fps_)));
	}
}
}
}