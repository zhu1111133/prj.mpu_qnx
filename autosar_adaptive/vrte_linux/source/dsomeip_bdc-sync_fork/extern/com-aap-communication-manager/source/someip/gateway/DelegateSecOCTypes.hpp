/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_DELEGATESECOCTYPES_HPP
#define COM_SOMEIP_DELEGATESECOCTYPES_HPP

#include "VerificationStatusServices.hpp"
#include "impl_type_overridestatus.h"
#include "secoc/SecOCAuthenticate.hpp"
#include "secoc/SecOCVerify.hpp"

namespace com
{
namespace someip
{
/**
 * @brief SecOC structure that is used in EventPublisherDelegate.
 *
 */
struct PublisherSecOC
{
    using SecOCVerify = bosch::vrte::sec::secoc::SecOCVerify;

    /**
     * @brief Constructor.
     *
     */
    PublisherSecOC(uint16_t secOCDataId,
                   uint16_t secOCFreshnessId,
                   std::mutex& secOCMutex,
                   SecOCVerify* secOCVerify,
                   VerificationStatus& verificationStatusSkeleton)
        : numberOfMessagesToOverride_(0U),
          dataId_(secOCDataId),
          freshnessId_(secOCFreshnessId),
          overrideStatus_(OverrideStatus::kSecOcOverrideCancel),
          mutex_(secOCMutex),
          verify_(secOCVerify),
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
    /** @brief SecOC Mutex. */
    std::mutex& mutex_;
    /** @brief SecOC Verify object. */
    SecOCVerify* verify_;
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
    SubscriberSecOC(uint16_t secOCDataId, std::mutex& secOCMutex, SecOCAuthenticate* secOCAuthenticate)
        : dataId_(secOCDataId), mutex_(secOCMutex), authenticate_(secOCAuthenticate)
    {
    }
    /** @brief SecOC Data Id. */
    uint16_t dataId_;
    /** @brief SecOC Mutex. */
    std::mutex& mutex_;
    /** @brief SecOC Authenticate object. */
    SecOCAuthenticate* authenticate_;
};

} // namespace someip
} // namespace com

#endif