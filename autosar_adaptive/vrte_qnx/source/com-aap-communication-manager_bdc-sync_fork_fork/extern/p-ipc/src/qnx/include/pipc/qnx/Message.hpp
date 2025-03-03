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

#ifndef PIPC_QNX_MESSAGE_HPP
#define PIPC_QNX_MESSAGE_HPP

#include <sys/dispatch.h>
#include <utility>

namespace pipc
{
namespace qnx
{
/**
 * @brief Definition of a message for QNX message passing.
 *
 * @remark
 * A message sent via QNX always incorporates the pulse
 * information at the beginning, even if it's not used.
 */
template<typename T>
struct Message
{
    /** @brief Constructor with forwarding arguments to the payload. */
    template<typename... Args>
    inline Message(Args&&... args) : payload(std::forward<Args>(args)...)
    {
    }

    /** @brief QNX pulse information. */
    /* RULECHECKER_comment(1, 1, check_union_object, "SCA warning triggered by standard library implementation.", true) */
    struct _pulse pulse
    {
    };
    /** @brief The typed payload. */
    T payload{};
};

/** @brief Template specialization for a pulse. */
template<>
struct Message<void>
{
    /** @brief QNX pulse information. */
    /* RULECHECKER_comment(1, 1, check_union_object, "SCA warning triggered by standard library implementation.", true) */
    struct _pulse pulse
    {
    };
};

using Pulse = Message<void>;

} // namespace qnx
} // namespace pipc

#endif // PIPC_QNX_MESSAGE_HPP
