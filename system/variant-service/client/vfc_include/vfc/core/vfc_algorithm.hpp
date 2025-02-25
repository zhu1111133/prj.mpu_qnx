//=============================================================================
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
/// @ingroup vfc_group_core_algorithms_stl
/// @par Revision History:
///     $Source: vfc_algorithm.hpp $
///     $Revision: 1.13 $
///     $Author: gaj2kor $
///     $Date: 2009/02/03 13:22:54MEZ $
///     $Locker:  $
///     $Name: 0032 RC1  $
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

#ifndef VFC_ALGORITHM_HPP_INCLUDED
#define VFC_ALGORITHM_HPP_INCLUDED

#include "vfc/core/vfc_tuple.hpp"   // used for minmax_element
#include "vfc/core/vfc_type_traits.hpp"
#include "vfc/core/vfc_types.hpp"      // used for size_t
#include "vfc/core/vfc_metaprog.hpp"   // used for TIf
#include <iterator>                    // used for iterator_traits

namespace vfc
{    // namespace vfc opened

    //=========================================================================
    //  DOXYGEN ADDTOGROUP vfc_group_core_algorithms_stl BEGIN
    //-------------------------------------------------------------------------
    /// @addtogroup vfc_group_core_algorithms_stl STL Enhancements
    /// @ingroup vfc_group_core_algorithms
    /// @brief STL enhancements.
    /// @{
    //-------------------------------------------------------------------------

    //=============================================================================
    /// @defgroup vfc_group_core_algorithm
    /// Basic STL-like algorithms on 1D arrays for dynamic sizes
    //=============================================================================

    //-------------------------------------------------------------------------
    /// applies a specified function object to each pair of elements of given
    /// sequences in a forward order  within a range and returns the function
    /// object.
    /// @dspec{454}     The SW component "vfc" shall apply a given function object to one or more items each coming
    ///                 from a given sequence in forward order and return the function object.
    /// @dsphinx{Algorithm - for_each(), FUNC_SW_VFC_ALGORITHM_FOR_EACH, closed, REQ_SW_VFC_ALGORITHM}
    /// \par implicit function object interface:
    /// \code
    /// class FunctorType
    /// {
    ///     void operator()(const ValueType1& val1, const ValueType2& val2);
    /// };
    /// \endcode
    /// @tparam InputIterator1  input iterator type of the first sequence
    /// @tparam InputIterator2  input iterator type of the second sequence
    /// @tparam FunctorType     user-defined functor type that is applied to each pair of elements in the range
    /// @param  f_first1        an input iterator addressing the position of the first element in the first sequence in the range to be operated on
    /// @param  f_last1         an input iterator addressing the position one past the final element in the first sequence in the range operated on.
    /// @param  f_first_2       an input iterator addressing the position of the first element in the second sequence in the range to be operated on
    /// @param  f_func          user-defined function object that is applied to each pair of elements in the range.
    /// @return copy of user-defined functor to which all elements of the sequence were passed
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class InputIterator1, class InputIterator2, class FunctorType>
    FunctorType    for_each        (  InputIterator1  f_first1,
                                      InputIterator1  f_last1,
                                      InputIterator2  f_first2,
                                      FunctorType     f_func
                                );

    //-------------------------------------------------------------------------
    /// assigns the values of specified number of elements from a source range
    /// to a destination range, iterating through the source sequence of elements
    /// and assigning them new positions in a forward direction.
    /// @dspec{458}     The SW component "vfc" shall copy a given number of items from an input sequence given by an
    ///                 input iterator to a given destination iterator processing the copies in forward order.
    /// @dsphinx{Algorithm - copy_n(), FUNC_SW_VFC_ALGORITHM_COPY_N, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam InputIterator   input iterator type of the first sequence
    /// @tparam OutputIterator  output iterator type of the sequence to store the specified number of elements to
    /// @tparam CountType       type for counting the number of copies
    /// @param  f_first  an input iterator addressing the position of the first element in the source range.
    /// @param  f_result an output iterator addressing the position of the first element in the destination range.
    /// @param  f_count  an unsigned integer type specifying the number of elements to be assigned
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class InputIterator, class OutputIterator, class CountType>
    void        copy_n            (   InputIterator   f_first,
                                      OutputIterator  f_result,
                                      CountType       f_count
                                );

    //-------------------------------------------------------------------------
    /// assigns the values of a specified number of elements from a source range
    /// to a destination range, iterating through the source sequence of elements
    /// and assigning them new positions in a backward direction.
    /// A typical use of copy_backward_n is to move a range of elements when
    /// source and destination ranges overlap and the source range lies before
    /// the destination range.
    /// @dspec{459}     The SW component "vfc" shall copy a given number of items from an input sequence given by
    ///                 an input iterator to a given destination iterator processing the copies in reverse order.
    /// @dsphinx{Algorithm - copy_backward_n(), FUNC_SW_VFC_ALGORITHM_COPY_BACKWARD_N, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam InputIterator  bidirectional input iterator type of the source sequence
    /// @tparam OutputIterator bidirectional output iterator type of the destination sequence
    /// @tparam CountType      type for counting the number of copies
    /// @param f_first  a bidirectional iterator pointing at the position directly
    ///                 behind the first element to be copied from the source range
    /// @param f_result a bidirectional iterator pointing at the position directly
    ///                 behind the first copied to position and the end of the destination range
    /// @param f_count  an unsigned integer type specifying the number of elements
    /// @note Iteration on source and destination will always be performed through operator--, i.e.
    ///   (f_first-1) is the first element to be copied and is also the last element of the range order.
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class InputIterator, class OutputIterator, class CountType>
    void        copy_backward_n    (  InputIterator    f_first,
                                      OutputIterator   f_result,
                                      CountType        f_count
                                );

    //-------------------------------------------------------------------------
    /// assigns a new value to a specified number of elements in a range beginning
    /// with a particular element.
    /// replaces std::fill_n() with an loop-unrolled implementation
    /// @dspec{457}     The SW component "vfc" shall contiguously fill a given item a given numer of times into a
    ///                 container at a position specified by a given output iterator incrementing the output generator after each step.
    /// @dsphinx{Algorithm - fill_n(), FUNC_SW_VFC_ALGORITHM_FILL_N, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam OutputIterator  output iterator type of the destination sequence
    /// @tparam CountType       type for counting the number of fills
    /// @tparam ValueType       the type to fill the destination sequence with
    /// @param f_first  an output iterator addressing the position of the first element in the range to be assigned the f_value.
    /// @param f_count  an unsigned integer type specifying the number of elements to be assigned the f_value
    /// @param f_value  the f_value to be assigned to elements in the range [f_first, f_first + f_count).
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class OutputIterator, class CountType, class ValueType>
    void        fill_n            (  OutputIterator  f_first,
                                     CountType       f_count,
                                     const ValueType&   f_value
                                );

    //-------------------------------------------------------------------------
    /// assigns the values of a specified number of elements from a memory
    /// contiguous source range to a compatible destination range.
    /// If some regions of the source area and the destination overlap,
    /// contiguous_move_n ensures that the original elements in the overlapping
    /// region are copied before being overwritten
    /// @dspec{1867}     The SW component "vfc" shall move a given number of items from an input sequence located
    ///                  in contiguous memory given by an input iterator to a given iterator.
    /// @dsphinx{Algorithm - contiguous_move_n(), FUNC_SW_VFC_ALGORITHM_CONTIGUOUS_MOVE_N, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam InputIterator   input iterator type of the source sequence to move from
    /// @tparam OutputIterator  output iterator type of the destination sequence to move to
    /// @tparam CountType       type for counting the number of elements to move
    /// @param f_first  an input iterator addressing the position of the first element in the source range.
    /// @param f_result  an output iterator addressing the position of the first element in the destination range.
    /// @param f_count  an unsigned integer type specifying the number of elements to be assigned
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class InputIterator, class OutputIterator, class CountType>
    void    contiguous_move_n    (  InputIterator    f_first,
                                    OutputIterator   f_result,
                                    CountType        f_count
                                );

    //-------------------------------------------------------------------------
    /// assigns the values of a specified number of elements from a memory
    /// contiguous source range to a compatible destination range,
    /// iterating through the source sequence of elements and assigning them
    /// new positions in a forward direction.
    /// If the source and destination overlap, the behavior of contiguous_copy_n
    /// is undefined. Use contiguous_move_n to handle overlapping regions.
    /// @dspec{1866}     The SW component "vfc" shall copy a given number of items from an input sequence located
    ///                  in contiguous memory given by an input iterator to a given iterator processing the copies in forward order.
    /// @dsphinx{Algorithm - contiguous_copy_n(), FUNC_SW_VFC_ALGORITHM_CONTIGUOUS_COPY_N, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam InputIterator   input iterator type of source sequence to copy from
    /// @tparam OutputIterator  output iterator type of destination sequence to copy to
    /// @tparam CountType       type for counting the number of elements to copy
    /// @param f_first   an input iterator addressing the position of the first element in the source range.
    /// @param f_result  an output iterator addressing the position of the first element in the destination range.
    /// @author zvh2hi
    /// @param f_count   an unsigned integer type specifying the number of elements to be assigned
    //-------------------------------------------------------------------------
    template <class InputIterator, class OutputIterator>
    void    contiguous_copy_n(InputIterator  f_first,
        OutputIterator  f_result,
        uint32_t f_count
    );

    template <class InputIterator, class OutputIterator, class CountType>
    VFC_ATR_DEPRECATED2(void contiguous_copy_n(InputIterator  f_first,
        OutputIterator  f_result,
        CountType       f_count
    ), "This function call is deprecated. Please use the new API now that doesn't require the CountType anymore. Only uint32_t is supported.");

    //-------------------------------------------------------------------------
    /// assigns a new value to a specified number of elements in a contiguous
    /// range beginning with a particular element.
    /// use the optimized version contiguous_fill_zero_n() for assigning zero
    /// to a contiguous range
    /// @dspecref{457}
    /// @dsphinx{Algorithm - contiguous_fill_n(), FUNC_SW_VFC_ALGORITHM_CONTIGUOUS_FILL_N, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam  OutputIterator  output iterator type to contiguous fill to
    /// @tparam  CountType       type for counting the number of elements to be filled
    /// @tparam  ValueType       the type used to fill the sequence
    /// @param  f_first  an output iterator addressing the position of the first element in the range to be assigned the f_value.
    /// @param  f_count  an unsigned integer type specifying the number of elements to be assigned the f_value
    /// @param  f_value  the f_value to be assigned to elements in the range [f_first, f_first + f_count).
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class OutputIterator, class ValueType>
    void    contiguous_fill_n(  OutputIterator  f_first,
                                uint32_t f_count,
                                const ValueType& f_value
    );


    template <class OutputIterator, class CountType, class ValueType>
    VFC_ATR_DEPRECATED2(void contiguous_fill_n   (   OutputIterator  f_first,
                                    CountType       f_count,
                                    const ValueType&        f_value
    ), "This function call is deprecated. Please use the new API now that doesn't require the CountType anymore. Only uint32_t is supported.");


    //-------------------------------------------------------------------------
    /// assigns zero to a specified number of elements in a contiguous range
    /// beginning with a particular element.
    /// @dspec{460}     The SW component "vfc" shall contiguously fill a given number of zero values into a container
    ///                 at position specified by a given output iterator incrementing the output generator after each step.
    /// @dsphinx{Algorithm - contiguous_fill_zero_n(), FUNC_SW_VFC_ALGORITHM_CONTIGUOUS_FILL_ZERO_N, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam OutputIterator  output iterator type of the sequence to be filled with zero
    /// @tparam CountType       type for counting the number of elements to filled with zero
    /// @param f_first  an output iterator addressing the position of the first element in the range to be assigned zero.
    /// @param f_count  an unsigned integer type specifying the number of elements to be assigned zero
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class OutputIterator>
    void    contiguous_fill_zero_n(OutputIterator   f_first,
        uint32_t f_count
    );

    template <class OutputIterator, class CountType>
    VFC_ATR_DEPRECATED2(void contiguous_fill_zero_n    ( OutputIterator   f_first,
                                        CountType        f_count
    ), "This function call is deprecated. Please use the new API now that doesn't require the CountType anymore. Only uint32_t is supported.");

    ///////////////////////////////////////////////////////////////////////////
    // for_each_n() generate_n() transform_n()
    ///////////////////////////////////////////////////////////////////////////


    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of
    /// elements in a forward order.
    /// The algorithm for_each is very flexible, allowing the modification of each
    /// element within a range in different, user-specified ways.
    /// Templatized functions may be reused in a modified form by passing different
    /// parameters. User-defined functions may accumulate information within an
    /// internal state that the algorithm may return after processing all of the
    /// elements in the range. \n
    /// The range referenced must be valid; all pointers must be dereferenceable
    /// and, within the sequence, the last position must be reachable from the first
    /// by incrementation.
    /// @dspecref{454}
    /// @dsphinx{Algorithm - for_each_n(), FUNC_SW_VFC_ALGORITHM_FOR_EACH_N_SINGLE, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @par implicit functor interface
    /// @code void FuncType::operator()(ValueType&) @endcode
    /// @tparam IOItType    input / output iterator type of the sequence to operate on
    /// @tparam FuncType    type of the user-defined function object
    /// @tparam CountType   type for counting the number of elements to operate on
    /// @param f_ioIt       input / output iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_func       user-defined function object that is applied to each of
    ///                     elements in the range.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @return the function object.
    /// @par Example usage:
    /// @code
    /// int32_t array[6];
    /// int32_t sum = for_each_n(array,TSumFunc<int>(),6);
    /// @endcode
    /// @author zvh2hi
    //-----------------------------------------------------------------------------

    template <class IOItType, class FuncType, class CountType>
    FuncType    for_each_n      (   IOItType  f_ioIt,
                                    FuncType  f_func,
                                    CountType f_countValue
                                );


    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of pairs
    /// from two ranges in a forward order.
    /// @dspecref{454}
    /// @dsphinx{Algorithm - for_each_n(), FUNC_SW_VFC_ALGORITHM_FOR_EACH_N_PAIRS, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @sa for_each_n
    /// @par implicit functor interface
    /// @code void FuncType::operator()(Value1Type&, Value2Type&) @endcode
    /// @tparam  IOIt1Type  input / output iterator type of the first sequence to operate on
    /// @tparam  IOIt2Type  input / output iterator type of the second sequence to operate on
    /// @tparam  FuncType   type of the user-defined function object
    /// @tparam  CountType  type for counting the number of elements to operate on
    /// @param f_ioIt1      input / output iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_ioIt2      input / output iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_func       user-defined function object that is applied to each pair of
    ///                     elements in the range.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @return  the function object.
    /// @author zvh2hi
    //-----------------------------------------------------------------------------
    template <class IOIt1Type, class IOIt2Type, class FuncType, class CountType>
    FuncType    for_each_n  (   IOIt1Type f_ioIt1,
                                IOIt2Type f_ioIt2,
                                FuncType  f_func,
                                CountType f_countValue
                            );

    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of triples
    /// from three ranges in a forward order.
    /// @dspecref{454}
    /// @dsphinx{Algorithm - for_each_n(), FUNC_SW_VFC_ALGORITHM_FOR_EACH_N_TRIPLES, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @sa for_each_n
    /// @par implicit functor interface
    /// @code
    /// void FuncType::operator()(Value1Type&, Value2Type&, Value3Type&)
    /// @endcode
    /// @tparam IOIt1Type  input / output iterator type of the first sequence to operate on
    /// @tparam IOIt2Type  input / output iterator type of the second sequence to operate on
    /// @tparam IOIt3Type  input / output iterator type of the third sequence to operate on
    /// @tparam FuncType   type of the user-defined function object
    /// @tparam CountType  type for counting the number of elements to operate on
    /// @param f_ioIt1      input / output iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_ioIt2      input / output iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_ioIt3      input / output iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_func       user-defined function object that is applied to each of
    ///                     elements in the range.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @return the function object.
    /// @author zvh2hi
    //-----------------------------------------------------------------------------
    template <class IOIt1Type, class IOIt2Type, class IOIt3Type, class FuncType, class CountType>
    FuncType    for_each_n  (   IOIt1Type f_ioIt1,
                                IOIt2Type f_ioIt2,
                                IOIt3Type f_ioIt3,
                                FuncType  f_func,
                                CountType f_countValue
                            );

    //-----------------------------------------------------------------------------
    /// Assigns the values generated by a function object to a specified
    /// number of element in a range.
    /// The function object is invoked for each element in the range and does not
    /// need to return the same value each time it is called. It may, for example,
    /// read from a file or refer to and modify a local state. The generator's
    /// result type must be convertible to the value type of the forward iterators
    /// for the range. The range referenced must be valid; all pointers must be
    /// dereferenceable and, within the sequence, the last position must be
    /// reachable from the first by incrementation.
    /// @dspec{455}     The SW component "vfc" shall assign a given number of values generated by a given generator
    ///                 function instance to a given output iterator while incrementing the output iterator after each step.
    /// @dsphinx{Algorithm - generate_n(), FUNC_SW_VFC_ALGORITHM_GENERATE_N, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @par implicit functor interface
    /// @code ValueType FuncType::operator()() @endcode
    /// @tparam  FwItType   output iterator type of sequence to operate on
    /// @tparam  FuncType   type of the user-defined function object
    /// @tparam  CountType  type for counting the number of elements to operate on
    /// @param f_fwIt       output iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_func       user-defined function object that is applied to each of
    ///                     elements in the range.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @return the position one past the last assigned value.
    /// @author zvh2hi
    //-----------------------------------------------------------------------------
    template <class FwItType, class FuncType, class CountType>
    void        generate_n  (   FwItType  f_fwIt,
                                FuncType  f_func,
                                CountType f_countValue
                            );


    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of element
    /// in a range and copies the return values of the function object
    /// into a destination range.
    /// The ranges referenced must be valid; all pointers must be dereferenceable
    /// and within each sequence the last position must be reachable from the first
    /// by incrementation.\n
    /// The destination range must be large enough to contain the transformed source
    /// range.\n
    /// If f_destIt is set equal to f_inIt, then the source and destination ranges
    /// will be the same and the sequence will be modified in place.
    /// @dspec{456}     The SW component "vfc" shall apply a given function object instance to a given number of elements
    ///                 in one or more ranges specified by one or more input iterators and store the return values of the
    ///                 calls of the function object into a destination range specified by a given output iterator and return
    ///                 the iterator pointing to the element after the last processed element.
    /// @dsphinx{Algorithm - transform_n(), FUNC_SW_VFC_ALGORITHM_TRANSFORM_N_SINGLE, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @par implicit functor interface
    /// @code DestValueType FuncType::operator()(const InValueType&) @endcode
    /// @tparam  InItType  input iterator type of the source sequence
    /// @tparam  OutItType output iterator type of the destination sequence
    /// @tparam  FuncType  type of the user-defined function object used to transform the sequence elements
    /// @tparam  CountType type for counting the number of elements to be transformed
    /// @param f_inIt       input iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_destIt     output iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_func       user-defined function object that is used to each of
    ///                     elements in the input and destination.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @return An output iterator addressing the position one past the final element in the destination
    /// range that is receiving the output elements transformed by the function object.
    /// @author zvh2hi
    //-----------------------------------------------------------------------------
    template <class InItType, class OutItType, class FuncType, class CountType>
    OutItType   transform_n     (   InItType  f_inIt,
                                    OutItType f_destIt,
                                    FuncType  f_func,
                                    CountType f_countValue
                                );

    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of pairs
    /// from two source ranges and copies the return values of the function
    /// object into a destination range.
    /// @dspecref{456}
    /// @dsphinx{Algorithm - transform_n(), FUNC_SW_VFC_ALGORITHM_TRANSFORM_N_PAIRS, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @sa transform_n
    /// @par implicit functor interface
    /// @code
    /// DestValueType FuncType::operator()(const InValue1Type&, const InValue2Type&)
    /// @endcode
    /// @par Example usage:
    /// @code
    /// // seq1 += seq2
    /// int seq1[] = { 1, 2, 3, 4, 5 };
    /// int seq2[] = { 5, 4, 3, 2, 1 };
    /// transform_n ( seq1, seq2, seq1, std::plus<int>(), 5);
    /// @endcode
    /// @tparam InIt1Type  input iterator type of the first source sequence
    /// @tparam InIt2Type  input iterator type of the second source sequence
    /// @tparam OutItType  output iterator type of the destination sequence
    /// @tparam FuncType   type of the user-defined function object applied to each pair of elements from both input sequences
    /// @tparam CountType  type for counting the number of elements to be transformed
    /// @param f_inIt1      input iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_inIt2      n input iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_destIt     output iterator addressing the position of the first
    ///                     element to be operated on
    /// @param f_func       user-defined function object that is used to each of
    ///                     elements in the inputs and destination.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @return An output iterator addressing the position one past the final element in the destination
    /// range that is receiving the output elements transformed by the function object.
    /// @author zvh2hi
    //-----------------------------------------------------------------------------
    template <class InIt1Type, class InIt2Type, class OutItType, class FuncType, class CountType>
    OutItType   transform_n     (   InIt1Type f_inIt1,
                                    InIt2Type f_inIt2,
                                    OutItType f_destIt,
                                    FuncType  f_func,
                                    CountType f_countValue
                                );

    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of elements
    /// from one source range and copies the return values of the function
    /// object into a destination range.
    /// @dspecref{456}
    /// @dsphinx{Algorithm - transform(), FUNC_SW_VFC_ALGORITHM_TRANSFORM_SINGLE, closed, REQ_SW_VFC_ALGORITHM}
    /// @sa transform
    /// @tparam InputIt         input iterator type of the source sequence
    /// @tparam OutputIt        output iterator type of the destination sequence
    /// @tparam UnaryOperation  type of the user-defined function object used to transform the sequence elements
    /// @param first1       input iterator addressing the position of the first
    ///                     element to be operated on
    /// @param last1        input iterator addressing the position after the last
    ///                     element
    /// @param d_first      output iterator addressing the position of the first
    ///                     element to be operated on
    /// @param unary_op     user-defined function object that is used to each of
    ///                     elements in the input and destination.
    //-----------------------------------------------------------------------------
    template <class InputIt, class OutputIt, class UnaryOperation>
    OutputIt transform(InputIt first1,
                       InputIt last1,
                       OutputIt d_first,
                       UnaryOperation  unary_op
    );

    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of pairs
    /// from two source ranges and copies the return values of the function
    /// object into a destination range.
    /// @dspecref{456}
    /// @dsphinx{Algorithm - transform(), FUNC_SW_VFC_ALGORITHM_TRANSFORM_PAIRS, closed, REQ_SW_VFC_ALGORITHM}
    /// @sa transform_n
    /// @precondition:      there must be distance(first1, last1) valid elements the
    ///                     beginning of the second range first2
    /// @tparam InputIt1         input iterator type of the first source sequence
    /// @tparam InputIt2         input iterator type of the second source sequence
    /// @tparam OutputIt         output iterator type of destination sequence
    /// @tparam BinaryOperation  type of the user-defined function object
    /// @param first1       first input iterator addressing the position of
    ///                     the first element to be operated on
    /// @param last1        first input iterator addressing the position after
    ///                     the last element
    /// @param first2       seconde input iterator addressing the position of the
    ///                     first element to be operated on
    /// @param d_first      output iterator addressing the position of the first
    ///                     element to be operated on
    /// @param binary_op    user-defined function object that is used to each of
    ///                     elements in the inputs and destination.
    //-----------------------------------------------------------------------------
    template< class InputIt1, class InputIt2, class OutputIt, class BinaryOperation >
    OutputIt  transform(InputIt1 first1,
                        InputIt1 last1,
                        InputIt2 first2,
                        OutputIt d_first,
                        BinaryOperation binary_op
    );

    //=============================================================================
    // modified STL for 1D random-access iterators (op[](n) square brackets)
    //=============================================================================

    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of
    /// elements from a range in a forward order.
    /// The algorithm for_each is very flexible, allowing the modification of each
    /// element within a range in different, user-specified ways.
    /// Templatized functions may be reused in a modified form by passing different
    /// parameters. User-defined functions may accumulate information within an
    /// internal state that the algorithm may return after processing all of the
    /// elements in the range.\n
    /// The elements in the range @b must be accessible with the square bracket
    /// operator[](int) (random-access iterator).
    /// @dspecref{454}
    /// @dsphinx{Algorithm - for_each_square_n(), FUNC_SW_VFC_ALGORITHM_FOR_EACH_SQUARE_N_SINGLE, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @par implicit functor interface
    /// @code void FuncType::operator()(ValueType&) @endcode
    /// @tparam IOArgType   input / output iterator type to operate on
    /// @tparam FuncType    type of the user-defined function object used to transform the sequence elements
    /// @tparam CountType   type for counting the number of elements the user-defined function object is applied to
    /// @param f_ioArg      input / output argument
    /// @param f_func       user-defined function object that is applied to each of
    ///                     elements in the specified argument.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @return the function object.
    /// @author zvh2hi
    //-----------------------------------------------------------------------------
    template <class IOArgType, class FuncType, class CountType>
    FuncType    for_each_square_n   (   IOArgType& f_ioArg,
                                        FuncType   f_func,
                                        CountType  f_countValue
                                    );


    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of pairs
    /// from two ranges in a forward order.
    /// The elements in the range @b must be accessible with the square bracket
    /// operator[](int) (random-access iterator).
    /// @dspecref{454}
    /// @dsphinx{Algorithm - for_each_square_n(), FUNC_SW_VFC_ALGORITHM_FOR_EACH_SQUARE_N_PAIRS, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @sa for_each_square_n
    /// @par implicit functor interface
    /// @code void FuncType::operator()(Value1Type&, Value2Type&) @endcode
    /// @tparam IOArg1Type  input / output iterator type of the first sequence to operate on
    /// @tparam IOArg2Type  input / output iterator type of the second sequence to operate on
    /// @tparam FuncType    type of the user-defined function object applied to the sequence elements
    /// @tparam CountType   type for counting the number of elements the user-defined function object is applied to
    /// @param f_ioArg1     input / output argument
    /// @param f_ioArg2     input / output argument
    /// @param f_func       user-defined function object that is applied to each pair of
    ///                     elements in the specified argument.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @return the function object.
    /// @author zvh2hi
    //-----------------------------------------------------------------------------
    template <class IOArg1Type, class IOArg2Type, class FuncType, class CountType>
    FuncType    for_each_square_n   (   IOArg1Type& f_ioArg1,
                                        IOArg2Type& f_ioArg2,
                                        FuncType    f_func,
                                        CountType   f_countValue
                                    );

    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of triples
    /// from three ranges in a forward order.
    /// The elements in the range @b must be accessible with the square bracket
    /// operator[](int) (random-access iterator).
    /// @dspecref{454}
    /// @dsphinx{Algorithm - for_each_square_n(), FUNC_SW_VFC_ALGORITHM_FOR_EACH_SQUARE_N_TRIPLES, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @sa for_each_square_n
    /// @par implicit functor interface
    /// @code void FuncType::operator()(Value1Type&, Value2Type&, Value3Type&) @endcode
    /// @tparam IOArg1Type  input / output iterator type of the first sequence to operate on
    /// @tparam IOArg2Type  input / output iterator type of the second sequence to operate on
    /// @tparam IOArg3Type  input / output iterator type of the third sequence to operate on
    /// @tparam FuncType    type of the user-defined function object applied to the sequence elements
    /// @tparam CountType   type for counting the number of elements the user-defined function object is applied to
    /// @param f_ioArg1     input / output argument
    /// @param f_ioArg2     input / output argument
    /// @param f_ioArg3     input / output argument
    /// @param f_func       user-defined function object that is applied to each of
    ///                     elements in the range.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @return the function object.
    /// @author zvh2hi
    //-----------------------------------------------------------------------------
    template <class IOArg1Type, class IOArg2Type, class IOArg3Type, class FuncType, class CountType>
    FuncType    for_each_square_n   (   IOArg1Type& f_ioArg1,
                                        IOArg2Type& f_ioArg2,
                                        IOArg3Type& f_ioArg3,
                                        FuncType    f_func,
                                        CountType   f_countValue
                                    );

    //-----------------------------------------------------------------------------
    /// Assigns the values generated by a function object to a specified
    /// number of element in a range.
    /// @par Description:
    /// The function object is invoked for each element in the range and does not
    /// need to return the same value each time it is called. It may, for example,
    /// read from a file or refer to and modify a local state.
    /// The generator's result type must be convertible to the value type of the
    /// forward iterators for the range.\n
    /// The elements in the range @b must be accessible with the square bracket
    /// operator[](int) (random-access iterator).
    /// @dspecref{455}
    /// @dsphinx{Algorithm - generate_square_n(), FUNC_SW_VFC_ALGORITHM_GENERATE_SQUARE_N, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @par implicit functor interface
    /// @code ValueType FuncType::operator()() @endcode
    /// @tparam OutArgType  output iterator type to apply the generate function to
    /// @tparam FuncType    the user-defined generate function
    /// @tparam CountType   type for counting the number of elements the user-defined function object is applied to
    /// @param f_outArg     output argument
    /// @param f_func       user-defined function object that is applied to each of
    ///                     elements in the range.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @author zvh2hi
    //-----------------------------------------------------------------------------
    template <class OutArgType, class FuncType, class CountType>
    void        generate_square_n   (   OutArgType& f_outArg,
                                        FuncType    f_func,
                                        CountType   f_countValue
                                    );

    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of element
    /// in a range and copies the return values of the function object
    /// into a destination range.
    /// @par Description:
    /// The elements in the range @b must be accessible with the square bracket
    /// operator[](int) (random-access iterator).\n
    /// The destination range must be large enough to contain the transformed
    /// source range.\n
    /// If f_destIt is set equal to f_inIt, then the source and destination
    /// ranges will be the same and the sequence will be modified in place.
    /// @dspecref{456}
    /// @dsphinx{Algorithm - transform_square_n(), FUNC_SW_VFC_ALGORITHM_TRANSFORM_SQUARE_N_SINGLE, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @par implicit functor interface
    /// @code DestValueType FuncType::operator()(const InValueType&) @endcode
    /// @tparam InArgType   input iterator type of the source sequence
    /// @tparam OutArgType  output iterator type of the destination sequence
    /// @tparam FuncType    user-defined function object type used to transform the elements of the sequence
    /// @tparam CountType   type for counting the number of elements the user-defined function object is applied to
    /// @param f_inArg      input argument
    /// @param f_destArg    output argument
    /// @param f_func       user-defined function object that is used to each of
    ///                     elements in the input and destination.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @author zvh2hi
    //-----------------------------------------------------------------------------
    template <class InArgType, class OutArgType, class FuncType, class CountType>
    void        transform_square_n  (   const InArgType& f_inArg,
                                        OutArgType& f_destArg,
                                        FuncType    f_func,
                                        CountType   f_countValue
                                    );

    //-----------------------------------------------------------------------------
    /// Applies a specified function object to a specified number of pairs
    /// from two source ranges and copies the return values of the function
    /// object into a destination range.
    /// @par Description:
    /// The elements in the range @b must be accessible with the square bracket
    /// operator[](int) (random-access iterator).\n
    /// @dspecref{456}
    /// @dsphinx{Algorithm - transform_square_n(), FUNC_SW_VFC_ALGORITHM_TRANSFORM_SQUARE_N_PAIRS, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @par implicit functor interface
    /// @code DestValueType FuncType::operator()(const InValue1Type&, const InValue2Type&) @endcode
    /// @tparam InArg1Type  input iterator type of the first source sequence
    /// @tparam InArg2Type  input iterator type of the second source sequence
    /// @tparam OutArgType  output iterator type of the destination sequence
    /// @tparam FuncType    user-defined function object type used to transform the elements of the sequences
    /// @tparam CountType   type for counting the number of elements the user-defined function object is applied to
    /// @param f_inIt1      input argument
    /// @param f_inIt2      input argument
    /// @param f_destIt     output argument
    /// @param f_func       user-defined function object that is used to each of
    ///                     elements in the inputs and destination.
    /// @param f_countValue unsigned integer type specifying the number of elements.
    /// @author zvh2hi
    //-----------------------------------------------------------------------------
    template <  class InArg1Type, class InArg2Type, class OutArgType,
                class FuncType, class CountType>
    void        transform_square_n  (   const InArg1Type&   f_inArg1,
                                        const InArg2Type&   f_inArg2,
                                        OutArgType&         f_destArg,
                                        FuncType            f_func,
                                        CountType           f_countValue
                                    );

    //=============================================================================
    // sorting
    //=============================================================================

    /// @brief If @p ValueType is small and can be trivially constructed, we want vfc::min / vfc::max to return by value
    /// GHS cannot properly optimize inlined by-reference returns. (It will put the arguments on the stack even if they are small like floats.)
    /// Therefore, we make vfc::min / vfc::max return by-value in this case. GHS can properly optimize an inlined by-value return function.
    template<class ValueType>
    using MinMaxReturnType = typename vfc::TIf<(sizeof(ValueType) <= 8) && vfc::THasTrivialCopy<ValueType>::value, ValueType, const ValueType&>::type; // PRQA S 2427 # Tool issue, see CDF-1530

    //---------------------------------------------------------------------
    /// returns the smaller of the given values.
    /// @dspec{461}     The SW component "vfc" shall compute the smaller of two given values and return the smaller of these values.
    /// @dsphinx{Algorithm - min(), FUNC_SW_VFC_ALGORITHM_MIN_LVALUE_LVALUE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam ValueType the type for comparison
    /// @param a input value for comparison
    /// @param b input value for comparison
    /// @return returns by reference
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    MinMaxReturnType<ValueType> min(const ValueType& a, const ValueType& b);

    //---------------------------------------------------------------------
    /// returns the smaller of the given values.
    /// @dspecref{461}
    /// @dsphinx{Algorithm - min(), FUNC_SW_VFC_ALGORITHM_MIN_RVALUE_RVALUE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam ValueType the type for comparison
    /// @param a input value for comparison
    /// @param b input value for comparison
    /// @return returns by value
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    const ValueType min(const ValueType&& a, const ValueType&& b);

    //---------------------------------------------------------------------
    /// returns the smaller of the given values.
    /// @dspecref{461}
    /// @dsphinx{Algorithm - min(), FUNC_SW_VFC_ALGORITHM_MIN_RVALUE_LVALUE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam ValueType the type for comparison
    /// @param a input value for comparison
    /// @param b input value for comparison
    /// @return returns by value
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    const ValueType min(const ValueType&& a, const ValueType& b);

    //---------------------------------------------------------------------
    /// returns the smaller of the given values.
    /// @dspecref{461}
    /// @dsphinx{Algorithm - min(), FUNC_SW_VFC_ALGORITHM_MIN_LVALUE_RVALUE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam ValueType the type for comparison
    /// @param a input value for comparison
    /// @param b input value for comparison
    /// @return returns by value
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    const ValueType min(const ValueType& a, const ValueType&& b);

    //---------------------------------------------------------------------
    /// return the smaller of two given values if both given values are not NaN values otherwise it returns the value NaN.
    /// @dspec{3008}     The SW component "vfc" shall compute and return the smaller of two given values
    ///                  if both given values are not NaN values otherwise it shall return the value NaN.
    /// @dsphinx{Algorithm - minNaNPropagate(), FUNC_SW_VFC_ALGORITHM_MIN_NAN_PROPAGATE, closed, REQ_SW_VFC_ALGORITHM}
    /// @param a input value for comparison
    /// @param b input value for comparison
    /// @return returns by value
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    ValueType minNaNPropagate(const  ValueType& a, const ValueType& b);

    //---------------------------------------------------------------------
    /// Finds the smallest element in the range
    /// @dspec{1870}     The SW component "vfc" shall find the first smallest value in a range of values given by a
    ///                  start iterator and an end iterator and return an iterator pointing to the found value.
    /// @dsphinx{Algorithm - min_element(), FUNC_SW_VFC_ALGORITHM_MIN_ELEMENT, closed, REQ_SW_VFC_ALGORITHM}
    /// @note If several elements in the range are equivalent to the smallest element, returns the iterator to
    ///       the first such element. Returns last if the range is empty.
    /// @tparam IteratorType the input iterator type of the sequence
    /// @param first iterator defining the range
    /// @param last iterator defining the range
    /// @return returns the iterator of the smallest element
    //---------------------------------------------------------------------
    template<typename IteratorType>
    IteratorType min_element(IteratorType first, IteratorType last);

    //---------------------------------------------------------------------
    /// Finds the smallest element in the range
    /// @dspec{3062}     The SW component "vfc" shall find the first smallest value using a given user-defined comparator in a range of
    ///                  values given by a start iterator and an end iterator and return an iterator pointing to the found value.
    /// @dsphinx{Algorithm - min_element(), FUNC_SW_VFC_ALGORITHM_MIN_ELEMENT_WITH_COMPARATOR, closed, REQ_SW_VFC_ALGORITHM}
    /// @note If several elements in the range are equivalent to the smallest element, returns the iterator to
    ///       the first such element. Returns last if the range is empty.
    /// @tparam IteratorType the input iterator type of the sequence
    /// @tparam CompareType user-defined comparator type, must be able to
    ///         compare two values pointed to by IteratorType.
    /// @param first iterator defining the range
    /// @param last iterator defining the range
    /// @param comp user-defined comparator to use for comparison
    /// @return returns the iterator of the smallest element
    //---------------------------------------------------------------------
    template<typename IteratorType, typename CompareType>
    IteratorType min_element(IteratorType first, IteratorType last, CompareType comp);

    //---------------------------------------------------------------------
    /// returns the greater of the given values.
    /// @dspec{462}     The SW component "vfc" shall compute the larger of two given values and return the larger of these values.
    /// @dsphinx{Algorithm - max(), FUNC_SW_VFC_ALGORITHM_MAX_LVALUE_LVALUE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam ValueType the type for comparison
    /// @param a input value for comparison
    /// @param b input value for comparison
    /// @return returns by reference
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    MinMaxReturnType<ValueType> max(const ValueType& a, const ValueType& b);

    //---------------------------------------------------------------------
    /// returns the greater of the given values.
    /// @dspecref{462}
    /// @dsphinx{Algorithm - max(), FUNC_SW_VFC_ALGORITHM_MAX_RVALUE_RVALUE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam ValueType the type for comparison
    /// @param a input value for comparison
    /// @param b input value for comparison
    /// @return returns by value
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    const ValueType max(const ValueType&& a, const ValueType&& b);

    //---------------------------------------------------------------------
    /// returns the greater of the given values.
    /// @dspecref{462}
    /// @dsphinx{Algorithm - max(), FUNC_SW_VFC_ALGORITHM_MAX_RVALUE_LVALUE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam ValueType the type for comparison
    /// @param a input value for comparison
    /// @param b input value for comparison
    /// @return returns by value
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    const ValueType max(const ValueType&& a, const ValueType& b);

    //---------------------------------------------------------------------
    /// returns the greater of the given values.
    /// @dspecref{462}
    /// @dsphinx{Algorithm - max(), FUNC_SW_VFC_ALGORITHM_MAX_LVALUE_RVALUE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam ValueType the type for comparison
    /// @param a input value for comparison
    /// @param b input value for comparison
    /// @return returns by value
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    const ValueType max(const ValueType& a, const ValueType&& b);

    //---------------------------------------------------------------------
    /// return the greater of two given values if both given values are not NaN values otherwise it returns the value NaN.
    /// @dspec{3009}     The SW component "vfc" shall compute and return the greater of two given values
    ///                  if both given values are not NaN values otherwise it shall return the value NaN.
    /// @dsphinx{Algorithm - maxNaNPropagate(), FUNC_SW_VFC_ALGORITHM_MAX_NAN_PROPAGATE, closed, REQ_SW_VFC_ALGORITHM}
    /// @param a input value for comparison
    /// @param b input value for comparison
    /// @return returns by value
    //---------------------------------------------------------------------
    template<typename ValueType>
    constexpr
    ValueType  maxNaNPropagate(const ValueType& a, const ValueType& b);


    //---------------------------------------------------------------------
    /// Finds the greatest element in the range
    /// @dspec{1871}     The SW component "vfc" shall find the first largest value in a range of values given by a
    ///                  start iterator and an end iterator and return an iterator pointing to the found value.
    /// @dsphinx{Algorithm - max_element(), FUNC_SW_VFC_ALGORITHM_MAX_ELEMENT, closed, REQ_SW_VFC_ALGORITHM}
    /// @note If several elements in the range are equivalent to the greatest element, returns the iterator to
    ///       the first such element. Returns last if the range is empty.
    /// @tparam IteratorType input iterator type of the sequence
    /// @param first iterator defining the range
    /// @param last iterator defining the range
    /// @return returns the iterator of the greatest element
    //---------------------------------------------------------------------
    template<typename IteratorType>
    IteratorType max_element(IteratorType first, IteratorType last);

    //---------------------------------------------------------------------
    /// Finds the greatest element in the range
    /// @dspec{3063}     The SW component "vfc" shall find the first largest value using a given user-defined comparator in a range of
    ///                  values given by a start iterator and an end iterator and return an iterator pointing to the found value.
    /// @dsphinx{Algorithm - max_element(), FUNC_SW_VFC_ALGORITHM_MAX_ELEMENT_WITH_COMPARATOR, closed, REQ_SW_VFC_ALGORITHM}
    /// @note If several elements in the range are equivalent to the greatest element, returns the iterator to
    ///       the first such element. Returns last if the range is empty.
    /// @tparam IteratorType input iterator type of the sequence
    /// @tparam CompareType user-defined comparator type, must be able to
    ///         compare two values pointed to by IteratorType.
    /// @param first iterator defining the range
    /// @param last iterator defining the range
    /// @param comp user-defined comparator to use for comparison
    /// @return returns the iterator of the greatest element
    //---------------------------------------------------------------------
    template<typename IteratorType, typename CompareType>
    IteratorType max_element(IteratorType first, IteratorType last, CompareType comp);

    //---------------------------------------------------------------------
    /// Finds the greatest and smallest element in the range
    /// @dspec{3064}     The SW component "vfc" shall find the last largest and the first smallest value in a range of values
    ///                  given by a start iterator and an end iterator and return an iterator pair for the first
    ///                  smallest value at the first position and the last largest value at the second position.
    /// @dsphinx{Algorithm - minmax_element(), FUNC_SW_VFC_ALGORITHM_MIN_MAX_ELEMENT, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam IteratorType input iterator type of the sequence
    /// @param first iterator defining the range
    /// @param last iterator defining the range
    /// @return returns the iterator pair [min, max]
    /// \see https://en.cppreference.com/w/cpp/algorithm/minmax_element
    /// @note The return type of the iterator pair is vfc::TPair<min, max> and not std::make_pair<min, max>.
    /// @note The performance of vfc:minmax_element is better than the single call of vfc::min_element and vfc:max_element.
    //---------------------------------------------------------------------
    template<typename IteratorType>
    vfc::TPair<IteratorType, IteratorType> minmax_element(IteratorType f_first, IteratorType f_last);

    //---------------------------------------------------------------------
    /// Finds the greatest and smallest element in the range
    /// @dspec{3065}     The SW component "vfc" shall find the last largest and the first smallest value using a given user-defined comparator in
    ///                  a range of values given by a start iterator and an end iterator and return an iterator pair for the smallest
    ///                  value at the first position and the largest value at the second position.
    /// @dsphinx{Algorithm - minmax_element(), FUNC_SW_VFC_ALGORITHM_MIN_MAX_ELEMENT_WITH_COMPARATOR, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam IteratorType input iterator type of the sequence
    /// @tparam CompareType user-defined comparator type, must be able to
    ///         compare two values pointed to by IteratorType.
    /// @param first iterator defining the range
    /// @param last iterator defining the range
    /// @param comp user-defined comparator to use for comparison
    /// @return returns the iterator pair [min, max]
    /// \see https://en.cppreference.com/w/cpp/algorithm/minmax_element
    /// @note The return type of the iterator pair is vfc::TPair<min, max> and not std::make_pair<min, max>.
    /// @note The performance of vfc:minmax_element is better than the single call of vfc::min_element and vfc:max_element.
    //---------------------------------------------------------------------
    template<typename IteratorType, typename CompareType>
    vfc::TPair<IteratorType, IteratorType> minmax_element(IteratorType f_first, IteratorType f_last, CompareType f_comp);

    //-------------------------------------------------------------------------
    /// Assigns the contents of a to b and the contents of b to a.
    /// This implementation of swap makes one call to a copy constructor and two
    /// calls to an assignment operator; roughly, then, it should be expected to
    /// take about the same amount of time as three assignments.
    /// In many cases, however, it is possible to write a specialized version of
    /// swap that is far more efficient.
    /// @note   The implementation of this utility contains various workarounds:
    /// - swap_impl is put outside the vfc namespace, to avoid infinite
    /// recursion (causing stack overflow) when swapping objects of a primitive
    /// type.
    /// - swap_impl has a using-directive, rather than a using-declaration,
    /// because some compilers (including MSVC 7.1, Borland 5.9.3, and
    /// Intel 8.1) don't do argument-dependent lookup when it has a
    /// using-declaration instead.
    /// - vfc::swap has two template arguments, instead of one, to
    /// avoid ambiguity when swapping objects of a vfc type that does
    /// not have its own vfc::swap overload.
    /// @dspec{466}     The SW component "vfc" shall swap the content of two given items.
    /// @dsphinx{Algorithm - swap(), FUNC_SW_VFC_ALGORITHM_SWAP, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam Arg1Type  the type of the first argument to be swapped
    /// @tparam Arg2Type  the type of the second argument to be swapped
    /// @param  f_left    first input value to be swapped
    /// @param  f_right   second input value to be swapped
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class Arg1Type, class Arg2Type>  inline
    void swap ( Arg1Type& f_left, Arg2Type& f_right );

    //-------------------------------------------------------------------------
    /// sorts the specified items into ascending order.
    /// @dspec{467}     The SW component "vfc" shall sort two up to four given items by ascending order.
    /// @dsphinx{Algorithm - sort(), FUNC_SW_VFC_ALGORITHM_SORT_TWO_ARGS, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam ArgType  type of the arguments to be sorted
    /// @param  f_a      first input value to be sorted
    /// @param  f_b      second input value to be sorted
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class ArgType>
    void    sort ( ArgType& f_a, ArgType& f_b );

    //-------------------------------------------------------------------------
    /// sorts the specified items into ascending order.
    /// @dspecref{467}
    /// @dsphinx{Algorithm - sort(), FUNC_SW_VFC_ALGORITHM_SORT_THREE_ARGS, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam ArgType  type of the arguments to be sorted
    /// @param  f_a      first input value to be sorted
    /// @param  f_b      second input value to be sorted
    /// @param  f_c      third input value to be sorted
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class ArgType>
    void    sort ( ArgType& f_a, ArgType& f_b, ArgType& f_c );

    //-------------------------------------------------------------------------
    /// sorts the specified items into ascending order.
    /// @dspecref{467}
    /// @dsphinx{Algorithm - sort(), FUNC_SW_VFC_ALGORITHM_SORT_FOUR_ARGS, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam ArgType  type of the arguments to be sorted
    /// @param  f_a      first input value to be sorted
    /// @param  f_b      second input value to be sorted
    /// @param  f_c      third input value to be sorted
    /// @param  f_d      forth input value to be sorted
    /// @author zvh2hi
    //-------------------------------------------------------------------------
    template <class ArgType>
    void    sort ( ArgType& f_a, ArgType& f_b, ArgType& f_c, ArgType& f_d );

    //-------------------------------------------------------------------------
    /// reverses the order of the elements in the range first to last)
    /// @dspec{3136}    The SW component "vfc" shall reorder a range of items between a given start iterator upto and
    ///                 not including a given end iterator such that the items appear in the reverse order than they
    ///                 did before.
    /// @dsphinx{Algorithm - reverse(), FUNC_SW_VFC_ALGORITHM_REVERSE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam IteratorType  input iterator type of the sequence to be reversed
    /// @param  first  iterator defining the start of the range
    /// @param  last   iterator defining the end of the range
    //-------------------------------------------------------------------------
    template<class IteratorType>
    inline void reverse(IteratorType first, IteratorType last);

    //-------------------------------------------------------------------------
    /// unstable shellsort: sorts  the specified items into ascending order
    /// @dspec{1519}     The SW component "vfc" shall sort a range of items between a given start iterator upto and
    ///                  not including a given end iterator in ascending order with respect to a given binary predicate
    ///                  using the non-stable shell sort algorithm.
    /// @dsphinx{Algorithm - shellSort(), FUNC_SW_VFC_ALGORITHM_SHELL_SORT, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam IteratorType  input iterator type of the sequence to be sorted
    /// @param first  iterator defining the start of the range
    /// @param last   iterator defining the end of the range
    /// @author hsd2lr
    //-------------------------------------------------------------------------
    template <class IteratorType>
    inline void shellSort(IteratorType first, IteratorType last);

    //-------------------------------------------------------------------------
    /// unstable shellsort: sorts  the specified items based on user defined
    /// sorting criteria
    /// @dspecref{1519}
    /// @dsphinx{Algorithm - shellSort(), FUNC_SW_VFC_ALGORITHM_SHELL_SORT_WITH_COMPARATOR, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam IteratorType  input iterator type of the sequence to be sorted
    /// @tparam CompareType   the user-defined comparator type used to sort the sequence
    /// @param  first  iterator defining the start of the range
    /// @param  last   iterator defining the end of the range
    /// @param  comp   user-defined comparator used to sort the sequence by a given criteria
    /// @author hsd2lr
    //-------------------------------------------------------------------------
    template <class IteratorType, class CompareType>
    inline void shellSort(IteratorType first, IteratorType last, CompareType comp);

    //-----------------------------------------------------------------------------
    /// distance
    ///
    /// Calculate the distance between two iterators. The distance is positive
    /// and iter2 has to be greater than iter1 (iter2 > iter1).
    ///
    /// @note Only RandomAccessIterators are supported currently
    /// @dspec{465}     The SW component "vfc" shall compute the distance in units on single step of two given
    ///                 iterators and return the computed distance.
    ///
    /// @dsphinx{Algorithm - distance(), FUNC_SW_VFC_ALGORITHM_DISTANCE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam IteratorType  input iterator type of the sequence
    /// @param  iter1  Iterator 1 pointing to some element of list/vector
    /// @param  iter2  Iterator 2 pointing to some element of the same list/vector
    /// @return Distance between two iterators = (iter2 - iter1).
    ///
    /// @author hde2lr
    //-----------------------------------------------------------------------------
    template <class IteratorType>
    typename stlalias::iterator_traits<IteratorType>::difference_type
    distance(IteratorType iter1, IteratorType iter2);

    //-----------------------------------------------------------------------------
    /// advance
    ///
    /// Advance iterator by specific number of steps.
    ///
    /// @note Only RandomAccessIterators are supported currently
    /// @dspec{464}     The SW component "vfc" shall a advance a given iterator by a given number of steps.
    ///
    /// @dsphinx{Algorithm - advance(), FUNC_SW_VFC_ALGORITHM_ADVANCE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam  IteratorType  input iterator type of the sequence
    /// @param  iter     Input/Output iterator
    /// @param  nsteps   Number of steps to advance iterator
    ///
    /// @author hde2lr
    //-----------------------------------------------------------------------------
    template <class IteratorType>
    void advance(IteratorType& iter, vfc::uint32_t nsteps);

    //-----------------------------------------------------------------------------
    /// lower_bound search algorithm (default)
    /// Standard lower_bound search algorithm to search an ordered structure using
    /// operator "element < value" as comparator. The search range is [first,last)
    /// and is sorted with respect to "<".
    ///
    /// @dspec{463} The SW component "vfc" shall find and return the first iterator
    ///  whose value is not larger than the a given value in a sorted sequence given
    ///  by two input iterators.
    /// @dsphinx{Algorithm - lower_bound(), FUNC_SW_VFC_ALGORITHM_LOWER_BOUND, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam  IteratorType  input iterator type of the sequence
    /// @tparam  ValueType     type of the value to be searched
    /// @param  first  Iterator (RandomAccessIterator) pointing to the first
    ///                element of the range.
    /// @param  last   Iterator (RandomAccessIterator) pointing to the last
    ///                element of the range, where last is excluded.
    /// @param  value  Value to be searched
    /// @return Iterator pointing to the first element that is not "smaller" than
    ///         value. If value is outside (to the right) of the range Iterator
    ///         last is returned.
    ///
    /// @pre    Step distance from first to last must be non-negative and
    ///         smaller than 2^32.
    /// @pre    Input range is sorted in ascending order with respect to
    ///         operator< .
    /// @note   If the value type of the IteratorType and the ValueType are not
    ///         same type then operator<(IteratorType::value_type, ValueType)
    ///         must be defined.
    /// @sa upper_bound
    /// @author hde2lr
    //-----------------------------------------------------------------------------
    template <class IteratorType, class ValueType>
    IteratorType lower_bound(IteratorType first, IteratorType last,
                             const ValueType& value);

    //-----------------------------------------------------------------------------
    /// lower_bound search algorithm (comparator)
    /// Standard lower_bound search algorithm to search an ordered structure using
    /// comparator "comp(element,value)" as comparator. The search range is
    /// [first,last) and is sorted with respect to "comp".\n
    ///
    /// @code
    /// bool CompareType::operator()(ValueType&, ValueType&)
    /// @endcode
    /// @dspecref{463}
    /// @dsphinx{Algorithm - lower_bound(), FUNC_SW_VFC_ALGORITHM_LOWER_BOUND_WITH_COMPARATOR, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam  IteratorType  input iterator type of the sequence
    /// @tparam  ValueType     type of the value to be searched
    /// @tparam  CompareType   user-defined comparator type, must be able to
    ///          compare two values pointed to by IteratorType.
    /// @param  first  Iterator (RandomAccessIterator) pointing to the first
    ///                element of the range.
    /// @param  last   Iterator (RandomAccessIterator) pointing to the last
    ///                element of the range, where last is excluded.
    /// @param  value  Value to be searched
    /// @param  comp   comparator to use for comparison comp(element,value)
    /// @return Iterator pointing to the first element that is not "smaller" than
    ///         value. If value is outside (to the right) of the range Iterator
    ///         last is returned.
    ///
    /// @pre    Step distance from first to last must be non-negative and smaller than 2^32.
    /// @pre    Input range is sorted in ascending order with respect to comp().
    /// @pre    Comp(x,x) returns false for all instances x of ValueType.
    /// @note It is possible to use a CompareType with mixed arguments such that
    ///       the value types pointed to by IteratorType and the ValueType of
    ///       "value" are different. The idea is to support searching in sorted
    ///       lists of complex objects with a custom comparison operation with
    ///       mixed types. In that case we require all mixed overloads to be
    ///       present and usable in addition to the non-mixed comparison of two
    ///       items pointed to by two iterators. Example for `class LargeObject`
    ///       and `vfc::float32_t`:
    ///       @code
    ///       struct CompareType
    ///       {
    ///           bool operator()(const LargeObject& const LargeObject&);
    ///           bool operator()(const LargeObject&, vfc::float32_t);
    ///           bool operator()(vfc::float32_t, const LargeObject&);
    ///       };
    ///       @endcode
    /// @sa upper_bound
    /// @author hde2lr
    //-----------------------------------------------------------------------------
    template <class IteratorType, class ValueType, class CompareType>
    IteratorType lower_bound(IteratorType first, IteratorType last,
                             const ValueType& value, CompareType comp);

    //-----------------------------------------------------------------------------
    /// upper_bound search algorithm (default)
    /// For a given range, return the iterator to the first element greater than the given value.
    /// The search range is [first,last) and must be sorted with respect to "<".
    ///
    /// @dspec{1872} The SW component "vfc" shall find and return the first iterator whose value
    ///  is strictly larger than the a given value in a sorted sequence given by two input iterators.
    /// @dsphinx{Algorithm - upper_bound(), FUNC_SW_VFC_ALGORITHM_UPPER_BOUND, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam  IteratorType  input iterator type of the sequence
    /// @tparam  ValueType     type of the value to be searched
    /// @param  first  Iterator (RandomAccessIterator) pointing to the first
    ///                element of the range.
    /// @param  last   Iterator (RandomAccessIterator) pointing to the last
    ///                element of the range, where last is excluded.
    /// @param  value  Value to be searched
    /// @return Iterator pointing to the first element that is (strictly) "greater" than
    ///         value. If value is outside (to the right) of the range Iterator
    ///         last is returned.
    /// @pre    Step distance from first to last must be non-negative and smaller than 2^32.
    /// @pre    Input range is sorted in ascending order with respect to operator< .
    /// @note   If the value type of the IteratorType and the ValueType are not
    ///         same type then operator<(ValueType, IteratorType::value_type)
    ///         must be defined.
    /// @sa lower_bound
    //-----------------------------------------------------------------------------
    template <class IteratorType, class ValueType>
    IteratorType upper_bound(IteratorType first, IteratorType last,
                             const ValueType& value);

    //-----------------------------------------------------------------------------
    /// upper_bound search algorithm (comparator)
    /// For a given range, return the iterator to the first element greater than the given value.
    /// The search range is [first,last) and must be sorted with respect to the binary predicate "comp".
    ///
    /// @code
    /// bool CompareType::operator()(ValueType&, ValueType&)
    /// @endcode
    /// @dspecref{1872}
    /// @dsphinx{Algorithm - upper_bound(), FUNC_SW_VFC_ALGORITHM_UPPER_BOUND_WITH_COMPARATOR, closed, REQ_SW_VFC_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam IteratorType  input iterator type of the sequence
    /// @tparam ValueType     type of the value to be searched
    /// @tparam CompareType   user-defined comparator type, must be able to
    ///                       compare two values pointed to by IteratorType.
    /// @param  first  Iterator (RandomAccessIterator) pointing to the first
    ///                element of the range.
    /// @param  last   Iterator (RandomAccessIterator) pointing to the last
    ///                element of the range, where last is excluded.
    /// @param  value  Value to be searched
    /// @param  comp   comparator to use for comparison comp(element,value)
    /// @return Iterator pointing to the first element that is (strictly) "greater" than
    ///         value. If value is outside (to the right) of the range Iterator
    ///         last is returned.
    /// @pre    Step distance from first to last must be non-negative and smaller than 2^32.
    /// @pre    Input range is sorted in ascending order with respect to comp
    /// @pre    Comp(x,x) returns false for all instances x of ValueType.
    /// @note It is possible to use a CompareType with mixed arguments such that
    ///       the value types pointed to by IteratorType and the ValueType of
    ///       "value" are different. The idea is to support searching in sorted
    ///       lists of complex objects with a custom comparison operation with
    ///       mixed types. In that case we require all mixed overloads to be
    ///       present and usable in addition to the non-mixed comparison of two
    ///       items pointed to by two iterators. Example for `class LargeObject`
    ///       and `vfc::float32_t`:
    ///       @code
    ///       struct CompareType
    ///       {
    ///           bool operator()(const LargeObject& const LargeObject&);
    ///           bool operator()(const LargeObject&, vfc::float32_t);
    ///           bool operator()(vfc::float32_t, const LargeObject&);
    ///       };
    ///       @endcode
    /// @sa lower_bound
    //-----------------------------------------------------------------------------
    template <class IteratorType, class ValueType, class CompareType>
    IteratorType upper_bound(IteratorType first, IteratorType last,
                             const ValueType& value, CompareType comp);

    //-----------------------------------------------------------------------------
    /// Standard find algorithm to search an element equal to a given value. The
    /// time complexity is linear with O(n) between first and last. Compares the
    /// elements until a match is found.
    /// @dspec{2035} The SW component "vfc" shall find a given item in a container
    /// range which is specified by a given start and a given end iterator and return
    /// the first iterator where the element compares equal to the given element, or
    /// if no element matches it shall return the end iterator.
    /// @dsphinx{Algorithm - find(), FUNC_SW_VFC_ALGORITHM_FIND, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam  IteratorType  input iterator type of the sequence
    /// @tparam  ValueType     type of the value to be searched
    /// @param  first  Iterator (ForwardIterator) pointing to the first
    ///                element of the range.
    /// @param  last   Iterator (ForwardIterator) pointing to the last
    ///                element of the range, where last is excluded.
    /// @param  value  Value to be searched
    /// @return Iterator to the first element in the range (first,last)
    ///         that compares equal to value. If no such element is found,
    ///         the function returns last.
    ///
    //-----------------------------------------------------------------------------
    template<class IteratorType, class ValueType>
    IteratorType find(IteratorType first, IteratorType last,
                      const ValueType& value );

    //-----------------------------------------------------------------------------
    /// Standard find_if algorithm to search an element which fulfills a condition.
    /// The time complexity is linear with O(n) between first and last. Checks the
    /// condition until a match is found.
    ///
    /// @dspec{3011} The SW component "vfc" shall find and return the iterator to the
    /// first element in the sequence defined by the given start iterator and the
    /// given end iterator, which fulfills a condition given as bool returning
    /// functional.
    ///
    /// @dsphinx{Algorithm - find_if(), FUNC_SW_VFC_ALGORITHM_FIND_IF, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam IteratorType input iterator type of the sequence
    /// @tparam UnaryPredicate callable which returns a bool-testable value
    /// @param  first  Iterator (ForwardIterator) pointing to the first
    ///                element of the range.
    /// @param  last   Iterator (ForwardIterator) pointing to the last
    ///                element of the range, where last is excluded.
    /// @param  predicate Callable which returns true for the desired element.
    /// @return Iterator to the first element in the range [first,last)
    ///         that fulfills the condition. If no such element is found,
    ///         the function returns last.
    //-----------------------------------------------------------------------------
    template<class IteratorType, class UnaryPredicate>
    inline
    IteratorType find_if(IteratorType first,
                         IteratorType last,
                         UnaryPredicate predicate);

    //-----------------------------------------------------------------------------
    /// Standard find_if_not algorithm to search an element which does not fulfill
    /// a condition.
    /// The time complexity is linear with O(n) between first and last. Checks the
    /// condition until it returns false.
    ///
    /// @dspec{3012} The SW component "vfc" shall find and return the iterator to the
    /// first element in the sequence defined by the given start iterator and the
    /// given end iterator, which does not fulfill a condition given as bool
    /// returning functional.
    ///
    /// @dsphinx{Algorithm - find_if_not(), FUNC_SW_VFC_ALGORITHM_FIND_IF_NOT, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam IteratorType input iterator type of the sequence
    /// @tparam UnaryPredicate callable which returns a bool-testable value
    /// @param  first  Iterator (ForwardIterator) pointing to the first
    ///                element of the range.
    /// @param  last   Iterator (ForwardIterator) pointing to the last
    ///                element of the range, where last is excluded.
    /// @param  predicate Callable which returns false for the desired element.
    /// @return Iterator to the first element in the range [first,last)
    ///         that does not fulfill the condition. If no such element is found,
    ///         the function returns last.
    //-----------------------------------------------------------------------------
    template<class IteratorType, class UnaryPredicate>
    inline
    IteratorType find_if_not(IteratorType first,
                             IteratorType last,
                             UnaryPredicate predicate);


    //-----------------------------------------------------------------------------
    /// Equal algorithm to compare two ranges of elements for equality.
    ///
    /// The time complexity is linear with O(n) between first and last. Checks the
    /// condition until it returns false.
    ///
    /// @dspec{4034}  The SW component "vfc" shall compare two given ranges of elements
    ///               provided via iterators for equality and returns true if they
    ///               are equal, false otherwise
    ///
    /// @dsphinx{Algorithm - equal(), FUNC_SW_VFC_ALGORITHM_EQUAL, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam InputIt1 input iterator type of the first range
    /// @tparam InputIt2 input iterator type of the second range
    /// @param  first1  Iterator pointing to the first element of the first range.
    /// @param  last1   Iterator pointing to the last element of the first range, where last is excluded.
    /// @param  first2  Iterator pointing to the first element of the second range.
    /// @param  last2   Iterator pointing to the last element of the second range, where last is excluded.
    /// @return true, if the elements in the ranges are the same, otherwise false
    /// @note   For comparing floating point values please use the overload of this function taking a custom comparator.
    //-----------------------------------------------------------------------------
    template<class InputIt1, class InputIt2>
    bool equal(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2);

    //-----------------------------------------------------------------------------
    /// Equal algorithm to compare two ranges of elements for equality using
    /// a custom comparator, to be provided by the user, which needs to return a bool.
    ///
    /// The time complexity is linear with O(n) between first and last. Checks the
    /// condition until it returns false.
    ///
    /// @dspec{4035}  The SW component "vfc" shall compare two given ranges of elements
    ///               provided via iterators for equality by using a user provided comparator
    ///               and returns true if they are equal, false otherwise.
    ///
    /// @dsphinx{Algorithm - equal(), FUNC_SW_VFC_ALGORITHM_EQUAL_WITH_COMPARATOR, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam InputIt1    input iterator type of the first range
    /// @tparam InputIt2    input iterator type of the second range
    /// @tparam CompareType Type of the custom comparator
    /// @param  first1  Iterator pointing to the first element of the first range.
    /// @param  last1   Iterator pointing to the last element of the first range, where last is excluded.
    /// @param  first2  Iterator pointing to the first element of the second range.
    /// @param  last2   Iterator pointing to the last element of the second range, where last is excluded.
    /// @param  comp    comparator object
    /// @return true, if the comparator returned true for all elements, otherwise false
    //-----------------------------------------------------------------------------
    template<class InputIt1, class InputIt2, class CompareType>
    bool equal(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2, CompareType comp);

    //-----------------------------------------------------------------------------
    /// Mismatch algorithm to find the first mismatching pair of elements
    /// from two ranges. For finding the mismatch the operator< is used.
    ///
    /// The time complexity is linear with O(n) between first and last.
    ///
    /// @dspec{4036}  The SW component "vfc" shall compare two given ranges of elements
    ///               provided via iterators and returns the pair of iterators for which they differ.
    ///
    /// @dsphinx{Algorithm - mismatch(), FUNC_SW_VFC_ALGORITHM_MISMATCH, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam InputIt1    input iterator type of the first range
    /// @tparam InputIt2    input iterator type of the second range
    /// @param  first1  Iterator pointing to the first element of the first range.
    /// @param  last1   Iterator pointing to the last element of the first range, where last is excluded.
    /// @param  first2  Iterator pointing to the first element of the second range.
    /// @param  last2   Iterator pointing to the last element of the second range, where last is excluded.
    /// @return vfc::TPair with iterators to the first two non-equal elements.
    //-----------------------------------------------------------------------------
    template<class InputIt1, class InputIt2>
    auto mismatch(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2) -> vfc::TPair<InputIt1, InputIt2>;

    //-----------------------------------------------------------------------------
    /// Mismatch algorithm to find the first mismatching pair of elements
    /// from two ranges using a user-provided comparator.
    ///
    /// The time complexity is linear with O(n) between first and last.
    ///
    /// @dspec{4037}  The SW component "vfc" shall compare two given ranges of elements
    ///               provided via iterators and returns the pair of iterators for which they differ by
    ///               using a user provided comparator.
    ///
    /// @dsphinx{Algorithm - mismatch(), FUNC_SW_VFC_ALGORITHM_MISMATCH_WITH_COMPARATOR, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam InputIt1    input iterator type of the first range
    /// @tparam InputIt2    input iterator type of the second range
    /// @tparam CompareType Type of the custom comparator
    /// @param  first1  Iterator pointing to the first element of the first range.
    /// @param  last1   Iterator pointing to the last element of the first range, where last is excluded.
    /// @param  first2  Iterator pointing to the first element of the second range.
    /// @param  last2   Iterator pointing to the last element of the second range, where last is excluded.
    /// @param  comp    comparator object
    /// @return vfc::TPair with iterators to the first two non-equal elements.
    /// @note   For comparing floating point values please use the overload of this function taking a custom comparator.
    //-----------------------------------------------------------------------------
    template<class InputIt1, class InputIt2, class CompareType>
    auto mismatch(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2, CompareType comp) -> vfc::TPair<InputIt1, InputIt2>;

    //-----------------------------------------------------------------------------
    /// Lexicographical_compare algorithm to check whether [first1, last1)
    /// is lexicographically less than the second range [first2, last2).
    ///
    /// The time complexity is linear with O(n) between first and last.
    ///
    /// @dspec{4038}  The SW component "vfc" shall compare two given ranges of elements
    ///               and returns true if the first is lexicographical less than the second range or
    ///               false if it is equal or lexicographical greater.
    ///
    /// @dsphinx{Algorithm - lexicographical_compare(), FUNC_SW_VFC_ALGORITHM_LEXICOGRAPHICAL_COMPARE, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam InputIt1    input iterator type of the first range
    /// @tparam InputIt2    input iterator type of the second range
    /// @param  first1  Iterator pointing to the first element of the first range.
    /// @param  last1   Iterator pointing to the last element of the first range, where last is excluded.
    /// @param  first2  Iterator pointing to the first element of the second range.
    /// @param  last2   Iterator pointing to the last element of the second range, where last is excluded.
    /// @return true if the first range is lexicographically less than the second, otherwise false.
    //-----------------------------------------------------------------------------
    template<class InputIt1, class InputIt2>
    bool lexicographical_compare(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2);


    //-----------------------------------------------------------------------------
    /// Lexicographical_compare algorithm to check whether [first1, last1)
    /// is lexicographically less than the second range [first2, last2) using a
    /// user-provided comparator
    ///
    /// The time complexity is linear with O(n) between first and last.
    ///
    /// @dspec{4039}  The SW component "vfc" shall compare two given ranges of elements
    ///               and returns true if the first is lexicographical less than the second range
    ///               after comparing with a user provided comparator.
    ///
    /// @dsphinx{Algorithm - lexicographical_compare(), FUNC_SW_VFC_ALGORITHM_LEXICOGRAPHICAL_COMPARE_WITH_COMPARATOR, closed, REQ_SW_VFC_ALGORITHM}
    /// @tparam InputIt1    input iterator type of the first range
    /// @tparam InputIt2    input iterator type of the second range
    /// @tparam CompareType Type of the custom comparator, needs to provide a strict weak ordering
    /// @param  first1  Iterator pointing to the first element of the first range.
    /// @param  last1   Iterator pointing to the last element of the first range, where last is excluded.
    /// @param  first2  Iterator pointing to the first element of the second range.
    /// @param  last2   Iterator pointing to the last element of the second range, where last is excluded.
    /// @param  comp    comparator object
    /// @return true if the first range is lexicographically less than the second, otherwise false.
    //-----------------------------------------------------------------------------
    template<class InputIt1, class InputIt2, class CompareType>
    bool lexicographical_compare(InputIt1 first1, InputIt1 last1, InputIt2 first2, InputIt2 last2, CompareType comp);


    //=========================================================================
    //  DOXYGEN ADDTOGROUP vfc_group_core_algorithms_stl END
    //-------------------------------------------------------------------------
    /// @}
    //-------------------------------------------------------------------------

}    // namespace vfc closed

#include "vfc/core/vfc_algorithm.inl"

#endif //VFC_ALGORITHM_HPP_INCLUDED
