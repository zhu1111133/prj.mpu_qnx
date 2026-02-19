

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
    InsufficientMemory = 0x81,
    IncorrectBlock = 0x82,
    IncorrectSize = 0x83,
    InvalidTransferId = 0x84,
    OperationNotPermitted = 0x85,
    InsufficientData = 0x86,
    PackageInconsistent = 0x87,
    AuthenticationFailed = 0x88,
    OldVersion = 0x89,
    GeneralReject = 0x8a,
    GeneralMemoryError = 0x8b,
    ServiceBusy = 0x8c,
    InvalidPackageManifest = 0x8d,
    NothingToRevert = 0x8e,
    NotAbleToRevertPackages = 0x8f,
    CancelFailed = 0x90,
    NothingToRollback = 0x91,
    NotAbleToRollback = 0x92,
    PreActivationFailed = 0x93,
    ErrorNoValidProcessing = 0x94,
    MissingDependencies = 0x95,
    ProcessSwPackageCancelled = 0x96,
    ProcessedSoftwarePackageInconsistent = 0x97,
    IncompatiblePackageVersion = 0x98,
    BlockInconsistent = 0x99,
    TransferInterrupted = 0x9a,
    VerificationFailed = 0x9b,
    IncompatibleDelta = 0x9c,
    IncorrectBlockSize = 0x9d,
    NewCampaignDisabled = 0x9e,
    UnexpectedPackage = 0x9f,
    UpdateSessionRejected = 0xa0,
    BusyWithCampaign = 0xa1,
    InvalidChecksumDescription = 0xa2,
    SoftwareClusterMissing = 0xa3,
    TransferFailed = 0xa4,
    NotImplement = 0xa5,
    RequestToVariantFailed = 0xa6,
    RequestToStmEnterFailed = 0xa7,
    RequestToParamMFailed = 0xa8,
    WrongMessageType = 0xa9,
    PkgInfoNull = 0xaa,
    ProxyNotReady = 0xab,
    UpgradeTimeout = 0xac,
    SecuritySignatureValueError = 0xad,
    PackageNotExist = 0xae,
    VehiclePackageManifestMissing = 0xaf,
    InsufficientSpace = 0xb0,
    RequestToStmRebootFailed = 0xb1,
    RequestToStmExitFailed = 0xb2,
    FileNotOpen = 0xb3,
    FilePathInvalid = 0xb4,
    VehicleConditionNotMatch = 0xb5,
    CreateFolderFailed = 0xb6,
    ExtractPackageFailed = 0xb7,
    VehiclePackageMissing = 0xb8,
    VersionCheckFailed = 0xb9,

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
