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

#include "idu_interface.h"
#include "hbn_idu_cfg.h"

#include "gpu_sample_log.hpp"

namespace gpus
{

namespace gpuc
{
class IDUout
{
public:
	enum class Status {
		SUCCESS,
		INIT_FAILED,
		DEINIT_FAILED,
		RUN_FAILED,
	};

	enum class IDUIndex {
		INVALIDE_INDEX = -1,
		INDEX0,
	};

	enum class IDULayerIndex {
		INVALIDE_INDEX = -1,
		INDEX0, // surport nv12
		INDEX1, // surport nv12
		INDEX2, // surport rgba
	};

	IDUout(IDUIndex idu_index, IDULayerIndex layer_index, std::string cfg_file);
	Status init(IDUIndex idu_index = IDUIndex::INVALIDE_INDEX,
		    IDULayerIndex layer_index = IDULayerIndex::INVALIDE_INDEX,
		    std::string cfg_file = "");
	Status run(uint8_t *virt_addr1 = nullptr);
	Status deInit(void);

	IDULayerIndex hbmemFormat2IDULayer(mem_pixel_format_t hbmem_format);

private:
	IDUIndex m_idu_index_;
	IDULayerIndex m_layer_index_;
	std::string m_cfg_file_;
};
}
}