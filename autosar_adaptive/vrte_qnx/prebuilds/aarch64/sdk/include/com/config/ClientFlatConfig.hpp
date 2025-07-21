//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2025 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_CONFIG_CLIENT_FLAT_CONFIG_HPP
#define COM_CONFIG_CLIENT_FLAT_CONFIG_HPP

#include "ara/core/map.h"
#include "ara/core/string.h"
#include "config/dds/Service.hpp"
#include "config/ipc/Service.hpp"
#include "config/someip/Service.hpp"
#include "utils/Logger.hpp"

#include <memory.h>

namespace com
{
namespace config
{
using namespace ara::core;

/**
 * @brief Class used to load the client flat bufffer.
 */
class ClientFlatConfig
{
public:
    /**
     * @brief Get the Instance object.
     */
    static ClientFlatConfig& GetInstance();

    /**
     * @brief Get the Someip Provided Instance object.
     */
    const someip::ProvidedServiceInstance* getSomeipProvidedInstance(const ara::com::InstanceIdentifier& identifier,
                                                                     const char* interfaceName) const
    {
        if (comFb == nullptr)
        {
            return nullptr;
        }

        return getInstance<const someip::ProvidedServiceInstance*>(identifier,
                                                                   interfaceName,
                                                                   comFb->providedSomeipInstances());
    }

    /**
     * @brief Get the Someip Required Instance object.
     */
    const someip::RequiredServiceInstance* getSomeipRequiredInstance(const ara::com::InstanceIdentifier& identifier,
                                                                     const char* interfaceName) const
    {
        if (comFb == nullptr)
        {
            return nullptr;
        }

        return getInstance<const someip::RequiredServiceInstance*>(identifier,
                                                                   interfaceName,
                                                                   comFb->requiredSomeipInstances());
    }

    /**
     * @brief Get the Ipc Provided Instance object.
     */
    const ipc::ProvidedServiceInstance* getIpcProvidedInstance(const ara::com::InstanceIdentifier& identifier,
                                                               const char* interfaceName) const
    {
        if (comFb == nullptr)
        {
            return nullptr;
        }

        return getInstance<const ipc::ProvidedServiceInstance*>(identifier,
                                                                interfaceName,
                                                                comFb->providedIpcInstances());
    }

    /**
     * @brief Get the Ipc Required Instance object.
     */
    const ipc::RequiredServiceInstance* getIpcRequiredInstance(const ara::com::InstanceIdentifier& identifier,
                                                               const char* interfaceName) const
    {
        if (comFb == nullptr)
        {
            return nullptr;
        }

        return getInstance<const ipc::RequiredServiceInstance*>(identifier,
                                                                interfaceName,
                                                                comFb->requiredIpcInstances());
    }

    /**
     * @brief Get the Dds Provided Instance object.
     */
    const aradds::ProvidedServiceInstance* getDdsProvidedInstance(const ara::com::InstanceIdentifier& identifier,
                                                                  const char* interfaceName) const
    {
        if (comFb == nullptr)
        {
            return nullptr;
        }

        return getInstance<const aradds::ProvidedServiceInstance*>(identifier,
                                                                   interfaceName,
                                                                   comFb->providedDdsInstances());
    }

    /**
     * @brief Get the Dds Required Instance object.
     */
    const aradds::RequiredServiceInstance* getDdsRequiredInstance(const ara::com::InstanceIdentifier& identifier,
                                                                  const char* interfaceName) const
    {
        if (comFb == nullptr)
        {
            return nullptr;
        }

        return getInstance<const aradds::RequiredServiceInstance*>(identifier,
                                                                   interfaceName,
                                                                   comFb->requiredDdsInstances());
    }

    /**
     * @brief Check if the specifier is known and return all matching identifiers.
     */
    ara::core::Result<ara::com::InstanceIdentifierContainer> ResolveInstanceIDs(ara::core::InstanceSpecifier modelName);

    /**
     * @brief Get the size of the connection thread pool.
     */
    uint8_t getThreadPoolSize() const
    {
        if (comFb == nullptr)
        {
            return 0U;
        }
        return comFb->threadPoolSize();
    }

private:
    /**
     * @brief Constructor.
     */
    ClientFlatConfig();

    /**
     * @brief Function used to load the client flat buffer.
     */
    void loadCfg();

    /**
     * @brief Logger
     */
    ara::log::Logger& logger_;

    /** @brief Flat buffer data. */
    std::shared_ptr<void> bufferData{nullptr};

    /** @brief Pointer to the com client root element. */
    const COMCLIENTFlatBuffer::COMCLIENTEcuCfg* comFb{nullptr};

    /**
     * @brief Template function used to get a instance pointer.
     */
    template<typename InstanceT, typename InstanceVectorT>
    const InstanceT getInstance(const ara::com::InstanceIdentifier& identifier,
                                const char* interfaceName,
                                const InstanceVectorT* instances) const
    {
        if ((!instances) || (!interfaceName))
        {
            return nullptr;
        }
        for (const auto& instance : *instances)
        {
            auto instanceId{instance->instanceId()};
            // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            auto serviceId{instance->deployment()->serviceId()};
            // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            if ((identifier.getInstanceId() == instanceId)
                && (instance->deployment()->serviceInterfaceName() != nullptr)
                && (instance->deployment()->serviceInterfaceName()->str() == interfaceName))
            {
                if (identifier.getServiceId() == ara::com::INVALID_SERVICE_ID)
                {
                    return instance;
                }
                else if (identifier.getServiceId() == serviceId)
                {
                    return instance;
                }
            }
        }
        return nullptr;
    }

    /**
     * @brief Print information for debugging purposes.
     */
    template<typename InstanceVectorT>
    void printInstances(const InstanceVectorT* instances)
    {
        if (instances)
        {
            for (const auto& instance : *instances)
            {
                printInfo(instance);
            }
        }
    }

    /**
     * @brief Print information for debugging purposes.
     */
    template<typename InstanceT>
    void printInfo(const InstanceT instance)
    {
        // coverity[NULL_RETURNS] The return value of c_str() cannot be nullptr.
        // coverity[cert_exp34_c_violation] The return value of c_str() cannot be nullptr.
        std::cout << "Service arxml path: " << instance->ruleContextKey()->c_str()
                  << " with instance Id: " << instance->instanceId()
                  << " service id: " << instance->deployment()->serviceId()
                  << " major version: " << static_cast<uint32_t>(instance->deployment()->majorVersion())
                  << " minor version: " << instance->deployment()->minorVersion() << std::endl;

        auto deployment{instance->deployment()};
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        if (deployment->events())
        {
            for (const auto& event : *deployment->events())
            {
                // coverity[NULL_RETURNS] The return value of c_str() cannot be nullptr.
                // coverity[cert_exp34_c_violation] The return value of c_str() cannot be nullptr.
                std::cout << "Event name: " << event->name()->c_str() /*<< " id: " << event->id() //WI 82222
                          << " serialization size: " << event->maxSerializationSize()
                          << " maxslotsperpublisher: " << event->maxPublisherSlots()
                          << " maxsubscriberslots: " << event->maxSubscriberSlots() << std::endl*/
                    ;
            }
        }
        if (deployment->methods())
        {
            for (const auto& method : *deployment->methods())
            {
                // coverity[NULL_RETURNS] The return value of c_str() cannot be nullptr.
                // coverity[cert_exp34_c_violation] The return value of c_str() cannot be nullptr.
                std::cout << "Method name: " << method->name()->c_str() << " id: " << method->id()
                          << " request serialization size: " << method->requestMaxSerializationSize()
                          << " response serialization size: " << method->responseMaxSerializationSize() << std::endl;
            }
        }
        if (deployment->fields())
        {
            for (const auto& field : *deployment->fields())
            {
                // coverity[NULL_RETURNS] The return value of c_str() cannot be nullptr.
                // coverity[cert_exp34_c_violation] The return value of c_str() cannot be nullptr.
                std::cout << "Field name: " << field->name()->c_str() << " has notifier: " << field->hasNotifier()
                          << " has getter : " << field->hasGetter() << " has setter: " << field->hasSetter()
                          << std::endl;
                if (field->notifier())
                {
                    const auto& notifier = field->notifier();
                    // coverity[NULL_RETURNS] The return value of c_str() cannot be nullptr.
                    // coverity[cert_exp34_c_violation] The return value of c_str() cannot be nullptr.
                    std::cout << "  >>> Notifier name: "
                              << notifier->name()->c_str() /*<< " id: " << notifier->id() //WI 82222
                              << " serialization size: " << notifier->maxSerializationSize()*/
                              << std::endl;
                }
                if (field->getter())
                {
                    const auto& getter = field->getter();
                    // coverity[NULL_RETURNS] The return value of c_str() cannot be nullptr.
                    // coverity[cert_exp34_c_violation] The return value of c_str() cannot be nullptr.
                    std::cout << "  >>> Getter name: " << getter->name()->c_str() << " id: " << getter->id()
                              << " request serialization size: " << getter->requestMaxSerializationSize()
                              << " response serialization size: " << getter->responseMaxSerializationSize()
                              << std::endl;
                }
                if (field->setter())
                {
                    const auto& setter = field->setter();
                    // coverity[NULL_RETURNS] The return value of c_str() cannot be nullptr.
                    // coverity[cert_exp34_c_violation] The return value of c_str() cannot be nullptr.
                    std::cout << "  >>> Setter name: " << setter->name()->c_str() << " id: " << setter->id()
                              << " request serialization size: " << setter->requestMaxSerializationSize()
                              << " response serialization size: " << setter->responseMaxSerializationSize()
                              << std::endl;
                }
            }
        }
    }
};
} // namespace config
} // namespace com

#endif
