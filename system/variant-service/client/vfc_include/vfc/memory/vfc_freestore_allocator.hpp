/// @copyright Copyright (C) 2007-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file vfc_freestore_allocator.hpp
/// @brief Generic heap allocator for objects of class ValueType.
/// @author zvh2hi

#ifndef VFC_FREESTORE_ALLOCATOR_HPP_INCLUDED
#define VFC_FREESTORE_ALLOCATOR_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_metaprog.hpp"   // used for TIsSameType
#include "vfc/core/vfc_static_assert.hpp"   // used for VFC_STATIC_ASSERT
#include "vfc/core/vfc_functionattributes.hpp"

namespace vfc
{   // namespace vfc opened

    //=============================================================================
    //  TFreeStoreAllocator<>
    //-----------------------------------------------------------------------------
    /// @ingroup vfc_group_memory_allocators
    /// @brief Generic heap allocator for objects of class ValueType.
    /// @tparam ValueType value type of the free store allocator.
    template<class ValueType>
    class TFreeStoreAllocator
    {
    public:

        using value_type = ValueType;
        using pointer = value_type*;
        using reference = value_type&;
        using const_pointer = const value_type*;
        using const_reference = const value_type&;
#if defined(VFC_MSVC) && (VFC_MSVC > 1930)
// when using this allocator with std::vector the MSVC 1935 implementation an issue occured:
// the STL implementation adds a check for the reserve of std::vector to determine whether the requested number does not
// exceed the numerical limits of the involved size_type and difference_type
// for this check a static_cast of numeric_limits< difference_type>::max() to size_type is done resulting in -1,
// thus all reserve operations fail --> workaround is to use the larger type for size_type
        using size_type = int64_t;
#else
        using size_type = int32_t;
#endif
        using difference_type = ptrdiff_t;

        using link_type = pointer;


        /// @brief Allocator does not store data inside members.
        using inplace_storage_flag = false_t;

        /// A structure that enables an allocator for objects of one type to allocate storage for objects of an other type.
        /// @tparam OtherType value type of the other free store allcocator.
        template<class OtherType>
        struct rebind
        {
            using other = TFreeStoreAllocator<OtherType>;
        };

        /// @details Default constructor.
        // qacpp-2628-R1: Constructor cannot be replaced with '=default' due to an assertion in the body and QACPP
        // cannot be configured to analyze assertions.
        TFreeStoreAllocator() // PRQA S 2628 # R1
        {
            // malloc is disabled by default
#ifndef VFC_ENABLE_MALLOC
            static_assert((TIsSameType<ValueType, ValueType>::value == false), "Malloc is not enabled!");
#endif
            // The freestore allocator is only used for SIL cases, not on the target.
            vfc::attributes::SoftwareQualification::Desktop();
        }

        ~TFreeStoreAllocator() = default;

        /// @details Copy constructor creates a new empty free store allocator instance without copying anything
        /// @note The "copied" instance shall be empty, as the physical copying is no responsibility of the mempool.
        /// @param - Unused object to be copied
        VFC_ATR_DEPRECATED2(TFreeStoreAllocator(const TFreeStoreAllocator<ValueType>&),
            "Copy constructor for TFreeStoreAllocator is deprecated (it performs no copy anyway). Replace by default constructor")
        = default;

        /// @details Copy constructor creates a new empty free store allocator instance without copying anything
        /// @tparam OtherType value type of the other allcocator.
        /// @param - Unused object to be copied
        // qacpp-2203-R1: Implicit conversion intended.
        template<class OtherType>
        VFC_ATR_DEPRECATED2(TFreeStoreAllocator(const TFreeStoreAllocator<OtherType>&), // PRQA S 2203 # R1
            "Copy constructor for TFreeStoreAllocator is deprecated (it performs no copy anyway). Replace by default constructor")
        {}

        /// @brief Request default assignment operator for non type-changing copies.
        VFC_ATR_DEPRECATED2(TFreeStoreAllocator<ValueType>& operator=(const TFreeStoreAllocator&),
            "Assignment operator for TFreeStoreAllocator is deprecated (it performs no copy anyway).")
        = default;

        /// @details Assign from a related allocator
        /// @tparam OtherType value type of the other free store allocator.
        /// @param - Unused const parameter.
        /// @return reference to current object.
        template<class OtherType>
        VFC_ATR_DEPRECATED2(TFreeStoreAllocator<ValueType>& operator=(const TFreeStoreAllocator<OtherType>&),
            "Assignment operator for TFreeStoreAllocator is deprecated (it performs no copy anyway).")
        {   return (*this); }

    public:

        /// @details Returns the address pointer of the argument
        /// @param f_arg reference of the object which shall be dereferenced.
        /// @return address of mutable f_arg.
        static pointer address(reference f_arg);

        /// @details Returns the address pointer of the argument
        /// @param f_arg reference of the object which shall be dereferenced.
        /// @return const address of nonmutable f_arg
        static const_pointer address(const_reference f_arg);

        /// @details Allocate array of f_count elements
        /// @param f_count number of value types to be allocated.
        /// @return address to the allocated store. Null pointer will be returned, if allocation fails.
        static pointer allocate(size_type f_count);

        /// @details Allocate array of f_count elements, ignore hint
        /// @param f_count number of value types to be allocated.
        /// @param - Unused parameter.
        /// @return address to the allocated store. Null pointer will be returned, if allocation fails.
        static pointer allocate(size_type f_count, const void *);

        /// @details Construct object at f_ptr with value f_arg
        /// @pre f_ptr should not be null
        /// @param f_ptr a pointer to the object to be constructed from free storage.
        /// @param f_val reference to the object used for initialisation.
        static void construct(pointer f_ptr, const ValueType& f_arg);

        /// @details Destroy object at f_ptr
        /// @pre f_ptr should not be null
        /// @param f_ptr a pointer to the object to be destroyed from storage.
        static void destroy(pointer f_ptr);

        /// @details Deallocate object at f_ptr, ignore size
        /// @param f_ptr a pointer to the object which shall be deallocated from storage.
        /// @param - Unused parameter.
        static void deallocate(pointer f_ptr, size_type);

        /// @details Estimate maximum array size
        /// @return estimated maximum array size
        static size_type max_size();
    };

    /// @details Test for allocator equality (always true). @sa TFreeStoreAllocator
    /// @tparam ValueType value type of the lhs free store allcocator.
    /// @tparam OtherType value type of the rhs free store allcocator.
    /// @return true if lhs and rhs are equal, false if they are not equal
    template<class ValueType, class OtherType>
    inline
    bool operator==(const TFreeStoreAllocator<ValueType>&, const TFreeStoreAllocator<OtherType>&)
    {
        return (true);
    }

    /// @details Test for allocator inequality (always false). @sa TFreeStoreAllocator
    /// @tparam ValueType value type of the lhs free store allcocator.
    /// @tparam OtherType value type of the rhs free store allcocator.
    /// @return true if lhs and rhs are not equal, false if they are equal
    template<class ValueType, class OtherType>
    inline
    bool operator!=(const TFreeStoreAllocator<ValueType>& lhs, const TFreeStoreAllocator<OtherType>& rhs)
    {
        return !(lhs == rhs);
    }


}   // namespace vfc closed

#include "vfc/memory/vfc_freestore_allocator.inl"

#endif // VFC_ALLOCATOR_HPP_INCLUDED
