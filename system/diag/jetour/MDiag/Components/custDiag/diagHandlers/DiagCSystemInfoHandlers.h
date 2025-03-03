#ifndef DIAGCSYSTEMINFOHANDLERS_H_
#define DIAGCSYSTEMINFOHANDLERS_H_
#include "Dispatcher.h"

namespace Diag {
namespace MDiag {
namespace CSystemInfo {

/**
* @brief The ReadBootSoftwareVersion class is used for reading Boot Software Version
* DID: f180
*/
DEF_DISPACTHER_HANDLER(ReadBootSoftwareVersion)

/**
* @brief The ReadActiveDiagnosticSession class is used for reading Active Diagnostic Session
* DID: f186
*/
DEF_DISPACTHER_HANDLER(ReadActiveDiagnosticSession)

/**
* @brief The ReadVehicleManuFacturerSn class is used for Read Vehicle Manu Facturer Sn
* DID: f187
*/
DEF_DISPACTHER_HANDLER(ReadVehicleManuFacturerSn)

/**
* @brief The WriteVehicleManuFacturerSn class is used for Write Vehicle Manu Facturer Sn
* DID: f187
*/
DEF_DISPACTHER_HANDLER(WriteVehicleManuFacturerSn)

/**
* @brief The ReadVehicleECUSoftwareVersion class is used for Read Vehicle ECU Software Version
* DID: f189
*/
DEF_DISPACTHER_HANDLER(ReadVehicleECUSoftwareVersion)

/**
* @brief The ReadVehicleECUHardwareVersion class is used for Read Vehicle ECU Hardware Version
* DID: f089
*/
DEF_DISPACTHER_HANDLER(ReadVehicleECUHardwareVersion)

/**
* @brief The WriteVehicleECUHardwareVersion class is used for Write Vehicle ECU Hardware Version
* DID: f089
*/
DEF_DISPACTHER_HANDLER(WriteVehicleECUHardwareVersion)

/**
* @brief The ReadVehicleECUSoftwareVersionPn class is used for Read Vehicle ECU Software Version Pn
* DID: f013
*/
DEF_DISPACTHER_HANDLER(ReadVehicleECUSoftwareVersionPn)

/**
* @brief The WriteVehicleECUSoftwareVersionPn class is used for Write Vehicle ECU Software Version Pn
* DID: f013
*/
DEF_DISPACTHER_HANDLER(WriteVehicleECUSoftwareVersionPn)

/**
* @brief The ReadSystemSupplierId class is used for Read System Supplier Id
* DID: f18a
*/
DEF_DISPACTHER_HANDLER(ReadSystemSupplierId)

/**
* @brief The ReadEcuSerialNumberId class is used for Read Ecu Serial Number Id
* DID: f18c
*/
DEF_DISPACTHER_HANDLER(ReadEcuSerialNumberId)

/**
* @brief The WriteEcuSerialNumberId class is used for Write Ecu Serial Number Id
* DID: f18c
*/
DEF_DISPACTHER_HANDLER(WriteEcuSerialNumberId)

/**
* @brief The ReadVINDataIdentifier class is used for Read VIN Data Identifier
* DID: f190
*/
DEF_DISPACTHER_HANDLER(ReadVINDataIdentifier)

/**
* @brief The WriteVINDataIdentifier class is used for Write VIN DataIdentifier
* DID: f190
*/
DEF_DISPACTHER_HANDLER(WriteVINDataIdentifier)


/**
* @brief The ReadADCCParameterConfigOne class is used for Read ADCC Parameter Config One
* DID: 4000
*/
DEF_DISPACTHER_HANDLER(ReadADCCParameterConfigOne)

/**
* @brief The ReadADCCParameterConfigTwo class is used for Read ADCC Parameter Config Two
* DID: 4080
*/
DEF_DISPACTHER_HANDLER(ReadADCCParameterConfigTwo)

/**
* @brief The ReadProductionMode class is used for Read Production Mode
* DID: 4005
*/
DEF_DISPACTHER_HANDLER(ReadProductionMode)

/**
* @brief The Write Production Mode class is used for Write Production Mode
* DID: 4005
*/
DEF_DISPACTHER_HANDLER(WriteProductionMode)

/**
* @brief get signature public key status
* DID: f160
*/
DEF_DISPACTHER_HANDLER(ReadSignaturePublicKeyStatus)
} // namespace SystemInfo
} // namespace MDiag
} // namespace Diag

#endif //DIAGCSYSTEMINFOHANDLERS_H_
