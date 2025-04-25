/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */
#ifndef ComCameraTestService_H_INCLUDED
#define ComCameraTestService_H_INCLUDED

/* Include std libraries */
#include <thread>
#include <future>

/* Include generated proxy-skeletons and impl_types*/
#include "com/bosch/wave3/cameratest/cameratestitf_skeleton.h"
// #include "com/bosch/wave3/cameratest/cameratestitf_proxy.h"

/* Include ara-libs */
#include "ara/log/logger.h"
#include "ara/core/string_view.h"

/* Include the common Interface IComponentSwc */
#include "CameraTestServiceImp.hpp"

#define ATTACH_POINT "CameraTest_Service"
namespace rb
{
namespace vrte
{

class ComCameraTestService :
    public com::bosch::wave3::cameratest::skeleton::CameraTestItfSkeleton

{
private:
    /* Fields */
    ara::log::Logger &m_logger;

public:
    explicit ComCameraTestService(const ara::com::InstanceIdentifier &f_instance, option_parser& options);

    /* rule of big five */
    /// @brief Destructor
    ~ComCameraTestService() noexcept override = default;

    /// @brief Copy constructor
    ComCameraTestService(ComCameraTestService const &) = delete;

    /// @brief Copy Assignment operator
    ComCameraTestService &operator=(ComCameraTestService const &) & = delete;

    /// @brief  Move Constructor
    ComCameraTestService(ComCameraTestService &&) = delete;

    /// @brief Move Assignment Operator
    ComCameraTestService &operator=(ComCameraTestService &&) & = delete;

    // these three functions are required by inheritance of the virtual class IComponentSwc
    int32_t Init();
    int32_t Run();
    int32_t Shutdown();
    std::shared_ptr<CameraTestServiceImp> mCameraTestServiceImplPtr{nullptr};

public:
    /*methods*/
    ara::core::Future<com::bosch::wave3::cameratest::OutputDumpCameraYuv> DumpCameraYuv(const CAMERA_TEST_ID camera_id) override;
    ara::core::Future<com::bosch::wave3::cameratest::OutputGetSerDesPinstatus> GetSerDesPinstatus() override;
    ara::core::Future<com::bosch::wave3::cameratest::OutputGetFrameLostInfo> GetFrameLostInfo() override;
    ara::core::Future<com::bosch::wave3::cameratest::OutputGetFrameRateInfo> GetFrameRateInfo() override;
};

} /* namespace vrte */
} /* namespace rb */

#endif //ComCameraTestService_H_INCLUDED
