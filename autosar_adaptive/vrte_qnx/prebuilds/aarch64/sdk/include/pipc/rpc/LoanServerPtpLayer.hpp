//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_LOANSERVERPTPLAYER_HPP
#define PIPC_RPC_LOANSERVERPTPLAYER_HPP

#include "pipc/Config.hpp"
#include "pipc/loan/Debitor.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/queue/SpScQueue.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief Ptp Layer for a LoanServer.
 *
 * Incoming notification to the server's endpoint are checked by this layer
 * If a client reported StateChange::kInvalid (disconnected) this layer
 * invalidates the pending requests of that client
 *
 * @tparam MaxLoans The max. no. of loans from a client
 */
template<size_t MaxLoans = PIPC_MAX_CONCURRENT_CLIENT_REQUESTS>
class LoanServerPtpLayer : public protocol::DefaultLayer
{
private: /** @brief Type-agnostic Debitor class. */
    using Debitor = loan::Debitor<utils::Placeholder>;

public:
    /** @brief getter for debitor*/
    Debitor& getDebitor()
    {
        return debitor_;
    };

protected:
    /** @brief Debitor class with access to SamplePool.*/
    Debitor debitor_{};
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANSERVERPTPLAYER_HPP
