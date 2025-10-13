#ifndef UCMERRORDOMAIN_ERROR_DOMAIN_HPP
#define UCMERRORDOMAIN_ERROR_DOMAIN_HPP
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ucmerrordomain_error_domain.hpp
 * \\authors This file was generated with VRTE Application Error Domain Generator 
 *
 **********************************************************************************************************************/
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

// Error condition enumeration       
enum class UCMErrorDomainErrc : ara::core::ErrorDomain::CodeType
{
    AuthenticationFailed = 8,
    BlockInconsistent = 25,
    BusyWithCampaign = 34,
    CancelFailed = 16,
    IncompatibleDelta = 29,
    IncompatiblePackageVersion = 24,
    IncorrectBlock = 2,
    IncorrectBlockSize = 30,
    IncorrectSize = 3,
    InsufficientData = 6,
    InsufficientMemory = 1,
    InvalidChecksumDescription = 35,
    InvalidPackageManifest = 13,
    InvalidTransferId = 4,
    MissingDependencies = 21,
    NewCampaignDisabled = 31,
    NotAbleToRevertPackages = 15,
    NotAbleToRollback = 18,
    OldVersion = 9,
    OperationNotPermitted = 5,
    PackageInconsistent = 7,
    PreActivationFailed = 19,
    ProcessSwPackageCancelled = 22,
    ProcessedSoftwarePackageInconsistent = 23,
    ServiceBusy = 12,
    SoftwareClusterMissing = 37,
    TransferFailed = 38,
    UnexpectedPackage = 32,
    UpdateSessionRejected = 33,
    VerificationFailed = 36
};

// Exception base class for this error domain
class UCMErrorDomainException : public ara::core::Exception
{
public:
    explicit UCMErrorDomainException(ara::core::ErrorCode err) noexcept : ara::core::Exception(err)
    {
    }
};

// ErrorDomain subclass
class UCMErrorDomainErrorDomain final: public ara::core::ErrorDomain
{
    constexpr static ara::core::ErrorDomain::IdType kId = 1;

public:
    // Type aliases           
    using Errc = UCMErrorDomainErrc;
    using Exception = UCMErrorDomainException;

    // Default constructor
    constexpr UCMErrorDomainErrorDomain() noexcept : ara::core::ErrorDomain(kId)
    {
    }

    // Get Shortname
    char const* Name() const noexcept override
    {      
        return "UCMErrorDomain";
    }

    // Get Error message based on error condition
    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        Errc const code = static_cast<Errc>(errorCode);
        char const* returnMessage;
        switch (code)
        {
        case Errc::AuthenticationFailed:
            returnMessage = "Errc::AuthenticationFailed occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::BlockInconsistent:
            returnMessage = "Errc::BlockInconsistent occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::BusyWithCampaign:
            returnMessage = "Errc::BusyWithCampaign occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::CancelFailed:
            returnMessage = "Errc::CancelFailed occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::IncompatibleDelta:
            returnMessage = "Errc::IncompatibleDelta occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::IncompatiblePackageVersion:
            returnMessage = "Errc::IncompatiblePackageVersion occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::IncorrectBlock:
            returnMessage = "Errc::IncorrectBlock occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::IncorrectBlockSize:
            returnMessage = "Errc::IncorrectBlockSize occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::IncorrectSize:
            returnMessage = "Errc::IncorrectSize occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::InsufficientData:
            returnMessage = "Errc::InsufficientData occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::InsufficientMemory:
            returnMessage = "Errc::InsufficientMemory occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::InvalidChecksumDescription:
            returnMessage = "Errc::InvalidChecksumDescription occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::InvalidPackageManifest:
            returnMessage = "Errc::InvalidPackageManifest occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::InvalidTransferId:
            returnMessage = "Errc::InvalidTransferId occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::MissingDependencies:
            returnMessage = "Errc::MissingDependencies occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::NewCampaignDisabled:
            returnMessage = "Errc::NewCampaignDisabled occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::NotAbleToRevertPackages:
            returnMessage = "Errc::NotAbleToRevertPackages occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::NotAbleToRollback:
            returnMessage = "Errc::NotAbleToRollback occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::OldVersion:
            returnMessage = "Errc::OldVersion occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::OperationNotPermitted:
            returnMessage = "Errc::OperationNotPermitted occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::PackageInconsistent:
            returnMessage = "Errc::PackageInconsistent occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::PreActivationFailed:
            returnMessage = "Errc::PreActivationFailed occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::ProcessSwPackageCancelled:
            returnMessage = "Errc::ProcessSwPackageCancelled occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::ProcessedSoftwarePackageInconsistent:
            returnMessage = "Errc::ProcessedSoftwarePackageInconsistent occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::ServiceBusy:
            returnMessage = "Errc::ServiceBusy occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::SoftwareClusterMissing:
            returnMessage = "Errc::SoftwareClusterMissing occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::TransferFailed:
            returnMessage = "Errc::TransferFailed occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::UnexpectedPackage:
            returnMessage = "Errc::UnexpectedPackage occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::UpdateSessionRejected:
            returnMessage = "Errc::UpdateSessionRejected occured"; // No user defined error message was provided, please check the error definition
            break;
        case Errc::VerificationFailed:
            returnMessage = "Errc::VerificationFailed occured"; // No user defined error message was provided, please check the error definition
            break;

        default:
            returnMessage = "Unknown error";
            break;
        }
        return returnMessage;
    }

    // Throw exception based on the error code if exceptions are supported
    void ThrowAsException(ara::core::ErrorCode const& errorCode) const noexcept(false) override
    {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
    }
};

// Global single instance of UCMErrorDomainErrorDomain
namespace internal
{
constexpr UCMErrorDomainErrorDomain g_UCMErrorDomainErrorDomain;
}

// Get reference to global UCMErrorDomainErrorDomain
constexpr ara::core::ErrorDomain const& GetUCMErrorDomainErrorDomain() noexcept
{
    return internal::g_UCMErrorDomainErrorDomain;
}

// Global MakeErrorCode function overload. Not to be called directly. Used by ara::core::ErrorCode constructors
constexpr ara::core::ErrorCode MakeErrorCode(UCMErrorDomainErrc code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetUCMErrorDomainErrorDomain(), data);
}
    

#endif