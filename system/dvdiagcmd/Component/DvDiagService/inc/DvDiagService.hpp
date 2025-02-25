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
#ifndef ComDvDiagService_H_INCLUDED
#define ComDvDiagService_H_INCLUDED

/* Include std libraries */
#include <thread>
#include <future>

/* Include generated proxy-skeletons and impl_types*/
#include "com/bosch/wave3/dvdiag/dvdiagcmd_skeleton.h"

/* Include ara-libs */
#include <ara/log/logger.h>
//#include <ara/per/key_value_storage.h>
#include <ara/core/string_view.h>
//#include <sys/dispatch.h>
/* Include the common Interface IComponentSwc */
#include "IComponentSwc.hpp"
//#include "CameraClient.hpp"
#include "GnssClient.hpp"
#include "DisplayClient.hpp"
#include "HsmClient.hpp"
#include "EthernetUtils.hpp"
#include "LoadUtils.h"

namespace rb
{
namespace vrte
{


#define ATTACH_POINT "camera_service"
using namespace com::bosch::wave3::dvdiag;
//using namespace ara::per;
static const bool SERVICE_OKAY{true};
class ComDvDiagService : public rb::pt::interfaces::IComponentSwc,
    public skeleton::DvDiagCmdSkeleton

{
private:
    /* Fields */
    ara::log::Logger &m_logger;

public:
    ComDvDiagService(const ara::com::InstanceIdentifier &f_instance);

    /* rule of big five */
    /// @brief Destructor
    ~ComDvDiagService() override = default;

    /// @brief Copy constructor
    ComDvDiagService(ComDvDiagService const &) = delete;

    /// @brief Copy Assignment operator
    ComDvDiagService &operator=(ComDvDiagService const &) & = delete;

    /// @brief  Move Constructor
    ComDvDiagService(ComDvDiagService &&) = delete;

    /// @brief Move Assignment Operator
    ComDvDiagService &operator=(ComDvDiagService &&) & = delete;

    // these three functions are required by inheritance of the virtual class IComponentSwc
    int32_t Init() override;
    int32_t Run() override;
    int32_t Shutdown() override;
#ifdef CAMERA_ENABLE
    CameraClient mCameraClient;
    GnssClient mGnssClient;
    DisplayClient mDisplayClient;
    HsmClient mHsmClient;
#endif
#ifdef ETH_ENABLE
    EthernetUtils mEthernetUtils;
#endif

    LoadUtils mLoadUtils;

public:
    /*methods*/
    ara::core::Future<OutputSetLedState> SetLedState(const LED_ID led_id, const STATE_OF_LED state);
    ara::core::Future<OutputGetLedState> GetLedState(const LED_ID led_id);
    ara::core::Future<OutputSlayCamera> SlayCamera(void);
    ara::core::Future<OutputSetCameraTestPattern> SetCameraTestPattern(const CAMERA_ID camera_id, const TP_STATE state);
    ara::core::Future<OutputShowCameraOnDisplay> ShowCameraOnDisplay(const CAMERA_ID camera_id, const DISPLAY_ID display_id);
    ara::core::Future<OutputDumpCameraYuv> DumpCameraYuv(const CAMERA_ID camera_id);
    ara::core::Future<OutputPullCameraYuv> PullCameraYuv(const string path, const string user_name, const string pass_word, const string sftp_ip, const uint32_t sftp_port);
    ara::core::Future<OutputDeleteCameraYuv> DeleteCameraYuv(void);
    ara::core::Future<OutputCombineAllCamerasToDisplay> CombineAllCamerasToDisplay(const DISPLAY_ID display_id);
    ara::core::Future<OutputCombineCameraGroupToDisplay> CombineCameraGroupToDisplay(const CAMERA_GROUP_ID camera_group_id, const DISPLAY_ID display_id);
    ara::core::Future<OutputStopCameraPreview> StopCameraPreview(void);
    ara::core::Future<OutputSetDisplayTestPattern> SetDisplayTestPattern(const DISPLAY_ID display_id, const COLOR color, const TP_STATE state);
    ara::core::Future<OutputGnssPpsinStatus> GnssPpsinStatus(void);
    ara::core::Future<OutputGnssAvailableSatellites> GnssAvailableSatellites(void);
    ara::core::Future<OutputGnssBand> GnssBand(void);
    ara::core::Future<OutputGnssPositionInfo> GnssPositionInfo(void);
    ara::core::Future<OutputGnssGyro> GnssGyro(void);
    ara::core::Future<OutputGnssAccele> GnssAccele(void);
    ara::core::Future<OutputHsmStatus> HsmStatus(void);
    ara::core::Future<OutputRequestDumpResult> RequestDumpResult(const CAMERA_ID camera_id);
    ara::core::Future<OutputSetVlan69Ip> SetVlan69Ip(const string ip);
    ara::core::Future<OutputGetPocStatus> GetPocStatus();
    ara::core::Future<OutputSetCpuLoad> SetCpuLoad(const LoadVector load);
    ara::core::Future<OutputStopCpuLoad> StopCpuLoad(void);
    ara::core::Future<OutputSetGpuLoad> SetGpuLoad(const LOAD_LEVEL level);
    ara::core::Future<OutputStopGpuLoad> StopGpuLoad(void);
    ara::core::Future<OutputSetBpuLoad> SetBpuLoad(const uint8_t input0);
    ara::core::Future<OutputStopBpuLoad> StopBpuLoad(void);
};

} /* namespace vrte */
} /* namespace rb */

#endif
