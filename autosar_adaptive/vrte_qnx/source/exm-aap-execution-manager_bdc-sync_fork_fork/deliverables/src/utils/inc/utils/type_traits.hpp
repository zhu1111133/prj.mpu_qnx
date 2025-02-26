//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      type_traits.hpp
/// @brief     Metaprogramming support struct to remove cv qualifiers
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    baetz

#ifndef QNX_EXM_DELIVERABLES_SRC_UTILS_INC_UTILS_TYPE_TRAITS_HPP_
#define QNX_EXM_DELIVERABLES_SRC_UTILS_INC_UTILS_TYPE_TRAITS_HPP_

#include <cstdint>
#include <cstddef>

#include <type_traits>

namespace exm
{

namespace utils
{

/// @brief Metaprogramming support struct to remove cv qualifiers.
/// Base template does not change type.
template <typename T>
struct RemoveQualifiers
{
    using type = T; ///< type of data
};

/// @brief Specialization to remove const.
template <typename T>
struct RemoveQualifiers<T const>
{
    using type = T; ///< type of data
};

/// @brief Specialization to remove volatile.
template <typename T>
struct RemoveQualifiers<T volatile>
{
    using type = T; ///< type of data
};

/// @brief Specialization to remove const volatile.
template <typename T>
struct RemoveQualifiers<T const volatile>
{
    using type = T; ///< type of data
};

/// @brief Metaprogramming helper struct to remove pointer type
template <typename T>
using RemovePointer_t = typename std::remove_pointer<T>::type;

/// @brief Metaprogramming helper struct to identify integral numbers and assign a true / false value.
/// Base template sets value to false.
template <typename T>
struct IsIntegralNumber_
{
    using type = IsIntegralNumber_<T>; ///< type of integral number
    /* RULECHECKER_comment(1, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    static constexpr bool value = false; ///< if number is integral or not
};

/// @brief Specialization to identify integer type.
template <>
struct IsIntegralNumber_<bool>
{
    using type = IsIntegralNumber_<bool>; ///< bool type of integral number
    /* RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    // coverity[autosar_cpp14_a0_1_1_violation] This variable is needed for template metaprogramming.
    static constexpr bool value = true; ///< whether the number is integral bool
};

/// @brief Specialization to identify integer type.
template <>
struct IsIntegralNumber_<char>
{
    using type = IsIntegralNumber_<char>; ///< char type of integral number
    /* RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    // coverity[autosar_cpp14_a0_1_1_violation] This variable is needed for template metaprogramming.
    static constexpr bool value = true; ///< whether the number is integral char
};

/// @brief Specialization to identify integer type.
template <>
struct IsIntegralNumber_<uint8_t>
{
    using type = IsIntegralNumber_<uint8_t>; ///< uint8 type of integral number
    /* RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    // coverity[autosar_cpp14_a0_1_1_violation] This variable is needed for template metaprogramming.
    static constexpr bool value = true; ///< whether the number is integral uint8
};

/// @brief Specialization to identify integer type.
template <>
struct IsIntegralNumber_<int8_t>
{
    using type = IsIntegralNumber_<int8_t>; ///< int8 type of integral number
    /* RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    // coverity[autosar_cpp14_a0_1_1_violation] This variable is needed for template metaprogramming.
    static constexpr bool value = true; ///< whether the number is integral int8
};

/// @brief Specialization to identify integer type.
template <>
struct IsIntegralNumber_<uint16_t>
{
    using type = IsIntegralNumber_<uint16_t>; ///< uint16 type of integral number
    /* RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    // coverity[autosar_cpp14_a0_1_1_violation] This variable is needed for template metaprogramming.
    static constexpr bool value = true; ///< whether the number is integral uint16
};

/// @brief Specialization to identify integer type.
template <>
struct IsIntegralNumber_<int16_t>
{
    using type = IsIntegralNumber_<int16_t>; ///< int16 type of integral number
    /* RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    // coverity[autosar_cpp14_a0_1_1_violation] This variable is needed for template metaprogramming.
    static constexpr bool value = true; ///< whether the number is integral int16
};

/// @brief Specialization to identify integer type.
template <>
struct IsIntegralNumber_<uint32_t>
{
    using type = IsIntegralNumber_<uint32_t>; ///< uint32 type of integral number
    /* RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    // coverity[autosar_cpp14_a0_1_1_violation] This variable is needed for template metaprogramming.
    static constexpr bool value = true; ///< whether the number is integral uint32
};

/// @brief Specialization to identify integer type.
template <>
struct IsIntegralNumber_<int32_t>
{
    using type = IsIntegralNumber_<int32_t>; ///< int32 type of integral number
    /* RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    // coverity[autosar_cpp14_a0_1_1_violation] This variable is needed for template metaprogramming.
    static constexpr bool value = true; ///< whether the number is integral int32
};

/// @brief Specialization to identify integer type.

template <>
struct IsIntegralNumber_<uint64_t>
{
    using type = IsIntegralNumber_<uint64_t>; ///< uint64 type of integral number
    /* RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    // coverity[autosar_cpp14_a0_1_1_violation] This variable is needed for template metaprogramming.
    static constexpr bool value = true; ///< whether the number is integral uint64
};

/// @brief Specialization to identify integer type.

template <>
struct IsIntegralNumber_<int64_t>
{
    using type = IsIntegralNumber_<int64_t>; ///< int64 type of integral number
    /* RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    // coverity[autosar_cpp14_a0_1_1_violation] This variable is needed for template metaprogramming.
    static constexpr bool value = true; ///< whether the number is integral int64
};

/// @brief User side metaprogramming struct to identify integral numbers.
/// Makes use of IsIntegralNumber_ helper.

template <typename T>
struct IsIntegralNumber : public IsIntegralNumber_<typename RemoveQualifiers<T>::type>::type
{
};

/// @brief Metaprogramming class to identify derived classes.
/// Makes use of function overloading resolution and different type sizes to
/// test if sub is derived from base.
/// The enum value Is is true if sub is derived from base, and false else.

template <typename sub, typename base>
class IsDerivedFrom
{
private:
    class No
    {
    };
    ///@brief To check if sub is derived from base
    class Yes
    {
        No no[3]{}; ///< array of object of empty class
    };

    static Yes Test(base*); ///< member function to test is sub is derived
    static No Test(...); ///< member function for non derived sub           // PRQA S 2012 # This is only done at a type-level and it does
                         ///< not matter if a short is cast to an int because it would still choose the same overload (which is the only
                         ///< thing that matters in this specific case)
public:
    /// @brief Is true if sub is derived from base, and false else.
    enum class BaseSubCompare
    {
        Is = sizeof(Test(static_cast<sub*>(0))) == sizeof(Yes)
    };
};

/// @brief Metaprogramming class to enable a certain template specialization if the first template parameter is true.
/// Default template is for false and will not be used as it does not define type.

template <bool, typename T = void>
struct EnableIf
{
};

/// @brief Partial specialization for true.

template <typename T>
struct EnableIf<true, T>
{
    using type = T; ///< data of given type
};

/// @brief Metaprogramming element to get the underlying integer type of an enum.
/// WARNING: The struct makes use of the built-in call
/// __underlying_type. If something else than an enum is
/// taken as T, a compile-time error is produced.
/// @return The underlying integer type of an enum

template <typename T>
struct UnderlyingType
{
    using type = __underlying_type(T); ///< type of enum
};

/// @brief Metaprogramming element to determine if a type T is an enum type.
/// WARNING: Makes use of the built-in call __is_enum() to do the actual work.

template <typename T>
struct IsEnum
{
    /* RULECHECKER_comment(1, 1, check_single_use_pod_variable, "This variable is needed for template metaprogramming.", true); */
    static constexpr bool value = __is_enum(T); ///< Is enum check result
};

/// @brief Aligned storage helper struct for <Len> no. of Bytes and <Align> alignment
/// If no alignment is specified, derive the system's default from size_t
template <size_t Len, size_t Align = alignof(size_t)>
struct AlignedStorage
{
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "wi 45913 - The coding rule mentions a constructor of a class,
     * not mentioning struct.", false); */
    struct type
    {
        alignas(Align) uint8_t data[Len];
    };
};

/// @brief Aligned storage helper struct for <Len> no. of Bytes and <Align> alignment
/// Typedef wrapper
template <size_t Len, size_t Align = alignof(size_t)>
using AlignedStorage_t = typename AlignedStorage<Len, Align>::type;

} // namespace utils

} // namespace exm

#endif // QNX_EXM_DELIVERABLES_SRC_UTILS_INC_UTILS_TYPE_TRAITS_HPP_
