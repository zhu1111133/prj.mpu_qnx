/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_SKELETONDELEGATE_HPP
#define COM_SOMEIP_SKELETONDELEGATE_HPP

#include "EventPublisherDelegate.hpp"
#include "FieldNotifierDelegate.hpp"
#include "MethodServerDelegate.hpp"
#include "MethodServerFireForgetDelegate.hpp"
#include "MethodServerFireForgetVoidDelegate.hpp"
#include "VerificationStatusServices.hpp"
#include "secoc/SecOCVerify.hpp"

#include <list>
#include <memory>

namespace com
{
namespace someip
{
/**
 * @brief Skeleton delegate implementation.
 *
 * A skeleton delegate represents a remote skeleton instance on the local machine.
 * It contains all events & methods related to the skeleton.
 */
class SkeletonDelegate
{
    using SecOCVerify           = bosch::vrte::sec::secoc::SecOCVerify;
    using SecOCAuthenticatorCfg = bosch::vrte::sec::secoc::SecOCAuthenticatorCfg;
    using SecOCCryptoCfg        = bosch::vrte::sec::secoc::SecOCCryptoCfg;
    using VerifyCfg             = bosch::vrte::sec::secoc::VerifyCfg;

public:
    /** @brief Destructor. */
    ~SkeletonDelegate()
    {
        for (auto& item : eventPublisherDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodServerDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodServerFireAndForgetDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodServerFireForgetVoidDelegates_)
        {
            item.deinit();
        }
        for (auto& item : fieldPublisherDelegates_)
        {
            item.deinit();
        }
        // Thread sync to ensure the components are no longer accessed in other threads
        pipc::sd::Runtime::GetInstance().threadSync();
    }

    /**
     * @brief Create the delegate components.
     *
     * @param serviceDefinition The definition of the service instance.
     * @param runtime The some/ip runtime.
     * @param secOCMutex Mutex to protect secOC calls.
     */
    void createDelegates(const ServiceDefinition& serviceDefinition,
                         Runtime& runtime,
                         std::mutex& secOCMutex,
                         VerificationStatus& verificationStatusSkeleton)
    {
        PipcProviderId baseProviderId{serviceDefinition.getServiceID(),
                                      serviceDefinition.getInstanceID(),
                                      static_cast<uint8_t>(0),
                                      serviceDefinition.getMajorVersion()};

        createSecOCVerify(serviceDefinition, secOCMutex);

        for (auto& event : serviceDefinition.getEventDefinitions())
        {
            if (secOcVerify_ && hasSecOC(event))
            {
                eventPublisherDelegates_.emplace_back(baseProviderId,
                                                      event,
                                                      runtime,
                                                      secOcVerify_.get(),
                                                      secOCMutex,
                                                      verificationStatusSkeleton);
            }
            else
            {
                eventPublisherDelegates_
                    .emplace_back(baseProviderId, event, runtime, nullptr, secOCMutex, verificationStatusSkeleton);
            }
        }

        for (auto& method : serviceDefinition.getMethodDefinitions())
        {
            if (method.isFireAndForget)
            {
                if (method.serializationSize > 0UL)
                {
                    methodServerFireAndForgetDelegates_.emplace_back(baseProviderId,
                                                                     method.serializationSize,
                                                                     method.methodId,
                                                                     runtime);
                }
                else
                {
                    methodServerFireForgetVoidDelegates_.emplace_back(baseProviderId, method.methodId, runtime);
                }
            }
            else
            {
                methodServerDelegates_.emplace_back(baseProviderId, method.serializationSize, method.methodId, runtime);
            }
        }

        for (auto& field : serviceDefinition.getFieldDefinitions())
        {
            if (field.hasNotifier())
            {
                fieldPublisherDelegates_.emplace_back(baseProviderId,
                                                      field,
                                                      runtime,
                                                      secOCMutex,
                                                      verificationStatusSkeleton);
            }
            if (field.hasSetter())
            {
                methodServerDelegates_.emplace_back(baseProviderId,
                                                    field.serializationSize,
                                                    field.fieldSetterId,
                                                    runtime);
            }
            if (field.hasGetter())
            {
                methodServerDelegates_.emplace_back(baseProviderId,
                                                    field.serializationSize,
                                                    field.fieldGetterId,
                                                    runtime);
            }
        }
    }

    /**
     * @brief Start offering the skeleton on the local machine.
     */
    void startOffer()
    {
        // HINT:
        // Event Publisher delegates are controlled via the subscription state handlers,
        // triggered by the someip library.
        for (auto& delegate : methodServerDelegates_)
        {
            delegate.startOffer();
        }
        for (auto& delegate : methodServerFireAndForgetDelegates_)
        {
            delegate.startOffer();
        }
        for (auto& delegate : methodServerFireForgetVoidDelegates_)
        {
            delegate.startOffer();
        }
        // PIPC SD sync to reduce backpressure on the socket to the daemon
        pipc::sd::Runtime::GetInstance().sdSync();
    }

    /**
     * @brief Stop offering the skeleton on the local machine.
     */
    void stopOffer()
    {
        // HINT:
        // Event Publisher delegates are controlled via the subscription state handlers,
        // triggered by the someip library.
        for (auto& delegate : methodServerDelegates_)
        {
            delegate.stopOffer();
        }
        for (auto& delegate : methodServerFireAndForgetDelegates_)
        {
            delegate.stopOffer();
        }
        for (auto& delegate : methodServerFireForgetVoidDelegates_)
        {
            delegate.stopOffer();
        }
        // PIPC SD sync to reduce backpressure on the socket to the daemon
        pipc::sd::Runtime::GetInstance().sdSync();
    }

    /**
     * @brief SecOC override by data id.
     *
     */
    void overrideByDataId(uint16_t dataID, OverrideStatus overrideStatus, uint8_t numberOfMessagesToOverride)
    {
        for (auto i = eventPublisherDelegates_.begin(); i != eventPublisherDelegates_.end(); ++i)
        {
            if (i->getDataID() == dataID)
            {
                i->overrideStatus(overrideStatus, numberOfMessagesToOverride);
            }
        }
    }

    /**
     * @brief SecOC override by freshness id.
     *
     */
    void overrideByFreshnessId(uint16_t freshnessID, OverrideStatus overrideStatus, uint8_t numberOfMessagesToOverride)
    {
        for (auto i = eventPublisherDelegates_.begin(); i != eventPublisherDelegates_.end(); ++i)
        {
            if (i->getFreshnessID() == freshnessID)
            {
                i->overrideStatus(overrideStatus, numberOfMessagesToOverride);
            }
        }
    }

private:
    /**
     * @brief Create a SecOC Verify object.
     *
     * @param serviceDefinition Service definition.
     * @param secOCMutex Mutex to protect secOC calls.
     */
    void createSecOCVerify(const ServiceDefinition& serviceDefinition, std::mutex& secOCMutex)
    {
        std::unordered_map<uint16_t, SecOCAuthenticatorCfg> authCfg;
        SecOCCryptoCfg secOcCrpytoCfg;
        bool secOcCrpytoCfgSet               = false;
        uint16_t authenticationBuildAttempts = 1U;
        uint16_t verificationBuildAttempts   = 1U;
        for (auto& event : serviceDefinition.getEventDefinitions())
        {
            if (hasSecOC(event))
            {
                uint16_t dataId                 = event.secOcConfig.dataID;
                uint16_t authInfoTxLength       = event.secOcConfig.authInfoTxLength;
                uint16_t freshnessValueId       = event.secOcConfig.freshnessValueId;
                uint16_t freshnessValueLength   = event.secOcConfig.freshnessValueLength;
                uint16_t freshnessValueTxLength = event.secOcConfig.freshnessValueTxLength;
                authCfg[dataId] = {authInfoTxLength, freshnessValueId, freshnessValueLength, freshnessValueTxLength};

                // @todo
                // in the current SecOc implementation provided by the security team , only one crypto config is
                // allowed per SecOCVerify, so currently crypto config is the same for all events in a service instance.
                // Same applies for authenticationBuildAttempts and authenticationVerifyAttempts.
                // In the future, we will need to support this configurations for each event.

                if (!secOcCrpytoCfgSet)
                {
                    secOcCrpytoCfg.authAlgo       = event.secOcConfig.authAlgorithm;
                    secOcCrpytoCfg.cryptoProvider = event.secOcConfig.cryptoProvider;
                    secOcCrpytoCfg.keySlot        = event.secOcConfig.keySlot;
                    authenticationBuildAttempts   = event.secOcConfig.authenticationBuildAttempts;
                    verificationBuildAttempts     = event.secOcConfig.verificationBuildAttempts;
                    secOcCrpytoCfgSet             = true;
                }
            }
        }
        if (!authCfg.empty())
        {
            VerifyCfg verifyCfg = {std::move(authCfg), authenticationBuildAttempts, verificationBuildAttempts};
            std::lock_guard<std::mutex> lk(secOCMutex);
            secOcVerify_ = std::make_unique<SecOCVerify>(verifyCfg, secOcCrpytoCfg, true);
        }
    }

    /**
     * @brief Helper function to check if an event has SecOC.
     *
     * @param event The EventDefinition.
     * @return True if the event has SecOC.
     */
    bool hasSecOC(const EventDefinition& event)
    {
        return ((event.secOcConfig.secOCState == SecOCState::kSomeipOk) && !event.isSignalBased)
               || ((event.secOcConfig.secOCState == SecOCState::kS2SOk) && event.isSignalBased);
    }

    /** @brief SecOC verify. */
    std::unique_ptr<SecOCVerify> secOcVerify_{nullptr};
    /** @brief List of event publisher delegates. */
    std::list<EventPublisherDelegate> eventPublisherDelegates_;
    /** @brief List of method server delegates. */
    std::list<MethodServerDelegate> methodServerDelegates_;
    /** @brief List of method server f&f delegates. */
    std::list<MethodServerFireForgetDelegate> methodServerFireAndForgetDelegates_;
    /** @brief List of method server f&f delegates with void input. */
    std::list<MethodServerFireForgetVoidDelegate> methodServerFireForgetVoidDelegates_;
    /** @brief List of field publisher delegates. */
    std::list<FieldNotifierDelegate> fieldPublisherDelegates_;
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_SKELETONDELEGATE_HPP
