/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
