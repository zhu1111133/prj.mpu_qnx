//=============================================================================
//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc
//          Synopsis:
//  Target system(s): cross platform
//       Compiler(s): c++ std conformal
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name:
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @ingroup vfc_group_core_iterator_stl
/// @par Revision History:
///     $Source: vfc_iterator.hpp $
///     $Revision:
///     $Author:
///     $Date:
///     $Locker:
///     $Name:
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

#ifndef VFC_ITERATOR_HPP_INCLUDED
#define VFC_ITERATOR_HPP_INCLUDED

#include <iterator>

namespace vfc
{    // namespace vfc opened

    // Provide stl reverse_iterator
    // reverse_iterator is an iterator adaptor that reverses the direction of a given iterator.
    // For example, when provided with a bidirectional iterator, std::reverse_iterator produces
    // a new iterator that moves from the end to the beginning of the sequence defined by the
    // underlying bidirectional iterator.
    using std::reverse_iterator;

    // Iterator category tags carry information that can be used to select the most efficient
    // algorithms for the specific requirement set that is implied by the category.

    // Provide stl input_iterator_tag
    using std::input_iterator_tag;

    // Provide stl output_iterator_tag
    using std::output_iterator_tag;

    // Provide stl forward_iterator_tag
    using std::forward_iterator_tag;

    // Provide stl bidirectional_iterator_tag
    using std::bidirectional_iterator_tag;

    // Provide stl random_access_iterator_tag
    using std::random_access_iterator_tag;

    /// Generic function for checking if two iterators are pointing to the same
    /// container. If it can not be determined due to missing information the return
    /// value is "true".
    /// It is meant to be used in assertions where two iterators should be
    /// assumed to be from the same container.
    /// @dspec{4040} The SW component "vfc" shall check whether two given iterators
    ///              are pointing to the same container.
    /// @tparam IterType1 type of the first iterator
    /// @tparam IterType2 type of the second iterator
    /// @param it1 the first iterator
    /// @param it2 the second iterator
    /// return true, if the iterators are from the same container, false otherwise
    template<typename IterType1, typename IterType2>
    inline bool isSameContainerWeak(IterType1 it1, IterType2 it2);

}    // namespace vfc closed

#include "vfc_iterator.inl"

#endif //VFC_ITERATOR_HPP_INCLUDED
