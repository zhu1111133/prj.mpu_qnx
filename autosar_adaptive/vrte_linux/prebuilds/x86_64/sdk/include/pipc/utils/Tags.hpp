/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_UTILS_TAGS_HPP
#define PIPC_UTILS_TAGS_HPP

namespace pipc
{
namespace utils
{
/**
 * @brief Call a function without lock.
 *
 * This tag is used to call a member function of an object
 * without locking its associated mutex.
 */
struct NoLock
{
    /** @brief Comparison operator (required for testing). */
    constexpr bool operator==(const NoLock&) const
    {
        return true;
    }
};

} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_TAGS_HPP
