/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_PERSISTENCY_HELPER_H_
#define UTILS_PERSISTENCY_HELPER_H_

namespace utils
{
/// @brief Calls abort if ara::per is not initialized
void
AbortIfPersistencyNotInitialized();
}  // namespace utils

#endif  // UTILS_PERSISTENCY_HELPER_H_
