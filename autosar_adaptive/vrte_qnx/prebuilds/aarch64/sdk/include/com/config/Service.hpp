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

#ifndef COM_CONFIG_SERVICE_INSTANCES_HPP
#define COM_CONFIG_SERVICE_INSTANCES_HPP

#include "ara/core/variant.h"
#include "com/Config.hpp"
#include "com/ErrorHandler.hpp"
#include "config/ClientFlatConfig.hpp"
#include "dds/Service.hpp"
#include "implicit/Service.hpp"
#include "ipc/Service.hpp"
#include "pipc/utils/ErrorHandler.hpp"
#include "pipc/utils/FixedString.hpp"
#include "someip/Service.hpp"

namespace com
{
namespace config
{
/**
 * @brief Variant index.
 */
enum class VariantIndex
{
    kImplicit,
    kIpc,
    kSomeip,
    kDds
};

/** @brief Variant of Provided Instance types. */
using ProvidedInstance = ara::core::Variant<const implicit::ProvidedServiceInstance*,
                                            const ipc::ProvidedServiceInstance*,
                                            const someip::ProvidedServiceInstance*,
                                            const aradds::ProvidedServiceInstance*>;
/** @brief Variant of Required Instance types. */
using RequiredInstance = ara::core::Variant<const implicit::RequiredServiceInstance*,
                                            const ipc::RequiredServiceInstance*,
                                            const someip::RequiredServiceInstance*,
                                            const aradds::RequiredServiceInstance*>;

class Service
{
public:
    /**
     * @brief Returns a ProvidedInstance variant, which is constructed based on the InstanceIdentifier deployment type.
     */
    // Rationale for autosar_cpp14_a0_1_3_violation: This function is used by functions in the generated code which
    // depends on the user configuration. Thus the checker tool can not determine that this function is used.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] used by generated code. Refer to the extended rational in code.
    static inline ProvidedInstance GetProvidedInstance(const ara::com::InstanceIdentifier& identifier,
                                                       const implicit::ProvidedServiceInstance& implicitInstance)
    {
        ProvidedInstance providedInstance;
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto interfaceName{implicitInstance.deployment()->serviceInterfaceName()->c_str()};
        switch (identifier.getDeploymentType())
        {
        case ara::com::DeploymentType::IMPLICIT:
            providedInstance.emplace<const implicit::ProvidedServiceInstance*>(&implicitInstance);
            break;
        case ara::com::DeploymentType::IPC:
            providedInstance.emplace<const ipc::ProvidedServiceInstance*>(
                ClientFlatConfig::GetInstance().getIpcProvidedInstance(identifier, interfaceName));
            break;
        case ara::com::DeploymentType::SOME_IP:
            providedInstance.emplace<const someip::ProvidedServiceInstance*>(
                ClientFlatConfig::GetInstance().getSomeipProvidedInstance(identifier, interfaceName));
            break;
        case ara::com::DeploymentType::DDS:
            providedInstance.emplace<const aradds::ProvidedServiceInstance*>(
                ClientFlatConfig::GetInstance().getDdsProvidedInstance(identifier, interfaceName));
            break;
        case ara::com::DeploymentType::RESERVED:
        default:
            // This should never happen
            ErrorHandler::CriticalError(ara::com::MakeErrorCode(ComErrc::kNetworkBindingFailure));
        }
        return providedInstance;
    }

    /**
     * @brief Returns a RequiredInstance variant, which is constructed based on the InstanceIdentifier deployment type.
     */
    // Rationale for autosar_cpp14_a0_1_3_violation: This function is used by functions in the generated code which
    // depends on the user configuration. Thus the checker tool can not determine that this function is used.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] used by generated code. Refer to the extended rational in code.
    static inline RequiredInstance GetRequiredInstance(const ara::com::InstanceIdentifier& identifier,
                                                       const implicit::RequiredServiceInstance& implicitInstance)
    {
        RequiredInstance requiredInstance;
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto interfaceName{implicitInstance.deployment()->serviceInterfaceName()->c_str()};
        switch (identifier.getDeploymentType())
        {
        case ara::com::DeploymentType::IMPLICIT:
            requiredInstance.emplace<const implicit::RequiredServiceInstance*>(&implicitInstance);
            break;
        case ara::com::DeploymentType::IPC:
            requiredInstance.emplace<const ipc::RequiredServiceInstance*>(
                ClientFlatConfig::GetInstance().getIpcRequiredInstance(identifier, interfaceName));
            break;
        case ara::com::DeploymentType::SOME_IP:
            requiredInstance.emplace<const someip::RequiredServiceInstance*>(
                ClientFlatConfig::GetInstance().getSomeipRequiredInstance(identifier, interfaceName));
            break;
        case ara::com::DeploymentType::DDS:
            requiredInstance.emplace<const aradds::RequiredServiceInstance*>(
                ClientFlatConfig::GetInstance().getDdsRequiredInstance(identifier, interfaceName));
            break;
        case ara::com::DeploymentType::RESERVED:
        default:
            // This should never happen
            ErrorHandler::CriticalError(ara::com::MakeErrorCode(ComErrc::kNetworkBindingFailure));
        }
        return requiredInstance;
    }

    /**
     * @brief Checks that provided instance is valid in terms of that the instance can be found in the configuration.
     */
    // Rationale for autosar_cpp14_a0_1_3_violation: This function is used by functions in the generated code which
    // depends on the user configuration. Thus the checker tool can not determine that this function is used.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] used by generated code. Refer to the extended rational in code.
    static inline bool isValid(ProvidedInstance instance)
    {
        switch (static_cast<config::VariantIndex>(instance.index()))
        {
        case config::VariantIndex::kImplicit:
            return checkNullPtr(ara::core::get<const ::com::config::implicit::ProvidedServiceInstance*>(instance));
        case config::VariantIndex::kIpc:
            return checkNullPtr(ara::core::get<const ::com::config::ipc::ProvidedServiceInstance*>(instance));
        case config::VariantIndex::kSomeip:
            return checkNullPtr(ara::core::get<const ::com::config::someip::ProvidedServiceInstance*>(instance));
        case config::VariantIndex::kDds:
            return checkNullPtr(ara::core::get<const ::com::config::aradds::ProvidedServiceInstance*>(instance));
        default:
            // Should never happen.
            return false;
        }
    }

    /**
     * @brief Checks that required instance is valid in terms of that the instance can be found in the configuration.
     */
    // Rationale for autosar_cpp14_a0_1_3_violation: This function is used by functions in the generated code which
    // depends on the user configuration. Thus the checker tool can not determine that this function is used.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] used by generated code. Refer to the extended rational in code.
    static inline bool isValid(RequiredInstance instance)
    {
        switch (static_cast<config::VariantIndex>(instance.index()))
        {
        case config::VariantIndex::kImplicit:
            return checkNullPtr(ara::core::get<const ::com::config::implicit::RequiredServiceInstance*>(instance));
        case config::VariantIndex::kIpc:
            return checkNullPtr(ara::core::get<const ::com::config::ipc::RequiredServiceInstance*>(instance));
        case config::VariantIndex::kSomeip:
            return checkNullPtr(ara::core::get<const ::com::config::someip::RequiredServiceInstance*>(instance));
        case config::VariantIndex::kDds:
            return checkNullPtr(ara::core::get<const ::com::config::aradds::RequiredServiceInstance*>(instance));
        default:
            return false;
        }
    }

    /**
     * @brief Templated function to get an event from the events list with the name.
     */
    template<typename EventCfgT, typename EventT>
    static const EventCfgT* GetEvent(const EventT* events, const char* name)
    {
        for (const auto& event : *events)
        {
            if ((event->name()->c_str() != nullptr) && strcmp(event->name()->c_str(), name) == 0)
            {
                return static_cast<const EventCfgT*>(event);
            }
        }

        static constexpr const char CONFIG_FOR_EVENT[] = "Configuration for event '";
        static constexpr const char IS_MISSING[]       = "' is missing";

        pipc::utils::FixedString<sizeof(CONFIG_FOR_EVENT) - 1U + MAX_SHORT_NAME_LENGTH + sizeof(IS_MISSING) - 1U> msg;
        msg += CONFIG_FOR_EVENT;
        msg += name;
        msg += IS_MISSING;
        ErrorHandler::CriticalError(msg.data());
    }

    /**
     * @brief Templated function to get a method from the methods list with the name.
     */
    template<typename MethodCfgT, typename MethodT>
    static const MethodCfgT* GetMethod(const MethodT* methods, const char* name)
    {
        for (const auto& method : *methods)
        {
            if ((method->name()->c_str() != nullptr) && strcmp(method->name()->c_str(), name) == 0)
            {
                return static_cast<const MethodCfgT*>(method);
            }
        }

        static constexpr const char CONFIG_FOR_METHOD[] = "Configuration for method '";
        static constexpr const char IS_MISSING[]        = "' is missing";

        pipc::utils::FixedString<sizeof(CONFIG_FOR_METHOD) - 1U + MAX_SHORT_NAME_LENGTH + sizeof(IS_MISSING) - 1U> msg;
        msg += CONFIG_FOR_METHOD;
        msg += name;
        msg += IS_MISSING;
        ErrorHandler::CriticalError(msg.data());
    }

    /**
     * @brief Templated function to get a field from the fields list with the name.
     */
    template<typename FieldCfgT, typename FieldT>
    static const FieldCfgT* GetField(const FieldT* fields, const char* name)
    {
        for (const auto& field : *fields)
        {
            if ((field->name()->c_str() != nullptr) && strcmp(field->name()->c_str(), name) == 0)
            {
                return static_cast<const FieldCfgT*>(field);
            }
        }

        static constexpr const char CONFIG_FOR_FIELD[] = "Configuration for field '";
        static constexpr const char IS_MISSING[]       = "' is missing";

        pipc::utils::FixedString<sizeof(CONFIG_FOR_FIELD) - 1U + MAX_SHORT_NAME_LENGTH + sizeof(IS_MISSING) - 1U> msg;
        msg += CONFIG_FOR_FIELD;
        msg += name;
        msg += IS_MISSING;
        ErrorHandler::CriticalError(msg.data());
    }

    /**
     * @brief Get the Versioned Instance Id object based on the instance information.
     */
    // RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true)
    template<typename ServiceInstanceT>
    static VersionedInstanceId GetVersionedInstanceId(const ServiceInstanceT& instance)
    {
        auto instanceId{instance.instanceId()};
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto minorVersion{instance.deployment()->minorVersion()};
        return VersionedInstanceId{instanceId, minorVersion};
    }

    /**
     * @brief Get the Required Versioned Instance Id object based on the instance information.
     */
    // RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true)
    template<typename ServiceInstanceT>
    static RequiredVersionedInstanceId GetRequiredVersionedInstanceId(const ServiceInstanceT& instance)
    {
        auto instanceId{instance.instanceId()};
        auto requiredMinVersion{instance.requiredMinVersion()};
        auto minimumMinorVersionFlag{instance.minimumMinorVersionFlag()};
        return RequiredVersionedInstanceId{instanceId, requiredMinVersion, minimumMinorVersionFlag};
    }

    /**
     * @brief Get the Versioned Service Id object based on the instance information.
     */
    // RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true)
    template<typename ServiceInstanceT>
    static VersionedServiceId GetVersionedServiceId(const ServiceInstanceT& instance)
    {
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto serviceId{instance.deployment()->serviceId()};
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto majorVersion{instance.deployment()->majorVersion()};
        return VersionedServiceId{serviceId, majorVersion};
    }

    /**
     * @brief Get the Deployment Context object based on the instance information.
     */
    // RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true)
    template<typename ServiceInstanceT>
    static DeploymentContext GetDeploymentContext(const ServiceInstanceT& instance)
    {
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto interfaceName{instance.deployment()->serviceInterfaceName()->c_str()};
        auto instanceId{instance.instanceId()};
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto serviceId{instance.deployment()->serviceId()};
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto majorVersion{instance.deployment()->majorVersion()};
        return DeploymentContext{interfaceName, instanceId, serviceId, majorVersion};
    }

    /**
     * @brief Returns True if the Provided instance has methods with e2e protection.
     */
    // Rationale for autosar_cpp14_a0_1_3_violation: This function is used by functions in the generated code which
    // depends on the user configuration. Thus the checker tool can not determine that this function is used.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] used by generated code. Refer to the extended rational in code.
    static inline bool HasE2EMethods(const ProvidedInstance& instance)
    {
        switch (static_cast<config::VariantIndex>(instance.index()))
        {
        case config::VariantIndex::kSomeip:
        {
            auto providedInstance{ara::core::get<const someip::ProvidedServiceInstance*>(instance)};
            if (!providedInstance->methodProtectionProps())
            {
                return false;
            }
            return providedInstance->methodProtectionProps()->size() != 0U;
        }
        case config::VariantIndex::kImplicit:
        case config::VariantIndex::kIpc:
        case config::VariantIndex::kDds:
        default:
            return false;
        }
    }

    /**
     * @brief Get the Service Identifier of the Provided Instance.
     */
    // Rationale for autosar_cpp14_a0_1_3_violation: This function is used by functions in the generated code which
    // depends on the user configuration. Thus the checker tool can not determine that this function is used.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] used by generated code. Refer to the extended rational in code.
    static inline ServiceId GetServiceIdentifier(const ProvidedInstance& instance)
    {
        switch (static_cast<config::VariantIndex>(instance.index()))
        {
        case config::VariantIndex::kSomeip:
        {
            auto providedInstance{ara::core::get<const someip::ProvidedServiceInstance*>(instance)};
            // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            return providedInstance->deployment()->serviceId();
        }
        case config::VariantIndex::kImplicit:
        {
            auto providedInstance{ara::core::get<const implicit::ProvidedServiceInstance*>(instance)};
            // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            return providedInstance->deployment()->serviceId();
        }
        case config::VariantIndex::kIpc:
        {
            auto providedInstance{ara::core::get<const ipc::ProvidedServiceInstance*>(instance)};
            // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            return providedInstance->deployment()->serviceId();
        }
        case config::VariantIndex::kDds:
        {
            auto providedInstance{ara::core::get<const aradds::ProvidedServiceInstance*>(instance)};
            // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            return providedInstance->deployment()->serviceId();
        }
        default:
            return 0UL;
        }
    }

private:
    /**
     * @brief Check that the instance is not null. If the condition is true, true is returned, otherwise false.
     */
    template<typename ServiceInstanceT>
    static inline bool checkNullPtr(ServiceInstanceT instance)
    {
        if (instance == nullptr)
        {
            return false;
        }
        return true;
    }
};

template<typename EventCfgT>
constexpr bool IsIpcEventCfg()
{
    return std::is_same<EventCfgT, implicit::Event>::value || std::is_same<EventCfgT, ipc::Event>::value;
}

template<typename MethodCfgT>
constexpr bool IsIpcMethodCfg()
{
    return std::is_same<MethodCfgT, implicit::Method>::value || std::is_same<MethodCfgT, ipc::Method>::value;
}

template<typename EventCfgT>
using EnableIfIpcEvent = typename std::enable_if<IsIpcEventCfg<EventCfgT>(), EventCfgT>::type;

template<typename EventCfgT>
using EnableIfNotIpcEvent = typename std::enable_if<!IsIpcEventCfg<EventCfgT>(), EventCfgT>::type;

template<typename MethodCfgT>
using EnableIfIpcMethod = typename std::enable_if<IsIpcMethodCfg<MethodCfgT>(), MethodCfgT>::type;

template<typename MethodCfgT>
using EnableIfNotIpcMethod = typename std::enable_if<!IsIpcMethodCfg<MethodCfgT>(), MethodCfgT>::type;

} // namespace config
} // namespace com

#endif // COM_CONFIG_SERVICE_HPP
