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

#ifndef PIPC_SA_E2E_INTEGRALWRAPPER_HPP
#define PIPC_SA_E2E_INTEGRALWRAPPER_HPP

#include "Trusted.hpp"
#include "internal/IntegralInverseProtected.hpp"
#include "internal/IntegralUnprotected.hpp"

namespace pipc_sa
{
namespace e2e
{
/**
 * @brief Wrapper to select a trusted or untrusted Integral type.
 *
 * Trusted means the integral is used as-is, while untrusted
 * protects it via inverse redundant storage.
 */
template<typename T, E2EProtection T2, typename T3 = void>
struct IntegralWrapper;

template<typename T>
struct IntegralWrapper<T, E2EProtection::kNone>
{
    using type = IntegralUnprotected<T>;
};

template<typename T>
struct IntegralWrapper<T, E2EProtection::kInverse>
{
    using type = IntegralInverseProtected<T>;
};

} // namespace e2e
} // namespace pipc_sa

#endif // PIPC_SA_E2E_INTEGRALWRAPPER_HPP
