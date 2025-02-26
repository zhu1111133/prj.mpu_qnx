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

#ifndef PIPC_LOAN_CREDITOR_HPP
#define PIPC_LOAN_CREDITOR_HPP

#include "mocks/pipc/loan/Mock_Creditor.hpp"

namespace pipc
{
namespace loan
{
template<size_t MaxLoans>
using Creditor = mock::Mock_Creditor<MaxLoans>;

} // namespace loan
} // namespace pipc

#endif
