#ifndef DIAGCAMERAHANDLERS_H_
#define DIAGCAMERAHANDLERS_H_

#include "Dispatcher.h"

namespace Diag{
namespace MDiag{
namespace Camera{

/**
* @brief The WriteCameraRegisterValue class is used for Write Camera Register Value
* DID: FD45
*/
DEF_DISPACTHER_HANDLER(WriteCameraRegisterValue)

/**
* @brief The ReadCameraRegisterValue class is used for Read Camera Register Value
* RID: FE36
*/
DEF_DISPACTHER_HANDLER(ReadCameraRegisterValue)


/**
* @brief The ReadCameraFirewareVersion class is used for Read Camera Fireware Version
* RID: FE37
*/
DEF_DISPACTHER_HANDLER(ReadCameraFirewareVersion)

} //namespace Camera
} //namespace MDiag
} //namespace Diag
#endif //DIAGCAMERAHANDLERS_H_
