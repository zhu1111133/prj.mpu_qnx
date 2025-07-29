//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_TYPES_HPP
#define COM_TYPES_HPP

#include "ara/com/com_error_domain.h"
#include "ara/com/types.h"
#include "ara/core/promise.h"
#include "ara/core/vector.h"

/**
 * @brief Using directives & other central types.
 *
 * These using directives are meant to make our code in the com namespace more readable:
 * We use lots of the ara::com types in our interfaces, with
 * the using directives we don't have to keep mentioning the
 * full namespaces.
 * The same applies for all commonly used types from ara::core.
 *
 * @remark
 * This is not meant to be done for user code and will likely result in SCA warnings,
 * though we import the names only into our own vendor-specific namespace.
 */

namespace com
{
using ComErrc = ara::com::ComErrc;

template<typename T>
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a type definition, should be kept here for better readability and maintenance.
using Result = ara::core::Result<T>;
// clang-format on

template<typename T>
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a type definition, should be kept here for better readability and maintenance.
using Promise = ara::core::Promise<T>;
// clang-format on

template<typename T>
using Future = ara::core::Future<T>;

using FindServiceHandle = ara::com::FindServiceHandle;

using InstanceIdentifier = ara::com::InstanceIdentifier;

using InstanceIdentifierContainer = ara::com::InstanceIdentifierContainer;

using InstanceSpecifier = ara::core::InstanceSpecifier;

using NetworkBindingEnum = ara::com::NetworkBindingEnum;

using DeploymentType = ara::com::DeploymentType;

using MethodCallProcessingMode = ara::com::MethodCallProcessingMode;

using ServiceId    = uint64_t;
using MajorVersion = uint8_t;
using MinorVersion = uint32_t;
using InstanceId   = uint32_t;

/** @brief Special value for requesting all available Instance Ids. */
static constexpr InstanceId ALL_INSTANCE_IDS{0xFFFFFFFFU};

/**
 * @brief Definition of a Service Handle.
 *
 * A generic service handle definition, which we can use to create any Proxy
 * within our middleware.
 *
 * @remark
 * {SWS_CM_EXT_00312}
 *
 * @remark
 * We require a generic definition, as our SD Runtime has a map of FindServiceHandlers
 * with template type 'HandleType'.
 * ServiceHandle is basically the same as an InstanceIdentifier, but makes its
 * protected method public, so a deployment type can be set when constructing
 * a ServiceHandle/InstanceIdentifier from the Runtime.
 *
 * @todo
 * - no clear separation for multiple deployments
 * - check ServiceHandle vs. provided instance. A service handle establishes a proxy that
 *   connect to a provided instance, might make sense to refer to that config in ServiceHandle
 */
class ServiceHandle : public InstanceIdentifier
{
public:
    /** @brief Constructor with an id, minor version and a deployment type. */
    // clang-format off
    // RULECHECKER_comment(2, 1, check_max_parameters, "Constructor of the ServiceHandle class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on
    ServiceHandle(ara::com::DeploymentType deploymentType,
                  InstanceId instanceId,
                  uint16_t serviceId,
                  uint32_t minorVersion)
        : InstanceIdentifier(instanceId, serviceId, deploymentType), minorVersion_(minorVersion)
    {
        // static_assert(sizeof(ServiceHandle) == sizeof(InstanceIdentifier),
        //               "Mem layout of ServiceHandle must match InstanceIdentifier.");
    }

    /**
     * @brief Get the underlying InstanceId.
     *
     * @todo
     * Check relationship between ServiceHandle and InstanceIdentifier.
     * Having to return a const reference means we have to store the instance id, but
     * it's not that useful.
     */
    const ara::com::InstanceIdentifier& GetInstanceId() const
    {
        return *this;
    }
    /** @brief Get minorVersion_. */
    uint32_t GetMinorVersion() const
    {
        return this->minorVersion_;
    }

private:
    /** @brief The minor version of the service instance. */
    uint32_t minorVersion_;
};

/**
 * @brief Definition of Someip Instance Identifier.
 *
 * Used so that we can instantiate more easily a Instance Identifier with SOMEIP deployment.
 */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a class to instantiate InstanceIdentifier with SOMEIP deployment, should be kept here for better readability and maintenance.
class SomeipInstanceIdentifier : public InstanceIdentifier
// clang-format on
{
public:
    SomeipInstanceIdentifier(InstanceId instanceId, uint16_t serviceId)
        : InstanceIdentifier(instanceId, serviceId, ara::com::DeploymentType::SOME_IP)
    {
    }
};

/**
 * @brief Definition of Ipc Instance Identifier.
 *
 * Used so that we can instantiate more easily a Instance Identifier with IPC deployment.
 */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a class to instantiate InstanceIdentifier with IPC deployment, should be kept here for better readability and maintenance.
class IpcInstanceIdentifier : public InstanceIdentifier
// clang-format on
{
public:
    IpcInstanceIdentifier(InstanceId instanceId, uint16_t serviceId)
        : InstanceIdentifier(instanceId, serviceId, ara::com::DeploymentType::IPC)
    {
    }
};

/**
 * @brief Definition of a generic ServiceHandleContainer.
 */
using ServiceHandleContainer = ara::com::ServiceHandleContainer<ServiceHandle>;

/**
 * @brief Definition of a generic FindServiceHandler.
 */
using FindServiceHandler = ara::com::FindServiceHandler<ServiceHandle>;

template<typename T>
using UniquePtr = ara::com::UniquePtr<T>;

template<typename T>
using Vector = ara::core::Vector<T>;

} // namespace com

#endif // COM_TYPES_HPP
