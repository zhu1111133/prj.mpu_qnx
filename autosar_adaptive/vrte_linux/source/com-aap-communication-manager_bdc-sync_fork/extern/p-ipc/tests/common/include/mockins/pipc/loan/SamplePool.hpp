/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_LOAN_SAMPLEPOOL_HPP
#define PIPC_LOAN_SAMPLEPOOL_HPP

#include "mocks/pipc/loan/Mock_SamplePool.hpp"

namespace pipc
{
namespace loan
{
template<typename T, size_t NLength>
using SamplePool = mock::Mock_SamplePool<T, NLength>;

} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_SAMPLEPOOL_HPP
