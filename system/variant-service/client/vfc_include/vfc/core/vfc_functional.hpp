//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2006 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc/core
//          Synopsis:
//  Target system(s):
//       Compiler(s): VS7.1
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: bol3lr
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_functional.hpp $
///     $Revision: $
///     $Author: Bornmann Lutz (CC-DA/ESI5) (bol3lr) $
///     $Date:  $
///     $Locker:  $
///     $Name:  $
///     $State: in_work $
///
/// @par Review Information:
/// - Reviewed version:
/// - Type (use 'X' to mark):
///     - [ ] Formal Review
///     - [ ] Walkthrough
///     - [ ] Inspection
/// - State including date (DD.MM.YYYY)
///     - [--.--.----] Preparation
///     - [--.--.----] Review audit
///     - [--.--.----] Integration of findings
///     - [--.--.----] Test
///     - [--.--.----] Verification of integration of findings
///     - [--.--.----] Review release
/// - Responsible:
/// - Review-Document:
//=============================================================================

#ifndef VFC_FUNCTIONAL_HPP_INCLUDED
#define VFC_FUNCTIONAL_HPP_INCLUDED

#include "vfc/core/vfc_metaprog.hpp"

namespace vfc
{    // namespace vfc opened

    //=============================================================================
    //  DOXYGEN DEFGROUP vfc_group_core_generic_functional BEGIN
    //-----------------------------------------------------------------------------
    /// @defgroup vfc_group_core_generic_functional
    /// @ingroup vfc_group_core_generic
    /// @brief Analogous to standar libary "functional" this group also provides
    /// strong arbitrary function.
    /// @{
    //=============================================================================

    //=============================================================================
    // isGreaterEnum
    //-----------------------------------------------------------------------------
    /// Compares two enum values of the same enum type and checks wether the lhs
    /// value is greater than the rhs value (lhs > rhs). Can be used for template
    /// Metaprogramming. Template type deduction is applicable for this function and
    /// can be used as follows.
    ///
    /// Only enum types are allowed as templater paramter. This will be ensured via
    /// an assert.
    ///
    /// enum MyEnum {
    ///     vfc::uint32_t value_9 = 9,
    ///     vfc::uint32_t value_7 = 7
    /// }
    ///
    /// std::cout << vfc::isGreaterEnum(value_9, value_7); /// will print true
    ///
    /// @tparam Type enum type of the lhs and rhs values
    /// @param lhs first enum value to check (to check greater than rhs)
    /// @param rhs second enum value to check
    /// @return true if the first enum value is greater than the second, otherwise false
    /// @author bol3lr
    //=============================================================================

    template<typename Type>
    constexpr
    bool isGreaterEnum(const Type& lhs, const Type& rhs)
    {
        static_assert(TIsEnumType<Type>::value, "EnumType must be of type enum");
        return (lhs > rhs);
    }

    //=============================================================================
    // isEqualEnum
    //-----------------------------------------------------------------------------
    /// Compares two enum values of the same enum type and checks wether the lhs
    /// value rhs value are equal (lhs == rhs). Can be used for template
    /// Metaprogramming. Template type deduction is applicable for this function and
    /// can be used as follows.
    ///
    /// Only enum types are allowed as templater paramter. This will be ensured via
    /// an assert.
    ///
    /// enum MyEnum {
    ///     vfc::uint32_t value_9 = 9
    /// }
    ///
    /// std::cout << vfc::isEqualEnum(value_9, value_9); /// will print true
    ///
    /// @tparam FirstType enum type of the lhs value
    /// @tparam SecondType enum type of the rhs value
    /// @param lhs first enum value
    /// @param rhs second enum value
    /// @return true if the enum values are equal, otherwise false
    /// @author bol3lr
    //=============================================================================

    template <typename FirstType, typename SecondType>
    constexpr
    bool isEqualEnum(FirstType lhs, SecondType rhs)
    {
        static_assert((TIsSameType<FirstType, SecondType>::value), "EnumTypes must be not equal");
        static_assert(TIsEnumType<FirstType>::value, "FirstType must be of type enum");
        static_assert(TIsEnumType<SecondType>::value, "SecondType must be of type enum");
        return (lhs == rhs);
    }

    //=============================================================================
    //  DOXYGEN DEFGROUP vfc_group_core_generic_functional END
    //-----------------------------------------------------------------------------
    /// @}
    //=============================================================================

}   // namespace vfc closed

#endif //VFC_FUNCTIONAL_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//=============================================================================
