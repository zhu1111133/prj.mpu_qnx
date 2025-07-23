//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2025 ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SD_ICLIENT_HPP
#define COM_SD_ICLIENT_HPP

#include "Service.hpp"
#include "com/Types.hpp"
#include "config/Service.hpp"

#include <cstdint>

namespace com
{
namespace sd
{
/**
 * @brief Interface for SD Client
 *
 * The IClient interface provides interface to Runtime,
 * which is required to do the service discovery.
 */
class IClient
{
protected:
    /** @brief Default Contructor.
     * Protected constructor to prevent instantiation of this abstract class
     */
    IClient() = default;

public:
    /** @brief Copy constructor is not allowed. */
    IClient(const IClient&) = delete;
    /** @brief Move constructor is not allowed. */
    IClient(IClient&&) = delete;

    /** @brief Virtual destructor for proper destruction via base pointers. */
    virtual ~IClient() = default;

    /** 
     * @brief Client initial and register itself.
     */
    virtual void doRegistration() = 0;
    /** 
     * @brief Client unregister and cleanup itself.
     */
    virtual void doUnregistration() = 0;

    /**
     * @brief Register a Skeleton.
     */
    virtual Result<void> registerSkeleton(const com::config::ProvidedInstance& instance) = 0;
    /**
     * @brief Unregister a Skeleton.
     */
    virtual void unregisterSkeleton(const com::config::ProvidedInstance& instance) = 0;
    /**
     * @brief Register a Proxy.
     */
    virtual Result<void> registerProxy(const com::config::RequiredInstance& instance) = 0;

    /**
     * @brief Start offering a service.
     */
    virtual void offerService(const com::config::ProvidedInstance& instance) = 0;
    /**
     * @brief Stop offering a service.
     */
    virtual void stopOfferService(const com::config::ProvidedInstance& instance) = 0;
    /**
     * @brief request to get available service Instance.
     */
    virtual Result<ServiceHandleContainer> findService(const com::config::RequiredInstance& instance) = 0;
    /**
     * @brief request to get available service Instance.
     */
    virtual Result<ServiceHandleContainer> findService(const ara::com::InstanceIdentifierContainer& instanceIdentifiers, const char* interfaceName) = 0;
    /**
     * @brief request to get available service instance by asynchronous way
     */
    virtual Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler, const com::config::RequiredInstance& instance) = 0;
    /**
     * @brief request to get available service instance by asynchronous way
     */
    virtual Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler, const ara::com::InstanceIdentifierContainer& instanceIdentifiers, const char* interfaceName) = 0;
    /**
     * @brief stop asynchronous find available service Instance.
     */
    virtual void stopFindService(FindServiceHandle findServiceHandle) = 0;

    /**
     * @brief request to do the sychronization
     */
    virtual void sdSync() = 0;

    /**
     * @brief IAM check for create a proxy
     */
    virtual Result<void> checkProxyGrant(const com::config::RequiredInstance& instance) = 0;

};

} // namespace sd
} // namespace com

#endif // COM_SD_ICLIENT_HPP
