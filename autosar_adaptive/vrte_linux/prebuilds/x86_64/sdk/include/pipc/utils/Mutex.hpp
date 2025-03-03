/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_UTILS_MUTEX_HPP
#define PIPC_UTILS_MUTEX_HPP

#include <mutex>

namespace pipc
{
namespace utils
{
/**
 * @brief Using directive for a mutex.
 */
using Mutex = std::mutex;

} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_MUTEX_HPP
