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
public:
    /** @brief Virtual destructor for proper destruction via base pointers. */
    virtual ~IRuntime() = default;

    /**
     * @brief Register a Skeleton at the Runtime.
     */
    virtual Result<void> registerSkeleton(const InstanceIdentifier& instance, const Service& serviceCfg) = 0;

    /**
     * @brief Unregister a Skeleton at the Runtime.
     */
    virtual void unregisterSkeleton(const InstanceIdentifier& instance, const Service& serviceCfg) = 0;

    /**
     * @brief Register a Proxy at the Runtime.
     */
    virtual Result<void> registerProxy(const InstanceIdentifier& instance, const Service& serviceCfg) = 0;

    /**
     * @brief Start offering a Service.
     */
    virtual void offerService(const InstanceIdentifier& instance, const Service& serviceCfg) = 0;

    /**
     * @brief Stop offering a Service.
     */
    virtual void stopOfferService(const InstanceIdentifier& instance, const Service& serviceCfg) = 0;

    /**
     * @brief Request the Runtime to get available Service Instances.
     */
    virtual Result<ServiceHandleContainer> findService(const InstanceIdentifier& instance, const Service& serviceCfg) = 0;

    /**
     * @brief Request the Runtime to get available Service Instances.
     */
    virtual Result<ServiceHandleContainer> findService(const InstanceSpecifier& specifier, const Service& serviceCfg) = 0;

    /**
     * @brief Request the Runtime to get available Service Instances and availability updates.
     */
    virtual Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                                       const InstanceIdentifier& instance,
                                                       const Service& serviceCfg)
        = 0;

    /**
     * @brief Request the Runtime to get available Service Instances and availability updates.
     */
    virtual Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                                       const InstanceSpecifier& specifier,
                                                       const Service& serviceCfg)
        = 0;

    /**
     * @brief Stop availability updates for the given findServiceHandle.
     */
    virtual void stopFindService(FindServiceHandle findServiceHandle) = 0;
};

} // namespace sd
} // namespace com

#endif // COM_SD_IRUNTIME_HPP
