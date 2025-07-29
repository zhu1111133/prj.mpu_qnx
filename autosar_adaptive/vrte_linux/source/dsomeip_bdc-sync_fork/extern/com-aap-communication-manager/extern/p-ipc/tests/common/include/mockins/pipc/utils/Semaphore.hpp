#ifndef PIPC_UTILS_SEMAPHORE_HPP
#define PIPC_UTILS_SEMAPHORE_HPP

#include "mocks/pipc/utils/Mock_Semaphore.hpp"

namespace pipc
{
namespace utils
{
inline namespace mockin
{
using Semaphore = mock::Mock_Semaphore;
}
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_SEMAPHORE_HPP
