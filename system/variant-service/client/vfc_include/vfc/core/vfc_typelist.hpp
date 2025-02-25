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
//        Name: sf71lr
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_typelist.hpp $
///     $Revision: 1.8 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2015/11/05 12:56:30MEZ $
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

#ifndef VFC_TYPELIST_HPP_INCLUDED
#define VFC_TYPELIST_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

namespace vfc
{
    //=========================================================================
    //  DOXYGEN DEFGROUP vfc_group_core_generic_typelist BEGIN
    //-------------------------------------------------------------------------
    /// @defgroup vfc_group_core_generic_typelist Typelist
    /// @ingroup vfc_group_core_generic
    /// @brief vfc typelist implementation.
    /// Typelists are an important generic programming technique.\n
    /// They add new capabilities for library writers: expressing and
    /// manipulating arbitrarily large collections of types, generating data
    /// structures and code from such collections, and more.\n
    /// Typelists are useful when you have to write the same code - either
    /// declarative or imperative - for a collection of types. They enable you
    /// to abstract and generalite entities that escape all other template
    /// programming techniques. For this reason, typelists are the enabling
    /// means for genuinely new idioms and library implementations.\n
    /// At compile time, typelists offer most primitive functions that lists of
    /// values typically implement: add (TTypeListAppend), access (TTypeListTypeAt),
    /// search (TTypeListIndexOf), erase, replace and more. The code that
    /// implements typelist manipulation is confined to a pure functional style
    /// because there are no compile-time mutable values - a type or compile-
    /// time constant, once defines, cannot be changed. For this reason most
    /// typelist processing relies on recursive templates and pattern matching
    /// through partial template specialization.\n
    /// @sa
    /// - TTypeList
    /// - TTypeListSize
    /// - TTypeListAppend
    /// - TTypeListTypeAt
    /// - TTypeListIndexOf
    /// - TGenTypeList1
    /// .
    /// @{
    //=========================================================================


    //=========================================================================
    // TTypeList<>
    //-------------------------------------------------------------------------
    /// Typelist list node.
    /// Typelists hold two types. They are accessible through the Head and Tail
    /// inner names.\n
    /// Typelists are devoid of any value: Their bodies are empty,
    /// they don't hold any state, and they don't define any functionality.
    /// at runtime typelists don't carry any value at all. Their only reason is
    /// to carry type information.\n
    /// There is a little problem, though. We can express typelists of two types
    /// or more, but we're unable to express typelists containing zero or one
    /// type. What's needed is a null list type, and the CTypeListNullType is
    /// exactly suited for such use. We establish the convention that every
    /// typelist must end with a CTypeListNullType. \n
    /// Now we can define a typelist of only one element:
    /// @par
    /// @code
    /// using OneTypeOnly = TTypeList<int, CTypeListNullType>;
    /// @endcode
    ///
    /// For linearizing typelist creation we provide the TGenTypeList1 types
    /// generators.
    /// @sa
    /// - CTypeListNullType
    /// - TGenTypeList1
    /// @author sf71lr
    //=========================================================================
    ///
    ///
    ///@tparam HeadType - Head Type of TTypeList (see above)
    ///@tparam TailType - Tail Type of TTypeList (see above)
    ///
    template < typename HeadType, typename TailType>
    struct TTypeList
    {
        using Head = HeadType;
        using Tail = TailType;
    };

    //=========================================================================
    // CTypeListNullType
    //-------------------------------------------------------------------------
    /// Typelist termination marker.
    /// Every typelelist must end with a CTypeListNullType. CTypeListNullType
    /// serves as a useful termination marker, much like '\\0' that helps
    /// traditional C string functions.
    /// @sa TTypeList
    /// @author sf71lr
    //=========================================================================

    struct
    CTypeListNullType {};

    //=========================================================================
    // TTypeListSize<>
    //-------------------------------------------------------------------------
    /// @struct vfc::TTypeListSize
    /// @brief Returns the length of the specified type list.
    /// The idea underlying most typelists manipulations is to exploit
    /// recursive templates, which are templates that uses instantiations of
    /// themselves as part of their definition. The implementation of
    /// TTypeListSize uses partial template specialization to distinguish
    /// between a CTypeListNullType and a TTypeList. When the Tail becomes
    /// CTypeListNullType the recursion is stopped and so is the length
    /// calculation which comes back nicely with the result.
    /// @return the list size stored in TTypeListSize<>::value
    /// @sa TTypeList
    /// @author sf71lr
    //=========================================================================

    ///
    ///@tparam ListType - Type of type list
    ///
    template <typename ListType>
    struct TTypeListSize;

    //=========================================================================
    // TTypeListIndexOf<>
    //-------------------------------------------------------------------------
    /// @struct vfc::TTypeListIndexOf
    /// @brief Returns the index of the first occurence of the type in a typelist.
    /// TIndexOf::value holds either the index or -1 if the type was not found.
    /// @return the index or -1 (not found) in TTypeListIndexOf<>::value.
    /// @sa TTypeList
    /// @author sf71lr
    //=========================================================================

    ///
    ///@tparam ListType - Type of type list
    ///@tparam SearchType - Type of search item in the list
    ///
    template <typename ListType, typename SearchType>
    struct TTypeListIndexOf;

    //=========================================================================
    // TTypeListTypeAt<>
    //-------------------------------------------------------------------------
    /// @struct vfc::TTypeListTypeAt
    /// @brief Returns the type at specified index.
    /// Having access by index to the elements of a typelist is a desireable
    /// feature. It linearizes typelist access, making it easier to manipulate
    /// typelists comfortably.
    /// @return the type at specified index in TTypeListTypeAt<>::type
    /// @note results in a compile time error if specified IndexValue is
    /// out-of-bounds.
    /// @sa TTypeList
    /// @author sf71lr
    //=========================================================================

    ///
    ///
    ///@tparam ListType - Type of type list
    ///@tparam IndexValue - Type of item index
    ///
    template <class ListType, int32_t IndexValue>
    struct TTypeListTypeAt;

    //=========================================================================
    // TTypeListAppend<>
    //-------------------------------------------------------------------------
    /// @struct vfc::TTypeListAppend
    /// @brief Appends a type or a typelist to specified type list.
    /// @return the enlarged type list in TTypeListAppend<>::type
    /// @sa TTypeList
    /// @author zvh2hi
    //=========================================================================
    ///
    ///
    ///@tparam ListType - Type of type list
    ///@tparam AppendType - Type of item to append
    ///
    template <class ListType, class AppendType>
    struct TTypeListAppend;

    //=========================================================================
    //  TGenTypeList1
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of one type only.
    /// Right of the bat, typelists are just too LISP-ish to be easy to use.
    /// LISP-style constructs are great for LISP-programmers, but they don't
    /// dovetail nicely with C++. For instance, here's a typelist of integral
    /// types:
    /// @par
    /// @code
    /// using type = TTypeList   <
    ///                     signed char,
    ///                     TTypeList   <
    ///                                 short int,
    ///                                 TTypeList   <
    ///                                             int,
    ///                                             TTypeList   <
    ///                                                         long int,
    ///                                                         CTypeListNullType
    ///                                                         >
    ///                                             >
    ///                                 >
    ///                     > SignedIntegrals;
    /// @endcode
    ///
    /// Typelists might be a cool concept, but they definitely need a nicer
    /// packaging.\n
    /// In order to linearize typelist creation, vfc's typelist library
    /// defines several generator types that transform the recursion into
    /// simple enumeration, at the expense of tedious repetition. This is not
    /// a problem, however. The repitition is done only once and it scales
    /// typelists to a large library-defined number (24).\n
    /// Now the earlier type definition can be expressed in a more pleasant
    /// way:
    /// @par
    /// @code
    /// using type = TGenTypeList4   <   signed char,
    ///                             short int,
    ///                             int,
    ///                             long int
    ///                         >::type SignedIntegrals;
    /// @endcode
    /// @sa
    /// -   TGenTypeList2
    /// -   TGenTypeList3
    /// -   TGenTypeList4
    /// -   TGenTypeList5
    /// -   TGenTypeList6
    /// -   TGenTypeList7
    /// -   TGenTypeList8
    /// -   TGenTypeList9
    /// -   TGenTypeList10
    /// -   TGenTypeList11
    /// -   TGenTypeList12
    /// -   TGenTypeList13
    /// -   TGenTypeList14
    /// -   TGenTypeList15
    /// -   TGenTypeList16
    /// -   TGenTypeList17
    /// -   TGenTypeList18
    /// -   TGenTypeList19
    /// -   TGenTypeList20
    /// -   TGenTypeList21
    /// -   TGenTypeList22
    /// -   TGenTypeList23
    /// -   TGenTypeList24
    /// -   TTypeList
    /// @author jat2hi
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1- Type of parameter to linearize 1
    ///
    template<class Type1>
    struct TGenTypeList1
    {
        using type =
        vfc::TTypeList<Type1, vfc::CTypeListNullType>;
    };

    //=========================================================================
    //  TGenTypeList2
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of two types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///
    template<class Type1, class Type2>
    struct TGenTypeList2
    {
        using type =
        vfc::TTypeList<Type1, typename vfc::TGenTypeList1<Type2>::type >;
    };

    //=========================================================================
    //  TGenTypeList3
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of three types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///
    template<class Type1, class Type2, class Type3>
    struct TGenTypeList3
    {
        using type =
        vfc::TTypeList<Type1, typename vfc::TGenTypeList2<Type2, Type3>::type >;
    };

    //=========================================================================
    //  TGenTypeList4
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of four types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///
    template<class Type1, class Type2, class Type3, class Type4>
    struct TGenTypeList4
    {
        using type =
        vfc::TTypeList<Type1, typename vfc::TGenTypeList3<Type2, Type3, Type4>::type >;
    };

    //=========================================================================
    //  TGenTypeList5
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of five types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5>
    struct TGenTypeList5
    {
        using type =
        vfc::TTypeList<Type1, typename vfc::TGenTypeList4<Type2, Type3, Type4, Type5>::type >;
    };

    //=========================================================================
    //  TGenTypeList6
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of six types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6>
    struct TGenTypeList6
    {
        using type =
        vfc::TTypeList<Type1, typename vfc::TGenTypeList5<Type2, Type3, Type4, Type5, Type6>::type >;
    };

    //=========================================================================
    //  TGenTypeList7
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of seven types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7>
    struct TGenTypeList7
    {
        using type =
        vfc::TTypeList<Type1, typename vfc::TGenTypeList6<Type2, Type3, Type4, Type5, Type6,
                                                          Type7>::type >;
    };

    //=========================================================================
    //  TGenTypeList8
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of eight types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8>
    struct TGenTypeList8
    {
        using type =
        vfc::TTypeList<Type1, typename vfc::TGenTypeList7<Type2, Type3, Type4, Type5, Type6,
                                                          Type7, Type8>::type >;
    };

    //=========================================================================
    //  TGenTypeList9
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of nine types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9>
    struct TGenTypeList9
    {
        using type =
        vfc::TTypeList<Type1, typename vfc::TGenTypeList8<Type2, Type3, Type4, Type5, Type6,
                                                          Type7, Type8, Type9>::type >;
    };

    //=========================================================================
    //  TGenTypeList10
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of ten types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10>
    struct TGenTypeList10
    {
        using type =
        vfc::TTypeList<Type1, typename vfc::TGenTypeList9<Type2, Type3, Type4, Type5, Type6,
                                                          Type7, Type8, Type9, Type10>::type >;
    };

    //=========================================================================
    //  TGenTypeList11
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of eleven types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11>
    struct TGenTypeList11
    {
        using type =
        vfc::TTypeList<Type1, typename vfc::TGenTypeList10<Type2, Type3, Type4, Type5, Type6,
                                                           Type7, Type8, Type9, Type10, Type11>::type >;
    };

    //=========================================================================
    //  TGenTypeList12
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation of twelfe types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12>
    struct TGenTypeList12
    {
        using type =
        vfc::TTypeList<Type1, typename vfc::TGenTypeList11<Type2, Type3, Type4, Type5, Type6,
                                                           Type7, Type8, Type9, Type10, Type11, Type12>::type >;
    };

    //=========================================================================
    //  TGenTypeList13
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of thirteen types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13>
    struct TGenTypeList13
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList12<Type2, Type3, Type4, Type5, Type6,
                                                         Type7, Type8, Type9, Type10, Type11,
                                                         Type12, Type13
                                                        >::type >;
    };

    //=========================================================================
    //  TGenTypeList14
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of fourteen types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///@tparam Type14 - Type of parameter to linearize 14
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13, class Type14>
    struct TGenTypeList14
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList13<Type2, Type3, Type4, Type5, Type6,
                                                         Type7, Type8, Type9, Type10, Type11,
                                                         Type12, Type13, Type14
                                                        >::type >;
    };

    //=========================================================================
    //  TGenTypeList15
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of fifteen types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///@tparam Type14 - Type of parameter to linearize 14
    ///@tparam Type15 - Type of parameter to linearize 15
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13, class Type14, class Type15>
    struct TGenTypeList15
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList14<Type2, Type3, Type4, Type5, Type6,
                                                         Type7, Type8, Type9, Type10, Type11,
                                                         Type12, Type13, Type14, Type15
                                                        >::type >;
    };

    //=========================================================================
    //  TGenTypeList16
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of sixteen types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///@tparam Type14 - Type of parameter to linearize 14
    ///@tparam Type15 - Type of parameter to linearize 15
    ///@tparam Type16 - Type of parameter to linearize 16
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13, class Type14, class Type15, class Type16>
    struct TGenTypeList16
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList15<Type2, Type3, Type4, Type5, Type6,
                                                         Type7, Type8, Type9, Type10, Type11,
                                                         Type12, Type13, Type14, Type15,
                                                         Type16
                                                        >::type >;
    };

    //=========================================================================
    //  TGenTypeList17
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of seventeen types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///@tparam Type14 - Type of parameter to linearize 14
    ///@tparam Type15 - Type of parameter to linearize 15
    ///@tparam Type16 - Type of parameter to linearize 16
    ///@tparam Type17 - Type of parameter to linearize 17
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13, class Type14, class Type15, class Type16, class Type17>
    struct TGenTypeList17
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList16<Type2, Type3, Type4, Type5, Type6,
                                                         Type7, Type8, Type9, Type10, Type11,
                                                         Type12, Type13, Type14, Type15,
                                                         Type16, Type17
                                                        >::type >;
    };

    //=========================================================================
    //  TGenTypeList18
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of eighteen types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///@tparam Type14 - Type of parameter to linearize 14
    ///@tparam Type15 - Type of parameter to linearize 15
    ///@tparam Type16 - Type of parameter to linearize 16
    ///@tparam Type17 - Type of parameter to linearize 17
    ///@tparam Type18 - Type of parameter to linearize 18
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13, class Type14, class Type15, class Type16, class Type17, class Type18>
    struct TGenTypeList18
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList17<Type2, Type3, Type4, Type5, Type6,
                                                         Type7, Type8, Type9, Type10, Type11,
                                                         Type12, Type13, Type14, Type15,
                                                         Type16, Type17, Type18
                                                        >::type >;
    };

    //=========================================================================
    //  TGenTypeList19
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of nineteen types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///@tparam Type14 - Type of parameter to linearize 14
    ///@tparam Type15 - Type of parameter to linearize 15
    ///@tparam Type16 - Type of parameter to linearize 16
    ///@tparam Type17 - Type of parameter to linearize 17
    ///@tparam Type18 - Type of parameter to linearize 18
    ///@tparam Type19 - Type of parameter to linearize 19
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13, class Type14, class Type15, class Type16, class Type17, class Type18,
             class Type19>
    struct TGenTypeList19
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList18<Type2, Type3, Type4, Type5, Type6,
                                                         Type7, Type8, Type9, Type10, Type11,
                                                         Type12, Type13, Type14, Type15,
                                                         Type16, Type17, Type18, Type19
                                                        >::type >;
    };

    //=========================================================================
    //  TGenTypeList20
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of twenty types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///@tparam Type14 - Type of parameter to linearize 14
    ///@tparam Type15 - Type of parameter to linearize 15
    ///@tparam Type16 - Type of parameter to linearize 16
    ///@tparam Type17 - Type of parameter to linearize 17
    ///@tparam Type18 - Type of parameter to linearize 18
    ///@tparam Type19 - Type of parameter to linearize 19
    ///@tparam Type20 - Type of parameter to linearize 20
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13, class Type14, class Type15, class Type16, class Type17, class Type18,
             class Type19, class Type20>
    struct TGenTypeList20
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList19<Type2, Type3, Type4, Type5, Type6,
                                                         Type7, Type8, Type9, Type10, Type11,
                                                         Type12, Type13, Type14, Type15,
                                                         Type16, Type17, Type18, Type19,
                                                         Type20
                                                        >::type >;
    };

    //=========================================================================
    //  TGenTypeList21
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of twenty-one types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///@tparam Type14 - Type of parameter to linearize 14
    ///@tparam Type15 - Type of parameter to linearize 15
    ///@tparam Type16 - Type of parameter to linearize 16
    ///@tparam Type17 - Type of parameter to linearize 17
    ///@tparam Type18 - Type of parameter to linearize 18
    ///@tparam Type19 - Type of parameter to linearize 19
    ///@tparam Type20 - Type of parameter to linearize 20
    ///@tparam Type21 - Type of parameter to linearize 21
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13, class Type14, class Type15, class Type16, class Type17, class Type18,
             class Type19, class Type20, class Type21>
    struct TGenTypeList21
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList20<Type2, Type3, Type4, Type5, Type6,
                                                         Type7, Type8, Type9, Type10, Type11,
                                                         Type12, Type13, Type14, Type15,
                                                         Type16, Type17, Type18, Type19,
                                                         Type20, Type21
                                                        >::type >;
    };

    //=========================================================================
    //  TGenTypeList22
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of twenty-two types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///@tparam Type14 - Type of parameter to linearize 14
    ///@tparam Type15 - Type of parameter to linearize 15
    ///@tparam Type16 - Type of parameter to linearize 16
    ///@tparam Type17 - Type of parameter to linearize 17
    ///@tparam Type18 - Type of parameter to linearize 18
    ///@tparam Type19 - Type of parameter to linearize 19
    ///@tparam Type20 - Type of parameter to linearize 20
    ///@tparam Type21 - Type of parameter to linearize 21
    ///@tparam Type22 - Type of parameter to linearize 22
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13, class Type14, class Type15, class Type16, class Type17, class Type18,
             class Type19, class Type20, class Type21, class Type22>
    struct TGenTypeList22
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList21<Type2, Type3, Type4, Type5, Type6,
                                                         Type7, Type8, Type9, Type10, Type11,
                                                         Type12, Type13, Type14, Type15,
                                                         Type16, Type17, Type18, Type19,
                                                         Type20, Type21, Type22
                                                        >::type >;
    };

    //=========================================================================
    //  TGenTypeList23
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of twenty-three types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///@tparam Type14 - Type of parameter to linearize 14
    ///@tparam Type15 - Type of parameter to linearize 15
    ///@tparam Type16 - Type of parameter to linearize 16
    ///@tparam Type17 - Type of parameter to linearize 17
    ///@tparam Type18 - Type of parameter to linearize 18
    ///@tparam Type19 - Type of parameter to linearize 19
    ///@tparam Type20 - Type of parameter to linearize 20
    ///@tparam Type21 - Type of parameter to linearize 21
    ///@tparam Type22 - Type of parameter to linearize 22
    ///@tparam Type23 - Type of parameter to linearize 23
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13, class Type14, class Type15, class Type16, class Type17, class Type18,
             class Type19, class Type20, class Type21, class Type22, class Type23>
    struct TGenTypeList23
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList22<Type2, Type3, Type4, Type5, Type6,
                                                          Type7, Type8, Type9, Type10, Type11,
                                                          Type12, Type13, Type14, Type15,
                                                          Type16, Type17, Type18, Type19,
                                                          Type20, Type21, Type22, Type23
                                                         >::type >;
    };

    //=========================================================================
    //  TGenTypeList24
    //-------------------------------------------------------------------------
    /// typelist generator for linearizing typelist creation
    /// of twenty-four types.
    /// @sa TGenTypeList1
    //=========================================================================
    ///
    ///
    ///@tparam Type1 - Type of parameter to linearize 1
    ///@tparam Type2 - Type of parameter to linearize 2
    ///@tparam Type3 - Type of parameter to linearize 3
    ///@tparam Type4 - Type of parameter to linearize 4
    ///@tparam Type5 - Type of parameter to linearize 5
    ///@tparam Type6 - Type of parameter to linearize 6
    ///@tparam Type7 - Type of parameter to linearize 7
    ///@tparam Type8 - Type of parameter to linearize 8
    ///@tparam Type9 - Type of parameter to linearize 9
    ///@tparam Type10 - Type of parameter to linearize 10
    ///@tparam Type11 - Type of parameter to linearize 11
    ///@tparam Type12 - Type of parameter to linearize 12
    ///@tparam Type13 - Type of parameter to linearize 13
    ///@tparam Type14 - Type of parameter to linearize 14
    ///@tparam Type15 - Type of parameter to linearize 15
    ///@tparam Type16 - Type of parameter to linearize 16
    ///@tparam Type17 - Type of parameter to linearize 17
    ///@tparam Type18 - Type of parameter to linearize 18
    ///@tparam Type19 - Type of parameter to linearize 19
    ///@tparam Type20 - Type of parameter to linearize 20
    ///@tparam Type21 - Type of parameter to linearize 21
    ///@tparam Type22 - Type of parameter to linearize 22
    ///@tparam Type23 - Type of parameter to linearize 23
    ///@tparam Type24 - Type of parameter to linearize 24
    ///
    template<class Type1, class Type2, class Type3, class Type4, class Type5, class Type6,
             class Type7, class Type8, class Type9, class Type10, class Type11, class Type12,
             class Type13, class Type14, class Type15, class Type16, class Type17, class Type18,
             class Type19, class Type20, class Type21, class Type22, class Type23, class Type24>
    struct TGenTypeList24
    {
        using type =
        vfc::TTypeList< Type1, typename vfc::TGenTypeList23<Type2, Type3, Type4, Type5, Type6,
                                                         Type7, Type8, Type9, Type10, Type11,
                                                         Type12, Type13, Type14, Type15,
                                                         Type16, Type17, Type18, Type19,
                                                         Type20, Type21, Type22, Type23,
                                                         Type24
                                                        >::type >;
    };

    //=========================================================================
    //  DOXYGEN DEFGROUP vfc_group_core_generic_typelist END
    //-------------------------------------------------------------------------
    /// @}
    //=========================================================================

} // vfc namespace

#include "vfc/core/vfc_typelist.inl"

#endif // VFC_TYPELIST_HPP_INCLUDED



//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_typelist.hpp  $
//  Revision 1.8 2015/11/05 12:56:30MEZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  -  base_lib::vfc_adaption_TGenTypeList (mantis0004973)
//  Revision 1.7 2012/12/18 08:27:32MEZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - Replace tabs by 4 spaces (mantis 4199)
//  Revision 1.6 2011/01/21 12:53:30MEZ Jaeger Thomas (CC/EPV2) (JAT2HI)
//  - sometimes .hpp or namespace qualifiers are missing (mantis3599)
//  Revision 1.5 2007/07/23 09:21:14MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - added docu (mantis1744)
//  Revision 1.4 2007/07/18 16:31:27CEST Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - doxygen documentation grouping (mantis1744)
//  Revision 1.3 2007/03/15 10:05:42CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - changed naming of generator structs (mantis1489)
//  Revision 1.2 2007/03/14 16:43:33CET Jaeger Thomas (AE-DA/ESA3) (jat2hi)
//  - replaced convenience macros by templated structs (mantis 1489)
//  Revision 1.1 2006/12/15 11:10:35CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/core/core.pj
//=============================================================================
