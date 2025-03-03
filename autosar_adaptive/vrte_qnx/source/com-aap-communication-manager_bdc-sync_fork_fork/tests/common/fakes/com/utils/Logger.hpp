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

#ifndef COM_UTILS_LOGGER_HPP
#define COM_UTILS_LOGGER_HPP

#include "logger/AraLogLogger.hpp"
#include "pipc/utils/FixedString.hpp"

namespace com
{
namespace utils
{
inline namespace fake
{
using Logger = ::ara::log::Logger;

} // namespace fake
} // namespace utils
} // namespace com

#endif // COM_UTILS_LOGGER_HPP
