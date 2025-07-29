//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_CONFIG_HPP
#define COM_CONFIG_HPP

#include <cstddef>

namespace com
{
/**
 * @brief Central location for defines and typedefs
 */

/** @brief The max. no. of services at once used for service discovery. */
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t COM_MAX_SD_SERVICES{512UL};

/** @brief The max. no. of instances at once used for service discovery. */
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t COM_MAX_SD_INSTANCES{512UL};

/** @brief The max. no. of concurrent pending request and startFindService requests. */
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t COM_MAX_SD_REQUESTS{512UL};

/** @brief The max. length of a short name. */
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t MAX_SHORT_NAME_LENGTH{128UL};

/** @brief The max. number of promises that can be created during ProcessNextMethodCall(). */
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t MAX_PROCESS_NEXT_METHOD_CALL_PROMISES{64U};

} // namespace com

#endif // COM_CONFIG_HPP
