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

#ifndef PIPC_LOAN_CLIENT_CONFIGURATION_HPP
#define PIPC_LOAN_CLIENT_CONFIGURATION_HPP

#include <cstddef>

namespace pipc
{
namespace loan
{
/**
 * @brief Client configuration.
 *
 * Struct used to configure a client with zero-copy messaging.
 */
struct ClientConfiguration
{
    /** @brief The size per element. */
    size_t sampleSize{};
    /** @brief The number of sample slots. */
    size_t sampleSlots{};
};

} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_CLIENT_CONFIGURATION_HPP
