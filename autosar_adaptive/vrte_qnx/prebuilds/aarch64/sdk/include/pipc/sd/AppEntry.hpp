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

#ifndef PIPC_SD_APPENTRY_HPP
#define PIPC_SD_APPENTRY_HPP

#include "pipc/rte/IApp.hpp"

#include <atomic>

namespace pipc
{
namespace sd
{
/**
 * @brief Struct used to store IApp information.
 */
struct AppEntry final
{
    /** @brief Posible entry state. */
    enum class EntryState : uint8_t
    {
        kUsed,
        kFree
    };

    /** @brief The IApp. */
    rte::IApp* app{nullptr};
    /** @brief The state of the entry. */
    EntryState state{EntryState::kFree};
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_APPENTRY_HPP
