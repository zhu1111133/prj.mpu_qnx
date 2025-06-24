//==================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef COM_UTILS_APPLY_HPP
#define COM_UTILS_APPLY_HPP

#include <cstddef>
#include <utility>

namespace com
{
namespace utils
{
/**
 * @brief Type trait to check whether a tuple is empty.
 *
 * A tuple is considered empty if has no types or only a void type.
 *
 * @tparam Tuple The type of the tuple.
 * @tparam N The tuple's size.
 *
 * @todo
 * Remove specialization for tuple<void> after method binding refactoring
 * (PWI 31671).
 */
template<typename Tuple, size_t N = std::tuple_size<Tuple>::value>
struct IsEmptyTuple
{
    using Type = std::false_type;
};
template<typename Tuple>
struct IsEmptyTuple<Tuple, 0>
{
    using Type = std::true_type;
};
template<typename Tuple>
struct IsEmptyTuple<Tuple, 1>
{
    using Type = std::is_void<typename std::tuple_element<0, Tuple>::type>;
};

} // namespace utils
} // namespace com

#endif // COM_UTILS_APPLY_HPP
