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
//       Projectname:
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
//        Name:
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_algorithm.inl $
///     $Revision: 1.21 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2014/11/21 14:53:43MEZ $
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

#ifndef VFC_ALGORITHM_INL_INCLUDED
#define VFC_ALGORITHM_INL_INCLUDED

//libc
#include <cstring>    // memmove(), memset(), memcpy()
#include <algorithm>   // used for std::swap()

// vfc
#include "vfc/core/vfc_math.hpp"    // notNegative<ValueType>
#include "vfc/core/vfc_iterator.hpp"
#include "vfc/core/vfc_util.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_static_assert.hpp"
// VFC_ASSERT
#include "vfc/core/vfc_algorithm_helper.hpp"
#include "vfc/user_types/vfc_user_types.hpp"

namespace vfc
{    // namespace vfc opened
    //-------------------------------------------------------------------------
    // conditional doxygen documentation
    /// @cond VFC_DOXY_INTERN
    //-------------------------------------------------------------------------
    namespace intern
    {
        //---------------------------------------------------------------------
        // contiguous_move
        //---------------------------------------------------------------------

        template <class InputIterator, class OutputIterator, class CountType>
        void    contiguous_move_n    (  InputIterator f_first, OutputIterator f_result,
                                        CountType f_count, true_t);

        template <class InputIterator, class OutputIterator, class CountType>
        void    contiguous_move_n    (  InputIterator f_first, OutputIterator f_result,
                                        CountType f_count, false_t);

        //---------------------------------------------------------------------
        // contiguous_copy
        //---------------------------------------------------------------------

        template <class InputIterator, class OutputIterator>
        void    contiguous_copy_n    (  InputIterator f_first, OutputIterator f_result,
                                        uint32_t f_count, true_t);

        template <class InputIterator, class OutputIterator>
        void    contiguous_copy_n    (  InputIterator f_first, OutputIterator f_result,
                                        uint32_t f_count, false_t);

        //---------------------------------------------------------------------
        // contiguous_fill_n
        //---------------------------------------------------------------------

        template <class OutputIterator, class ValueType>
        void    contiguous_fill_n    (  OutputIterator f_first, uint32_t f_count,
                                        const ValueType& f_value, true_t);

        template <class OutputIterator, class ValueType>
        void    contiguous_fill_n    (  OutputIterator f_first, uint32_t f_count,
                                        const ValueType& f_value, false_t);

        //---------------------------------------------------------------------
        // contiguous_fill_zero_n
        //---------------------------------------------------------------------

        template <class OutputIterator>
        inline
        void    contiguous_fill_zero_n    ( OutputIterator f_first,
                                            uint32_t f_count, true_t );

        template <class OutputIterator>
        inline
        void    contiguous_fill_zero_n    ( OutputIterator f_first,
                                            uint32_t f_count, false_t );
        //---------------------------------------------------------------------
        // distance
        //---------------------------------------------------------------------

        template <class IteratorType>
        typename stlalias::iterator_traits<IteratorType>::difference_type
        distance(IteratorType iter1, IteratorType iter2, vfc::random_access_iterator_tag);

        template <class IteratorType>
        typename stlalias::iterator_traits<IteratorType>::difference_type
        distance(IteratorType iter1, IteratorType iter2, vfc::bidirectional_iterator_tag);

        //---------------------------------------------------------------------
        // advance
        //---------------------------------------------------------------------

        template <class IteratorType>
        void advance(IteratorType& iter, vfc::uint32_t nsteps, vfc::random_access_iterator_tag);

        template <class IteratorType>
        void advance(IteratorType& iter, vfc::uint32_t nsteps, vfc::forward_iterator_tag);

        template <class IteratorType, class ValueType, class SortType, class CompareType>
        IteratorType find_bound(IteratorType first, IteratorType last, const ValueType& value, SortType sorter, CompareType comp);


        //---------------------------------------------------------------------
        // NanPropagateDelegate
        // so we can partially specialize this for other type like SIUnits or TVec2
        //---------------------------------------------------------------------
        template<typename ValueType>
        struct NanPropagateDelegate
        {
            static constexpr inline ValueType minNaNPropagate(const  ValueType& a, const ValueType& b)
            {
                // Any comparison involving a NAN is 'false'. If a is a number and b is not, 'a <= b == false' and b will be returned.
                return vfc::isNAN(a) ? a : (a <= b) ? a : b;
            }

            static constexpr inline ValueType maxNaNPropagate(const  ValueType& a, const ValueType& b)
            {
                // Any comparison involving a NAN is 'false'. If a is a number and b is not, 'a <= b == false' and b will be returned.
                return vfc::isNAN(a) ? a : (a >= b) ? a : b;
            }
        };

        template <typename Iter>
        struct TIsRAIterator : vfc::TIsBaseOf<
                                    vfc::random_access_iterator_tag,
                                    typename std::iterator_traits<Iter>::iterator_category>::type
        {

        };

        /// for Random access iterators, we check the distance between the iterators and return false when they are different
        template <class InputIt1, class InputIt2,
                    vfc::enable_if_t<TIsRAIterator<InputIt1>::value && TIsRAIterator<InputIt2>::value, bool> = true
                    >
        bool hasDistanceDifferenceWeak(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2)
        {
            VFC_REQUIRE2(vfc::isSameContainerWeak(first1, last1), "iterators needs to point to the same container.");
            VFC_REQUIRE2(vfc::isSameContainerWeak(first2, last2), "iterators needs to point to the same container.");
            const auto dist1 = vfc::distance(first1, last1);
            const auto dist2 = vfc::distance(first2, last2);
            return (dist1 != dist2);
        }

        // for non random access iterators distance cannot be used as it is calculated differently
        // therefore false is return for such iterators
        template <class InputIt1, class InputIt2,
                    vfc::enable_if_t<!TIsRAIterator<InputIt1>::value || !TIsRAIterator<InputIt2>::value, bool> = true
                    >
        bool hasDistanceDifferenceWeak(InputIt1, InputIt1, InputIt2, InputIt2)
        {
            return false;
        }
    }    // namespace intern closed
    //-------------------------------------------------------------------------
    /// @endcond
    // of VFC_DOXY_INTERN
    //-------------------------------------------------------------------------
}    // namespace vfc closed

//---------------------------------------------------------------------
// for_each
//---------------------------------------------------------------------

template <class InputIterator1, class InputIterator2, class FunctorType>
inline
FunctorType    vfc::for_each        (InputIterator1 f_first1, InputIterator1 f_last1,
                                     InputIterator2 f_first2, FunctorType f_func)
{
    while (f_first1 != f_last1)
    {
        f_func(*f_first1,*f_first2);
        ++f_first1;
        ++f_first2;
    }
    return f_func;
}

//---------------------------------------------------------------------
// copy_n
//---------------------------------------------------------------------
// qacpp-2008-R3: Size of argument unknown in template context.
template <class InputIterator, class OutputIterator, class CountType>
inline
void    ::vfc::copy_n    (InputIterator f_first, OutputIterator f_result, // PRQA S 2008 # R3 // PRQA S 2755 # Technical debt L6 id=00c11432b4a35ae04f3b-e01d15366900370e
                          CountType f_count)
{
    static_assert(numeric_limits<CountType>::is_specialized,
        "numeric_limits for CountType must be specialized");
    VFC_REQUIRE(notNegative(f_count));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;
    static_assert(numeric_limits<unsigned_counttype>::is_specialized,
        "numeric_limits for Unsigned CountType must be specialized");

    VFC_STATIC_ASSERT(vfc::numeric_limits<unsigned_counttype>::max() >= static_cast<unsigned_counttype>(vfc::numeric_limits<CountType>::max()));
    const unsigned_counttype l_count = static_cast<unsigned_counttype>(f_count);
    VFC_STATIC_ASSERT(vfc::numeric_limits<unsigned_counttype>::max() >= intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = l_count & static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask); // PRQA S 3010 # Technical debt L2 id=01c0c7ff2beb0714462f-53f53ee841d71fab

    unsigned_counttype i = 0;

    // process unaligned elements first
    while (i<unaligned)
    {
        user_types::assignment( *(f_result++), *(f_first++) ); // PRQA S 3361 # Technical debt L2 id=00c19e31f2c6073540ff-a1b92bfaf3a22d75
        ++i;
    }

    // process aligned elements in chunks of four
    while (i<l_count)
    {
        user_types::assignment( *(f_result++), *(f_first++) ); // PRQA S 3361 # Technical debt L2 id=00c1cd01a7e39dbc411d-a1b92bfaf3a22d75
        user_types::assignment( *(f_result++), *(f_first++) ); // PRQA S 3361 # Technical debt L2 id=00c10e73b7a9237944f6-a1b92bfaf3a22d75
        user_types::assignment( *(f_result++), *(f_first++) ); // PRQA S 3361 # Technical debt L2 id=00c1a618faf893cc4afa-a1b92bfaf3a22d75
        user_types::assignment( *(f_result++), *(f_first++) ); // PRQA S 3361 # Technical debt L2 id=00c1b37cffd0dacb4581-a1b92bfaf3a22d75
        i+=intern::CUnroll4::Offset;
    }
}

//---------------------------------------------------------------------
// copy_backward_n
//---------------------------------------------------------------------

template <class InputIterator, class OutputIterator, class CountType>
inline
void    ::vfc::copy_backward_n    (InputIterator f_first, OutputIterator f_result, // PRQA S 2755 # Technical debt L6 id=00c18d6271167ac64fce-73fa71dc69abb0a1
                                   CountType f_count)
{
    VFC_REQUIRE(notNegative(f_count));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_count; // PRQA S 3000 # Technical debt L2 id=00c11c65baf80a2f46f3-dd774a2da3a7bfa7
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;

    // process unaligned elements first
    while (i<unaligned)
    {
        *(--f_result) = *(--f_first); // PRQA S 3362 # Technical debt L2 id=00c1e80faaa7ce4d48ce-56c33d7c9adb4d33
        ++i;
    }

    // process aligned elements in chunks of four
    while (i<l_count)
    {
        *(--f_result) = *(--f_first); // PRQA S 3362 # Technical debt L2 id=00c156052b094f414832-56c33d7c9adb4d33
        *(--f_result) = *(--f_first); // PRQA S 3362 # Technical debt L2 id=00c1e13af7f4bcfc49d2-56c33d7c9adb4d33
        *(--f_result) = *(--f_first); // PRQA S 3362 # Technical debt L2 id=00c1df7eb90e62934d13-56c33d7c9adb4d33
        *(--f_result) = *(--f_first); // PRQA S 3362 # Technical debt L2 id=00c177401f5ea1af4885-56c33d7c9adb4d33
        i+=intern::CUnroll4::Offset;
    }
}

//---------------------------------------------------------------------
// fill_n
//---------------------------------------------------------------------
// qacpp-2008-R3: Size of argument unknown in template context.
template <class OutputIterator, class CountType, class ValueType>
inline
void    ::vfc::fill_n            (OutputIterator f_first, CountType f_count, // PRQA S 2008 # R3
                                  const ValueType& f_value)
{
    VFC_REQUIRE(notNegative(f_count));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_count; // PRQA S 3000 # Technical debt L2 id=00c19eee727ef5d548f0-dd774a2da3a7bfa7
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;

    // process unaligned elements first
    while (i<unaligned)
    {
        *(f_first++) =f_value; // PRQA S 3361 # Technical debt L2 id=00c1f96e053663fd4aa1-5cc7d3084ebe8f34 // PRQA S 3011 # Technical debt L4 id=00c1e50ff344ab224bf3-160ddf634f3c9a59
        ++i;
    }

    // process aligned elements in chunks of four
    while (i<l_count)
    {
        *(f_first++) = f_value; // PRQA S 3361 # Technical debt L2 id=00c1f29a4f9043c742de-5cc7d3084ebe8f34 // PRQA S 3011 # Technical debt L4 id=00c1261bab7bc2414260-160ddf634f3c9a59
        *(f_first++) = f_value; // PRQA S 3361 # Technical debt L2 id=00c104dff4f6dc5d4c32-5cc7d3084ebe8f34 // PRQA S 3011 # Technical debt L4 id=00c10b3336e82e414d2a-160ddf634f3c9a59
        *(f_first++) = f_value; // PRQA S 3361 # Technical debt L2 id=00c1809efb778aaa44c1-5cc7d3084ebe8f34 // PRQA S 3011 # Technical debt L4 id=00c1e227212105e749f6-160ddf634f3c9a59
        *(f_first++) = f_value; // PRQA S 3361 # Technical debt L2 id=00c1e6815b0191b64f0f-5cc7d3084ebe8f34 // PRQA S 3011 # Technical debt L4 id=00c1519cb22180734897-160ddf634f3c9a59
        i+=intern::CUnroll4::Offset;
    }
}

//---------------------------------------------------------------------
// intern::contiguous_copy_n
//---------------------------------------------------------------------

template <class InputIterator, class OutputIterator>
inline
void    ::vfc::intern::contiguous_copy_n(InputIterator f_first, OutputIterator f_result,
    uint32_t f_count, true_t)
{
    using input_value_type = typename stlalias::iterator_traits<InputIterator>::value_type;
    using output_value_type = typename stlalias::iterator_traits<OutputIterator>::value_type;

    VFC_STATIC_ASSERT(sizeof(input_value_type) == sizeof(output_value_type));

    static_cast<void>(std::memcpy(static_cast<void*>(&(*f_result)),
        static_cast<const void*>(&(*f_first)),
        f_count * sizeof(input_value_type)
    ));
}

template <class InputIterator, class OutputIterator>
inline
void    ::vfc::intern::contiguous_copy_n    (InputIterator f_first, OutputIterator f_result,
                                             uint32_t f_count, false_t)
{
    ::vfc::copy_n(f_first, f_result, f_count);
}

//---------------------------------------------------------------------
// intern::contiguous_fill_n
//---------------------------------------------------------------------


template <class OutputIterator, class ValueType>
inline
void    ::vfc::intern::contiguous_fill_n    (OutputIterator f_first, uint32_t f_count,
                                             const ValueType& f_value, true_t)
{
    using value_type = typename stlalias::iterator_traits<OutputIterator>::value_type;

    std::memset    (       static_cast<void*>(&(*f_first)), // PRQA S 3803 # Technical debt L2 id=00c1592bb962d32e4b84-faaae2f514eb7235
                        static_cast<built_in::int_t>(f_value), // 2nd argument to memset is 'int', but avoid a warning
                        f_count * sizeof(value_type)
                    );
}

// qacpp-2009-R2: Size of argument unknown in template context.
template <class OutputIterator, class ValueType>
inline
void    ::vfc::intern::contiguous_fill_n    (OutputIterator f_first, uint32_t f_count,  // PRQA S 2009 # R2
                                             const ValueType& f_value, false_t)
{
    ::vfc::fill_n( f_first, f_count, f_value);
}

//---------------------------------------------------------------------
// intern::contiguous_move_n
//---------------------------------------------------------------------

template <class InputIterator, class OutputIterator, class CountType>
inline
void    ::vfc::intern::contiguous_move_n    (InputIterator f_first, OutputIterator f_result,
                                             CountType f_count, true_t)
{
    using input_value_type = typename stlalias::iterator_traits<InputIterator>::value_type;
    using output_value_type = typename stlalias::iterator_traits<OutputIterator>::value_type;

    VFC_STATIC_ASSERT(    sizeof (input_value_type ) == sizeof(output_value_type) );

    std::memmove    (   static_cast<void*>(&(*f_result)), // PRQA S 3803 # Technical debt L2 id=00c167ada9ad42bc409a-e4bea8f2e8ad12ec
                    static_cast<const void*>(&(*f_first)),
                    f_count * sizeof(input_value_type) // PRQA S 3000 # Technical debt L2 id=00c1e8158d73391d4a8f-5dfb4131206990d7
                );
}

template <class InputIterator, class OutputIterator, class CountType>
inline
void    ::vfc::intern::contiguous_move_n    (InputIterator f_first, OutputIterator f_result,
                                             CountType f_count, false_t)
{
    // sequences of same type may overlap, so check it
    //
    // (destit <= srcit)
    //     s|-------------|
    // d|-------------|
    //
    // (destit >= srcit + f_count)
    // s|-------------|
    //                  d|-------------|
    //
    if (    (static_cast<void*>(&(*f_result)) <= static_cast<const void*>(&(*f_first)))
        ||  (static_cast<void*>(&(*f_result)) >= static_cast<const void*>(&(*f_first) + f_count) ) // PRQA S 3705 # Technical debt L2 id=00ddfcbc29d390c84bd9-43f264128204edcd
        )
    {
        // use forward copy
        ::vfc::copy_n( f_first, f_result, f_count);
    }
    else
    {
        // use backward copy
        ::vfc::copy_backward_n( f_first+f_count, f_result+f_count, f_count); // PRQA S 3000 # Technical debt L2 id=00c150ee004bc4154359-6d50f5a474de1935
    }
}

//---------------------------------------------------------------------
// intern::contiguous_fill_zero_n
//---------------------------------------------------------------------

template <class OutputIterator>
inline
void    vfc::intern::contiguous_fill_zero_n    (OutputIterator f_first, uint32_t f_count, true_t )
{
    using value_type = typename stlalias::iterator_traits<OutputIterator>::value_type;
    using RefType = decltype(*f_first);

    RefType const valref = user_types::dereference<RefType>(f_first);
    const void* const res = std::memset(
                        &valref, // destination, implicit cast to void*
                        0, // value, 0 is an octal number literal, promoted to 'int'
                        f_count * sizeof(value_type)
                    );
    vfc::nop(res); // Not needing the return value.
}

template <class OutputIterator>
inline
void    vfc::intern::contiguous_fill_zero_n    (OutputIterator f_first, uint32_t f_count, false_t )
{
    using value_type = typename stlalias::iterator_traits<OutputIterator>::value_type;

    ::vfc::contiguous_fill_n(f_first, f_count, static_cast<value_type>(0) );

}

//---------------------------------------------------------------------
//  contiguous_move_n
//---------------------------------------------------------------------

template <class InputIterator, class OutputIterator, class CountType>
inline
void    ::vfc::contiguous_move_n    (InputIterator f_first, OutputIterator f_result,
                                     CountType f_count)
{
    using input_value_type = typename stlalias::iterator_traits<InputIterator>::value_type;
    using output_value_type = typename stlalias::iterator_traits<OutputIterator>::value_type;

    using use_optimized_path_type = typename ::vfc::TInt2Boolean
                        <   ::vfc::THasTrivialCopy<input_value_type>::value
                        &&  ::vfc::TIsSameType
                                <   input_value_type,
                                    output_value_type>::value
                        >::type;

    ::vfc::intern::contiguous_move_n    (   f_first,
                                            f_result,
                                            f_count,
                                            use_optimized_path_type()
                                        );
}

//---------------------------------------------------------------------
//  contiguous_copy_n
//---------------------------------------------------------------------


template <class InputIterator, class OutputIterator>
inline
void    ::vfc::contiguous_copy_n(InputIterator f_first, OutputIterator f_result,
    uint32_t f_count)
{
    using input_value_type = typename stlalias::iterator_traits<InputIterator>::value_type;
    using output_value_type = typename stlalias::iterator_traits<OutputIterator>::value_type;

    using use_optimized_path_type = typename ::vfc::TInt2Boolean
            <   ::vfc::THasTrivialCopy<input_value_type>::value
            &&  ::vfc::TIsSameType
                    <   input_value_type,
                        output_value_type>::value
            >::type;

    ::vfc::intern::contiguous_copy_n( f_first,
            f_result,
            f_count,
            use_optimized_path_type());

}

// Deprecated
template <class InputIterator, class OutputIterator, class CountType>
inline
void    ::vfc::contiguous_copy_n    (InputIterator f_first, OutputIterator f_result,
                                     CountType f_count)
{
    static_assert(false == TIsPointer<CountType>::value, "Pointer types are not supported");
    static_assert(false == TIsValidFloating<CountType>::value, "Floating types are not supported");

    const bool castable = ::vfc::intern::isCastableToUint32_t(f_count);
    if (castable)
    {
        contiguous_copy_n(f_first,
            f_result,
            static_cast<uint32_t>(f_count));
    }
    else
    {
        // Do nothing due to robustness
        VFC_REQUIRE2(castable, "f_count has to fit in a uint32");
    }
}

//---------------------------------------------------------------------
//  contiguous_fill_n
//---------------------------------------------------------------------
// qacpp-2009-R2: Size of argument unknown in template context.
template <class OutputIterator, class ValueType>
inline
void    ::vfc::contiguous_fill_n(OutputIterator f_first, uint32_t f_count, // PRQA S 2009 # R2
    const ValueType& f_value)
{
    using value_type = typename stlalias::iterator_traits<OutputIterator>::value_type;

    using use_optimized_path = typename ::vfc::TInt2Boolean
        <    THasTrivialSet<value_type>::value
        >::type;

    ::vfc::intern::contiguous_fill_n(f_first,
        f_count,
        f_value,
        use_optimized_path()
    );
}

template <class OutputIterator, class CountType, class ValueType>
inline
void    ::vfc::contiguous_fill_n    (OutputIterator f_first, CountType f_count,
                                     const ValueType& f_value)
{
    static_assert(false == TIsPointer<CountType>::value, "Pointer types are not supported");
    static_assert(false == TIsValidFloating<CountType>::value, "Floating types are not supported");

    const bool castable = ::vfc::intern::isCastableToUint32_t(f_count);
    if (castable)
    {
        contiguous_fill_n(f_first,
            static_cast<uint32_t>(f_count),
            f_value);
    }
    else
    {
        // Do nothing due to robustness
        VFC_REQUIRE2(castable, "f_count has to fit in a uint32");
    }
}

//---------------------------------------------------------------------
//  contiguous_fill_zero_n
//---------------------------------------------------------------------

template <class OutputIterator>
inline
void    ::vfc::contiguous_fill_zero_n(OutputIterator f_first, uint32_t f_count)
{
    using value_type = typename stlalias::iterator_traits<OutputIterator>::value_type;

    using use_optimized_path = typename ::vfc::TInt2Boolean
        <    THasTrivialSetZero<value_type>::value
        >::type;

    ::vfc::intern::contiguous_fill_zero_n(f_first,
        f_count,
        use_optimized_path()
    );
}

// Deprecated
template <class OutputIterator, class CountType>
inline
void    ::vfc::contiguous_fill_zero_n    (OutputIterator f_first, CountType f_count)
{
    static_assert(false == TIsPointer<CountType>::value, "Pointer types are not supported");
    static_assert(false == TIsValidFloating<CountType>::value, "Floating types are not supported");

    const bool castable = ::vfc::intern::isCastableToUint32_t(f_count);
    if (castable)
    {
        contiguous_fill_zero_n(f_first,
            static_cast<uint32_t>(f_count));
    }
    else
    {
        // Do nothing due to robustness
        VFC_REQUIRE2(castable, "f_count has to fit in a uint32");
    }
}


//---------------------------------------------------------------------
//  for_each_n
//---------------------------------------------------------------------

template <class IOItType, class FuncType, class CountType>
inline
FuncType    vfc::for_each_n (IOItType f_ioIt, FuncType f_func, CountType f_countValue) // PRQA S 2008 # Technical debt L2 id=00c1dddc9d9d09a84da9-6eb32bfcf4dad056
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c13895828334464e45-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        f_func( *f_ioIt);
        ++f_ioIt;
        ++i;
    }

    while (i<l_count)
    {
        f_func( *f_ioIt);
        ++f_ioIt;

        f_func( *f_ioIt);
        ++f_ioIt;

        f_func( *f_ioIt);
        ++f_ioIt;

        f_func( *f_ioIt);
        ++f_ioIt;
        i+=intern::CUnroll4::Offset;
    }

    return f_func;
}

//---------------------------------------------------------------------
//  for_each_n
//---------------------------------------------------------------------

template <class IOIt1Type, class IOIt2Type, class FuncType, class CountType>
inline
FuncType    vfc::for_each_n (IOIt1Type f_ioIt1, IOIt2Type f_ioIt2, FuncType f_func, // PRQA S 2008 # Technical debt L2 id=00c193951cabdb724a21-0b6aedd6707fd3f9
                             CountType f_countValue)
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c1f5e0dc31d5a64b93-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        f_func( *f_ioIt1, *f_ioIt2);
        ++f_ioIt1;
        ++f_ioIt2;
        ++i;
    }

    while (i<l_count)
    {
        f_func( *f_ioIt1, *f_ioIt2);
        ++f_ioIt1;
        ++f_ioIt2;

        f_func( *f_ioIt1, *f_ioIt2);
        ++f_ioIt1;
        ++f_ioIt2;

        f_func( *f_ioIt1, *f_ioIt2);
        ++f_ioIt1;
        ++f_ioIt2;

        f_func( *f_ioIt1, *f_ioIt2);
        ++f_ioIt1;
        ++f_ioIt2;
        i+=intern::CUnroll4::Offset;
    }

    return f_func;
}

//---------------------------------------------------------------------
//  for_each_n
//---------------------------------------------------------------------

template <class IOIt1Type, class IOIt2Type, class IOIt3Type, class FuncType, class CountType>
inline
FuncType    vfc::for_each_n (IOIt1Type f_ioIt1, IOIt2Type f_ioIt2, IOIt3Type f_ioIt3,
                             FuncType f_func, CountType f_countValue) // PRQA S 2008 # Technical debt L2 id=00c1287f867df18a4fca-2446816b598f7746
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c1eed1416a3edf4ee2-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        f_func( *f_ioIt1, *f_ioIt2, *f_ioIt3);
        ++f_ioIt1;
        ++f_ioIt2;
        ++f_ioIt3;
        ++i;
    }

    while (i<l_count)
    {
        f_func( *f_ioIt1, *f_ioIt2, *f_ioIt3);
        ++f_ioIt1;
        ++f_ioIt2;
        ++f_ioIt3;

        f_func( *f_ioIt1, *f_ioIt2, *f_ioIt3);
        ++f_ioIt1;
        ++f_ioIt2;
        ++f_ioIt3;

        f_func( *f_ioIt1, *f_ioIt2, *f_ioIt3);
        ++f_ioIt1;
        ++f_ioIt2;
        ++f_ioIt3;

        f_func( *f_ioIt1, *f_ioIt2, *f_ioIt3);
        ++f_ioIt1;
        ++f_ioIt2;
        ++f_ioIt3;
        i+=intern::CUnroll4::Offset;
    }

    return f_func;
}

//---------------------------------------------------------------------
//  generate_n
//---------------------------------------------------------------------

template <class FwItType, class FuncType, class CountType>
inline
void        vfc::generate_n (FwItType f_fwIt, FuncType f_func, CountType f_countValue)
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c1bd0c730243384ef7-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        *f_fwIt = f_func();
        ++f_fwIt;
        ++i;
    }

    while (i<l_count)
    {
        *f_fwIt = f_func();
        ++f_fwIt;

        *f_fwIt = f_func();
        ++f_fwIt;

        *f_fwIt = f_func();
        ++f_fwIt;

        *f_fwIt = f_func();
        ++f_fwIt;
        i+=intern::CUnroll4::Offset;
    }
}

//---------------------------------------------------------------------
//  transform_n
//---------------------------------------------------------------------

template <class InItType, class OutItType, class FuncType, class CountType>
inline
OutItType   vfc::transform_n (InItType f_inIt, OutItType f_destIt, FuncType f_func,
                              CountType f_countValue)
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c10ed33212e7014be3-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        *f_destIt = f_func(*f_inIt);
        ++f_inIt;
        ++f_destIt;
        ++i;
    }

    while (i<l_count)
    {
        *f_destIt = f_func(*f_inIt);
        ++f_inIt;
        ++f_destIt;

        *f_destIt = f_func(*f_inIt);
        ++f_inIt;
        ++f_destIt;

        *f_destIt = f_func(*f_inIt);
        ++f_inIt;
        ++f_destIt;

        *f_destIt = f_func(*f_inIt);
        ++f_inIt;
        ++f_destIt;
        i+=intern::CUnroll4::Offset;
    }

    return f_destIt;
}

//---------------------------------------------------------------------
//  transform_n
//---------------------------------------------------------------------

template <class InIt1Type, class InIt2Type, class OutItType, class FuncType, class CountType>
inline
OutItType   vfc::transform_n (InIt1Type f_inIt1, InIt2Type f_inIt2, OutItType f_destIt, // PRQA S 2755 # Technical debt L6 id=00c149ef9dce49884b9c-df4cf9ec4ac7a665
                              FuncType f_func, CountType f_countValue)
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c1631e091417984552-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        *f_destIt = f_func( *f_inIt1, *f_inIt2);
        ++f_inIt1;
        ++f_inIt2;
        ++f_destIt;
        ++i;
    }

    while (i<l_count)
    {
        *f_destIt = f_func( *f_inIt1, *f_inIt2);
        ++f_inIt1;
        ++f_inIt2;
        ++f_destIt;

        *f_destIt = f_func( *f_inIt1, *f_inIt2);
        ++f_inIt1;
        ++f_inIt2;
        ++f_destIt;

        *f_destIt = f_func( *f_inIt1, *f_inIt2);
        ++f_inIt1;
        ++f_inIt2;
        ++f_destIt;

        *f_destIt = f_func( *f_inIt1, *f_inIt2);
        ++f_inIt1;
        ++f_inIt2;
        ++f_destIt;
        i+=intern::CUnroll4::Offset;
    }

    return f_destIt;
}

//---------------------------------------------------------------------
//  transform
//---------------------------------------------------------------------

template<class InputIt, class OutputIt, class UnaryOperation>
inline
OutputIt vfc::transform(InputIt first1, InputIt last1, OutputIt d_first, UnaryOperation unary_op)
{
    while (first1 != last1)
    {
        *d_first = unary_op(*first1);
        ++first1;
        ++d_first;
    }
    return d_first;
}

template<class InputIt1, class InputIt2, class OutputIt, class BinaryOperation>
inline
OutputIt vfc::transform(InputIt1 first1, InputIt1 last1, InputIt2 first2, OutputIt d_first, BinaryOperation binary_op)
{
    while (first1 != last1)
    {
        *d_first = binary_op(*first1, *first2);
        ++first1;
        ++first2;
        ++d_first;
    }
    return d_first;
}

//=============================================================================
// modified STL for 1D random-access iterators (op[](n) square brackets)
//=============================================================================

//---------------------------------------------------------------------
//  for_each_square_n
//---------------------------------------------------------------------

template <class IOArgType, class FuncType, class CountType>
inline
FuncType    vfc::for_each_square_n (IOArgType& f_ioArg, FuncType f_func, CountType f_countValue) // PRQA S 2008 # Technical debt L2 id=00c1ae3550b2bf644f76-9c32ceedbd241cb4
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c1618d13b1b2b44c67-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        f_func( f_ioArg[i]);
        ++i;
    }

    while (i<l_count)
    {
        f_func( f_ioArg[i]);
        f_func( f_ioArg[i+1]); // PRQA S 3000 # Technical debt L2 id=00c19fcc2eb24a344cf8-850128a9468dd714
        f_func( f_ioArg[i+2]); // PRQA S 3000 # Technical debt L2 id=00c1cbad6fd0e8ac4180-c500795678a0b225
        f_func( f_ioArg[i+3]); // PRQA S 3000 # Technical debt L2 id=00c1f9f5bc723b05452a-f619803f982be24e
        i+=intern::CUnroll4::Offset;
    }

    return f_func;
}

//---------------------------------------------------------------------
//  for_each_square_n
//---------------------------------------------------------------------

template <class IOArg1Type, class IOArg2Type, class FuncType, class CountType>
inline
FuncType    vfc::for_each_square_n (IOArg1Type& f_ioArg1, IOArg2Type& f_ioArg2,
                                    FuncType f_func, CountType f_countValue) // PRQA S 2008 # Technical debt L2 id=00c15ae174dbe10f4fe6-2446816b598f7746
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c193e7dd9680c74e30-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        f_func( f_ioArg1[i], f_ioArg2[i]);
        ++i;
    }

    while (i<l_count)
    {
        f_func( f_ioArg1[i], f_ioArg2[i]);
        f_func( f_ioArg1[i+1], f_ioArg2[i+1]); // PRQA S 3000 # Technical debt L2 id=00c16872ff0239fd4de2-f9093fa238270a66
        f_func( f_ioArg1[i+2], f_ioArg2[i+2]); // PRQA S 3000 # Technical debt L2 id=00c1a1e61930b067445d-4c022b290060932b
        f_func( f_ioArg1[i+3], f_ioArg2[i+3]); // PRQA S 3000 # Technical debt L2 id=00c144b862ac40c64961-58085ac0e7f7a940
        i+=intern::CUnroll4::Offset;
    }
    return f_func;
}

//---------------------------------------------------------------------
//  for_each_square_n
//---------------------------------------------------------------------

template <class IOArg1Type, class IOArg2Type, class IOArg3Type, class FuncType, class CountType>
inline
FuncType    vfc::for_each_square_n (IOArg1Type& f_ioArg1, IOArg2Type& f_ioArg2,
                                    IOArg3Type& f_ioArg3, FuncType f_func, CountType f_countValue) // PRQA S 2008 # Technical debt L2 id=00c17e96574eb5f4433a-eb752fce78ff5627
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c13032ecc12cda43ef-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        f_func( f_ioArg1[i], f_ioArg2[i], f_ioArg3[i]);
        ++i;
    }

    while (i<l_count)
    {
        f_func( f_ioArg1[i], f_ioArg2[i], f_ioArg3[i]);
        f_func( f_ioArg1[i+1], f_ioArg2[i+1], f_ioArg3[i+1]); // PRQA S 3000 # Technical debt L2 id=00c18adddee600314b21-d6191476eecb0839
        f_func( f_ioArg1[i+2], f_ioArg2[i+2], f_ioArg3[i+2]); // PRQA S 3000 # Technical debt L2 id=00c1e724a8031eb74a6a-d7b0a4ffc06a8e98
        f_func( f_ioArg1[i+3], f_ioArg2[i+3], f_ioArg3[i+3]); // PRQA S 3000 # Technical debt L2 id=00c1285ed75fdc4e4297-73ec55dfc0c28cc2
        i+=intern::CUnroll4::Offset;
    }

    return f_func;
}

//---------------------------------------------------------------------
//  generate_square_n
//---------------------------------------------------------------------

template <class OutArgType, class FuncType, class CountType>
inline
void        vfc::generate_square_n (OutArgType& f_outArg, FuncType f_func, CountType f_countValue)
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c10ffac8ac8d9644ff-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        f_outArg[i] = f_func();
        ++i;
    }

    while (i<l_count)
    {
        f_outArg[i] = f_func();
        f_outArg[i+1] = f_func(); // PRQA S 3000 # Technical debt L2 id=00c1738b8dfd790e4ebc-0f9c0b7a623486c9
        f_outArg[i+2] = f_func(); // PRQA S 3000 # Technical debt L2 id=00c1bbf0e70bdb9143c1-77b441aea6e35286
        f_outArg[i+3] = f_func(); // PRQA S 3000 # Technical debt L2 id=00c1160ca408e4f84f8c-70e417c94dd923d7
        i+=intern::CUnroll4::Offset;
    }
}

//---------------------------------------------------------------------
//  transform_square_n
//---------------------------------------------------------------------

template <class InArgType, class OutArgType, class FuncType, class CountType>
inline
void        vfc::transform_square_n (const InArgType& f_inArg, OutArgType& f_destArg,
                                     FuncType f_func, CountType f_countValue)
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c1db0571acc60748d7-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        f_destArg[i] = f_func(f_inArg[i]); // PRQA S 3000 # Technical debt L2 id=00c11906dc1466134eae-064c8dd0f12dd519
        ++i;
    }

    while (i<l_count)
    {
        f_destArg[i] = f_func(f_inArg[i]); // PRQA S 3000 # Technical debt L2 id=00c15e9ea47f2e2b436d-064c8dd0f12dd519
        f_destArg[i+1] = f_func(f_inArg[i+1]); // PRQA S 3000 # Technical debt L2 id=00c1ec09d1f65fe840f1-4cf0ebc43e54bab4
        f_destArg[i+2] = f_func(f_inArg[i+2]); // PRQA S 3000 # Technical debt L2 id=00c1edfad33346744fc1-5c16fdc663f78adc
        f_destArg[i+3] = f_func(f_inArg[i+3]); // PRQA S 3000 # Technical debt L2 id=00c1774cee71711542fc-c8afec8ae2eba7ba
        i+=intern::CUnroll4::Offset;
    }
}

//---------------------------------------------------------------------
//  transform_square_n
//---------------------------------------------------------------------

template <class InArg1Type, class InArg2Type, class OutArgType, class FuncType, class CountType>
inline
void        vfc::transform_square_n (const InArg1Type& f_inArg1, const InArg2Type& f_inArg2,
                                     OutArgType& f_destArg, FuncType f_func, CountType f_countValue)
{
    VFC_REQUIRE(notNegative(f_countValue));

    using unsigned_counttype = typename vfc::TSigned2Unsigned<CountType>::type;

    const unsigned_counttype l_count = f_countValue; // PRQA S 3000 # Technical debt L2 id=00c187e24f496085438d-c82fe2a319f97155
    const unsigned_counttype l_bitmask = static_cast<unsigned_counttype>(intern::CUnroll4::Bitmask);
    const unsigned_counttype unaligned = static_cast<unsigned_counttype>(l_count & l_bitmask);

    unsigned_counttype i = 0;
    while (i<unaligned)
    {
        f_destArg[i] = f_func( f_inArg1[i], f_inArg2[i]); // PRQA S 3000 # Technical debt L2 id=00c169052e2e45d7472d-e26b4ac3f299bd49
        ++i;
    }

    while (i<l_count)
    {
        f_destArg[i] = f_func( f_inArg1[i], f_inArg2[i]); // PRQA S 3000 # Technical debt L2 id=00c1def56a0e1a8d4902-e26b4ac3f299bd49
        f_destArg[i+1] = f_func( f_inArg1[i+1], f_inArg2[i+1]); // PRQA S 3000 # Technical debt L2 id=00c1ba8a77f38fc241fa-ea4d875b69254cbe
        f_destArg[i+2] = f_func( f_inArg1[i+2], f_inArg2[i+2]); // PRQA S 3000 # Technical debt L2 id=00c18dbbd41958a644d9-656224320fc73834
        f_destArg[i+3] = f_func( f_inArg1[i+3], f_inArg2[i+3]); // PRQA S 3000 # Technical debt L2 id=00c17abe203c4d5d4a3c-225803715b58fe5a
        i+=intern::CUnroll4::Offset;
    }

}
    //-------------------------------------------------------------------------
    // conditional doxygen documentation
    /// @cond VFC_DOXY_INTERN
    //-------------------------------------------------------------------------
    namespace vfc_swap_impl
    {
        template<class ValueType>
        inline
        void swap_impl(ValueType& f_left, ValueType& f_right)
        {
            using namespace stlalias;   //use std::swap if argument dependent lookup fails // PRQA S 2520 # Technical debt L2 id=00c19e37bf1947a44dbf-d95ec33bd62b1646
            swap( f_left, f_right);
        }

        template<class ValueType, vfc::int32_t SizeValue>
        inline
        void swap_impl(ValueType (& f_left)[SizeValue], ValueType (& f_right)[SizeValue])
        {
            for (vfc::int32_t i = 0; i < SizeValue; ++i)
            {
                ::vfc_swap_impl::swap_impl(f_left[i], f_right[i]);
            }
        }
    }
    //-------------------------------------------------------------------------
    /// @endcond
    // of VFC_DOXY_INTERN
    //-------------------------------------------------------------------------

    //---------------------------------------------------------------------
    // min
    //---------------------------------------------------------------------
    template<class ValueType>
    constexpr
    vfc::MinMaxReturnType<ValueType> vfc::min(const ValueType& a, const ValueType& b)
    {
        static_assert(!TIsFloating<ValueType>::value || TIsValidFloating<ValueType>::value, "invalid floating type used for min");
        return (a <= b) ? a : b;
    }

    //---------------------------------------------------------------------
    // min
    //---------------------------------------------------------------------
    template<class ValueType>
    constexpr
    const ValueType vfc::min(const ValueType&& a, const ValueType&& b)
    {
        static_assert(!TIsFloating<ValueType>::value || TIsValidFloating<ValueType>::value, "invalid floating type used for min");
        return (a <= b) ? a : b;
    }

    //---------------------------------------------------------------------
    // min
    //---------------------------------------------------------------------
    template<class ValueType>
    constexpr
    const ValueType vfc::min(const ValueType&& a, const ValueType& b)
    {
        static_assert(!TIsFloating<ValueType>::value || TIsValidFloating<ValueType>::value, "invalid floating type used for min");
        return (a <= b) ? a : b;
    }

    //---------------------------------------------------------------------
    // min
    //---------------------------------------------------------------------
    template<class ValueType>
    constexpr
    const ValueType vfc::min(const ValueType& a, const ValueType&& b)
    {
        static_assert(!TIsFloating<ValueType>::value || TIsValidFloating<ValueType>::value, "invalid floating type used for min");
        return (a <= b) ? a : b;
    }

    //---------------------------------------------------------------------
    // min nan propagate
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    ValueType vfc::minNaNPropagate(const ValueType& a, const ValueType& b)
    {
        static_assert(TIsValidFloating<ValueType>::value, "Function minNaNPropagate() is usable only with floats.");
        return vfc::intern::NanPropagateDelegate<ValueType>::minNaNPropagate(a,b);
    }

    //---------------------------------------------------------------------
    // min_element
    //---------------------------------------------------------------------
    // qacpp-2008-R3: Size of argument unknown in template context.
    // qacpp-2009-R2: Size of argument unknown in template context.
    template<typename IteratorType>
    IteratorType vfc::min_element(IteratorType first, IteratorType last) // PRQA S 2008 # R3 // PRQA S 2009 # R2
    {
        using iter_value_type = typename stlalias::iterator_traits<IteratorType>::value_type;
        static_assert(!TIsFloating<iter_value_type>::value || TIsValidFloating<iter_value_type>::value,
            "invalid floating type used for min_element");

        const auto comp = [](const iter_value_type& lhs, const iter_value_type& rhs) -> bool { return (lhs < rhs); };

        return vfc::min_element(first, last, comp);
    }

    //---------------------------------------------------------------------
    // min_element compare
    //---------------------------------------------------------------------
    // qacpp-2008-R3: Size of argument unknown in template context.
    // qacpp-2009-R2: Size of argument unknown in template context.
    template<typename IteratorType, typename CompareType>
    IteratorType vfc::min_element(IteratorType first, IteratorType last, CompareType comp) // PRQA S 2008 # R3 // PRQA S 2009 # R2
    {
        using iter_value_type = typename stlalias::iterator_traits<IteratorType>::value_type;
        static_assert(!TIsFloating<iter_value_type>::value || TIsValidFloating<iter_value_type>::value,
            "invalid floating type used for min_element");

        if (first == last)
        {
            return last;
        }

        IteratorType smallest = first;
        ++first;
        for (; first != last; ++first)
        {
            if (comp(*first, *smallest))
            {
                smallest = first;
            }
        }
        return smallest;
    }

    //---------------------------------------------------------------------
    // max
    //---------------------------------------------------------------------
    template<class ValueType>
    constexpr
    vfc::MinMaxReturnType<ValueType> vfc::max(const ValueType& a, const ValueType& b)
    {
        static_assert(!TIsFloating<ValueType>::value || TIsValidFloating<ValueType>::value, "invalid floating type used for max");
        return (a >= b) ? a : b;
    }

    //---------------------------------------------------------------------
    // max
    //---------------------------------------------------------------------
    template<class ValueType>
    constexpr
    const ValueType vfc::max(const ValueType&& a, const ValueType&& b)
    {
        static_assert(!TIsFloating<ValueType>::value || TIsValidFloating<ValueType>::value, "invalid floating type used for max");
        return (a >= b) ? a : b;
    }

    //---------------------------------------------------------------------
    // max
    //---------------------------------------------------------------------
    template<class ValueType>
    constexpr
    const ValueType vfc::max(const ValueType&& a, const ValueType& b)
    {
        static_assert(!TIsFloating<ValueType>::value || TIsValidFloating<ValueType>::value, "invalid floating type used for max");
        return (a >= b) ? a : b;
    }

    //---------------------------------------------------------------------
    // max
    //---------------------------------------------------------------------
    template<class ValueType>
    constexpr
    const ValueType vfc::max(const ValueType& a, const ValueType&& b)
    {
        static_assert(!TIsFloating<ValueType>::value || TIsValidFloating<ValueType>::value, "invalid floating type used for max");
        return (a >= b) ? a : b;
    }

    //---------------------------------------------------------------------
    // max nan propagate
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    ValueType  vfc::maxNaNPropagate(const ValueType& a, const ValueType& b)
    {
        static_assert(TIsValidFloating<ValueType>::value, "Function maxNaNPropagate() is usable only with floats.");
        return vfc::intern::NanPropagateDelegate<ValueType>::maxNaNPropagate(a,b);
    }

    //---------------------------------------------------------------------
    // max_element
    //---------------------------------------------------------------------
    // qacpp-2008-R3: Size of argument unknown in template context.
    // qacpp-2009-R2: Size of argument unknown in template context.
    template<typename IteratorType>
    IteratorType vfc::max_element(IteratorType first, IteratorType last) // PRQA S 2008 # R3 // PRQA S 2009 # R2
    {
        using iter_value_type = typename stlalias::iterator_traits<IteratorType>::value_type;
        static_assert(!TIsFloating<iter_value_type>::value || TIsValidFloating<iter_value_type>::value,
            "invalid floating type used for max_element");

        const auto comp = [](const iter_value_type& lhs, const iter_value_type& rhs) -> bool { return (lhs < rhs); };

        return vfc::max_element(first, last, comp);
    }

    //---------------------------------------------------------------------
    // max_element compare
    //---------------------------------------------------------------------
    // qacpp-2008-R3: Size of argument unknown in template context.
    // qacpp-2009-R2: Size of argument unknown in template context.
    template<typename IteratorType, typename CompareType>
    IteratorType vfc::max_element(IteratorType first, IteratorType last, CompareType comp) // PRQA S 2008 # R3 // PRQA S 2009 # R2
    {
        using iter_value_type = typename stlalias::iterator_traits<IteratorType>::value_type;
        static_assert(!TIsFloating<iter_value_type>::value || TIsValidFloating<iter_value_type>::value,
            "invalid floating type used for max_element");

        if (first == last)
        {
            return last;
        }

        IteratorType greatest = first;
        ++first;
        for (; first != last; ++first)
        {
            if (comp(*greatest, *first))
            {
                greatest = first;
            }
        }
        return greatest;
    }

    //---------------------------------------------------------------------
    // minmax_element
    //---------------------------------------------------------------------
    template<typename IteratorType>
    vfc::TPair<IteratorType, IteratorType> vfc::minmax_element(IteratorType f_first, IteratorType f_last)
    {
        using iter_value_type = typename stlalias::iterator_traits<IteratorType>::value_type;
        static_assert(!TIsFloating<iter_value_type>::value || TIsValidFloating<iter_value_type>::value,
            "invalid floating type used for minmax_element");

        const auto comp = [](const iter_value_type& lhs, const iter_value_type& rhs) -> bool { return (lhs < rhs); };

        return vfc::minmax_element(f_first, f_last, comp);
    }

    //---------------------------------------------------------------------
    // minmax_element compare
    //---------------------------------------------------------------------
    template<typename IteratorType, typename CompareType>
    vfc::TPair<IteratorType, IteratorType> vfc::minmax_element(IteratorType f_first, IteratorType f_last, CompareType f_comp)
    {
        using iter_value_type = typename stlalias::iterator_traits<IteratorType>::value_type;
        static_assert(!TIsFloating<iter_value_type>::value || TIsValidFloating<iter_value_type>::value,
            "invalid floating type used for minmax_element");

        IteratorType smallest = f_first;
        IteratorType greatest = f_first;

        // Return first element if no element is present
        if (f_first == f_last) {
            return { smallest, greatest };
        }

        ++f_first;
        // Return first element if one element is present
        if (f_first == f_last) {
            return { smallest, greatest };
        }

        // Check whether the second element is smaller or greater than the first element
        if (f_comp(*f_first, *smallest)) {
            smallest = f_first;
        }
        else {
            greatest = f_first;
        }

        // The first element are already checked, the Increment can be performed.
        ++f_first;

        // In each step, 2 elements with 3 comparisons from the given range are processed, resulting in 3/2n comparisons.
        // Example: If first < second, then we only need to check min(first, smallest) & max(second, largest) else vice-versa.
        IteratorType iter1 = f_first;
        while (iter1 != f_last) {
            IteratorType iter2 = iter1;
            ++iter1;
            if (iter1 == f_last) {
                if (f_comp(*iter2, *smallest)) {
                    smallest = iter2;
                }
                else if (!(f_comp(*iter2, *greatest))) {
                    greatest = iter2;
                }
                else {
                    // Else case not required, since smallest and largest value already determined
                }
                break;
            }
            else {
                bool iter1Smaller = f_comp(*iter1, *iter2);
                IteratorType smallerIter = (iter1Smaller ? iter1 : iter2);
                IteratorType greaterIter = (iter1Smaller ? iter2 : iter1);
                if (f_comp(*smallerIter, *smallest)) {
                    smallest = smallerIter;
                }
                if (!(f_comp(*greaterIter, *greatest))) {
                    greatest = greaterIter;
                }
            }
            ++iter1;
        }

        return { smallest, greatest };
    }

    //---------------------------------------------------------------------
    //  swap
    //---------------------------------------------------------------------

    template<class Arg1Type, class Arg2Type>
    inline
    void vfc::swap(Arg1Type& f_left, Arg2Type& f_right)
    {
        ::vfc_swap_impl::swap_impl(f_left, f_right);
    }

    //---------------------------------------------------------------------
    //  sort
    //---------------------------------------------------------------------

    template <class ArgType>
    inline
    void    vfc::sort(ArgType& f_a, ArgType& f_b)
    {
        // sorting
        //  a  b
        //  <-->

        if (f_a > f_b)
        {
            ::vfc::swap(f_a, f_b);
        }
    }

    //---------------------------------------------------------------------
    //  sort
    //---------------------------------------------------------------------

    template <class ArgType>
    inline
    void vfc::sort(ArgType& f_a, ArgType& f_b, ArgType& f_c)
    {
        // sorting
        //  a  b  c
        //  <-->
        //  <----->
        //     <-->

        ::vfc::sort(f_a, f_b);
        ::vfc::sort(f_a, f_c);
        ::vfc::sort(f_b, f_c);
    }

    //---------------------------------------------------------------------
    //  sort
    //---------------------------------------------------------------------

    template <class ArgType>
    inline
    void vfc::sort(ArgType& f_a, ArgType& f_b, ArgType& f_c, ArgType& f_d)
    {
        // sorting
        //  a  b  c  d
        //  <-->
        //        <-->
        //  <----->
        //     <----->
        //     <-->

        ::vfc::sort(f_a, f_b);
        ::vfc::sort(f_c, f_d);
        ::vfc::sort(f_a, f_c);
        ::vfc::sort(f_b, f_d);
        ::vfc::sort(f_b, f_c);
    }

    //---------------------------------------------------------------------
    //  reverse
    //---------------------------------------------------------------------
    // qacpp-2008-R3: Size of argument unknown in template context.
    template<class IteratorType>
    inline
    void vfc::reverse(IteratorType first, IteratorType last) // PRQA S 2008 # R3
    {
        while(first!=last)
        {
	        --last;
	        if (first==last)
            {
                break;   // odd number of items, middle item reached
            }
            vfc::swap(*first, *last);
	        ++first;
        }
    }

    //---------------------------------------------------------------------
    //  unstable shellsort: Sorts container of types TList, TVector TFixedList, TCircularBuffer and
    //  TCArray in ascending order of value types u32,i32 and f32
    //---------------------------------------------------------------------
    template <class IteratorType>
    inline
    void vfc::shellSort(IteratorType first, IteratorType last) // PRQA S 2755 # Technical debt L6 id=00c16f9a932211554606-461eb80bc62afb53 // PRQA S 2009 # Technical debt L2 id=00c19e12413b08b74e24-a3aefb48d3cb1ab7
    {
        using diff_type = typename stlalias::iterator_traits<IteratorType>::difference_type;
        const diff_type l_distance = vfc::distance(first, last);
        // The difference type (vfc::int32_t) ranges from -2147483648 ... 0 ... 2147483647
        // Sorting done only for positive distance value
        VFC_ASSERT(vfc::notNegative(l_distance));
        // This check is done because to avoid overflow of l_powerOfFour.
        // Therefore the maximum elements that can be supported is 1073790977
        VFC_ASSERT(l_distance <= static_cast<diff_type>(1073790977));

        const vfc::uint32_t l_numOfElements = static_cast<vfc::uint32_t>(l_distance);
        vfc::uint32_t l_gap = 1;
        vfc::uint32_t l_powerOfTwo = 1;
        vfc::uint32_t l_powerOfFour = 1;

        // Calculation of l_gap based on 4^k + 3*2^(k-1) + 1, prefixed with 1, k>0
        while (l_gap < l_numOfElements)
        {
            l_powerOfTwo = l_powerOfTwo * 2;
            l_powerOfFour = l_powerOfFour * 4;
            l_gap = l_powerOfFour + 3 * (l_powerOfTwo >> 1) + 1;
        }

        while (l_gap != 1)
        {
            l_powerOfTwo = l_powerOfTwo >> 1;
            l_powerOfFour = l_powerOfFour >> 2;
            l_gap = l_powerOfFour + 3 * (l_powerOfTwo >> 1) + 1;

            for (vfc::uint32_t i = l_gap; i < l_numOfElements; ++i)
            {
                vfc::uint32_t j = i;
                IteratorType it_j = first;
                IteratorType it_cond = first;
                vfc::advance(it_j, j);
                const typename stlalias::iterator_traits<IteratorType>::value_type temp = *(it_j);
                it_j = first;
                vfc::advance(it_cond, j - l_gap);
                while (j >= l_gap && *(it_cond) > temp)
                {
                    vfc::advance(it_j, j);
                    *(it_j) = *(it_cond);
                    it_j = first;
                    j = j - l_gap;
                    if (j >= l_gap)
                    {
                        it_cond = first;
                        vfc::advance(it_cond, j - l_gap);
                    }
                }
                vfc::advance(it_j, j);
                *(it_j) = temp;
            }
        }
    }

    //---------------------------------------------------------------------
    //  unstable shellsort: Sorts container of type TList, TVector TFixedList, TCircularBuffer and
    //  TCArray based on user defined CompareType comp for values of types u32,i32 and f32
    //---------------------------------------------------------------------
    template <class IteratorType, class CompareType>
    inline
    void vfc::shellSort(IteratorType first, IteratorType last, CompareType comp) // PRQA S 2755 # Technical debt L6 id=00c1cef297173df14dcc-e3e4a3dc98f5d91f // PRQA S 2009 # Technical debt L2 id=00c1c04577d0851f4080-9ae2dddbf109588c
    {
        using diff_type = typename stlalias::iterator_traits<IteratorType>::difference_type;
        const diff_type l_distance = vfc::distance(first, last);
        // The difference type (vfc::int32_t) ranges from -2147483648 ... 0 ... 2147483647
        // Sorting done only for positive distance value
        VFC_ASSERT(vfc::notNegative(l_distance));
        // This check is done because to avoid overflow of l_powerOfFour.
        // Therefore the maximum elements that can be supported is 1073790977
        VFC_ASSERT(l_distance <= static_cast<diff_type>(1073790977));

        const vfc::uint32_t l_numOfElements = static_cast<vfc::uint32_t>(l_distance);
        vfc::uint32_t l_gap = 1;
        vfc::uint32_t l_powerOfTwo = 1;
        vfc::uint32_t l_powerOfFour = 1;

        // Calculation of l_gap based on 4^k + 3*2^(k-1) + 1, prefixed with 1, k>0
        while (l_gap < l_numOfElements)
        {
            l_powerOfTwo = l_powerOfTwo * 2;
            l_powerOfFour = l_powerOfFour * 4;
            l_gap = l_powerOfFour + 3 * (l_powerOfTwo >> 1) + 1;
        }

        while (l_gap != 1)
        {
            l_powerOfTwo = l_powerOfTwo >> 1;
            l_powerOfFour = l_powerOfFour >> 2;
            l_gap = l_powerOfFour + 3 * (l_powerOfTwo >> 1) + 1;

            for (vfc::uint32_t i = l_gap; i < l_numOfElements; ++i)
            {
                vfc::uint32_t j = i;
                IteratorType it_j = first;
                IteratorType it_cond = first;
                vfc::advance(it_j, j);
                const typename stlalias::iterator_traits<IteratorType>::value_type temp = *(it_j);
                it_j = first;
                vfc::advance(it_cond, j - l_gap);
                while (j >= l_gap && comp(temp,*(it_cond)))
                {
                    vfc::advance(it_j, j);
                    *(it_j) = *(it_cond);
                    it_j = first;
                    j = j - l_gap;
                    if (j >= l_gap)
                    {
                        it_cond = first;
                        vfc::advance(it_cond, j - l_gap);
                    }
                }
                vfc::advance(it_j, j);
                *(it_j) = temp;
            }
        }
    }

    //---------------------------------------------------------------------
    //  distance
    //---------------------------------------------------------------------
    template <class IteratorType>
    inline
    typename stlalias::iterator_traits<IteratorType>::difference_type
    vfc::distance(IteratorType iter1, IteratorType iter2) // PRQA S 2009 # Technical debt L2 id=00c12be62f8f88ec44c6-8b7cf7815ce64dcf
    {
        // Overloaded function call
        using cat = typename stlalias::iterator_traits<IteratorType>::iterator_category;
        return vfc::intern::distance<IteratorType>(iter1, iter2, cat());
    }

    //---------------------------------------------------------------------
    //  advance
    //---------------------------------------------------------------------
    template <class IteratorType>
    inline
    void vfc::advance(IteratorType& iter, vfc::uint32_t nsteps)
    {
        // Overloaded function call
        using cat = typename stlalias::iterator_traits<IteratorType>::iterator_category;
        vfc::intern::advance<IteratorType>(iter, nsteps, cat()); // PRQA S 3072 # Technical debt L2 id=00c1f248005d45d94e18-906216a508017d10
    }

    //---------------------------------------------------------------------
    //  distance - RandomAccessIterator
    //---------------------------------------------------------------------
    template <class IteratorType>
    inline
    typename stlalias::iterator_traits<IteratorType>::difference_type
    vfc::intern::distance(IteratorType iter1, IteratorType iter2,
        vfc::random_access_iterator_tag)
    {
        // Calculate distance between two random access iterators
        return (iter2 - iter1); // PRQA S 2668 # Technical debt L5 id=00c1d7827d79dc194383-57d6fc0dc7ff3767 // PRQA S 3705 # Technical debt L2 id=00c1ca14d05d62c1431a-22d57725f69731f9
    }

    //---------------------------------------------------------------------
    //  distance - BidirectionalIterator
    //---------------------------------------------------------------------
    template <class IteratorType>
    inline
    typename stlalias::iterator_traits<IteratorType>::difference_type
    vfc::intern::distance(IteratorType iter1, IteratorType iter2, // PRQA S 2009 # Technical debt L2 id=00c161a6ee2ae629484a-053312d009a021bd // PRQA S 2008 # Technical debt L2 id=00c112d4f338ac6a498b-db232b99ef14d247
        vfc::bidirectional_iterator_tag)
    {
        typename stlalias::iterator_traits<IteratorType>::difference_type l_dist = 0;
        IteratorType l_it = iter1;
        while (l_it != iter2) {
            vfc::ignoreReturn(++l_it);  // Dubious QACPP-3804 // PRQA S 3360 # Technical debt L2 id=00c1c955bdc05d514591-29f0956d4be2fc5e
            ++l_dist;
        }
        return l_dist;
    }

    //---------------------------------------------------------------------
    //  advance - RandomAccessIterator
    //---------------------------------------------------------------------
    template <class IteratorType>
    inline
    void vfc::intern::advance(IteratorType& iter, vfc::uint32_t nsteps,
        vfc::random_access_iterator_tag)
    {
        // Advance RandomAccessIterator by nsteps
        iter += nsteps; // PRQA S 3705 # Technical debt L2 id=0158b15bd51619424951-e06f46690812f75c
    }

    //---------------------------------------------------------------------
    //  advance - ForwardAccessIterator
    //---------------------------------------------------------------------
    template <class IteratorType>
    inline
    void vfc::intern::advance(IteratorType& iter, vfc::uint32_t nsteps,
            vfc::forward_iterator_tag)
    {
        for (vfc::uint32_t i = 0; i < nsteps; ++i)
        {
            ++iter;
        }
    }

    /// helper function for lower_bound and upper_bound
    /// @tparam IteratorType Type of iterator.
    /// @tparam ValueType Type Values pointed to by iterators.
    /// @tparam SortType BinaryPredicate type taking two
    ///         IteratorType::value_type parameters defining the order by which
    ///         the iterator range is sorted.
    /// @tparam CompareType BinaryPredicate type taking an
    ///         IteratorType::value_type and a ValueType parameter compatible with SortType.
    /// @return Return the first iterator where CompareType(it,value) returns
    ///         false or last if no such iterator exists
    /// @note It is possible to use a CompareType with mixed arguments such that
    ///       the IteratorType::value_type and the ValueType are different. The
    ///       idea is to support searching in sorted lists of complex objects
    ///       with a custom comparison operation with mixed types. In that case
    ///       we require all mixed overloads to be present.
    template <class IteratorType, class ValueType, class SortType, class CompareType>
    inline
    IteratorType vfc::intern::find_bound(IteratorType first, IteratorType last, const ValueType& value, SortType sorter, CompareType comp)
    {
        using diff_type = typename stlalias::iterator_traits<IteratorType>::difference_type;

        const diff_type dist = vfc::distance<IteratorType>(first, last);

        VFC_REQUIRE2( vfc::notNegative(dist) , "Distance of iterators must not be negative");
        // need to cast to diff_type to avoid signed <-> unsigned compare, diff_type can be 64 bit wide so best to cast to larger type
        VFC_REQUIRE2( intern::safeLessEqual(dist, vfc::uint32_t{vfc::numeric_limits<vfc::uint32_t>::max()}), "Distance of iterators exceed 32 bits.");
        // Casting to uint32_t to avoid implicit cast when calling advance().
        uint32_t range = static_cast<uint32_t>(dist);
        uint32_t hrange = range / 2;

        IteratorType it = first;
        while (range > 0)
        {
            vfc::advance<IteratorType>(it, hrange);
            VFC_REQUIRE2(false==sorter(*it, *first), "Sorting assertion invalid"); // PRQA S 3010 # Technical debt L2 id=00c1247c68b737d9463e-eff91e9f1ff7fde2
            vfc::nop(sorter);
            if (comp(*it, value)) // PRQA S 3010 # Technical debt L2 id=00c1e95c9bafcf594865-a95ad40d3699a1a5
            {
                vfc::advance<IteratorType>(it, 1);
                range -= hrange + 1;
                VFC_REQUIRE2(0==range || false==sorter(*it, *first), "Sorting assertion invalid"); // PRQA S 3010 # Technical debt L2 id=00c1f26cbe3ca0f148c4-da50a20efca1189c
                first = it;
            }
            else
            {
                range = hrange;
            }
            hrange = range / 2;
            it = first;
        }

        return first;
    }


    //---------------------------------------------------------------------
    //  lower_bound
    //---------------------------------------------------------------------

    template <class IteratorType, class ValueType>
    inline
    IteratorType vfc::lower_bound(IteratorType first,
                                  IteratorType last,
                                  const ValueType &value)
    {
        using iter_value_type = typename stlalias::iterator_traits<IteratorType>::value_type;
        static_assert(!TIsFloating<iter_value_type>::value || TIsValidFloating<iter_value_type>::value,
            "invalid floating type used for lower_bound");
        // here std::less could be used when available
        const auto sorter = [](const iter_value_type& lhs, const iter_value_type& rhs) -> bool { return (lhs < rhs); };
        const auto comp   = [](const iter_value_type& lhs, const ValueType& rhs) -> bool { return (lhs < rhs); }; // PRQA S 2427 # Tool issue, see CDF-1532 // PRQA S 3010 # Technical debt L2 id=00c1e19da43c537d4306-27079be915876324

        return vfc::intern::find_bound(first, last, value, sorter, comp);
    }

    //---------------------------------------------------------------------
    //  lower_bound
    //---------------------------------------------------------------------

    template <class IteratorType, class ValueType, class CompareType>
    inline
    IteratorType vfc::lower_bound(IteratorType first,
                                  IteratorType last,
                                  const ValueType& value,
                                  CompareType comp)
    {
        using iter_value_type = typename stlalias::iterator_traits<IteratorType>::value_type;
        static_assert(!TIsFloating<iter_value_type>::value || TIsValidFloating<iter_value_type>::value,
            "invalid floating type used for lower_bound");
        VFC_REQUIRE2(first==last || false==comp(*first, *first), "Comparison operator must not be reflexive, i.e. comp(x,x) must be false for all x"); // PRQA S 3010 # Technical debt L2 id=00c168816eddb97a48c5-5cf3d9c38ade71ba

        return vfc::intern::find_bound(first, last, value, comp, comp);
    }

    //---------------------------------------------------------------------
    //  upper_bound
    //---------------------------------------------------------------------

    template <class IteratorType, class ValueType>
    inline
    IteratorType vfc::upper_bound(IteratorType first,
                                  IteratorType last,
                                  const ValueType &value)
    {
        using iter_value_type = typename stlalias::iterator_traits<IteratorType>::value_type;
        static_assert(!TIsFloating<iter_value_type>::value || TIsValidFloating<iter_value_type>::value,
            "invalid floating type used for upper_bound");

        // here std::less could be used when available
        const auto sorter    = [](const iter_value_type& lhs, const iter_value_type& rhs) -> bool { return (lhs < rhs); };
        // here we avoid using "lhs <= rhs" so users need not implement operator<= for their type (operator< is enough)
        const auto compUpper = [](const iter_value_type& lhs, const ValueType& rhs) -> bool { return false == (rhs < lhs); }; // PRQA S 2427 # Tool issue, see CDF-1532

        return vfc::intern::find_bound(first, last, value, sorter, compUpper);
    }

    //---------------------------------------------------------------------
    //  upper_bound
    //---------------------------------------------------------------------

    template <class IteratorType, class ValueType, class CompareType>
    inline
    IteratorType vfc::upper_bound(IteratorType first,
                                  IteratorType last,
                                  const ValueType& value,
                                  CompareType comp)
    {
        using iter_value_type = typename stlalias::iterator_traits<IteratorType>::value_type;
        static_assert(!TIsFloating<iter_value_type>::value || TIsValidFloating<iter_value_type>::value,
            "invalid floating type used for upper_bound");
        VFC_REQUIRE2(first==last || false==comp(*first, *first), "Comparison operator must not be reflexive, i.e. comp(x,x) must be false for all x");

        // reversed and negated comparison must be used for upper_bound
        const auto compUpper = [&comp](const iter_value_type& lhs, const ValueType& rhs) -> bool { return false == comp(rhs, lhs); }; // PRQA S 2427 # Tool issue, see CDF-1532

        return vfc::intern::find_bound(first, last, value, comp, compUpper);
    }

    //---------------------------------------------------------------------
    //  find
    //---------------------------------------------------------------------

    // qacpp-2008-R3: Size of argument unknown in template context.
    template<class IteratorType, class ValueType>
    inline
    IteratorType vfc::find(IteratorType first, // PRQA S 2008 # R3
                           IteratorType last, // PRQA S 2008 # R3
                           const ValueType& value)
    {
        for (; first != last; ++first) {
            if( user_types::comparison( *first, value )) {
                return first;
            }
        }
        return last;
    }

    //---------------------------------------------------------------------
    //  find_if
    //---------------------------------------------------------------------

    // qacpp-2008-R3: Size of argument unknown in template context.
    // qacpp-2009-R2: Size of argument unknown in template context.
    template<class IteratorType, class UnaryPredicate>
    inline
    IteratorType vfc::find_if(IteratorType first, // PRQA S 2008 # R3
                              IteratorType last, // PRQA S 2008 # R3
                              UnaryPredicate predicate) // PRQA S 2009 # R2
    {
        for (; first != last; ++first)
        {
            if (predicate(*first)) {
                return first;
            }
        }
        return last;
    }

    //---------------------------------------------------------------------
    //  find_if_not
    //---------------------------------------------------------------------

    // qacpp-2008-R3: Size of argument unknown in template context.
    // qacpp-2009-R2: Size of argument unknown in template context.
    template<class IteratorType, class UnaryPredicate>
    inline
    IteratorType vfc::find_if_not(IteratorType first, // PRQA S 2008 # R3
                                  IteratorType last, // PRQA S 2008 # R3
                                  UnaryPredicate predicate)  // PRQA S 2009 # R2
    {
        for (; first != last; ++first)
        {
            if (!predicate(*first)) {
                return first;
            }
        }
        return last;
    }

    //---------------------------------------------------------------------
    //  equal
    //---------------------------------------------------------------------
    // qacpp-2008-R3: Size of argument unknown in template context.
    // qacpp-2009-R2: Size of argument unknown in template context.
    template <class InputIt1, class InputIt2>
    inline
    bool vfc::equal(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2) // PRQA S 2008 # R3 // PRQA S 2009 # R2
    {
        using ValueType1 = typename std::iterator_traits<InputIt1>::value_type;
        using ValueType2 = typename std::iterator_traits<InputIt2>::value_type;
        static_assert(!(vfc::TIsValidFloating<ValueType1>::value || vfc::TIsValidFloating<ValueType2>::value),
            "For comparing floating point values please use the overload of this function taking a custom comparator.");
        auto comp = [](const ValueType1 &lhs, const ValueType2 &rhs) -> bool { return lhs == rhs; };
        return vfc::equal(first1, last1, first2, last2, comp);
    }

    // qacpp-2008-R3: Size of argument unknown in template context.
    // qacpp-2009-R2: Size of argument unknown in template context.
    template<class InputIt1, class InputIt2, class CompareType>
    inline
    bool vfc::equal(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2, CompareType comp) // PRQA S 2008 # R3 // PRQA S 2009 # R2
    {
        VFC_REQUIRE2(vfc::notNegative(vfc::distance(first1, last1)), "end iterator of first range not allowed before begin iterator");
        VFC_REQUIRE2(vfc::notNegative(vfc::distance(first2, last2)), "end iterator of second range not allowed before begin iterator");
        // if the length of the ranges is different no need to compare all
        if (vfc::intern::hasDistanceDifferenceWeak(first1, last1, first2, last2))
        {
            return false;
        }

        for (; first1 != last1 && first2 != last2; ++first1, ++first2)
        {
            if(!comp(*first1, *first2))
            {
                return false;
            }
        }
        return true;
    }

    //---------------------------------------------------------------------
    //  mismatch
    //---------------------------------------------------------------------
    template <class InputIt1, class InputIt2>
    inline
    vfc::TPair<InputIt1, InputIt2> vfc::mismatch(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2)
    {
        using ValueType1 = typename std::iterator_traits<InputIt1>::value_type;
        using ValueType2 = typename std::iterator_traits<InputIt2>::value_type;
        static_assert(!(vfc::TIsValidFloating<ValueType1>::value || vfc::TIsValidFloating<ValueType2>::value),
            "For comparing floating point values please use the overload of this function taking a custom comparator.");
        auto comp = [](const ValueType1 &lhs, const ValueType2 &rhs) -> bool { return lhs == rhs; };
        return vfc::mismatch(first1, last1, first2, last2, comp);
    }

    template<class InputIt1, class InputIt2, class CompareType>
    inline
    vfc::TPair<InputIt1, InputIt2> vfc::mismatch(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2, CompareType comp)
    {
        VFC_REQUIRE2(vfc::isSameContainerWeak(first1, last1), "iterators needs to point to the same container.");
        VFC_REQUIRE2(vfc::isSameContainerWeak(first2, last2), "iterators needs to point to the same container.");
        while (first1 != last1 && first2 != last2 && comp(*first1, *first2))
        {
            ++first1;
            ++first2;
        }
        return vfc::make_pair(first1, first2);
    }


    template <class InputIt1, class InputIt2>
    inline
    bool vfc::lexicographical_compare(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2)
    {
        using ValueType1 = typename std::iterator_traits<InputIt1>::value_type;
        using ValueType2 = typename std::iterator_traits<InputIt2>::value_type;
        auto comp = [](const ValueType1 &lhs, const ValueType2 &rhs) -> bool { return lhs < rhs; };
        return vfc::lexicographical_compare(first1, last1, first2, last2, comp);
    }

    template<class InputIt1, class InputIt2, class CompareType>
    inline
    bool vfc::lexicographical_compare(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2, CompareType comp)
    {
        VFC_REQUIRE2(first1==last1 || false==comp(*first1, *first1), "Comparison operator must not be reflexive, i.e. comp(x,x) must be false for all x");
        for (; (first1 != last1) && (first2 != last2); ++first1, ++first2)
        {
            if (comp(*first1, *first2))
            {
                return true;
            }
            if (comp(*first2, *first1))
            {
                return false;
            }
        }

        // we did not return in the previous loop, so the first N elements are equal with N being the min of the sizes
        // of the two ranges including empty ranges.
        // if they have the same length and all elements are equal we return false:
        //        first1 == last1 -> true, first2 != last2 -> false

        // if the first of the two ranges has less elements we return true:
        //        first1 == last1 -> true, first2 != last2 -> true

        // if the second of the two ranges has less elements we return false:
        //        first1 == last1 -> false, first2 != last2 -> false
        return (first1 == last1) && (first2 != last2);
    }


#endif //VFC_ALGORITHM_INL_INCLUDED
