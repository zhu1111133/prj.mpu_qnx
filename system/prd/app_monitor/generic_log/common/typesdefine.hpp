#ifndef COMMON_TYPESDEFINE_HPP
#define COMMON_TYPESDEFINE_HPP

#include <string>
#include <future>
#include <map>
#include <vector>
#include <array>

using UInt8 = std::uint8_t; /*PRQA S 2400 ++ #RB_DEVIATION_PJ-W3_qacpp_2400*/
using Int32 = std::int32_t; /*PRQA S 2400 ++ #RB_DEVIATION_PJ-W3_qacpp_2400*/
using UInt32 = std::uint32_t; /*PRQA S 2400 ++ #RB_DEVIATION_PJ-W3_qacpp_2400*/
using UInt16 = std::uint16_t; /*PRQA S 2400 ++ #RB_DEVIATION_PJ-W3_qacpp_2400*/
using UInt64 = std::uint64_t; /*PRQA S 2400 ++ #RB_DEVIATION_PJ-W3_qacpp_2400*/
using Char = char; /*PRQA S 2400 ++ #RB_DEVIATION_PJ-W3_qacpp_2400*/
using Bool = bool; /*PRQA S 2400 ++ #RB_DEVIATION_PJ-W3_qacpp_2400*/

using String = std::string; /*PRQA S 2400 ++ #RB_DEVIATION_PJ-W3_qacpp_2400*/

template <typename K, typename V>
using Map = std::map<K, V>;

template <typename T>
using Vector = std::vector<T>;

template <typename T, std::size_t N>
using Array = std::array<T, N>;

#endif  //COMMON_TYPESDEFINE_HPP
