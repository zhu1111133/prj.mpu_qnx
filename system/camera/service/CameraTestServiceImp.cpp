
#include "CameraTestServiceImp.hpp"
#include <stdint.h>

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

} /* namespace vrte */
} /* namespace rb */
