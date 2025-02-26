/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LOAN_CREDITOR_HPP
#define PIPC_LOAN_CREDITOR_HPP

#include "mocks/pipc/loan/Mock_Creditor.hpp"

namespace pipc
{
namespace loan
{
template<size_t NLoans>
using Creditor = mock::Mock_Creditor<NLoans>;

} // namespace loan
} // namespace pipc

#endif
