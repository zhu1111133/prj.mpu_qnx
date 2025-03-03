#ifndef PIPC_UTILS_FASTSEMAPHORE_HPP
#define PIPC_UTILS_FASTSEMAPHORE_HPP

#include "mocks/pipc/utils/Mock_FastSemaphore.hpp"

namespace pipc
{
namespace utils
{
inline namespace mockin
{
using FastSemaphore = mock::Mock_FastSemaphore;
}
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_FASTSEMAPHORE_HPP
