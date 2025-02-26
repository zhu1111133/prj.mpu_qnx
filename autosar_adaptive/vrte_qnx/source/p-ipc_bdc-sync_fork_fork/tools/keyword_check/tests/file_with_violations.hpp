//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef FILE_WITH_KEYWORD_VIOLATIONS_HPP
#define FILE_WITH_KEYWORD_VIOLATIONS_HPP

#include <cstdlib>
#include <exception>
#include <stdexcept>

namespace n1
{
namespace n2
{
namespace psx
{
void abort();
}

/// @brief The following lines are expected to cause keyword violations
void violations()
{
    std::abort();
    psx::abort();
    std::terminate();
    throw std::runtime_error("Error");
    throw int(42);
    throw 5;
    throw new int(1024);
}

/// @brief The following lines are expected to cause no keyword violations
void suppressed_violations()
{
    // keyword-check-suppress
    std::terminate();
    std::abort(); // keyword-check-suppress
}

} // namespace n2
} // namespace n1

#endif // FILE_WITH_KEYWORD_VIOLATIONS_HPP
