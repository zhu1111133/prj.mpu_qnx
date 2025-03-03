#ifndef DIAGPDCAMERAHANDLERS_H__
#define DIAGPDCAMERAHANDLERS_H__

#include "Dispatcher.h"

namespace Diag {
namespace MDiag {
namespace PDCamera {


/**
* @brief The StartRouteAllCameraToDisplay class is used for Start Route Camera Group To Display
* RID: FE05
*/
DEF_DISPACTHER_HANDLER(StartRouteAllCameraToDisplay)

/**
* @brief The StopRouteAllCameraToDisplay class is used for Stop Route Camera Group To Display
* RID: FE05
*/
DEF_DISPACTHER_HANDLER(StopRouteAllCameraToDisplay)

/**
* @brief The StartDumpCamera class is used for start dump camera data to soc
* DID: 0xFE16
*/
DEF_DISPACTHER_HANDLER(StartDumpCamera)

/**
* @brief The RequestDumpCameraResult class is used for request dump camera data to soc status
* DID: 0xFE16
*/
DEF_DISPACTHER_HANDLER(RequestDumpCameraResult)

/**
* @brief The ReadCameraGPIOStatus class is used for read camera GPIO status
* DID: 0xFE01
*/
DEF_DISPACTHER_HANDLER(ReadCameraGPIOStatus)

/**
* @brief The ReadCameraPowerStatus class is used for read camera power status
* DID: 0xFDE5
*/
DEF_DISPACTHER_HANDLER(ReadCameraPowerStatus)

} // namespace PDCamera
} // namespace MDiag
} // namespace Diag

#endif // DIAGPDCAMERAHANDLERS_H__
