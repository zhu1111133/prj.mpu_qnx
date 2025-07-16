//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SD_GATEWAYCLIENT_HPP
#define COM_SD_GATEWAYCLIENT_HPP

#include "Client.hpp"
#include "pipc/sd/Runtime.hpp"

#include <cstdint>

namespace com
{
namespace sd
{
/**
 * @brief Implementing for ARA SD towards gateways.
 *
 * This implementation is used for managing an ARA SD client, which communicates
 * to gateways for additional deployments (e.g. Some/Ip, Dds) instead of the IPC
 * deployments. As opposed to IPC deployments, gateways are located in different
 * processes and need to be found via PIPC SD.
 *
 * This Client sits therefore between the ARA user layer and PIPC:
 * From the ARA perspective it acts as a Client providing SD services,
 * from the PIPC perspective it acts as a User App.
 */
class GatewayClient : public Client, public pipc::rte::IApp
{
public:
    using BaseClass  = Client;
    using ProviderId = pipc::session::ProviderId;

public:
    /** @brief Constructor with registration at the Runtime. */
    GatewayClient(FindServiceDispatcher& findServiceDispatcher,
                  NetworkBindingEnum binding,
                  const pipc::session::ProviderId& providerId,
                  pipc::transport::Port port,
                  pipc::rte::IRuntime& runtime = pipc::sd::Runtime::GetInstance());

    /**
     * @brief Do an unregistration at the pipc runtime.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    void doUnregistration();

    /**
     * @brief Register a skeleton.
     *
     * @param versionedServiceId
     * @param versionedInstanceId
     * @return Result<void> Whether the registration was successful.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    Result<void> registerSkeleton(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId);

    /**
     * @brief Register a proxy.
     *
     * @remark Stub for future implementations
     *
     * @param versionedServiceId
     * @param versionedInstanceId
     * @return Result<void> Whether the registration was successful.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    Result<void> registerProxy(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId);

    /**
     * @brief Request FindService with an RequiredVersionedInstanceIdContainer.
     *
     * @param versionedServiceId
     * @param requiredInstanceIds
     * @return Result<ServiceHandleContainer> Returned service handles.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    Result<ServiceHandleContainer> findService(VersionedServiceId versionedServiceId,
                                               const RequiredVersionedInstanceIdContainer& requiredInstanceIds);

    /**
     * @brief Request StartFindService with an RequiredVersionedInstanceIdContainer.
     *
     * @param findServiceHandler
     * @param versionedServiceId
     * @param requiredInstanceIds
     * @return Result<FindServiceHandle> The received find service handle.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    Result<FindServiceId> startFindService(const FindServiceHandler& findServiceHandler,
                                           VersionedServiceId versionedServiceId,
                                           const RequiredVersionedInstanceIdContainer& requiredInstanceIds);

    /** @brief Overrides of the pipc::rte::IApp interface. */
    const ProviderId& getProviderId() override;
    Port getPort() const override;
    /** @brief Get the segment size. */
    size_t getSegmentSize() const override;
    bool isProvider() override;
    void init(bool standalone = false) override;
    void onProviderOnline(Socket& socket, Port port) override;
    void onProviderOffline() override;
    void onSocketOffline(Socket& socket) override;
    /** @brief Get grant flag. This method should be used by the com-layer. */
    bool isGrantDenied() const override;
    /** @brief Set that the grant has been denied. */
    void setGrantDenied() override;

private:
    /**
     * @brief Do a registration at the pipc runtime.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    void doRegistration();

    /**
     * @brief Wait until the connection to the SD Server is established.
     *
     * This method is used for means of lazy initialization.
     * During initialization of this Client, the PIPC daemon is requested to publish information
     * about the Server's availability once available.
     *
     * Upon first requiring the Server's facilities, this function will do a timed wait
     * and abort if a timeout occurs.
     */
    void waitForConnection();

    /** @brief The pipc provider id. */
    ProviderId providerId_;
    /** @brief Flag to check whether the client is connected to the server. */
    std::atomic<bool> connected_;
    /**
     * @brief Flag to check whether this client is used.
     *
     * This flag checks whether the application depends on the functionality
     * of the gateway this client is connected to. If it is and the gateway
     * becomes offline, we are moving into an undefined state.
     *
     * @todo
     * Implement reinit capability.
     */
    bool used_;
    /** @brief IAM grant flag. */
    bool grantDenied_{false};
};

} // namespace sd
} // namespace com

#endif // COM_SD_GATEWAYCLIENT_HPP
