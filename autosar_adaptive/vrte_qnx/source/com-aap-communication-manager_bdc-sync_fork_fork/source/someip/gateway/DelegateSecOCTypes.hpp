/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_DELEGATESECOCTYPES_HPP
#define COM_SOMEIP_DELEGATESECOCTYPES_HPP

#include "ServiceDefinitionConfig.hpp"
#include "VerificationStatusServices.hpp"
#include "ara/com/secoc/impl_type_overridestatus.h"
#include "ara/com/secoc/impl_type_verificationstatusresult.h"
#include "secoc/SecOCAuthenticate.hpp"
#include "secoc/SecOCVerify.hpp"

namespace com
{
namespace someip
{
using VerificationStatusResult = ara::com::secoc::VerificationStatusResult;
using SecOcStatusResult        = bosch::vrte::sec::secoc::SecOcStatusResult;

/**
 * @brief SecOC structure that is used in EventPublisherDelegate.
 *
 */
struct PublisherSecOC
{
    using SecOCVerify    = bosch::vrte::sec::secoc::SecOCVerify;
    using OverrideStatus = ara::com::secoc::OverrideStatus;

    /**
     * @brief Constructor.
     *
     */
    PublisherSecOC(uint16_t secOCDataId, uint16_t secOCFreshnessId, VerificationStatus& verificationStatusSkeleton)
        : numberOfMessagesToOverride_(0U),
          dataId_(secOCDataId),
          freshnessId_(secOCFreshnessId),
          overrideStatus_(OverrideStatus::kSecOcOverrideCancel),
          mutex_(),
          verify_(nullptr),
          verificationStatusSkeleton_(verificationStatusSkeleton)
    {
    }

    /** @brief secoc numberOfMessagesToOverride. */
    uint8_t numberOfMessagesToOverride_;
    /** @brief SecOC Data Id. */
    uint16_t dataId_;
    /** @brief SecOC Freshness Id. */
    uint16_t freshnessId_;
    /** @brief secoc overrideStatus. */
    OverrideStatus overrideStatus_;
    /** @brief SecOC Mutex for overwrite status. */
    std::mutex mutex_;
    /** @brief SecOC Verify object. */
    std::unique_ptr<SecOCVerify> verify_;
    /** @brief SecOC Verification status skeleton. */
    VerificationStatus& verificationStatusSkeleton_;
};

/**
 * @brief SecOC structure that is used in EventSubscriberDelegate.
 *
 */
struct SubscriberSecOC
{
    using SecOCAuthenticate = bosch::vrte::sec::secoc::SecOCAuthenticate;

    /**
     * @brief Constructor
     *
     */
    SubscriberSecOC(uint16_t secOCDataId) : dataId_(secOCDataId), authenticate_(nullptr)
    {
    }
    /** @brief SecOC Data Id. */
    uint16_t dataId_;
    /** @brief SecOC Authenticate object. */
    std::unique_ptr<SecOCAuthenticate> authenticate_;
};

/**
 * @brief Helper function to check if an event has SecOC.
 *
 * @param event The EventDefinition.
 * @return True if the event has SecOC.
 */
static bool hasSecOC(const EventDefinition& event)
{
    return ((event.secOcConfig.secOCState == static_cast<uint8_t>(SecOCState::kSomeipOk)) && !event.isSignalBased)
           || ((event.secOcConfig.secOCState == static_cast<uint8_t>(SecOCState::kS2SOk)) && event.isSignalBased);
}

/**
 * @brief Translate a secoc status result into a verification status result.
 * @param secOcStatusResult The secoc status result.
 * @return The verification status result.
 */
static VerificationStatusResult translateSecocResult(SecOcStatusResult secOcStatusResult)
{
    VerificationStatusResult verificationStatusResult;
    switch (secOcStatusResult)
    {
    case SecOcStatusResult::kSecOcVerificationSuccess:
        verificationStatusResult = VerificationStatusResult::kSecOcVerificationSuccess;
        break;
    case SecOcStatusResult::kSecOcVerificationFailure:
        verificationStatusResult = VerificationStatusResult::kSecOcVerificationFailure;
        break;
    case SecOcStatusResult::kSecOcFreshnessFailure:
        verificationStatusResult = VerificationStatusResult::kSecOcFreshnessFailure;
        break;
    case SecOcStatusResult::kSecOcAuthenticationBuildFailure:
        verificationStatusResult = VerificationStatusResult::kSecOcAuthenticationBuildFailure;
        break;
    case SecOcStatusResult::kSecOcNoVerification:
        verificationStatusResult = VerificationStatusResult::kSecOcNoVerification;
        break;
    case SecOcStatusResult::kSecOcVerificationFailureOverwritten:
        verificationStatusResult = VerificationStatusResult::kSecOcVerificationFailureOverwritten;
        break;
    default:
        verificationStatusResult = VerificationStatusResult::kSecOcVerificationFailure;
        break;
    }
    return verificationStatusResult;
}

} // namespace someip
} // namespace com

#endif
