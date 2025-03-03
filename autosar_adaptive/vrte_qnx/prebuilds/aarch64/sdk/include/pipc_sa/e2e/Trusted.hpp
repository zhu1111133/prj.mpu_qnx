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

#ifndef PIPC_SA_E2E_TRUSTED_HPP
#define PIPC_SA_E2E_TRUSTED_HPP

namespace pipc_sa
{
namespace e2e
{
/**
 * @brief Enum which selects the type of E2E protection.
 *
 * This enum is used in combination with storage wrappers for
 * enabling mechanisms like inverse redundant storage.
 */
enum class E2EProtection
{
    kNone = 0,
    kInverse
};

} // namespace e2e
} // namespace pipc_sa

#endif // PIPC_SA_E2E_TRUSTED_HPP
