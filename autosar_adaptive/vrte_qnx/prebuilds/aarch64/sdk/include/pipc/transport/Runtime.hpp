//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_TRANSPORT_RUNTIME_HPP
#define PIPC_TRANSPORT_RUNTIME_HPP

#include "MsgDispatcher.hpp"

namespace pipc
{
namespace transport
{
/**
 * @brief Runtime of PIPC transport (contains MsgDispatcher).
 *
 * The runtime contains singleton instances of all classes, which we (usually)
 * need only once.
 *
 * @todo
 * Remove the transport Runtime.
 *
 */
class Runtime final
{
private:
    /** @brief No instances of Runtime. */
    Runtime() = default;

public:
    /** @brief Copy constructor not allowed. */
    Runtime(const Runtime&) = delete;

    /** @brief Move constructor not allowed. */
    Runtime(Runtime&&) = delete;

    /** @brief Explicit destructor to comply to rule of five. */
    ~Runtime() = default;

    /** @brief Copy assignment operator not allowed. */
    Runtime& operator=(const Runtime&) = delete;

    /** @brief Move assignment operator not allowed. */
    Runtime& operator=(Runtime&&) = delete;

    /**
     * @brief Get the message dispatcher.
     *
     * @todo
     * Move the dispatcher out of this Runtime and somewhere into rte.
     *
     * @return MsgDispatcher& The dispatcher.
     */
    static MsgDispatcher& GetDispatcher();
};

} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_RUNTIME_HPP
