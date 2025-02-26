/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LOAN_DEBITOR_HPP
#define PIPC_LOAN_DEBITOR_HPP

#include "mocks/pipc/loan/Mock_Debitor.hpp"

namespace pipc
{
namespace loan
{
inline namespace mockin
{
template<typename T, size_t NLength>
using Debitor = mock::Mock_Debitor<T, NLength>;

} // namespace mockin
} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_DEBITOR_HPP
