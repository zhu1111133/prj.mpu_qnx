/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_VERIFICATIONSTATUSSERVICES_HPP
#define COM_SOMEIP_VERIFICATIONSTATUSSERVICES_HPP

#include "ara/com/secoc/verificationstatus_skeleton.h"
#include "ara/com/secoc/verificationstatusconfigurationbydataid_skeleton.h"
#include "ara/com/secoc/verificationstatusconfigurationbyfreshnessid_skeleton.h"

namespace com
{
namespace someip
{
/** @brief VerificationStatusSkeleton skeleton. */
using VerificationStatus = ara::com::secoc::skeleton::VerificationStatusSkeleton;

/** @brief VerificationStatusConfigurationByDataId skeleton. */
class VerificationStatusConfigurationByDataId
    : public ara::com::secoc::skeleton::VerificationStatusConfigurationByDataIdSkeleton
{
public:
    using ara::com::secoc::skeleton::VerificationStatusConfigurationByDataIdSkeleton::
        VerificationStatusConfigurationByDataIdSkeleton;

    /**
     * @brief Method implementation for VerifyStatusOverride.
     *
     *  It will use the callBack_ to give the information to the Gateway, which in turn will give the information to
     * every SkeletonDelegate.
     */
    void VerifyStatusOverride(const uint16_t dataID,
                              const OverrideStatus overrideStatus,
                              const uint8_t numberOfMessagesToOverride) override
    {
        callBack_(dataID, overrideStatus, numberOfMessagesToOverride);
    }

    /**
     * @brief Method used to register a callback.
     *
     * The callBack will be used in VerifyStatusOverride.
     */
    void registerOverrideCallBack(std::function<void(uint16_t, OverrideStatus, uint8_t)> callBack)
    {
        callBack_ = callBack;
    }

private:
    /** @brief Function that will be called in case of VerifyStatusOverride. */
    std::function<void(uint16_t, OverrideStatus, uint8_t)> callBack_;
};

/** @brief VerificationStatusConfigurationByFreshnessId skeleton. */
class VerificationStatusConfigurationByFreshnessId
    : public ara::com::secoc::skeleton::VerificationStatusConfigurationByFreshnessIdSkeleton
{
public:
    using ara::com::secoc::skeleton::VerificationStatusConfigurationByFreshnessIdSkeleton::
        VerificationStatusConfigurationByFreshnessIdSkeleton;

    /**
     * @brief Method implementation for VerifyStatusOverride.
     *
     *  It will use the callBack_ to give the information to the Gateway, which in turn will give the information to
     * every SkeletonDelegate.
     */
    void VerifyStatusOverride(const uint16_t freshnessValueID,
                              const OverrideStatus overrideStatus,
                              const uint8_t numberOfMessagesToOverride) override
    {
        callBack_(freshnessValueID, overrideStatus, numberOfMessagesToOverride);
    }

    /**
     * @brief Method used to register a callback.
     *
     * The callBack will be used in VerifyStatusOverride.
     */
    void registerOverrideCallBack(std::function<void(uint16_t, OverrideStatus, uint8_t)> callBack)
    {
        callBack_ = callBack;
    }

private:
    /** @brief Function that will be called in case of VerifyStatusOverride. */
    std::function<void(uint16_t, OverrideStatus, uint8_t)> callBack_;
};
} // namespace someip
} // namespace com
#endif // COM_SOMEIP_VERIFICATIONSTATUSSERVICES_HPP