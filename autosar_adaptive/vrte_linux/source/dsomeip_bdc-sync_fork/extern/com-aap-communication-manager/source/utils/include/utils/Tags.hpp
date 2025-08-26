/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_UTILS_TAGS_HPP
#define COM_UTILS_TAGS_HPP

namespace com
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
} // namespace com

#endif // COM_UTILS_TAGS_HPP
