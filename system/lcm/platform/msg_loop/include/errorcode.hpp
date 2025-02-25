#ifndef ERRORCODE_HPP
#define ERRORCODE_HPP

#include <map>

namespace stm
{
namespace msg_loop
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

    WrongMessageType = 1003,
    PkgInfoNull = 1004,
    ProxyNotReady = 1005,
    UpgradeTimeout = 1006,
    SecuritySignatureValueError = 1007,

    PackageNotExist = 1008,
    VehiclePackageManifestMissing = 1009,
    InsufficientSpace = 1010,
    RequestToStmRebootFailed = 1011,

    // Wave3 Error, defined by ucm
    ActivationFailed = 2000,
    DeployFailed = 2001,
    CloneFailed = 2002,

    // common for Wave3 Error
    ProxyCallTimeout = 3000,

};

inline std::ostringstream& operator<<(std::ostringstream& out, const ErrorCode& errorCode)
{
    static std::map<ErrorCode, std::string> errorCodeStr =       /*PRQA S 2045 ++ #RB_DEVIATION_PJ-W3_qacpp_2045*/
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
            {ErrorCode::ActivationFailed, "ActivationFailed"},
            {ErrorCode::DeployFailed, "DeployFailed"},
            {ErrorCode::CloneFailed, "CloneFailed"},
            {ErrorCode::ProxyCallTimeout, "ProxyCallTimeout"},
        };

    if (errorCodeStr.count(errorCode) != 0) {
        out << errorCodeStr[errorCode];
    }
    else {
        out << "need defined in " << __builtin_FILE();
    }

    return out;
}

}  // namespace msg_loop
}  // namespace stm


#endif  //ERRORCODE_HPP
