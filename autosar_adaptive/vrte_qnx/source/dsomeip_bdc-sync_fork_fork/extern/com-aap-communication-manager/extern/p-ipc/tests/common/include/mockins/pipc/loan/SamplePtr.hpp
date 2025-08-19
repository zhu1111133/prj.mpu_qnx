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

#ifndef PIPC_LOAN_SAMPLEPTR_HPP
#define PIPC_LOAN_SAMPLEPTR_HPP

#include "mocks/pipc/loan/Mock_SamplePtr.hpp"

namespace pipc
{
namespace loan
{
inline namespace mockin
{
template<typename T>
using SamplePtr = mock::Mock_SamplePtr<T>;

} // namespace mockin
} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_SAMPLEPTR_HPP
