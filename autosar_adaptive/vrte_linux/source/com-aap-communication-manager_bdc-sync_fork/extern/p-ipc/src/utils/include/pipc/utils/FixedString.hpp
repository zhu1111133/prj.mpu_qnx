/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_UTILS_FIXEDSTRING_HPP
#define PIPC_UTILS_FIXEDSTRING_HPP

#include <string>

namespace pipc
{
namespace utils
{
/**
 * @brief String with fixed size capacity.
 *
 * Just a wrapper to std::string for now, can be adjusted later.
 *
 */
template<size_t N>
using FixedString = std::string;

} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_FIXEDSTRING_HPP
