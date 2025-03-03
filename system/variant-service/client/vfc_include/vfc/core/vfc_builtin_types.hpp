//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  @copyright(C) 2009 - 2019 Robert Bosch GmbH. All rights reserved.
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
//      Department: CC-DA/ESI5
//=============================================================================
/// @swcomponent vfc
/// @file vfc_builtin_types.hpp
//=============================================================================

#ifndef RB_VFC_BUILTIN_TYPES_HPP_INCLUDED
#define RB_VFC_BUILTIN_TYPES_HPP_INCLUDED

namespace vfc {

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Built-in fundamental types
//
// The purpose of these aliases is simply to satisfy static code analysis to not use the fundamental types directly.
// Such rule makes sense, but sometimes you need explicitly the set of built-in types, e.g. in overloads. So this set
// will always simply alias the built-in set of types, no magic.
// See https://en.cppreference.com/w/cpp/language/types for an overview of fundamental types in C++.
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
namespace built_in {
    using schar_t = signed char;
    using uchar_t = unsigned char;
    using char_t = char;
    using short_t = signed short int;
    using ushort_t = unsigned short int;
    using int_t = signed int;
    using uint_t = unsigned int;
    using long_t = signed long;
    using ulong_t = unsigned long;
    using longlong_t = signed long long;
    using ulonglong_t = unsigned long long;
    using float_t = float;
    using double_t = double;
    using longdouble_t = long double; // PRQA S 2441 # Technical debt L2 id=00c15579f8e6f3e94974-738715ee0977991f
}


// Special type definition to plain 'int' to be used as dummy argument for overloaded post-increment or post-decrement
// operators, which use - by definition - this signature to differentiate between pre- and postfix versions.
using postfix_operator_tag = int;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
} // NS vfc
#endif // RB_VFC_BUILTIN_TYPES_HPP_INCLUDED
