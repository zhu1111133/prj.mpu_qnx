/********************************************************************
* C O P Y R I G H T
*--------------------------------------------------------------------
* Copyright (c) 2005 by Robert Bosch GmbH. All rights reserved.
*
* This file is property of Robert Bosch GmbH. Any unauthorised copy,
* use or distribution is an offensive act against international law
* and may me prosecuted under federal law. Its content is company
* confidential.
*--------------------------------------------------------------------
* D E S C R I P T I O N
*--------------------------------------------------------------------
*   Projectname: vfc
*      Synopsis:
* Target system:
*      Compiler: VS7.1
*--------------------------------------------------------------------
* N O T E S
*--------------------------------------------------------------------
* Notes:
*--------------------------------------------------------------------
* I N I T I A L   A U T H O R   I D E N T I T Y
*--------------------------------------------------------------------
*       Name:
* Department:
*--------------------------------------------------------------------
* R E V I S I O N   I N F O R M A T I O N
*------------------------------------------------------------------*/
/*!   \file
*     \par Revision History
*     $Source: vfc_aligned_storage.hpp $
*     $Revision: 1.7 $
*     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
*     $Date: 2014/01/28 11:30:46MEZ $
*     $Locker:  $
*     $Name:  $
*     $State: in_work $
*/
/*******************************************************************/

#ifndef VFC_ALIGNED_STORAGE_HPP_INCLUDED
#define VFC_ALIGNED_STORAGE_HPP_INCLUDED

#include "vfc/core/vfc_metaprog.hpp"            // used for TAlignUp
#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_type_traits.hpp"         // used for TAlignmentOf

namespace vfc
{    // namespace vfc opened

    //=========================================================================
    //  TAlignAs<>
    //-------------------------------------------------------------------------
    /// a memberless type with a specified alignment
    ///
    /// TAlignAs is a template wrapped version of the C++11 alignas()
    /// attribute. Types requiring a specific alignment can derive
    /// from TAlignAs and will inherit the the alignment.
    ///
    /// The reason to wrap this in a struct is ease of use, portability
    /// for legacy platforms and better tooling support.
    ///
    /// Due to portability constraints alignments are only supported upto
    /// and including 4096.
    ///
    /// @param AlignValue specifies the alignment in bytes
    /// @ingroup vfc_group_core_types
    //=========================================================================

    enum EAlignmentConstant : vfc::int32_t
    {
        EMaxAlignValue = 4096   //< maximally supported alignment value across all compilers
    };
// no need to check VFC_GCC_VERSION_PATCH as it is always 0 for gcc newer than 4.9.4
#if (!defined(VFC_COMPILER_GCC) \
    || 7 < VFC_GCC_VERSION_MAYOR \
    || (7 == VFC_GCC_VERSION_MAYOR && (0 < VFC_GCC_VERSION_MINOR)))
    template<size_t AlignValue>
    struct alignas(AlignValue) TAlignAs
    {
        static_assert( TIsPow2<AlignValue>::value , "AlignValue must be a power of 2");
        static_assert( EMaxAlignValue >= AlignValue , "Maximal supported alignment exceeded");
    };
#elif defined(VFC_TYPE_ALIGNMENT_PREFIX) && defined(VFC_TYPE_ALIGNMENT_SUFFIX)
    // Fallback case; also for old gcc versions (<7.1) that do not support
    // C++11 alignas with values > 128 but where the compiler intrinsic does work
    template<size_t AlignValue>
    struct VFC_TYPE_ALIGNMENT_PREFIX(AlignValue) TAlignAs
    {
        static_assert( TIsPow2<AlignValue>::value , "AlignValue must be a power of 2");
        static_assert( EMaxAlignValue >= AlignValue , "Maximal supported alignment exceeded" );
    }  VFC_TYPE_ALIGNMENT_SUFFIX(AlignValue);
#else
    static_assert(false, "VFC_TYPE_ALIGNMENT_PREFIX and / or VFC_TYPE_ALIGNMENT_SUFFIX not defined.");
#endif

    //=========================================================================
    /// @class TAlignedStorage
    /// @brief a POD type with size `SizeValue` and an alignment value
    /// TAlignedStorage is an essential component for custom made memory
    /// allocators.
    /// @tparam SizeValue specifies the size of the instantiated type.
    /// @tparam AlignValue specifies the alignment in bytes, defaults to `TAlignmentOf<max_aligned_t>`
    /// @sa max_aligned_t
    /// @ingroup vfc_group_memory_allocators
    //=========================================================================

    template <size_t SizeValue, size_t AlignValue=TAlignmentOf<max_aligned_t>::value>
    class    TAlignedStorage
    {
        static_assert(0 < SizeValue, "SizeValue must be greater than zero");
        static_assert(TIsPow2<AlignValue>::value, "AlignValue must be a power of 2");

    public:

        /// @dspec{378}     The SW component "vfc" shall create a new empty Aligned storage instance with given size
        ///                 and given alignment.
        /// @dsphinx{TAlignedStorage - default constructor, FUNC_SW_VFC_ALIGNED_STORAGE_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        TAlignedStorage() {} // PRQA S 2628 # Technical debt L2 id=00c1ad4a06f261294b38-1521f063f9ae892c

        enum {
            Align = AlignValue,   ///< alignment in bytes
            Size = SizeValue,     ///< size in bytes
        };

        /// @dspec{381}     The SW component "vfc" shall return the number of bytes allocated by the given Aligned storage instance.
        /// @dsphinx{TAlignedStorage - size(), FUNC_SW_VFC_ALIGNED_STORAGE_SIZE, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return the size of the aligned storage in bytes
        size_t          size    (void)    const     {    return Size;} // PRQA S 4212 # Technical debt L2 id=01c01e39c62ce60d4040-25807bcd87591d79

        /// @dspec{379}     The SW component "vfc" shall return a void pointer to the begin of the given Aligned storage instance.
        /// @dsphinx{TAlignedStorage - begin(), FUNC_SW_VFC_ALIGNED_STORAGE_BEGIN, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a mutable pointer to the first byte of the aligned memory chunk
        void*           begin   (void)              {    return static_cast<void*>(m_data);}
        /// @dspecref{379}
        /// @return a const pointer to the first byte of the aligned  memory chunk
        const void*     begin   (void)    const     {    return static_cast<const void*>(m_data);}
        /// @dspecref{379}
        /// @dsphinx{TAlignedStorage - cbegin(), FUNC_SW_VFC_ALIGNED_STORAGE_CBEGIN, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a const pointer to the first byte of the aligned  memory chunk
        const void*     cbegin   (void)    const     {    return static_cast<const void*>(m_data);}

        /// @dspec{380}     The SW component "vfc" shall return a void pointer which points to the location after the last
        ///                 item of the given Aligned storage instance.
        /// @return a mutable pointer that points just beyond the last byte of the memory chunk.
        /// @dsphinx{TAlignedStorage - end(), FUNC_SW_VFC_ALIGNED_STORAGE_END, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        void*           end     (void)              {    return static_cast<void*>(m_data+Size);} // PRQA S 3705 # Technical debt L2 id=01c0aa41bf6efcb74ef5-e6586d92d8cf2133
        /// @dspecref{380}
        /// @return a const pointer that points just beyond the last byte of the memory chunk.
        const void*     end     (void)    const     {    return static_cast<const void*>(m_data+Size);} // PRQA S 3705 # Technical debt L2 id=01c00e1db7b0ba794e52-52884b2e65ef46fa
        /// @dspecref{380}
        /// @dsphinx{TAlignedStorage - cend(), FUNC_SW_VFC_ALIGNED_STORAGE_CEND, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a const pointer that points just beyond the last byte of the memory chunk.
        const void*     cend     (void)    const     {    return static_cast<const void*>(m_data+Size);} // PRQA S 3705 # Technical debt L2 id=01c0b353ee1806a5461b-b83819568d458ebd

    private:
        /// type for enforcing alignment
        union alignas(AlignValue){ // PRQA S 2176 # Technical debt L2 id=00c17c33f346387e405e-9adf8072a704b9a8
            char_t      m_data[TAlignUp<SizeValue, AlignValue>::value];
        };

    };

    namespace intern
    {
        /// template to deduce ABI specific alignment of the concrete type.
        /// Greenhills Tricore ABI requires structures/unions to have alignment of 2, even if all its members have alignment 1.
        // qacpp-2176-R1: Member shall have a type but not be constructed
        // automatically. Union has only one member.
        template<class ValueType, size_t NumItems>
        union TAlignStorageHelper // PRQA S 2176 # R1
        {
            TAlignStorageHelper() = delete;
            TAlignStorageHelper(const TAlignStorageHelper&) = delete;
            TAlignStorageHelper& operator=(const TAlignStorageHelper&) = delete;
            ~TAlignStorageHelper() = delete;
            static_assert( NumItems>0, "Items number must not be zero or less!");
            ValueType m_items[NumItems];
        };

        /// specialization for size 0
        // qacpp-2176-R1: Member shall have a type but not be constructed
        // automatically. Union has only one member.
        template<class ValueType>
        union TAlignStorageHelper<ValueType, 0> // PRQA S 2176 # R1
        {
            TAlignStorageHelper() = delete;
            TAlignStorageHelper(const TAlignStorageHelper&) = delete;
            TAlignStorageHelper& operator=(const TAlignStorageHelper&) = delete;
            ~TAlignStorageHelper() = delete;
        };

        // qacpp-2176-R1: Member shall have a type but not be constructed
        // automatically. Union has only one member.
        template<class ValueType1, size_t NumItems1, class ValueType2, size_t NumItems2>
        union TAlign2TypeStorageHelper // PRQA S 2176 # R1
        {
            TAlign2TypeStorageHelper() = delete;
            TAlign2TypeStorageHelper(const TAlign2TypeStorageHelper&) = delete;
            TAlign2TypeStorageHelper& operator=(const TAlign2TypeStorageHelper&) = delete;
            ~TAlign2TypeStorageHelper() = delete;
            static_assert(0 < NumItems1, "NumItems1 must be greater than zero");
            static_assert(0 < NumItems2, "NumItems2 must be greater than zero");
            struct ValueArrays {
                ValueType1      m_items1[NumItems1];
                ValueType2      m_items2[NumItems2];
            };
            ValueArrays m_items;
        };


    } // namespace intern closed

    //=========================================================================
    /// @class TAlignedTypeStorage
    /// @brief A POD type which is suitable for `NumItems` instances of `ValueType`.
    /// By default it is aligned as `alignof(ValueType)`.
    ///
    /// @tparam ValueType specifies the type that should be held
    /// @tparam NumItems number of instances of ValueType to hold
    /// @tparam AlignValue alignment value in bytes
    /// @sa max_aligned_t
    /// @ingroup vfc_group_memory_allocators
    //=========================================================================

    template <typename ValueType, size_t NumItems, size_t AlignValue = alignof(intern::TAlignStorageHelper<ValueType, NumItems>)>
    union alignas(AlignValue)
    TAlignedTypeStorage // PRQA S 2176 # Technical debt L2 id=00c1ce02eeef93bd4801-f432afcd9d2c3271
    {
        static_assert(0 < NumItems, "NumItems must be greater than zero");
        static_assert(TIsPow2<AlignValue>::value, "AlignValue must be a power of 2");

        /// @dspec{384}     The SW component "vfc" shall create a new empty Aligned type storage instance with given item type,
        ///                 with given number of items, and given alignment.
        /// @dsphinx{TAlignedTypeStorage - default constructor, FUNC_SW_VFC_ALIGNED_TYPE_STORAGE_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        // qacpp-2628-R1: Constructor cannot be replaced with '=default' due to an assertion in the body and QACPP
        // cannot be configured to analyze assertions. Note: This rationale needs an update by the ruleset. This is an
        // union which does not want to construct m_values by intention.
        TAlignedTypeStorage() {} // PRQA S 2628 # R1

        TAlignedTypeStorage(const TAlignedTypeStorage&) = delete;

        TAlignedTypeStorage& operator=(const TAlignedTypeStorage&) = delete;

        // d'tor cannot be defaulted, as ValueType can have a non trivial d'tor
        // in that case defaulted d'tors are deleted as defined in the standard
        ~TAlignedTypeStorage() VFC_NOEXCEPT { static_cast<void>(this); }

        enum {
            Align = AlignValue,
            Num = NumItems,
            Size = NumItems*sizeof(ValueType),
        };

        /// @dspec{387}     The SW component "vfc" shall return the number of bytes allocated by the given Aligned type
        ///                 storage instance.
        /// @dsphinx{TAlignedTypeStorage - size(), FUNC_SW_VFC_ALIGNED_TYPE_STORAGE_SIZE, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return the size of the aligned storage in bytes
        size_t           size    ()    const     { return Size; }

        /// @dspec{385}     The SW component "vfc" shall return a void pointer to the begin of the given Aligned type storage instance.
        /// @dsphinx{TAlignedTypeStorage - begin(), FUNC_SW_VFC_ALIGNED_TYPE_STORAGE_BEGIN, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a mutable pointer to the begin of the aligned memory chunk
        void*            begin   ()              { return typed_begin();}
        /// @dspecref{385}
        /// @return a const pointer to the begin of the aligned  memory chunk
        const void*      begin   ()    const     { return typed_begin();}
        /// @dspecref{385}
        /// @return a const pointer to the begin of the aligned  memory chunk
        /// @dsphinx{TAlignedTypeStorage - cbegin(), FUNC_SW_VFC_ALIGNED_TYPE_STORAGE_CBEGIN, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        const void*      cbegin   ()    const     { return typed_begin();}

        /// @dspec{386}     The SW component "vfc" shall return a void pointer which points to the location after the last
        ///                 item of the given Aligned type storage instance.
        /// @dsphinx{TAlignedTypeStorage - end(), FUNC_SW_VFC_ALIGNED_TYPE_STORAGE_END, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a mutable pointer that points just beyond the memory chunk.
        void*            end     ()             { return typed_begin()+Num; } // PRQA S 3705 # Technical debt L2 id=01c0283ca3cae20f4714-284aa3cb42052116
        /// @dspecref{386}
        /// @return a const pointer that points just beyond the memory chunk.
        const void*      end     ()    const    { return typed_begin()+Num; } // PRQA S 3705 # Technical debt L2 id=01c0c3fac090b01a4047-0528274d92312fbe
        /// @dspecref{386}
        /// @dsphinx{TAlignedTypeStorage - cend(), FUNC_SW_VFC_ALIGNED_TYPE_STORAGE_CEND, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a const pointer that points just beyond the memory chunk.
        const void*      cend     ()    const    { return typed_begin()+Num; } // PRQA S 3705 # Technical debt L2 id=01c01ca50de235f64fb7-0370c1405c8a280a

        /// @dspec{388}     The SW component "vfc" shall return a typed pointer to the begin of the given Aligned type storage instance.
        /// @dsphinx{TAlignedTypeStorage - typed_begin(), FUNC_SW_VFC_ALIGNED_TYPE_STORAGE_TYPED_BEGIN, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a mutable pointer to the first value of the aligned memory chunk
        ValueType*       typed_begin   ()              { return &m_values[0];}
        /// @dspecref{388}
        /// @return a const pointer to the first value of the aligned  memory chunk
        const ValueType* typed_begin   ()    const     { return &m_values[0];}

        /// @dspec{389}     The SW component "vfc" shall return a typed pointer which points to the location after the
        ///                 last valid item of the given Aligned type storage instance.
        /// @dsphinx{TAlignedTypeStorage - typed_end(), FUNC_SW_VFC_ALIGNED_TYPE_STORAGE_TYPED_END, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a mutable pointer that points just beyond the last value of the memory chunk.
        // qacpp-3705-R1: Providing memory management.
        ValueType*       typed_end     ()             { return typed_begin()+Num; } // PRQA S 3705 # R1
        /// @dspecref{389}
        /// @return a const pointer that points just beyond the last value of the memory chunk.
        // qacpp-3705-R1: Providing memory management.
        const ValueType* typed_end     ()    const    { return typed_begin()+Num; } // PRQA S 3705 # R1

        /// generalized union (>= C++11): will not default-construct array members
        ValueType       m_values[Num];
    };

    /// specialize for NumItems==0, allow empty storage
    /// Iterators are provided and are as safe to use as regular iterators
    /// because begin()==end()==nullptr
    template <typename ValueType, size_t AlignValue>
    union alignas(AlignValue) TAlignedTypeStorage<ValueType, 0, AlignValue> // PRQA S 2176 # Technical debt L2 id=00c1811a011491bb4153-e4d1851f813aaf90
    {
        static_assert(TIsPow2<AlignValue>::value, "AlignValue must be a power of 2");

        /// @dspecref{384}
        TAlignedTypeStorage() {} // PRQA S 2628 # Technical debt L2 id=00c11eec0eed143b4561-2930476a6bd45d54

        ~TAlignedTypeStorage() VFC_NOEXCEPT = default;

        enum {
            Num = 0,
            Size = 0,
            Align = AlignValue,
        };

        /// @dspecref{387}
        /// @return the size of the aligned storage in bytes
        size_t           size    ()    const     { return Size; }

        /// @dspecref{385}
        /// @return a nullptr, safe to compare to end()
        void*            begin   ()              { return nullptr; }
        /// @dspecref{385}
        /// @return a nullptr, safe to compare to end()
        const void*      begin   ()    const     { return nullptr; }
        /// @dspecref{385}
        /// @return a nullptr, safe to compare to end()
        const void*      cbegin   ()    const     { return nullptr; }

        /// @dspecref{386}
        /// @return a nullptr, safe to compare to begin()
        void*            end     ()             { return nullptr; }
        /// @dspecref{386}
        /// @return a nullptr, safe to compare to begin()
        const void*      end     ()    const    { return nullptr; }
        /// @dspecref{386}
        /// @return a nullptr, safe to compare to begin()
        const void*      cend     ()    const    { return nullptr; }

        /// @dspecref{388}
        /// @return a nullptr, safe to compare to end()
        ValueType*       typed_begin   ()              { return nullptr; }
        /// @dspecref{388}
        /// @return a nullptr, safe to compare to end()
        const ValueType* typed_begin   ()    const     { return nullptr; }

        /// @dspecref{389}
        /// @return a nullptr, safe to compare to begin()
        ValueType*       typed_end     ()             { return nullptr; }
        /// @dspecref{389}
        /// @return a nullptr, safe to compare to begin()
        const ValueType* typed_end     ()    const    { return nullptr; }

    };


    //=========================================================================
    /// @class TAligned2TypeStorage
    /// @brief a POD type which is suitable for `NumItems1` instances of `ValueType1`
    /// and `NumItems2` instances of `ValueType2`.
    /// By default it is aligned as `max_aligned_t`.
    ///
    /// @tparam ValueType1 specifies the first type that should be held
    /// @tparam NumItems1 number of instances of `ValueType1` to hold
    /// @tparam ValueType2 specifies the second type that should be held
    /// @tparam NumItems2 number of instances of `ValueType2` to hold
    /// @tparam AlignValue alignment first value in bytes
    /// @sa max_aligned_t
    /// @ingroup vfc_group_memory_allocators
    //=========================================================================

    template <typename ValueType1, size_t NumItems1,
              typename ValueType2, size_t NumItems2,
              size_t AlignValue=alignof(intern::TAlign2TypeStorageHelper<ValueType1, NumItems1, ValueType2, NumItems2>)>
    union alignas(AlignValue)
    TAligned2TypeStorage // PRQA S 2176 # Technical debt L2 id=00c139f4acb552d64474-7e3b1bd2e74ef133
    {
        static_assert(0 < NumItems1, "NumItems1 must be greater than zero");
        static_assert(0 < NumItems2, "NumItems2 must be greater than zero");
        static_assert(TIsPow2<AlignValue>::value, "AlignValue must be a power of 2");

        /// @dspec{392}     The SW component "vfc" shall create a new empty Aligned 2 type storage instance with two given item types,
        ///                 with two given numbers of items, and one given alignment.
        /// @dsphinx{TAligned2TypeStorage - default constructor, FUNC_SW_VFC_ALIGNED_2_TYPE_STORAGE_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        TAligned2TypeStorage() {
            // For TFixedList we want the Value2 items to directly follow
            // the Value1 items. This is only possible for general sizes
            // if the alignment of the ValueType2 is smaller or equal to the
            // alignment of ValueType1 (otherwise padding may be added).
            static_assert(alignof(ValueType2) <= alignof(ValueType1), "Alignment of ValueType2 must be smaller or equal than the alignment of ValueType1");
            static_assert(alignof(ValueType1) <= AlignValue, "Alignment of ValueType1 must be smaller or equal than the value of the AlignValue parameter");
        }

        TAligned2TypeStorage(const TAligned2TypeStorage&) = delete;

        TAligned2TypeStorage& operator=(const TAligned2TypeStorage&) = delete;

        ~TAligned2TypeStorage() VFC_NOEXCEPT { static_cast<void>(this); };

        enum {
            Align = AlignValue,
            Num1 = NumItems1,
            Num2 = NumItems2,
            Size = NumItems1*sizeof(ValueType1)+NumItems2*sizeof(ValueType2),
        };

        /// @dspec{397}     The SW component "vfc" shall return the number of bytes allocated by the given Aligned 2 type storage
        ///                 instance.
        /// @dsphinx{TAligned2TypeStorage - size(), FUNC_SW_VFC_ALIGNED_2_TYPE_STORAGE_SIZE, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return the size of the aligned storage in bytes
        size_t           size    ()    const     { return Size; }

        /// @dspec{393}     The SW component "vfc" shall return a void pointer to the begin of the given Aligned 2 type storage instance.
        /// @dsphinx{TAligned2TypeStorage - begin(), FUNC_SW_VFC_ALIGNED_2_TYPE_STORAGE_BEGIN, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a mutable pointer to the begin of the aligned memory chunk
        void*            begin   ()              { return typed_begin1();}
        /// @dspecref{393}
        /// @return a const pointer to the begin of the aligned  memory chunk
        const void*      begin   ()    const     { return typed_begin1();}
        /// @dspecref{393}
        /// @dsphinx{TAligned2TypeStorage - cbegin(), FUNC_SW_VFC_ALIGNED_2_TYPE_STORAGE_CBEGIN, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a const pointer to the begin of the aligned  memory chunk
        const void*      cbegin   ()    const     { return typed_begin1();}

        /// @dspec{394}     The SW component "vfc" shall return a void pointer to the end of the given Aligned 2 type storage instance.
        /// @return a mutable pointer that points just beyond the memory chunk.
        /// @dsphinx{TAligned2TypeStorage - end(), FUNC_SW_VFC_ALIGNED_2_TYPE_STORAGE_END, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        void*            end     ()             { return typed_end2(); }
        /// @dspecref{394}
        /// @return a const pointer that points just beyond the memory chunk.
        const void*      end     ()    const    { return typed_end2(); }
        /// @dspecref{394}
        /// @dsphinx{TAligned2TypeStorage - cend(), FUNC_SW_VFC_ALIGNED_2_TYPE_STORAGE_CEND, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a const pointer that points just beyond the memory chunk.
        const void*      cend     ()    const    { return typed_end2(); }


        /// @dspec{395}     The SW component "vfc" shall return a typed pointer to the begin of the items of the first type of
        ///                 the given Aligned 2 type storage instance.
        /// @dsphinx{TAligned2TypeStorage - typed_begin1(), FUNC_SW_VFC_ALIGNED_2_TYPE_STORAGE_TYPED_BEGIN1, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a mutable pointer to the first value of the aligned memory chunk
        ValueType1*       typed_begin1  ()              { return &m_vals.v1[0];}
        /// @dspecref{395}
        /// @return a const pointer to the first value of the aligned  memory chunk
        const ValueType1* typed_begin1  ()    const     { return &m_vals.v1[0];}

        /// @dspec{396}     The SW component "vfc" shall return a typed pointer to the position after the last valid item of the
        ///                 first type of the given Aligned 2 type storage instance.
        /// @dsphinx{TAligned2TypeStorage - typed_end1(), FUNC_SW_VFC_ALIGNED_2_TYPE_STORAGE_TYPED_END1, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a mutable pointer that points just beyond the last value of the memory chunk.
        // qacpp-3705-R1: Providing memory management.
        ValueType1*       typed_end1    ()             { return typed_begin1()+Num1; } // PRQA S 3705 # R1
        /// @dspecref{396}
        /// @return a const pointer that points just beyond the last value of the memory chunk.
        // qacpp-3705-R1: Providing memory management.
        const ValueType1* typed_end1    ()    const    { return typed_begin1()+Num1; } // PRQA S 3705 # R1

        /// @dspec{398}     The SW component "vfc" shall return a typed pointer to the begin of the items of the second type of the
        ///                 given Aligned 2 type storage instance.
        /// @dsphinx{TAligned2TypeStorage - typed_begin2(), FUNC_SW_VFC_ALIGNED_2_TYPE_STORAGE_TYPED_BEGIN2, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a mutable pointer to the first value of the aligned memory chunk
        ValueType2*       typed_begin2  ()              { return &m_vals.v2[0];}
        /// @dspecref{398}
        /// @return a const pointer to the first value of the aligned  memory chunk
        const ValueType2* typed_begin2  ()    const     { return &m_vals.v2[0];}

        /// @dspec{399}     The SW component "vfc" shall return a typed pointer to the position after the last valid item of
        ///                 the second type of the given Aligned 2 type storage instance.
        /// @dsphinx{TAligned2TypeStorage - typed_end2(), FUNC_SW_VFC_ALIGNED_2_TYPE_STORAGE_TYPED_END2, closed, REQ_SW_VFC_CONTAINER_ALIGNMENT}
        /// @return a mutable pointer that points just beyond the last value of the memory chunk.
        // qacpp-3705-R1: Providing memory management.
        ValueType2*       typed_end2    ()             { return typed_begin2()+Num2; } // PRQA S 3705 # R1
        /// @dspecref{399}
        /// @return a const pointer that points just beyond the last value of the memory chunk.
        // qacpp-3705-R1: Providing memory management.
        const ValueType2* typed_end2    ()    const    { return typed_begin2()+Num2; } // PRQA S 3705 # R1

        struct ValueArrays {
            ValueType1      v1[Num1];
            ValueType2      v2[Num2];
        };
        ValueArrays m_vals;

    };


}    // namespace vfc closed


#endif //VFC_ALIGNED_STORAGE_HPP_INCLUDED
