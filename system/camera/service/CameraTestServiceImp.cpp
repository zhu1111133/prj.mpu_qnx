
#include "CameraTestServiceImp.hpp"
#include <stdint.h>
#include <vector>

namespace rb
{
namespace vrte
{

CameraTestServiceImp::CameraTestServiceImp(option_parser& options) /*PRQA S 4054 # RB_DEVIATION_PJ-W3_qac_4054*/
    : m_logger(ara::log::CreateLogger("PDCM", "ComCameraTestService SoftwareComponent", ara::log::LogLevel::kVerbose))
    , mvcOption(options)
{
}

int32_t CameraTestServiceImp::DumpCameraYuv(const uint32_t& camera_id, std::string& file_path)
{
    return mvcManager->DumpCameraYuv(camera_id, file_path);
}

std::vector<uint8_t> CameraTestServiceImp::GetSerDesPinstatus()
{
    return mvcManager->GetSerDesPinstatus();
}

std::vector<bool> CameraTestServiceImp::GetFrameLostInfo()
{
    return mvcManager->GetFrameLostInfo();
}

std::vector<bool> CameraTestServiceImp::GetFrameRateInfo()
{
    return mvcManager->GetFrameRateInfo();
}

} /* namespace vrte */
} /* namespace rb */
