//=============================================================================
/// @copyright (C) 2006-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief
/// @swcomponent vfc
//=============================================================================

#ifndef RB_VFC_LINEARHEAP_HPP_INCLUDED
#define RB_VFC_LINEARHEAP_HPP_INCLUDED

// vfc includes
#include "vfc/core/vfc_types.hpp"           // used for size_t, max_aligned_t
#include "vfc/core/vfc_type_traits.hpp"     // used for TAlignmentOf<>
#include "vfc/core/vfc_math.hpp"            // used for alignUp
#include "vfc/core/vfc_metaprog.hpp"        // used for TIsPow2<>
#include "vfc/core/vfc_aligned_storage.hpp" // used for TAlignedStorage<>

namespace vfc
{    // namespace vfc opened

    /// @class TLinearHeap
    /// @brief A heap implementation which allocates linear memory blocks
    /// @note In order to successfully reclaim previously allocated memory, the blocks have
    /// to be freed in the reverse order they have been allocated.
    /// @details A Linear Heap is a contiguous memory area divided into allocated and
    /// unallocated portions.
    /// A break pointer (brk) contains the address of the unallocated portion. It
    /// initially points to the beginning of the heap.
    /// You allocate memory by moving the pointer upwards and you free memory by
    /// moving the pointer downwards (stack-like).
    /// @tparam SizeValue  Reserved heap size in bytes.
    /// @tparam AlignValue Specified byte alignment for allocation with `malloc`, has to
    ///                    be a power of two. default: alignment of `max_aligned_t`.
    /// @author zvh2hi
    /// @ingroup vfc_group_memory_managers
    template    <   int32_t SizeValue,
                    int32_t AlignValue = TAlignmentOf<max_aligned_t>::value
                >
    class TLinearHeap
    {
        // Template argument checks
        static_assert ( 0 < SizeValue, "The size of a linear heap should always be a positive number");
        static_assert ( 0 < AlignValue, "The alignment of a linear heap should always be a positive number" );
        static_assert ( TIsPow2<AlignValue>::value, "The alignment should be a power of 2");
        static_assert ( 0 == SizeValue%AlignValue, "The size of a linear heap should be a multiple number of the alignment");

    public:
        enum {
            Size = SizeValue,
        };

        enum {
            Align = AlignValue,
        };

        using size_type = vfc::int32_t;

        /// @brief Constructor
        ///
        /// @dspec{1378} The SW component "vfc" shall create a new empty heap instance.
        /// @dsphinx{TLinearHeap - default constructor, FUNC_SW_VFC_LINEAR_HEAP_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_LINEAR_HEAP}
        /// @details Creates a new empty heap instance
        TLinearHeap    (void);

        TLinearHeap (const TLinearHeap<SizeValue,AlignValue>& ) = delete;

        /// @brief Destructor
        ///
        /// @dspec{1888} The SW component "vfc" shall destruct a heap instance and check for memory leakage.
        /// @dsphinx{TLinearHeap - destructor, FUNC_SW_VFC_LINEAR_HEAP_DESTRUCTOR, closed, REQ_SW_VFC_LINEAR_HEAP}
        /// @details Destructor checking for possible memory leaks.
        /// @note Asserts that nothing is allocated on destruction.
        ~TLinearHeap    (void) VFC_UNITTEST_THROWING_DESTRUCTOR; // PRQA S 2045 # Technical debt L2 id=00ddcbf75eb8df564608-7c1068a966265903

        TLinearHeap& operator= (const TLinearHeap<SizeValue,AlignValue>& ) = delete;

        /// @brief Allocate memory from the heap
        ///
        /// @dspec{1374} The SW component "vfc" shall allocate a given number of bytes of memory
        ///              from a given heap instance and return a pointer to the allocated memory.
        /// @dsphinx{TLinearHeap - malloc(), FUNC_SW_VFC_LINEAR_HEAP_MALLOC, closed, REQ_SW_VFC_LINEAR_HEAP, REQ_SW_VFC_SECURITY_TESTS}
        /// @details allocates n-bytes from linear heap, returns a pointer to the initial
        ///          element of an contiguous memory block.
        ///          Memory is appropriately aligned for all object types.
        /// @param[in] f_count number of bytes to be allocated.
        /// @return pointer to allocated storage or `nullptr` if storage cannot be obtained or `malloc(0)` is called.
        /// @pre the number of bytes to allocate has to be zero or a positive number
        void*    malloc    (size_type f_count);

        /// @brief Release memory from the heap
        ///
        /// @dspec{1376} The SW component "vfc" shall release the given number of bytes of allocated memory
        /// given by a pointer from the given heap instance where the pointer and the size must be identical
        /// to the parameters of the last allocation of the given heap instance.
        /// @dsphinx{TLinearHeap - free(), FUNC_SW_VFC_LINEAR_HEAP_FREE, closed, REQ_SW_VFC_LINEAR_HEAP, REQ_SW_VFC_SECURITY_TESTS}
        /// @details Release f_count bytes from the heap starting at memory position `f_memblock_vp`. In order
        /// for the operation to be successful, the linear heap expects that the given pointer and size are
        /// identical to the parameters of the last allocation. Otherwise, a dynamic assertion occurs.
        /// @param[in]  f_memblock_vp   Pointer to the block of memory to release from the heap.
        ///                             Should be a pointer value obtained when executing malloc().
        /// @param[in]  f_count         Size of the block of memory to release from the heap.
        ///                             Should be equal to the value passed as argument to the
        ///                             invocation of malloc() that originally returned f_memblock_vp.
        /// @pre The number of bytes to free (that is, f_count) should be a positive number.
        ///      The pointer to the memory block to free (that is, f_memblock_vp) should not be a `nullptr`.
        ///      The pointer and size to free must be identical to the parameters of the last allocation for this heap instance.
        void    free    (void* f_memblock_vp, size_type f_count);


        /// @brief Query available memory for allocation
        ///
        /// @dspec{1591} The SW component "vfc" shall return the maximum size for which
        ///              an allocation might succeed for a given heap instance.
        /// @dsphinx{TLinearHeap - max_size(), FUNC_SW_VFC_LINEAR_HEAP_MAX_SIZE, closed, REQ_SW_VFC_LINEAR_HEAP}
        /// @return the largest value N for which the call `malloc(N)` might succeed.
        size_type    max_size         (void)    const;

        /// @brief Return the number of currently allocated bytes in the given heap instance
        ///
        /// @dspec{1592} The SW component "vfc" shall return the number of currently allocated bytes in the given heap instance.
        /// @dsphinx{TLinearHeap - allocated_size(), FUNC_SW_VFC_LINEAR_HEAP_ALLOCATED_SIZE, closed, REQ_SW_VFC_LINEAR_HEAP}
        /// @details Return the number of currently allocated bytes in the given heap instance.
        /// @return The number of currently allocated bytes.
        size_type    allocated_size   (void)    const    { return m_allocated; }

        /// @brief Return the percentage [0, 1) of fragmentation due to alignment or unreachable areas of a given heap instance
        ///
        /// @dspec{1375} The SW component "vfc" shall return the percentage of fragmentation due to alignment or
        ///              unreachable areas of a given heap instance.
        /// @dsphinx{TLinearHeap - fragmentation(), FUNC_SW_VFC_LINEAR_HEAP_FRAGMENTATION, closed, REQ_SW_VFC_LINEAR_HEAP}
        /// @details Return the percentage [0, 1) of fragmentation due to alignment or unreachable areas of a given heap instance.
        ///          When the heap is empty, the returned value is 0. Given that when the heap is not empty at least one byte will
        ///          allocated, the fragmentation will never return 1.
        /// @return The percentage [0, 1) of fragmentation due to alignment or unreachable areas of a given heap instance. For example,
        ///         for a heap with an alignment of 4 bytes, if only one allocation of 1 byte is made, then 1 byte is effectively
        ///         allocated while 3 bytes are unreachable due to the alignment, therefore the fragmentation will return 0.75.
        float32_t    fragmentation    (void)    const;

    private:
        /// Aligned raw storage
        TAlignedStorage<Size>    m_storage;

        /// Break pointer that contains the address of the unallocated memory block (see UNIX sbrk() for details)
        char_t*     m_brk;

        /// Allocation counter for statistics, particularly, used to compute the fragmentation
        size_type   m_allocated;
    };

    //=============================================================================
    //  TGenLinearHeap<>
    //=============================================================================
    /// @ingroup vfc_group_memory_managers
    /// @brief  A type generator for TLinearHeap<>
    /// @details Type generator for generating a TLinearHeap<> type with optimal size and
    /// alignment for given ValueType and SizeValue.
    /// @tparam ValueType    type of objects to be stored inside the heap
    /// @tparam SizeValue    maximum number of objects
    /// @author zvh2hi
    template <class ValueType, size_t SizeValue>
    struct TGenLinearHeap
    {
        using type = TLinearHeap<SizeValue*sizeof(ValueType),TAlignmentOf<ValueType>::value>;
    };

}    // namespace vfc closed

#include "vfc/memory/vfc_linearheap.inl"

#endif //RB_VFC_LINEARHEAP_HPP_INCLUDED
