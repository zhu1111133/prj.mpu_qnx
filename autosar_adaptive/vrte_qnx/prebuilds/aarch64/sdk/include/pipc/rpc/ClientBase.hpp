//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_CLIENTBASE_HPP
#define PIPC_RPC_CLIENTBASE_HPP

#include "ClientPtpLayer.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/rte/User.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief Base class for RPC Clients.
 *
 * Contains data & functionality common for all RPC clients.
 * Specifically stores a serverAvailabilityCbk in the base class,
 * which is an (optional) feature to inform the user that pending
 * requests will not be processed.
 *
 * @tparam TClientPtpLayer The app layer in the client's PtpEndpoint.
 */
template<typename TClientPtpLayer = ClientPtpLayer>
class ClientBase : public rte::User<TClientPtpLayer>
{
protected:
    using BaseClass = rte::User<TClientPtpLayer>;

    /** @brief Take over the internal constructors of rte::User. */
    using BaseClass::BaseClass;

    /** @brief Default constructor. */
    ClientBase() = default;

public:
    using ServerAvailabilityCmd = utils::Command<void(utils::Placeholder&, bool)>;

    /** @brief Copy constructor not allowed. */
    ClientBase(const ClientBase&) = delete;

    /** @brief Move constructor not allowed. */
    ClientBase(ClientBase&&) = delete;

    /** @brief Copy assignment operator not allowed. */
    ClientBase& operator=(const ClientBase&) = delete;

    /** @brief Move assignment operator not allowed. */
    ClientBase& operator=(ClientBase&&) = delete;

    /**
     * @brief Register a callback to be informed whenever the server goes offline.
     *
     * @param cbk The callback invoked when the server goes offline.
     */
    constexpr void registerServerAvailabilityCbk(ServerAvailabilityCmd cbk)
    {
        return this->getAppLayer().registerServerAvailabilityCbk(cbk);
    }

protected:
    /**
     * @brief Destructor for all RPC clients. Made protected for prohibiting deletion through reference to base class.
     *
     * In the client's destructor we need to express our desire to not connect again
     * to the session layer, otherwise we try to immediately reconnect during the deconstruction.
     */
    ~ClientBase()
    {
        this->getAppLayer().setConnectionDesired(false);
    }
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_CLIENTBASE_HPP
