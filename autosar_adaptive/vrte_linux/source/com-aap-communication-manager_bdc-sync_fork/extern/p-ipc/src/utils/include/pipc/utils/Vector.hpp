/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_UTILS_VECTOR_HPP
#define PIPC_UTILS_VECTOR_HPP

#include <vector>

namespace pipc
{
namespace utils
{
/**
 * @brief Vector with variable size capacity.
 *
 * @remark
 * We cannot use the VFC vector implementation as of now, because it
 * supports neither emplacing nor move semantics.
 *
 * For example:
 * If we try to erase an element from a vector with elements, which are not
 * copy-assignable, the code will fail!
 *
 */
template<typename T>
using Vector = std::vector<T>;

} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_VECTOR_HPP
