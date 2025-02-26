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

#ifndef PIPC_LOAN_LOANMSG_HPP
#define PIPC_LOAN_LOANMSG_HPP

#include "LoanId.hpp"
#include "pipc/Config.hpp"

#include <cstdint>

namespace pipc
{
namespace loan
{
/** @brief Message with a loan (identical to LoanId). */
using LoanMsg = LoanId;

/** @brief Message with a restitute (identical to LoanId). */
using RestituteMsg = LoanId;

} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_LOANMSG_HPP
