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

#ifndef PIPC_SA_UTILS_PLACEHOLDER_HPP
#define PIPC_SA_UTILS_PLACEHOLDER_HPP

namespace pipc_sa
{
namespace utils
{
/** @brief Empty placeholder. */
struct Placeholder final
{
    /** @brief Equal operator (used mainly for testing). */
    constexpr bool operator==(Placeholder) const
    {
        return true;
    }
};

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_PLACEHOLDER_HPP
