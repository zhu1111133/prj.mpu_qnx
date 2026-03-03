

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/com/errorcode.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef ERRORCODE_HPP
#define ERRORCODE_HPP

#include "typesdefine.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 3143 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:3143 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace com
{
enum class ErrorCode : std::uint16_t
{
    // UCMErrorDomainErrc, keep these error code match with ucm-aap-vpkgmanager ucmerrordomain_error_domain.h
    Ok = 0x0000,
    InsufficientMemory = 1,
    IncorrectBlock = 2,
    IncorrectSize = 3,
    InvalidTransferId = 4,
    OperationNotPermitted = 5,
    InsufficientData = 6,
    PackageInconsistent = 7,
    AuthenticationFailed = 8,
    OldVersion = 9,
    GeneralReject = 10,
    GeneralMemoryError = 11,
    ServiceBusy = 12,
    InvalidPackageManifest = 13,
    NothingToRevert = 14,
    NotAbleToRevertPackages = 15,
    CancelFailed = 16,
    NothingToRollback = 17,
    NotAbleToRollback = 18,
    PreActivationFailed = 19,
    ErrorNoValidProcessing = 20,
    MissingDependencies = 21,
    ProcessSwPackageCancelled = 22,
    ProcessedSoftwarePackageInconsistent = 23,
    IncompatiblePackageVersion = 24,
    BlockInconsistent = 25,
    TransferInterrupted = 26,
    VerificationFailed = 27,
    IncompatibleDelta = 29,
    IncorrectBlockSize = 30,
    NewCampaignDisabled = 31,
    UnexpectedPackage = 32,
    UpdateSessionRejected = 33,
    BusyWithCampaign = 34,
    InvalidChecksumDescription = 35,
    SoftwareClusterMissing = 37,
    TransferFailed = 38,

    // Wave3 Error, defined by otaclient
    NotImplement = 1000,
    RequestToVariantFailed = 1001,
    RequestToStmEnterFailed = 1002,
    RequestToParamMFailed = 1003,

    WrongMessageType = 1003,
    PkgInfoNull = 1004,
    ProxyNotReady = 1005,
    UpgradeTimeout = 1006,
    SecuritySignatureValueError = 1007,

    PackageNotExist = 1008,
    VehiclePackageManifestMissing = 1009,
    InsufficientSpace = 1010,
    RequestToStmRebootFailed = 1011,
    RequestToStmExitFailed = 1012,
    FileNotOpen = 1013,
    FilePathInvalid = 1014,
    VehicleConditionNotMatch = 1015,
    CreateFolderFailed = 1016,
    ExtractPackageFailed = 1017,
    VehiclePackageMissing = 1018,
    VersionCheckFailed = 1019,

    // Wave3 Error, defined by ucm
    ActivationFailed = 2000,
    DeployFailed = 2001,
    CloneFailed = 2002,
    RevertFailed = 2003,
    RevertSucceed = 2004,
    RollbackFailed = 2005,
    SetNextBootChainFailed = 2006,
    SetDefaultBootChainFailed = 2007,
    ExchangeBootChainFailed = 2008,
    HashVerifyFailed = 2009,
    ParameterBackupFailed = 2010,

    // common for Wave3 Error
    ProxyCallTimeout = 3000,
    ServiceNotReady = 3001,
    ConnectionRefused = 3002,

    // defined by lite app library
    InitFailed = 4000,
    UpgradeFailed = 4001,
    GetUpgradeProgressFailed = 4002,
    GetUpgradeResultFailed = 4003,
    DidReadFailed = 4004,
    InvalidParameter = 4005,

};

inline std::ostringstream& operator<<(std::ostringstream& out, const ErrorCode& errorCode)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static std::map<ErrorCode, std::string> errorCodeStr =
        {
            {ErrorCode::Ok, "Ok"},
            {ErrorCode::InsufficientMemory, "InsufficientMemory"},
            {ErrorCode::IncorrectBlock, "IncorrectBlock"},
            {ErrorCode::IncorrectSize, "IncorrectSize"},
            {ErrorCode::InvalidTransferId, "InvalidTransferId"},
            {ErrorCode::OperationNotPermitted, "OperationNotPermitted"},
            {ErrorCode::InsufficientData, "InsufficientData"},
            {ErrorCode::PackageInconsistent, "PackageInconsistent"},
            {ErrorCode::AuthenticationFailed, "AuthenticationFailed"},
            {ErrorCode::OldVersion, "OldVersion"},
            {ErrorCode::ServiceBusy, "ServiceBusy"},
            {ErrorCode::InvalidPackageManifest, "InvalidPackageManifest"},
            {ErrorCode::NotAbleToRevertPackages, "NotAbleToRevertPackages"},
            {ErrorCode::CancelFailed, "CancelFailed"},
            {ErrorCode::NotAbleToRollback, "NotAbleToRollback"},
            {ErrorCode::PreActivationFailed, "PreActivationFailed"},
            {ErrorCode::MissingDependencies, "MissingDependencies"},
            {ErrorCode::ProcessSwPackageCancelled, "ProcessSwPackageCancelled"},
            {ErrorCode::ProcessedSoftwarePackageInconsistent, "ProcessedSoftwarePackageInconsistent"},
            {ErrorCode::IncompatiblePackageVersion, "IncompatiblePackageVersion"},
            {ErrorCode::BlockInconsistent, "BlockInconsistent"},
            {ErrorCode::IncompatibleDelta, "IncompatibleDelta"},
            {ErrorCode::IncorrectBlockSize, "IncorrectBlockSize"},
            {ErrorCode::NewCampaignDisabled, "NewCampaignDisabled"},
            {ErrorCode::UnexpectedPackage, "UnexpectedPackage"},
            {ErrorCode::UpdateSessionRejected, "UpdateSessionRejected"},
            {ErrorCode::BusyWithCampaign, "BusyWithCampaign"},
            {ErrorCode::InvalidChecksumDescription, "InvalidChecksumDescription"},
            {ErrorCode::VerificationFailed, "VerificationFailed"},
            {ErrorCode::SoftwareClusterMissing, "SoftwareClusterMissing"},
            {ErrorCode::TransferFailed, "TransferFailed"},
            {ErrorCode::NotImplement, "NotImplement"},
            {ErrorCode::RequestToVariantFailed, "RequestToVariantFailed"},
            {ErrorCode::RequestToStmEnterFailed, "RequestToStmEnterFailed"},
            {ErrorCode::WrongMessageType, "WrongMessageType"},
            {ErrorCode::PkgInfoNull, "PkgInfoNull"},
            {ErrorCode::ProxyNotReady, "ProxyNotReady"},
            {ErrorCode::UpgradeTimeout, "UpgradeTimeout"},
            {ErrorCode::SecuritySignatureValueError, "SecuritySignatureValueError"},
            {ErrorCode::PackageNotExist, "PackageNotExist"},
            {ErrorCode::VehiclePackageManifestMissing, "VehiclePackageManifestMissing"},
            {ErrorCode::InsufficientSpace, "InsufficientSpace"},
            {ErrorCode::RequestToStmRebootFailed, "RequestToStmRebootFailed"},
            {ErrorCode::RequestToStmExitFailed, "RequestToStmExitFailed"},
            {ErrorCode::FileNotOpen, "FileNotOpen"},
            {ErrorCode::FilePathInvalid, "FilePathInvalid"},
            {ErrorCode::VehicleConditionNotMatch, "VehicleConditionNotMatch"},
            {ErrorCode::CreateFolderFailed, "CreateFolderFailed"},
            {ErrorCode::ExtractPackageFailed, "ExtractPackageFailed"},
            {ErrorCode::VehiclePackageMissing, "VehiclePackageMissing"},
            {ErrorCode::VersionCheckFailed, "VersionCheckFailed"},
            {ErrorCode::ActivationFailed, "ActivationFailed"},
            {ErrorCode::DeployFailed, "DeployFailed"},
            {ErrorCode::CloneFailed, "CloneFailed"},
            {ErrorCode::RevertFailed, "RevertFailed"},
            {ErrorCode::RevertSucceed, "RevertSucceed"},
            {ErrorCode::RollbackFailed, "RollbackFailed"},
            {ErrorCode::SetNextBootChainFailed, "SetNextBootChainFailed"},
            {ErrorCode::SetDefaultBootChainFailed, "SetDefaultBootChainFailed"},
            {ErrorCode::ExchangeBootChainFailed, "ExchangeBootChainFailed"},
            {ErrorCode::HashVerifyFailed, "HashVerifyFailed"},
            {ErrorCode::ParameterBackupFailed, "ParameterBackupFailed"},
            {ErrorCode::ProxyCallTimeout, "ProxyCallTimeout"},
            {ErrorCode::ServiceNotReady, "ServiceNotReady"},
            {ErrorCode::ConnectionRefused, "ConnectionRefused"},
            {ErrorCode::InitFailed, "InitFailed"},
            {ErrorCode::UpgradeFailed, "UpgradeFailed"},
            {ErrorCode::GetUpgradeProgressFailed, "GetUpgradeProgressFailed"},
            {ErrorCode::GetUpgradeResultFailed, "GetUpgradeResultFailed"},
            {ErrorCode::DidReadFailed, "DidReadFailed"},
            {ErrorCode::InvalidParameter, "InvalidParameter"},
        };

    if (errorCodeStr.count(errorCode) != 0) {
        out << errorCodeStr[errorCode];
    }
    else {
        out << "need defined in " << __builtin_FILE();
    }

    return out;
}

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //ERRORCODE_HPP
