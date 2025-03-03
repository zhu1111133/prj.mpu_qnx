/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SD_IRUNTIME_HPP
#define COM_SD_IRUNTIME_HPP

#include "Service.hpp"
#include "com/Types.hpp"
#include "config/Service.hpp"

namespace com
{
namespace sd
{
/**
 * @brief Interface for a Runtime supporting AUTOSAR Service Discovery.
 *
 * The IRuntime interface provides callbacks for Proxies and Skeletons,
 * which are required to support Service Discovery.
 */
class IRuntime
{
protected:
    /** @brief Default constructor. */
    IRuntime() = default;

public:
    /** @brief Copy constructor not allowed. */
    IRuntime(const IRuntime&) = delete;

    /** @brief Move constructor not allowed. */
    IRuntime(IRuntime&&) = delete;

    /** @brief Virtual destructor for proper destruction via base pointers. */
    virtual ~IRuntime() = default;

    /** @brief Copy assignment operator not allowed. */
    IRuntime& operator=(const IRuntime&) = delete;

    /** @brief Move assignment operator not allowed. */
    IRuntime& operator=(IRuntime&&) = delete;

    /**
     * @brief Register a Skeleton at the Runtime.
     */
    virtual Result<void> registerSkeleton(const com::config::ProvidedInstance& instance) = 0;

    /**
     * @brief Unregister a Skeleton at the Runtime.
     */
    virtual void unregisterSkeleton(const com::config::ProvidedInstance& instance) = 0;

    /**
     * @brief Register a Proxy at the Runtime.
     */
    virtual Result<void> registerProxy(const com::config::RequiredInstance& instance) = 0;

    /**
     * @brief Start offering a Service.
     */
    virtual void offerService(const com::config::ProvidedInstance& instance) = 0;

    /**
     * @brief Stop offering a Service.
     */
    virtual void stopOfferService(const com::config::ProvidedInstance& instance) = 0;

    /**
     * @brief IAM check for creating a Proxy.
     */
    virtual Result<void> checkProxyGrant(const com::config::RequiredInstance& instance) = 0;

    /**
     * @brief Request the Runtime to get available Service Instances.
     */
    virtual Result<ServiceHandleContainer> findService(const com::config::RequiredInstance& instance) = 0;

    /**
     * @brief Request the Runtime to get available Service Instances.
     */
    virtual Result<ServiceHandleContainer> findService(const InstanceSpecifier& specifier, const char* interfaceName) = 0;

    /**
     * @brief Request the Runtime to get available Service Instances and availability updates.
     */
    virtual Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                                       const com::config::RequiredInstance& instance)
        = 0;

    /**
     * @brief Request the Runtime to get available Service Instances and availability updates.
     */
    virtual Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                                       const InstanceSpecifier& specifier,
                                                       const char* interfaceName)
        = 0;

    /**
     * @brief Stop availability updates for the given findServiceHandle.
     */
    virtual void stopFindService(FindServiceHandle findServiceHandle) = 0;
};

} // namespace sd
} // namespace com

#endif // COM_SD_IRUNTIME_HPP
