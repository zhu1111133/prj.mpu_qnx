/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_PROXYDELEGATE_HPP
#define COM_SOMEIP_PROXYDELEGATE_HPP

#include "EventSubscriberDelegate.hpp"
#include "FieldSubscriberDelegate.hpp"
#include "MethodClientDelegate.hpp"
#include "MethodClientFireForgetDelegate.hpp"
#include "MethodClientFireForgetVoidDelegate.hpp"
#include "secoc/SecOCAuthenticate.hpp"

#include <list>
#include <memory>

namespace com
{
namespace someip
{
/**
 * @brief Proxy delegate implementation.
 *
 * A proxy delegate represents a remote proxy instance on the local machine.
 * It contains all events & methods related to the proxy.
 */
class ProxyDelegate
{
    using SecOCAuthenticate     = bosch::vrte::sec::secoc::SecOCAuthenticate;
    using SecOCAuthenticatorCfg = bosch::vrte::sec::secoc::SecOCAuthenticatorCfg;
    using SecOCCryptoCfg        = bosch::vrte::sec::secoc::SecOCCryptoCfg;
    using AuthCfg               = bosch::vrte::sec::secoc::AuthCfg;

public:
    /** @brief Destructor. */
    ~ProxyDelegate()
    {
        for (auto& item : eventSubscriberDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodClientDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodClientFFDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodClientFFVoidDelegates_)
        {
            item.deinit();
        }
        for (auto& item : fieldSubscriberDelegates_)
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
    void createDelegates(const ServiceDefinition& serviceDefinition, Runtime& runtime, std::mutex& secOCMutex)
    {
        PipcProviderId baseProviderId{serviceDefinition.getServiceID(),
                                      serviceDefinition.getInstanceID(),
                                      static_cast<uint16_t>(0),
                                      serviceDefinition.getMajorVersion()};

        createSecOCAuthenticate(serviceDefinition, secOCMutex);

        for (auto& event : serviceDefinition.getEventDefinitions())
        {
            if (secOCAuthenticate_ && hasSecOC(event))
            {
                eventSubscriberDelegates_.emplace_back(baseProviderId,
                                                       event,
                                                       runtime,
                                                       secOCAuthenticate_.get(),
                                                       secOCMutex);
            }
            else
            {
                eventSubscriberDelegates_.emplace_back(baseProviderId, event, runtime, nullptr, secOCMutex);
            }
        }

        for (auto& method : serviceDefinition.getMethodDefinitions())
        {
            if (method.isFireAndForget)
            {
                if (method.serializationSize > 0UL)
                {
                    methodClientFFDelegates_.emplace_back(baseProviderId,
                                                          method.serializationSize,
                                                          method.methodId,
                                                          runtime);
                }
                else
                {
                    methodClientFFVoidDelegates_.emplace_back(baseProviderId, method.methodId, runtime);
                }
            }
            else
            {
                methodClientDelegates_.emplace_back(baseProviderId, method.serializationSize, method.methodId, runtime);
            }
        }

        for (auto& field : serviceDefinition.getFieldDefinitions())
        {
            if (field.hasNotifier())
            {
                fieldSubscriberDelegates_.emplace_back(baseProviderId, field, runtime, secOCMutex);
            }
            if (field.hasSetter())
            {
                methodClientDelegates_.emplace_back(baseProviderId,
                                                    field.serializationSize,
                                                    field.fieldSetterId,
                                                    runtime);
            }
            if (field.hasGetter())
            {
                methodClientDelegates_.emplace_back(baseProviderId,
                                                    field.serializationSize,
                                                    field.fieldGetterId,
                                                    runtime);
            }
        }
    }

private:
    /**
     * @brief Create a SecOC Authenticate object.
     *
     * @param serviceDefinition Service definition.
     * @param secOCMutex Mutex to protect secOC calls.
     */
    void createSecOCAuthenticate(const ServiceDefinition& serviceDefinition, std::mutex& secOCMutex)
    {
        std::unordered_map<uint16_t, SecOCAuthenticatorCfg> authCfgMap;
        SecOCCryptoCfg secOcCrpytoCfg;
        bool secOcCrpytoCfgSet             = false;
        uint16_t verificationBuildAttempts = 1U;
        for (auto& event : serviceDefinition.getEventDefinitions())
        {
            if (hasSecOC(event))
            {
                uint16_t dataId                 = event.secOcConfig.dataID;
                uint16_t authInfoTxLength       = event.secOcConfig.authInfoTxLength;
                uint16_t freshnessValueId       = event.secOcConfig.freshnessValueId;
                uint16_t freshnessValueLength   = event.secOcConfig.freshnessValueLength;
                uint16_t freshnessValueTxLength = event.secOcConfig.freshnessValueTxLength;
                authCfgMap[dataId] = {authInfoTxLength, freshnessValueId, freshnessValueLength, freshnessValueTxLength};

                // @todo
                // in the current SecOc implementation provided by the security team , only one crypto config is
                // allowed per SecOCAuthenticate ,so currently crypto config is the same for all events in a service
                // instance. Same applies for authenticationBuildAttempts.
                // In the future, we will need to support this configurations for each event.

                if (!secOcCrpytoCfgSet)
                {
                    secOcCrpytoCfg.authAlgo       = event.secOcConfig.authAlgorithm;
                    secOcCrpytoCfg.cryptoProvider = event.secOcConfig.cryptoProvider;
                    secOcCrpytoCfg.keySlot        = event.secOcConfig.keySlot;
                    verificationBuildAttempts     = event.secOcConfig.verificationBuildAttempts;
                    secOcCrpytoCfgSet             = true;
                }
            }
        }
        if (!authCfgMap.empty())
        {
            AuthCfg authCfg = {std::move(authCfgMap), verificationBuildAttempts};
            std::lock_guard<std::mutex> lk(secOCMutex);
            secOCAuthenticate_ = std::make_unique<SecOCAuthenticate>(authCfg, secOcCrpytoCfg);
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

    /** @brief SecOC Authenticate. */
    std::unique_ptr<SecOCAuthenticate> secOCAuthenticate_{nullptr};
    /** @brief List of event subscriber delegates. */
    std::list<EventSubscriberDelegate> eventSubscriberDelegates_;
    /** @brief List of method client delegates. */
    std::list<MethodClientDelegate> methodClientDelegates_;
    /** @brief List of method client fire and forget delegates. */
    std::list<MethodClientFireForgetDelegate> methodClientFFDelegates_;
    /** @brief List of method client fire and forget delegates with void input. */
    std::list<MethodClientFireForgetVoidDelegate> methodClientFFVoidDelegates_;
    /** @brief List of field subscriber delegates. */
    std::list<FieldSubscriberDelegate> fieldSubscriberDelegates_;
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_PROXYDELEGATE_HPP
