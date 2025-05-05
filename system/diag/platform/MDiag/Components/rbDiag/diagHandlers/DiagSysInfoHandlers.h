#ifndef DIAGSYSINFOHANDLERS_H__
#define DIAGSYSINFOHANDLERS_H__

#include "Dispatcher.h"

namespace Diag {
namespace MDiag {
namespace SysInfo {

/**
* @brief The ReadHwVersion class is used for reading SOC HW version
* DID: F193
*/
DEF_DISPACTHER_HANDLER(ReadHwVersion)

/**
* @brief The ReadSwVersion class is used for reading SOC SW version
* DID: F195
*/
DEF_DISPACTHER_HANDLER(ReadSwVersion)

/**
* @brief The ReadSlaveFBLSwVersion class is used for reading Slave MCU FBL SW version
* DID: FD12
*/
DEF_DISPACTHER_HANDLER(ReadSlaveFBLSwVersion)

/**
* @brief The ReadProductPartNumber class is used for reading productPartNumber
* DID: FDF6
*/
DEF_DISPACTHER_HANDLER(ReadProductPartNumber)

/**
* @brief The ReadProductSerialNumber class is used for reading productSerialNumber
* DID: FDF7
*/
DEF_DISPACTHER_HANDLER(ReadProductSerialNumber)

/**
* @brief The ReadHDMapVersion class is used for reading HDMap version 
* DID: FEA5
*/
DEF_DISPACTHER_HANDLER(ReadHDMapVersion)

/**
* @brief The WriteProductPartNumber class is used for writing ProductPartNumber
* DID: FDF6
*/
DEF_DISPACTHER_HANDLER(WriteProductPartNumber)

/**
* @brief The WriteProductSerialNumber class is used for writing ProductSerialNumber
* DID: FDF7
*/
DEF_DISPACTHER_HANDLER(WriteProductSerialNumber)

/**
* @brief The ReadBSWSwVersion class is used for reading BSW SW version
* DID: FEA6
*/
DEF_DISPACTHER_HANDLER(ReadBSWSwVersion)

/**
* @brief The ReadSOCSwVersion class is used for reading SOC SW version
* DID: FEA3
*/
DEF_DISPACTHER_HANDLER(ReadSOCSwVersion)

/**
* @brief The ReadChipIDAndUID class is used for reading chip ID and UID
* DID: FEA2
*/
DEF_DISPACTHER_HANDLER(ReadChipIDAndUID)

} // namespace SysInfo
} // namespace MDiag
} // namespace Diag
#endif // DIAGSYSINFOHANDLERS_H__
