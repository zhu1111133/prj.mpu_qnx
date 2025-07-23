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

#ifndef PIPC_PROTOCOL_LAYER_HPP
#define PIPC_PROTOCOL_LAYER_HPP

#include "pipc/utils/StringView.hpp"

#include <array>

namespace pipc
{
namespace protocol
{
enum class LayerType : size_t
{
    kNetwork = 0,
    kTransport,
    kSession,
    kApp
};

/**
 * @brief A generic state definition.
 *
 * A layer's state can be one of...
 *  - kValid    : Fully functional (e.g. a working socket)
 *  - kInvalid  : Unusable (e.g. a broken socket or a denied
 *                connection)
 *  - kIdle     : Not valid yet and can be requested to trigger a
 *                validation (e.g. inactive session)
 *  - kBusy     : Temporarily unusable due to pending action
 *                (e.g. connection pending)
 */
enum class LayerState : uint8_t
{
    kValid = 0,
    kInvalid,
    kIdle,
    kBusy
};
/**
 * @brief A generic state change definition for notifications.
 *
 * Similar to State but without kBusy, which does not require
 * a notification.
 */
enum class LayerStateChange : uint8_t
{
    kValid = 0,
    kInvalid,
    kIdle
};

/**
 * @brief Return a string representation for LayerStateChange.
 *
 * @todo
 * Should not be static inline.
 */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used for testing.
static inline utils::StringView ToString(LayerStateChange change)
{
    static const std::array<const char*, 3> enumAsString{
        {"LayerStateChange::kValid", "LayerStateChange::kInvalid", "LayerStateChange::kIdle"}};
    return static_cast<utils::StringView>(enumAsString[static_cast<std::size_t>(change)]);
}

} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_LAYER_HPP
