/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include "idu_utils.hpp"

namespace gpus
{

namespace gpuc
{

IDUout::IDUout(IDUIndex idu_index, IDULayerIndex layer_index, std::string cfg_file)
	: m_idu_index_(idu_index)
	, m_layer_index_(layer_index)
	, m_cfg_file_(cfg_file)
{}

IDUout::Status IDUout::init(IDUIndex idu_index, IDULayerIndex layer_index, std::string cfg_file)
{
	int32_t ret = 0;

	if (idu_index != IDUIndex::INVALIDE_INDEX) {
		m_idu_index_ = idu_index;
	}

	if (layer_index != IDULayerIndex::INVALIDE_INDEX) {
		m_layer_index_ = layer_index;
	}

	if (cfg_file.length() > 0) {
		m_cfg_file_ = cfg_file;
	}

	ret = hb_disp_init_dev_cfg(static_cast<uint32_t>(m_idu_index_), m_cfg_file_.c_str());
	if (ret < 0) {
		SAMPLE_LOG_ERROR("hb_disp_init_dev_cfg failed, ret: %d", ret);
		return IDUout::Status::INIT_FAILED;
	}

	ret = hb_disp_start_id(static_cast<uint32_t>(m_idu_index_));
	if (ret < 0) {
		SAMPLE_LOG_ERROR("hb_disp_start_id failed, ret: %d", ret);
		return IDUout::Status::INIT_FAILED;
	}

	return IDUout::Status::SUCCESS;
}

IDUout::Status IDUout::run(uint8_t *virt_addr1)
{
	int32_t ret;

	ret = hb_disp_set_video_bufaddr_id(static_cast<uint32_t>(m_idu_index_), static_cast<uint32_t>(m_layer_index_), virt_addr1, nullptr);
	if (ret < 0) {
		SAMPLE_LOG_ERROR("hb_disp_set_video_bufaddr_id failed, ret: %d", ret);
		return IDUout::Status::RUN_FAILED;
	}

	ret = hb_disp_get_disp_done_sync_id(static_cast<uint32_t>(m_idu_index_), 1);
	if (ret < 0) {
		SAMPLE_LOG_ERROR("hb_disp_get_disp_done_sync_id failed, ret: %d", ret);
		return IDUout::Status::RUN_FAILED;
	}

	return IDUout::Status::SUCCESS;
}

IDUout::Status IDUout::deInit(void)
{
	int32_t ret;

	ret = hb_disp_stop_id(static_cast<uint32_t>(m_idu_index_));
	if (ret < 0) {
		SAMPLE_LOG_ERROR("hb_disp_stop_id failed, ret: %d", ret);
		return IDUout::Status::DEINIT_FAILED;
	}

	ret = hb_disp_close_id(static_cast<uint32_t>(m_idu_index_));
	if (ret < 0) {
		SAMPLE_LOG_ERROR("hb_disp_close_id failed, ret: %d", ret);
		return IDUout::Status::DEINIT_FAILED;
	}

	return IDUout::Status::SUCCESS;
}

IDUout::IDULayerIndex IDUout::hbmemFormat2IDULayer(mem_pixel_format_t hbmem_format)
{
	switch (hbmem_format) {
	case MEM_PIX_FMT_NV12:
		return IDULayerIndex::INDEX0;
	case MEM_PIX_FMT_RGBA:
		return IDULayerIndex::INDEX2;
	default:
		SAMPLE_LOG_ERROR("This sample only considered rgba8888 and nv12 format");
		return IDULayerIndex::INVALIDE_INDEX;
	}

	return IDULayerIndex::INVALIDE_INDEX;
}

}
}