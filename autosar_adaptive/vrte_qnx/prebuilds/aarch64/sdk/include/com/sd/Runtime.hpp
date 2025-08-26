//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2025 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SD_RUNTIME_HPP
#define COM_SD_RUNTIME_HPP

#include "IClient.hpp"
#include "ImplicitIpcClient.hpp"
#include "ExplicitIpcClient.hpp"
#include "GatewayClient.hpp"
#include "IRuntime.hpp"
#include "pipc/utils/Optional.hpp"
#include "sd/FindServiceDispatcher.hpp"
#include "sd/Service.hpp"

namespace com
{
namespace sd
{
/**
 * @brief Runtime class for ARA SD.
 *
 * This implementation is most commonly used in all ara::com User Apps.
 * It realizes the Client side of the ARA SD protocol via PIPC & PIMP Sockets.
 */
constexpr size_t NETWORK_BINDING_NUM{5UL};

class Runtime : public IRuntime
{
protected:
    /** @brief Constructor with setup of the SD Clients. */
    Runtime();

public:
    /** @brief Copy constructor not allowed. */
    Runtime(const Runtime&) = delete;

    /** @brief Move constructor not allowed. */
    Runtime(Runtime&&) = delete;

    /** @brief Destructor. */
    ~Runtime() override;

    /** @brief Copy assignment operator not allowed. */
    Runtime& operator=(const Runtime&) = delete;

    /** @brief Move assignment operator not allowed. */
    Runtime& operator=(Runtime&&) = delete;

    /**
     * @brief Returns the runtime instance.
     */
    static Runtime& GetInstance();

    /** @brief Overrides of the ARA SD IRuntime interface. */
    Result<void> registerSkeleton(const com::config::ProvidedInstance& instance) override;
    void unregisterSkeleton(const com::config::ProvidedInstance& instance) override;
    /** @brief Stub for future implementations. */
    Result<void> registerProxy(const com::config::RequiredInstance& instance) override;
    void offerService(const com::config::ProvidedInstance& instance) override;
    void stopOfferService(const com::config::ProvidedInstance& instance) override;
    Result<void> checkProxyGrant(const com::config::RequiredInstance& instance) override;
    Result<ServiceHandleContainer> findService(const com::config::RequiredInstance& instance) override;
    Result<ServiceHandleContainer> findService(const InstanceSpecifier& specifier, const char* interfaceName) override;
    Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                               const com::config::RequiredInstance& instance) override;
    Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                               const InstanceSpecifier& specifier,
                                               const char* interfaceName) override;
    void stopFindService(FindServiceHandle findServiceHandle) override;
    Result<void> setClient(const com::config::VariantIndex id, const std::shared_ptr<IClient>& client);

private:
    inline std::shared_ptr <IClient>& getClient(const com::config::VariantIndex id);

    /**
     * @brief Resolve the instance specifier to a list instance identifiers.
     *
     * Translates the instance specifier to a list of Instance identifiers.
     *
     * Returns an error if no instances were found.
     *
     * @param specifier The instance specifier.
     * @return Result<InstanceIdentifierContainer> List of Instance Identifiers or the error.
     */
    static Result<InstanceIdentifierContainer> GetAllInstanceIdentifiers(const InstanceSpecifier& specifier);

    /** @brief Dispatcher to handle calling of FindServiceHandlers. */
    FindServiceDispatcher findServiceDispatcher_;
    std::array<std::shared_ptr <IClient>, NETWORK_BINDING_NUM> clients_ptr;
};

} // namespace sd
} // namespace com

#endif // COM_SD_RUNTIME_HPP
