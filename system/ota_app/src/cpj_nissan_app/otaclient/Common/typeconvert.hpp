/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Common/typeconvert.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef TYPECONVERT_HPP
#define TYPECONVERT_HPP

#include "upgradehistory.hpp"
#include "message_da.hpp"
#include "message_diag.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
inline DaGetResultInd::DaGetResultDef upgradeResultType2DaResult(swupdate::com::UpgradeResultType upgradeResult, bool enableRollback)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static const Map<swupdate::com::UpgradeResultType, DaGetResultInd::DaGetResultDef> daResultMap{
        {swupdate::com::UpgradeResultType::kTransferring, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kTransferSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kTransferFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kPreInstalling, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kPreInstallSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kPreInstallFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kInstalling, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kInstallSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kInstallFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kVerifying, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kVerifySucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kVerifyFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kActivating, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kActivateSucceed, DaGetResultInd::DaGetResultDef::kWriteDone},  // for OTAClient, kActivateSucceed is the last state, and wait for Lion to trigger reboot
        {swupdate::com::UpgradeResultType::kActivateFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kCloning, DaGetResultInd::DaGetResultDef::kWriteDone},
        {swupdate::com::UpgradeResultType::kCloneSucceed, DaGetResultInd::DaGetResultDef::kWriteDone},
        {swupdate::com::UpgradeResultType::kCloneFailed, DaGetResultInd::DaGetResultDef::kWriteDone},
        {swupdate::com::UpgradeResultType::kReverting, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRevertSucceed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kRevertFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kRollbacking, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRollbackSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRollbackFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kOtherFailures, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kInvalid, DaGetResultInd::DaGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kIdle, DaGetResultInd::DaGetResultDef::kInit},
        {swupdate::com::UpgradeResultType::kFinalSucceed, DaGetResultInd::DaGetResultDef::kSucceed},
    };

    static const Map<swupdate::com::UpgradeResultType, DaGetResultInd::DaGetResultDef> rollbackDaResultMap{
        {swupdate::com::UpgradeResultType::kTransferring, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kTransferSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kTransferFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kPreInstalling, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kPreInstallSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kPreInstallFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kInstalling, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kInstallSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kInstallFailed, DaGetResultInd::DaGetResultDef::kUpgrading},  // going to revert

        // following states are under system restarts
        {swupdate::com::UpgradeResultType::kVerifying, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kVerifySucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kVerifyFailed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kActivating, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kActivateSucceed, DaGetResultInd::DaGetResultDef::kWriteDone},  // for OTAClient, kActivateSucceed is the last state, and wait for Lion to trigger reboot
        {swupdate::com::UpgradeResultType::kActivateFailed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kCloning, DaGetResultInd::DaGetResultDef::kWriteDone},
        {swupdate::com::UpgradeResultType::kCloneSucceed, DaGetResultInd::DaGetResultDef::kWriteDone},
        {swupdate::com::UpgradeResultType::kCloneFailed, DaGetResultInd::DaGetResultDef::kWriteDone},
        {swupdate::com::UpgradeResultType::kReverting, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRevertSucceed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kRevertFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kRollbacking, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRollbackSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRollbackFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kOtherFailures, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kInvalid, DaGetResultInd::DaGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kIdle, DaGetResultInd::DaGetResultDef::kInit},
        {swupdate::com::UpgradeResultType::kFinalSucceed, DaGetResultInd::DaGetResultDef::kSucceed},
    };

    auto& resultMap = (enableRollback ? rollbackDaResultMap : daResultMap);
    const auto& it = resultMap.find(upgradeResult);
    if (it != daResultMap.end()) {
        return it->second;
    }
    return DaGetResultInd::DaGetResultDef::kInvalid;
}

inline DiagGetResultInd::DiagGetResultDef upgradeResultType2DiagResult(swupdate::com::UpgradeResultType upgradeResult, bool enableRollback, bool startedActivate)
{
    // diag upgrade result values:
    // 00 - upgrade success
    // 01 - other failures
    // 02 - installing
    // 03 - verifying(activating)
    // 04 - install failed
    // 05 - verify failed(activate failed)
    static Map<swupdate::com::UpgradeResultType, DiagGetResultInd::DiagGetResultDef> diagResultMap{
        {swupdate::com::UpgradeResultType::kTransferring, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kTransferSucceed, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kTransferFailed, DiagGetResultInd::DiagGetResultDef::kInstallFailed},
        {swupdate::com::UpgradeResultType::kPreInstalling, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kPreInstallSucceed, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kPreInstallFailed, DiagGetResultInd::DiagGetResultDef::kInstallFailed},
        {swupdate::com::UpgradeResultType::kInstalling, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kInstallSucceed, DiagGetResultInd::DiagGetResultDef::kInstallSucceed},
        {swupdate::com::UpgradeResultType::kInstallFailed, DiagGetResultInd::DiagGetResultDef::kInstallFailed},
        // following states are under system restarts
        {swupdate::com::UpgradeResultType::kVerifying, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kVerifySucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kVerifyFailed, DiagGetResultInd::DiagGetResultDef::kVerifyFailed},
        {swupdate::com::UpgradeResultType::kActivating, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kActivateSucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},  // return kVerifying for DoIp
        {swupdate::com::UpgradeResultType::kActivateFailed, DiagGetResultInd::DiagGetResultDef::kVerifyFailed},
        {swupdate::com::UpgradeResultType::kCloning, DiagGetResultInd::DiagGetResultDef::kVerifying},            // not use for otaclient now
        {swupdate::com::UpgradeResultType::kCloneSucceed, DiagGetResultInd::DiagGetResultDef::kInstallSucceed},  // not use for otaclient now
        {swupdate::com::UpgradeResultType::kCloneFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},    // not use for otaclient now
        {swupdate::com::UpgradeResultType::kReverting, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRevertSucceed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kRevertFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kRollbacking, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRollbackSucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRollbackFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kOtherFailures, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kInvalid, DiagGetResultInd::DiagGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kIdle, DiagGetResultInd::DiagGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kFinalSucceed, DiagGetResultInd::DiagGetResultDef::kInstallSucceed},
    };

    static Map<swupdate::com::UpgradeResultType, DiagGetResultInd::DiagGetResultDef> enableRollbackDiagResultMap{
        {swupdate::com::UpgradeResultType::kTransferring, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kTransferSucceed, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kTransferFailed, DiagGetResultInd::DiagGetResultDef::kInstallFailed},
        {swupdate::com::UpgradeResultType::kPreInstalling, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kPreInstallSucceed, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kPreInstallFailed, DiagGetResultInd::DiagGetResultDef::kInstallFailed},
        {swupdate::com::UpgradeResultType::kInstalling, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kInstallSucceed, DiagGetResultInd::DiagGetResultDef::kInstallSucceed},
        {swupdate::com::UpgradeResultType::kInstallFailed, DiagGetResultInd::DiagGetResultDef::kInstalling},
        // following states are under system restarts
        {swupdate::com::UpgradeResultType::kVerifying, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kVerifySucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kVerifyFailed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kActivating, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kActivateSucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},  // return kVerifying for DoIp
        {swupdate::com::UpgradeResultType::kActivateFailed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kCloning, DiagGetResultInd::DiagGetResultDef::kVerifying},          // not use for otaclient now
        {swupdate::com::UpgradeResultType::kCloneSucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},     // not use for otaclient now
        {swupdate::com::UpgradeResultType::kCloneFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},  // not use for otaclient now
        {swupdate::com::UpgradeResultType::kReverting, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRevertSucceed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},  // for DoIP, return failed to user though revert succeed
        {swupdate::com::UpgradeResultType::kRevertFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kRollbacking, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRollbackSucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRollbackFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kOtherFailures, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kInvalid, DiagGetResultInd::DiagGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kIdle, DiagGetResultInd::DiagGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kFinalSucceed, DiagGetResultInd::DiagGetResultDef::kInstallSucceed},
    };

    // Workaround for reverting convert:
    // return kInstalling if revert happens during installing process
    // return kVerifying if revert happens during activating process
    if (upgradeResult == swupdate::com::UpgradeResultType::kReverting) {
        if (startedActivate) {
            return DiagGetResultInd::DiagGetResultDef::kVerifying;
        }
        else {
            return DiagGetResultInd::DiagGetResultDef::kInstalling;
        }
    }

    auto& resultMap = (enableRollback ? enableRollbackDiagResultMap : diagResultMap);
    const auto& it = resultMap.find(upgradeResult);
    if (it != resultMap.end()) {
        return it->second;
    }
    return DiagGetResultInd::DiagGetResultDef::kInvalid;
}

inline DiagFOTAStatus::DiagFOTAStatusDef upgradeResultType2DiagFOTAStatus(swupdate::com::UpgradeResultType upgradeResult, bool enableRollback, bool startedActivate)
{
    static Map<swupdate::com::UpgradeResultType, DiagFOTAStatus::DiagFOTAStatusDef> diagResultMap{
        {swupdate::com::UpgradeResultType::kTransferring, DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress},
        {swupdate::com::UpgradeResultType::kTransferSucceed, DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress},
        {swupdate::com::UpgradeResultType::kTransferFailed, DiagFOTAStatus::DiagFOTAStatusDef::kErrorDetected},
        {swupdate::com::UpgradeResultType::kPreInstalling, DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress},
        {swupdate::com::UpgradeResultType::kPreInstallSucceed, DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress},
        {swupdate::com::UpgradeResultType::kPreInstallFailed, DiagFOTAStatus::DiagFOTAStatusDef::kErrorDetected},
        {swupdate::com::UpgradeResultType::kInstalling, DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress},
        {swupdate::com::UpgradeResultType::kInstallSucceed, DiagFOTAStatus::DiagFOTAStatusDef::kVehicleConditionCheckInProgress},
        {swupdate::com::UpgradeResultType::kInstallFailed, DiagFOTAStatus::DiagFOTAStatusDef::kErrorDetected},
        // following states are under system restarts
        {swupdate::com::UpgradeResultType::kVerifying, DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress},
        {swupdate::com::UpgradeResultType::kVerifySucceed, DiagFOTAStatus::DiagFOTAStatusDef::kIdle},
        {swupdate::com::UpgradeResultType::kVerifyFailed, DiagFOTAStatus::DiagFOTAStatusDef::kUpdateErrorDetected},
        {swupdate::com::UpgradeResultType::kActivating, DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress},
        {swupdate::com::UpgradeResultType::kActivateSucceed, DiagFOTAStatus::DiagFOTAStatusDef::kIdle},
        {swupdate::com::UpgradeResultType::kActivateFailed, DiagFOTAStatus::DiagFOTAStatusDef::kUpdateErrorDetected},
        {swupdate::com::UpgradeResultType::kCloning, DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress},
        {swupdate::com::UpgradeResultType::kCloneSucceed, DiagFOTAStatus::DiagFOTAStatusDef::kIdle},
        {swupdate::com::UpgradeResultType::kCloneFailed, DiagFOTAStatus::DiagFOTAStatusDef::kUpdateErrorDetected},
        {swupdate::com::UpgradeResultType::kReverting, DiagFOTAStatus::DiagFOTAStatusDef::kCancelInProgress},
        {swupdate::com::UpgradeResultType::kRevertSucceed, DiagFOTAStatus::DiagFOTAStatusDef::kIdle},
        {swupdate::com::UpgradeResultType::kRevertFailed, DiagFOTAStatus::DiagFOTAStatusDef::kUpdateErrorDetected},
        {swupdate::com::UpgradeResultType::kRollbacking, DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress},
        {swupdate::com::UpgradeResultType::kRollbackSucceed, DiagFOTAStatus::DiagFOTAStatusDef::kIdle},
        {swupdate::com::UpgradeResultType::kRollbackFailed, DiagFOTAStatus::DiagFOTAStatusDef::kUpdateErrorDetected},
        {swupdate::com::UpgradeResultType::kOtherFailures, DiagFOTAStatus::DiagFOTAStatusDef::kUpdateErrorDetected},
        {swupdate::com::UpgradeResultType::kInvalid, DiagFOTAStatus::DiagFOTAStatusDef::kUpdateErrorDetected},
        {swupdate::com::UpgradeResultType::kIdle, DiagFOTAStatus::DiagFOTAStatusDef::kIdle},
        {swupdate::com::UpgradeResultType::kFinalSucceed, DiagFOTAStatus::DiagFOTAStatusDef::kIdle},
    };

    const auto& it = diagResultMap.find(upgradeResult);
    if (it != diagResultMap.end()) {
        return it->second;
    }
    return DiagFOTAStatus::DiagFOTAStatusDef::kIdle;
}

inline DaGetResultInd::DaInstallErrorCode errorCode2DaInstallErrorCode(swupdate::com::ErrorCode errorCode)
{
    static Map<swupdate::com::ErrorCode, DaGetResultInd::DaInstallErrorCode> daErrorCodeMap{
        {ErrorCode::Ok, DaGetResultInd::DaInstallErrorCode::kSucceed},
        {ErrorCode::InsufficientMemory, DaGetResultInd::DaInstallErrorCode::kSpaceNotEnough},
        {ErrorCode::IncorrectBlock, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},
        {ErrorCode::IncorrectSize, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},
        {ErrorCode::InvalidTransferId, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},
        {ErrorCode::OperationNotPermitted, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},
        {ErrorCode::InsufficientData, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},  // not used yet
        {ErrorCode::PackageInconsistent, DaGetResultInd::DaInstallErrorCode::kManifestFailed},
        {ErrorCode::AuthenticationFailed, DaGetResultInd::DaInstallErrorCode::kPackageSignFailed},
        {ErrorCode::OldVersion, DaGetResultInd::DaInstallErrorCode::kManifestFailed},      // not used yet
        {ErrorCode::GeneralReject, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},  // not used yet
        {ErrorCode::GeneralMemoryError, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},
        {ErrorCode::ServiceBusy, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},
        {ErrorCode::InvalidPackageManifest, DaGetResultInd::DaInstallErrorCode::kManifestFailed},
        {ErrorCode::NothingToRevert, DaGetResultInd::DaInstallErrorCode::kRollbackFailed},  // not used yet
        {ErrorCode::NotAbleToRevertPackages, DaGetResultInd::DaInstallErrorCode::kRollbackFailed},
        {ErrorCode::CancelFailed, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},      // not used yet
        {ErrorCode::NothingToRollback, DaGetResultInd::DaInstallErrorCode::kRollbackFailed},  // not used yet
        {ErrorCode::NotAbleToRollback, DaGetResultInd::DaInstallErrorCode::kRollbackFailed},  // not used yet
        {ErrorCode::PreActivationFailed, DaGetResultInd::DaInstallErrorCode::kActivateFailed},
        {ErrorCode::ErrorNoValidProcessing, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},     // not used yet
        {ErrorCode::MissingDependencies, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},        // not used yet
        {ErrorCode::ProcessSwPackageCancelled, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},  // not used yet
        {ErrorCode::ProcessedSoftwarePackageInconsistent, DaGetResultInd::DaInstallErrorCode::kManifestFailed},
        {ErrorCode::IncompatiblePackageVersion, DaGetResultInd::DaInstallErrorCode::kManifestFailed},  // not used yet
        {ErrorCode::BlockInconsistent, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},    // not used yet
        {ErrorCode::TransferInterrupted, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},  // not used yet
        {ErrorCode::VerificationFailed, DaGetResultInd::DaInstallErrorCode::kPackageSignFailed},       // not used yet
        {ErrorCode::IncompatibleDelta, DaGetResultInd::DaInstallErrorCode::kFailed},                   // not used yet
        {ErrorCode::IncorrectBlockSize, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},   // not used yet
        {ErrorCode::NewCampaignDisabled, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},        // not used yet
        {ErrorCode::UnexpectedPackage, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},
        {ErrorCode::UpdateSessionRejected, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},         // not used yet
        {ErrorCode::BusyWithCampaign, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},              // not used yet
        {ErrorCode::InvalidChecksumDescription, DaGetResultInd::DaInstallErrorCode::kPackageSignFailed},  // not used yet
        {ErrorCode::SoftwareClusterMissing, DaGetResultInd::DaInstallErrorCode::kFailed},                 // not used yet
        {ErrorCode::TransferFailed, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},
        {ErrorCode::NotImplement, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},  // not used yet
        {ErrorCode::RequestToVariantFailed, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},
        {ErrorCode::RequestToStmEnterFailed, DaGetResultInd::DaInstallErrorCode::kEnterUpdateModeFailed},
        {ErrorCode::RequestToParamMFailed, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},  // not used yet
        {ErrorCode::WrongMessageType, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},
        {ErrorCode::PkgInfoNull, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},
        {ErrorCode::ProxyNotReady, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},
        {ErrorCode::UpgradeTimeout, DaGetResultInd::DaInstallErrorCode::kFailed},
        {ErrorCode::SecuritySignatureValueError, DaGetResultInd::DaInstallErrorCode::kPackageSignFailed},  // not used yet
        {ErrorCode::PackageNotExist, DaGetResultInd::DaInstallErrorCode::kPathNotExist},
        {ErrorCode::VehiclePackageManifestMissing, DaGetResultInd::DaInstallErrorCode::kManifestFailed},
        {ErrorCode::InsufficientSpace, DaGetResultInd::DaInstallErrorCode::kSpaceNotEnough},
        {ErrorCode::RequestToStmRebootFailed, DaGetResultInd::DaInstallErrorCode::kFailed},
        {ErrorCode::RequestToStmExitFailed, DaGetResultInd::DaInstallErrorCode::kExitUpdateModeFailed},
        {ErrorCode::FileNotOpen, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},
        {ErrorCode::FilePathInvalid, DaGetResultInd::DaInstallErrorCode::kPathNotExist},
        {ErrorCode::VehicleConditionNotMatch, DaGetResultInd::DaInstallErrorCode::kPreConditionNotMatch},
        {ErrorCode::CreateFolderFailed, DaGetResultInd::DaInstallErrorCode::kPackageTransferFailed},
        {ErrorCode::ExtractPackageFailed, DaGetResultInd::DaInstallErrorCode::kPackageUnzipFailed},
        {ErrorCode::VehiclePackageMissing, DaGetResultInd::DaInstallErrorCode::kManifestFailed},
        {ErrorCode::VersionCheckFailed, DaGetResultInd::DaInstallErrorCode::kBackToOldVersionFailed},
        {ErrorCode::ActivationFailed, DaGetResultInd::DaInstallErrorCode::kActivateFailed},
        {ErrorCode::DeployFailed, DaGetResultInd::DaInstallErrorCode::kFailed},
        {ErrorCode::CloneFailed, DaGetResultInd::DaInstallErrorCode::kActivateFailed},
        {ErrorCode::RevertFailed, DaGetResultInd::DaInstallErrorCode::kRollbackFailed},
        {ErrorCode::RevertSucceed, DaGetResultInd::DaInstallErrorCode::kRollbackSucceed},
        {ErrorCode::RollbackFailed, DaGetResultInd::DaInstallErrorCode::kRollbackFailed},
        {ErrorCode::SetNextBootChainFailed, DaGetResultInd::DaInstallErrorCode::kSetPartitionFailed},
        {ErrorCode::SetDefaultBootChainFailed, DaGetResultInd::DaInstallErrorCode::kSetPartitionFailed},  // not used yet
        {ErrorCode::ExchangeBootChainFailed, DaGetResultInd::DaInstallErrorCode::kActivateFailed},
        {ErrorCode::HashVerifyFailed, DaGetResultInd::DaInstallErrorCode::kManifestFailed},  // not used yet
        {ErrorCode::ParameterBackupFailed, DaGetResultInd::DaInstallErrorCode::kFailed},     // not used yet
        {ErrorCode::ProxyCallTimeout, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},
        {ErrorCode::ServiceNotReady, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},           // not used by OTAClient yet
        {ErrorCode::ConnectionRefused, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},         // not used by OTAClient yet
        {ErrorCode::InitFailed, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},                // not used by OTAClient yet
        {ErrorCode::UpgradeFailed, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},             // not used by OTAClient yet
        {ErrorCode::GetUpgradeProgressFailed, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},  // not used by OTAClient yet
        {ErrorCode::GetUpgradeResultFailed, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},    // not used by OTAClient yet
        {ErrorCode::DidReadFailed, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},             // not used by OTAClient yet
        {ErrorCode::InvalidParameter, DaGetResultInd::DaInstallErrorCode::kInnerLogicError},          // not used by OTAClient yet
    };
    const auto& it = daErrorCodeMap.find(errorCode);
    if (it != daErrorCodeMap.end()) {
        return it->second;
    }
    return DaGetResultInd::DaInstallErrorCode::kFailed;
}

inline DaGetResultInd::DaInstallErrorCode daResult2InstallErrorCode(DaGetResultInd::DaGetResultDef result, swupdate::com::ErrorCode errorCode)
{
    if (errorCode != ErrorCode::Ok) {
        return errorCode2DaInstallErrorCode(errorCode);
    }
    else {
        switch (result) {
        case DaGetResultInd::DaGetResultDef::kInit: {
            return DaGetResultInd::DaInstallErrorCode::kIdle;
        }
        case DaGetResultInd::DaGetResultDef::kUpgrading: {
            return DaGetResultInd::DaInstallErrorCode::kUpgrading;
        }
        case DaGetResultInd::DaGetResultDef::kSucceed: {
            return DaGetResultInd::DaInstallErrorCode::kSucceed;
        }
        case DaGetResultInd::DaGetResultDef::kBackup: {
            return DaGetResultInd::DaInstallErrorCode::kBackup;
        }
        case DaGetResultInd::DaGetResultDef::kWriteDone: {
            return DaGetResultInd::DaInstallErrorCode::kWriteDone;
        }
        case DaGetResultInd::DaGetResultDef::kFailed:
        case DaGetResultInd::DaGetResultDef::kInvalid:
        default: {
            // if the result is failed/invalid, but the errorCode is not set(default is ErrorCode::Ok), we need to return DaInstallErrorCode::failed instead of DaInstallErrorCode::kSucceed
            DaGetResultInd::DaInstallErrorCode installErrCode = errorCode2DaInstallErrorCode(errorCode);
            if (static_cast<Int8>(installErrCode) >= 0) {
                installErrCode = DaGetResultInd::DaInstallErrorCode::kFailed;
            }
            return installErrCode;
        }
        }
    }
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
