//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucmerror_error_domain.hpp
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza

#ifndef ERROR_DOMAIN_UCMERROR_H_
#define ERROR_DOMAIN_UCMERROR_H_

#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

namespace ara {
namespace ucm {
// clang-format off
enum class UCMErrorErrc : ara::core::ErrorDomain::CodeType
{
    InsufficientMemory                   = 1U,    ///< Insufficient memory to perform operation.
    IncorrectBlock                       = 2U,    ///< The same block number is received twice.
    IncorrectSize                        = 3U,    ///< The size of the Software or Vehicle Package exceeds the providedsize in TransferStart.
    InvalidTransferId                    = 4U,    ///< The Transfer ID is invalid.
    OperationNotPermitted                = 5U,    ///< The operation is not supported in the current context.
    InsufficientData                     = 6U,    ///< TransferExit has been called but total transferred data size does not match expected data size provided with TransferStart call.
    PackageInconsistent                  = 7U,    ///< Package integrity check failed.
    AuthenticationFailed                 = 8U,    ///< Package authentication failed.
    OldVersion                           = 9U,    ///< Software Package version is too old.
    ServiceBusy                          = 12U,   ///< Another processing is already ongoing and therefore the current processing request has to be rejected.
    InvalidPackageManifest               = 13U,   ///< Package manifest could not be read.
    NotAbleToRevertPackages              = 15U,   ///< RevertProcessedSwPackages failed.
    CancelFailed                         = 16U,   ///< Cancel failed.
    NotAbleToRollback                    = 18U,   ///< Rollback failed.
    PreActivationFailed                  = 19U,   ///< Error during preActivation step.
    MissingDependencies                  = 21U,   ///< Activate cannot be performed because of missing dependencies.
    ProcessSwPackageCancelled            = 22U,   ///< The processing operation has been interrupted by a Cancel() call.
    ProcessedSoftwarePackageInconsistent = 23U,   ///< The processed Software Package integrity check has failed.
    IncompatiblePackageVersion           = 24U,   ///< The version of the Software or Vehicle Package to be processed is not compatible with the current version of UCM or UCM Master.
    BlockInconsistent                    = 25U,   ///< Consistency check for transferred block failed.
    IncompatibleDelta                    = 29U,   ///< Delta package dependency check failed.
    IncorrectBlockSize                   = 30U,   ///< The size of the block exceeds the provided block size from TransferStart or TransferVehiclePackage.
    NewCampaignDisabled                  = 31U,   ///< New campaigns are disabled, calling AllowCampaign will enable new campaigns.
    UnexpectedPackage                    = 32U,   ///< The Software Package name does not correspond to the RequestedPackage field value.
    UpdateSessionRejected                = 33U,   ///< Start of an update session was rejected by State Management
    BusyWithCampaign                     = 34U,   ///< Campaign has already started.
    InvalidChecksumDescription           = 35U,   ///< Checksum attribute not recognised.
    VerificationFailed                   = 36U,   ///< State Management returned verification failure
    SoftwareClusterMissing               = 37U,   ///< The Software Cluster is not present in the Machine.
    TransferFailed                       = 38U,   ///< UCM cannot persist transferred block.
};
// clang-format on

class UCMErrorException : public ara::core::Exception
{
public:
    explicit UCMErrorException(ara::core::ErrorCode err) noexcept
        : ara::core::Exception(err)
    {}
};

class UCMErrorErrorDomain final : public ara::core::ErrorDomain
{
    constexpr static ara::core::ErrorDomain::IdType kId = 88800;

public:
    using Errc      = UCMErrorErrc;
    using Exception = UCMErrorException;

    /// @brief Default constructor
    constexpr UCMErrorErrorDomain() noexcept : ara::core::ErrorDomain(kId) {}

    /// @brief Return the "shortname" ApApplicationErrorDomain.SN of this error domain.
    char const* Name() const noexcept override { return "UCMError"; }

    char const* Message(
        ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        Errc const code = static_cast<Errc>(errorCode);
        switch (code) {
            case Errc::InsufficientMemory:
                return "Insufficient memory to perform operation";
            case Errc::IncorrectBlock:
                return "The same block number is received twice";
            case Errc::IncorrectSize:
                return "The size of the Software or Vehicle Package exceeds "
                       "the providedsize in TransferStart";
            case Errc::InvalidTransferId:
                return "The Transfer ID is invalid";
            case Errc::OperationNotPermitted:
                return "The operation is not supported in the current context";
            case Errc::InsufficientData:
                return "TransferExit has been called but total transferred "
                       "data size does not match expected data size provided "
                       "with TransferStart call";
            case Errc::PackageInconsistent:
                return "Package integrity check failed";
            case Errc::AuthenticationFailed:
                return "Package authentication failed";
            case Errc::OldVersion:
                return "Software Package version is too old";
            case Errc::ServiceBusy:
                return "Another processing is already ongoing and therefore "
                       "the current processing request has to be rejected";
            case Errc::InvalidPackageManifest:
                return "Package manifest could not be read";
            case Errc::NotAbleToRevertPackages:
                return "RevertProcessedSwPackages failed";
            case Errc::CancelFailed:
                return "Cancel failed";
            case Errc::NotAbleToRollback:
                return "Rollback failed";
            case Errc::PreActivationFailed:
                return "Error during preActivation step";
            case Errc::MissingDependencies:
                return "Activate cannot be performed because of missing "
                       "dependencies";
            case Errc::ProcessSwPackageCancelled:
                return "The processing operation has been interrupted by a "
                       "Cancel() call";
            case Errc::ProcessedSoftwarePackageInconsistent:
                return "The processed Software Package integrity check has "
                       "failed";
            case Errc::IncompatiblePackageVersion:
                return "The version of the Software or Vehicle Package to be "
                       "processed is not compatible with the current version "
                       "of UCM or UCM Master";
            case Errc::BlockInconsistent:
                return "Consistency check for transferred block failed";
            case Errc::IncompatibleDelta:
                return "Delta package dependency check failed";
            case Errc::IncorrectBlockSize:
                return "The size of the block exceeds the provided block size "
                       "from TransferStart or TransferVehiclePackage";
            case Errc::NewCampaignDisabled:
                return "New campaigns are disabled, calling AllowCampaign will "
                       "enable new campaigns";
            case Errc::UnexpectedPackage:
                return "The Software Package name does not correspond to the "
                       "RequestedPackage field value";
            case Errc::UpdateSessionRejected:
                return "Start of an update session was rejected by State "
                       "Management";
            case Errc::BusyWithCampaign:
                return "Campaign has already started";
            case Errc::InvalidChecksumDescription:
                return "Checksum attribute not recognised";
            case Errc::VerificationFailed:
                return "State Management returned verification failure";
            case Errc::SoftwareClusterMissing:
                return "The Software Cluster is not present in the Machine";
            case Errc::TransferFailed:
                return "UCM cannot persist transferred block";
            default:
                return "Unknown error";
        }
    }

    void ThrowAsException(ara::core::ErrorCode const& errorCode) const
        noexcept(false) override
    {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
    }
};

namespace internal {
constexpr UCMErrorErrorDomain g_UCMErrorErrorDomain;
}

inline constexpr ara::core::ErrorDomain const& GetUCMErrorErrorDomain() noexcept
{
    return internal::g_UCMErrorErrorDomain;
}

inline constexpr ara::core::ErrorCode MakeErrorCode(
    UCMErrorErrc code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(
        static_cast<ara::core::ErrorDomain::CodeType>(code),
        GetUCMErrorErrorDomain(), data);
}

} // namespace ucm
} // namespace ara
#endif  //ERROR_DOMAIN_UCMERROR_H_
