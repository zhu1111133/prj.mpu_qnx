//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_TRANSPORT_MSGDISPATCHER_HPP
#define PIPC_TRANSPORT_MSGDISPATCHER_HPP

#include "DispatchEntry.hpp"
#include "Message.hpp"
#include "Port.hpp"
#include "pipc/Config.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/ErrorHandler.hpp"
#include "pipc/utils/Expect.hpp"

namespace pipc
{
namespace transport
{
namespace internal
{
/**
 * @brief Class for dispatching messages.
 *
 * The MsgDispatcher has a table with one entry per Port, which is used upon dispatch.
 * It provides APIs to register and unregister callbacks for dispatching.
 *
 * @todo
 * Clean handling of registering and unregistering to prevent race conditions:
 * - Unregister & concurrent register
 */
template<size_t NDynamic, size_t NStatic>
class MsgDispatcher
{
    /** @brief A Message up to the transport layer (to get the destination port). */
    using TransportMsg = transport::Message<protocol::Placeholder>;

public:
    /** @brief The Type of the callbacks called when receiving a message */
    using CallbackType = DispatchEntry::CallbackType;

    /** @brief Default constructor. */
    constexpr MsgDispatcher() noexcept : lastUsedPort_(static_cast<Port>(NStatic + NDynamic - 1U))
    {
    }

    /**
     * @brief Get no. of static ports.
     *
     * @return size_t The no. of available
     */
    static constexpr size_t GetStaticPorts()
    {
        return NStatic;
    }

    /**
     * @brief Register a callback and return the mapped port no.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    template<typename... TCallback>
    Port registerCbk(TCallback... callbacks)
    {
        Port port{registerCallbackFreePort(callbacks...)};
        if (port == INVALID_PORT)
        {
            // TODO: Critical error callback shall be invoked by the API caller,
            // not by the transport layer itself
            utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral, "Could not find a free port!");
        }
        return port;
    }

    /**
     * @brief Register a callback for a static port.
     *
     * Registration for static port works only once.
     * If the port has already been assigned or out of range, an error will be returned.
     *
     * @return
     *   - kOk if registration was successful
     *   - kPortInUse if the port is already occupied
     *   - kPortOutOfBounds if the port is higher than the max. allowed value
     */
    template<typename... TCallback>
    ReturnCode registerCbk(Port port, TCallback... callbacks)
    {
        if (port >= NStatic)
        {
            return ReturnCode::kPortOutOfBounds;
        }
        if (!dispatchTable_[static_cast<std::size_t>(port)].trySet(callbacks...))
        {
            return ReturnCode::kPortInUse;
        }
        return ReturnCode::kOk;
    }

    /** @brief Unregister a callback, resetting the function to nullptr. */
    void unregisterCbk(Port port)
    {
        dispatchTable_[static_cast<std::size_t>(port)].reset();
    }

    /** @brief Receive a given message and dispatch it. */
    template<typename TSocket>
    ReturnCode receive(TSocket& socket, utils::Placeholder& msg)
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        At the points where the method 'receive' is called, usually a more specific message (e.g. 'Msg<uint32_t> msg' of
        the type 'transport::Message<T>') is converted into the generic type 'utils:::Placeholder*'. This object is then
        transferred in the generic form to the method 'receive'. The reinterpret-cast from '&msg' to 'TransportMsg*'
        (transport::Message<protocol::Placeholder>*) is no problem. This is done here to be able to handle all types of
        messages.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "A more generic parameter 'msg' (with type utils::Placeholder*) is interpreted as a generic message 'transport::Message<protocol::Placeholder>*', see additional informations.", true) */
        // clang-format on
        auto& transportMsg = *reinterpret_cast<TransportMsg*>(&msg);
        Port tmp           = transportMsg.header().dstPort;
        auto port          = GetPort(tmp);
        size_t callbackIdx = (static_cast<std::size_t>(tmp) & 1U);
        if (EXPECT_UNLIKELY(port >= dispatchTable_.size()))
        {
            PIPC_LOG_ERROR() << "MsgDispatcher: Couldn't dispatch msg, port OOB: " << port;
            return ReturnCode::kTransportError;
        }
        auto& entry = dispatchTable_[static_cast<std::size_t>(port)];
        if (EXPECT_UNLIKELY(!entry(callbackIdx, socket, msg)))
        {
            // HINT:
            // Erroneous dispatches are expected, as there are unavoidable race conditions if service components
            // shut down at about the same time.
            if (!callbackIdx)
            {
                PIPC_LOG_WARN() << "MsgDispatcher: Couldn't dispatch ctrl msg to dst port: " << port;

                // For temporary debugging, activate below to get a hex dump of the msg
                // TODO: Convert without dynamic types to keep this in here
                // std::stringstream ss;
                // ss << std::hex;
                // uint8_t* data = reinterpret_cast<uint8_t*>(&msg);
                // for (size_t i = 0; i < PIPC_NETWORK_MAX_PAYLOAD_SIZE; i++)
                // {
                //     ss << std::setw(2) << std::setfill('0') << (int)data[i] << " ";
                // }
                // PIPC_LOG_DEBUG() << ss.str() ;
            }
            else
            {
                PIPC_LOG_WARN() << "MsgDispatcher: Couldn't dispatch datagram to dst port: " << port;
            }
            return ReturnCode::kTransportError;
        }
        return ReturnCode::kOk;
    }

private:
    /**
     * @brief Get the next dynamic port no.
     *
     * Utility function which takes care of a proper wrap-around.
     *
     * @param port The previous port.
     * @return Port The next port.
     */
    static Port getNextDynamicPort(Port port)
    {
        if (port >= (NDynamic + NStatic) - 1U)
        {
            port = static_cast<Port>(NStatic);
        }
        else
        {
            port++;
        }
        return port;
    }

    /**
     * @brief Try to register callbacks for a port for a new dispatch entry.
     *
     * We can re-use old ports here later. The entries' context could act as
     * a reservation mechanism with a CAS. We will also have to revisit
     * the mechanisms between set and reset to distinguish between first-time
     * usage of an entry (direct set) and re-usage (reset and then set).
     *
     * @param  callbacks The callbacks to register
     *
     * @return The port that was found and used for the registration; INVALID_PORT otherwise.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    template<typename... TCallback>
    Port registerCallbackFreePort(TCallback... callbacks)
    {
        auto lastPort    = lastUsedPort_.load(std::memory_order_relaxed);
        Port currentPort = lastPort;
        // Start with the next port that is most likely free:
        // We increment first and then check whether we can reserve
        do
        {
            currentPort = getNextDynamicPort(currentPort);
            if (dispatchTable_[static_cast<std::size_t>(currentPort)].trySet(callbacks...))
            {
                lastUsedPort_.store(currentPort, std::memory_order_relaxed);
                return currentPort;
            }
        } while (currentPort != lastPort);

        return INVALID_PORT;
    }

    /** @brief Table for message callbacks. */
    std::array<DispatchEntry, NDynamic + NStatic> dispatchTable_{};
    /** @brief The last assigned dynamic port. */
    std::atomic<Port> lastUsedPort_;
};

} // namespace internal

/** @brief The MsgDispatcher used in PIPC with default configuration. */
using MsgDispatcher = internal::MsgDispatcher<PIPC_MAX_DYNAMIC_PORTS, PIPC_MAX_STATIC_PORTS>;

} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_MSGDISPATCHER_HPP
