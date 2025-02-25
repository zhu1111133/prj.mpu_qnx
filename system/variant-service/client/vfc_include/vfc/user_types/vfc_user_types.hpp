//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  @copyright(C) 2020 Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================
//  P R O J E C T   I N F O R M A T I O N
//-----------------------------------------------------------------------------
//     Projectname: vfc/core
//  Target systems:
//       Compilers: ISO C++11 compliant
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//            Name: Peter Holtwick
//      Department: CC-DA/EAS1
//=============================================================================
/// @swcomponent vfc
/// @file vfc_user_types.hpp
//=============================================================================

#ifndef RB_VFC_USER_TYPES_HPP_INCLUDED
#define RB_VFC_USER_TYPES_HPP_INCLUDED

// vfc/core includes
#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_metaprog.hpp"

namespace vfc {
namespace user_types {

/// Inline functions for user-defined types.
///
/// When downstream projects pass in types into container or algorithms of VFC as template arguments, operations
/// involving those types can lead to QACPP warnings, e.g. integer truncation. The functions below are collecting these
/// operations done from inside VFC to a common place, so that they can be easily distinguised from issues within VFC.
/// This also applies to data-flow warnings, such as dereferening an iterator which can be possibly NULL.


/// A value assignment such as "var1 = var2;"
/// @tparam LeftType    Type of left side of assignment.
/// @tparam RightType   Type of right side of assignment.
/// @param[out] lhs     Left side variable (destination).
/// @param[in] rhs      Right side variable (source).
template< typename LeftType, typename RightType >
inline void assignment( LeftType& lhs, RightType&& rhs )
{
    lhs = vfc::forward<RightType>(rhs); // Warning qacpp-3010 - if warning is triggered here check calling code for problematic conversions
}


/// An comparison such as "if( var1 == var2 ){..}"
/// @tparam LeftType    Type of left side of comparison.
/// @tparam RightType   Type of right side of comparison.
/// @param[in] lhs      Left side variable.
/// @param[in] rhs      Right side variable.
/// @return             True iff lhs == rhs.
template< typename LeftType, typename RightType >
inline bool comparison( const LeftType& lhs, const RightType& rhs )
{
    return lhs == rhs; // Warning qacpp-3270 - if warning is triggered here check calling sites
}


/// A dereferencation such as "*iter = val;"
/// @tparam ValueType   Type of the value the iterator is pointing to.
/// @tparam Iter        Type of the iterator.
/// @param[in] iter     Iterator.
/// @return             Result of dereferencing, i.e. *iter.
template< typename ValueType, typename Iter >
inline ValueType& dereference( const Iter& iter )
{
    return *iter; // Warning qacpp-2841 or Warning 2846 - if warning is triggered here check calling sites
}




}} // namespace vfc::user_types
#endif // RB_VFC_USER_TYPES_HPP_INCLUDED
