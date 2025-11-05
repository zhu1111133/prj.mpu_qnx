#ifndef IMPL_TYPE_CM_UPGRADERESULTTYPE_H
#define IMPL_TYPE_CM_UPGRADERESULTTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_cm_upgraderesulttype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using CM_UpgradeResultType = enum class CM_UpgradeResultType:uint8_t {
                                kIdle = 0x00U, 
                                kTransferring = 0x01U, 
                                kTransferSucceed = 0x02U, 
                                kTransferFailed = 0x03U, 
                                kPreInstalling = 0x04U, 
                                kPreInstallSucceed = 0x05U, 
                                kPreInstallFailed = 0x06U, 
                                kInstalling = 0x07U, 
                                kInstallSucceed = 0x08U, 
                                kInstallFailed = 0x09U, 
                                kVerifying = 0x0aU, 
                                kVerifySucceed = 0x0bU, 
                                kVerifyFailed = 0x0cU, 
                                kActivating = 0x0dU, 
                                kActivateSucceed = 0x0eU, 
                                kActivateFailed = 0x0fU, 
                                kCloning = 0x10U, 
                                kCloneSucceed = 0x11U, 
                                kCloneFailed = 0x12U, 
                                kReverting = 0x13U, 
                                kRevertSucceed = 0x14U, 
                                kRevertFailed = 0x15U, 
                                kRollbacking = 0x16U, 
                                kRollbackSucceed = 0x17U, 
                                kRollbackFailed = 0x18U, 
                                kOtherFailures = 0x19U, 
                                kFinalSucceed = 0x1aU, 
                                kInvalid = 0xFFU
                              };

#endif

