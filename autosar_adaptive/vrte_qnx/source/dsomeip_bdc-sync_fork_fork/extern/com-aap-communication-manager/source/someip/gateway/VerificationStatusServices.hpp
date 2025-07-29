/// @copyright : 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef COM_SOMEIP_VERIFICATIONSTATUSSERVICES_HPP
#define COM_SOMEIP_VERIFICATIONSTATUSSERVICES_HPP

#include "ara/com/secoc/impl_type_overridestatus.h"
#include "ara/com/secoc/verificationstatus_skeleton.h"
#include "ara/com/secoc/verificationstatusconfigurationbydataid_skeleton.h"
#include "ara/com/secoc/verificationstatusconfigurationbyfreshnessid_skeleton.h"
#include "ara/core/promise.h"

namespace com
{
namespace someip
{
/** @brief VerificationStatusSkeleton skeleton. */
using VerificationStatus = ara::com::secoc::skeleton::VerificationStatusSkeleton;
using OverrideStatus     = ara::com::secoc::OverrideStatus;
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
    // clang-format off
    /* RULECHECKER_comment(2, 3, check_parameter_name_match, "Parameter names differ from the base class names to improve readability. ", true) */
    // clang-format on
    ara::core::Future<void> VerifyStatusOverride(const uint16_t dataID,
                                                 const OverrideStatus overrideStatus,
                                                 const uint8_t numberOfMessagesToOverride) override
    {
        callBack_(dataID, overrideStatus, numberOfMessagesToOverride);
        ara::core::Promise<void> promise;
        promise.set_value();
        return promise.get_future();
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
    // clang-format off
    /* RULECHECKER_comment(2, 3, check_parameter_name_match, "Parameter names differ from the base class names to improve readability. ", true) */
    // clang-format on
    ara::core::Future<void> VerifyStatusOverride(const uint16_t freshnessValueID,
                                                 const OverrideStatus overrideStatus,
                                                 const uint8_t numberOfMessagesToOverride) override
    {
        callBack_(freshnessValueID, overrideStatus, numberOfMessagesToOverride);
        ara::core::Promise<void> promise;
        promise.set_value();
        return promise.get_future();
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
