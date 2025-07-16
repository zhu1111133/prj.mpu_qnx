/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
