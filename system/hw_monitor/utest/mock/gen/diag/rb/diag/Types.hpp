#ifndef COM_TYPES_HPP
#define COM_TYPES_HPP

// #include "ara/com/com_error_domain.h"
// #include "ara/com/types.h"
// #include "ara/core/promise.h"
// #include "ara/core/vector.h"
#include "ara/com/mock_instanceidentifier.h"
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
namespace ara
{
namespace com
{
	
enum class DeploymentType  : std::uint8_t
{
	off,
	on
};

}
}

namespace com
{
// using ComErrc = ara::com::ComErrc;

// template<typename T>
// using Result = ara::core::Result<T>;

/**
 * @brief Identifier for a triggered FindService request.
 *
 * This identifier is needed to later cancel the FindService request.
 */
// using FindServiceId = uint16_t;

// template<typename T>
// using Promise = ara::core::Promise<T>;

// template<typename T>
// using Future = ara::core::Future<T>;

// using FindServiceHandle = ara::com::FindServiceHandle;

 using InstanceIdentifier = ara::com::InstanceIdentifier;

// using InstanceIdentifierContainer = ara::com::InstanceIdentifierContainer;

// using InstanceSpecifier = ara::core::InstanceSpecifier;

// using NetworkBindingEnum = ara::com::NetworkBindingEnum;

 using DeploymentType = ara::com::DeploymentType;

// using MethodCallProcessingMode = ara::com::MethodCallProcessingMode;

class ServiceHandle;
static inline uint32_t GetMinorVersion(const ServiceHandle& serviceHandle);

/**
 * @brief Definition of a Service Handle.
 *
 * A generic service handle definition, which we can use to create any Proxy
 * within our middleware.
 *
 * @remark
 * {SWS_CM_00312}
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
    friend uint32_t GetMinorVersion(const ServiceHandle& serviceHandle);

public:
    /** @brief Constructor with an id, minor version and a deployment type. */
    ServiceHandle(ara::com::DeploymentType deploymentType, uint32_t instanceId, uint32_t minorVersion)
        : InstanceIdentifier(instanceId, deploymentType), minorVersion_(minorVersion)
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

private:
    /** @brief The minor version of the service instance. */
    uint32_t minorVersion_;
};

/**
 * @brief Get the minor version of a service handle.
 *
 * Static function which is not part of ServiceHandle to obfuscate this from users.
 * This is an implementation detail and shall not be mistaken as public API of
 * ServiceHandle.
 *
 * @param serviceHandle The service handle.
 * @return uint32_t Minor version.
 */
static inline uint32_t GetMinorVersion(const ServiceHandle& serviceHandle)
{
    return serviceHandle.minorVersion_;
}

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
