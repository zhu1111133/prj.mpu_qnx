/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#pragma once

#include <string>
#include <string.h>
#include <cstdint>
#include <thread>
#include <unordered_map>

#include "hb_mem_mgr.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"

#include "gpu_sample_log.hpp"
#include "file_system.hpp"

namespace gpus
{

namespace gpuc
{
class VIOCAM4VSrc
{
public:
	enum class Status {
		SUCCESS,
		INIT_FAILED,
		RUN_FAILED,
	};

	VIOCAM4VSrc(int32_t max_fps);
	~VIOCAM4VSrc();

	Status init(void);
	Status deInit(void);

	pym_buffer_v3_t *getVIOV3Buffer(uint32_t pipe_id, bool debug = false);

private:
	const uint64_t second_to_nonasecond_ = 1000 * 1000 * 1000;

	void VIOthreadFunc(void);

	std::string m_vpm_config_file_;
	std::string m_cam_config_file_;
	uint32_t m_pipeline_mask_;

	int32_t m_max_fps_;
	bool m_inited_;
	bool m_pipelines_inited_[HB_VIO_PIPELINE_MAX];
	std::thread m_vio_thread_;
	bool m_vio_thread_should_stop_;
	std::unordered_map<uint32_t, pym_buffer_v3_t> m_pipelinebuf_map_;
	bool m_vio_data_ready_;
};

}
}