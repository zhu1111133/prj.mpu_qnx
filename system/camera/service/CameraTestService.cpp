/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */

#include "CameraTestService.hpp"
#include <stdint.h>
#include "logger.hpp"

namespace rb
{
namespace vrte
{

/**
 * constructor
 *
 * @param f_instance - Service Instance ID
 */
ComCameraTestService::ComCameraTestService(const ara::com::InstanceIdentifier &f_instance, option_parser& options)
    : com::bosch::wave3::cameratest::skeleton::CameraTestItfSkeleton(f_instance)
    , m_logger(ara::log::CreateLogger("CameraTest", "ComCameraTestService SoftwareComponent", ara::log::LogLevel::kVerbose))
{
    mCameraTestServiceImplPtr = std::make_shared<CameraTestServiceImp>(options);

    #ifndef UNIT_TEST
    if(mCameraTestServiceImplPtr != nullptr)
    #endif
    {
        LogW << "CameraTestService implementation service created";
    }
}


int32_t ComCameraTestService::Init()
{
    LogW << "ComCameraTestService::Init()";
    #ifndef UNIT_TEST
    std::ignore = this->OfferService();
    #endif
    mCameraTestServiceImplPtr->Init();
    return 0;
}

// overrides the function of IComponentSwc-Interface
int32_t ComCameraTestService::Run()
{
    LogW << "[ComCameraTestService] Run(): Method called";
    mCameraTestServiceImplPtr->Run();
    return 0;
}

// overrides the function of IComponentSwc-Interface
int32_t ComCameraTestService::Shutdown()
{
    LogW << "[ComCameraTestService] Shutdown(): Method called";
    this->StopOfferService();
    mCameraTestServiceImplPtr->Shutdown();
    return 0;
}

ara::core::Future<com::bosch::wave3::cameratest::OutputDumpCameraYuv> ComCameraTestService::DumpCameraYuv(const CAMERA_TEST_ID camera_id)
{
    std::string file_path;
    LogW << "DumpCameraYuv: Method begin";
    ara::core::Promise<com::bosch::wave3::cameratest::OutputDumpCameraYuv> promise;
    com::bosch::wave3::cameratest::OutputDumpCameraYuv res{};
    #ifndef UNIT_TEST
    if(mCameraTestServiceImplPtr != nullptr)
    #endif
    {
        int32_t ret = mCameraTestServiceImplPtr->DumpCameraYuv(static_cast<uint32_t>(camera_id), file_path);
        if (ret) {
            res.result = CAMERA_TEST_RESULT::FAIL;
        } else {
            res.result = CAMERA_TEST_RESULT::SUCCESS;
        }
        res.path = file_path;
    }
    promise.set_value(res);
    return promise.get_future();
}

} /* namespace vrte */
} /* namespace rb */
