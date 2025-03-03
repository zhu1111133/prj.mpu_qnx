/// @copyright (C) 2015-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
//-----------------------------------------------------------------------------
//     Projectname: VFC
//  Target systems:
//       Compilers: C++11
//=============================================================================
/// @swcomponent core
/// @file
/// @brief Atomic operations
//=============================================================================

#ifndef RB_VFC_ATOMIC_HPP_INCLUDED
#define RB_VFC_ATOMIC_HPP_INCLUDED

#include "vfc/core/vfc_config.hpp"
#include "vfc/core/vfc_type_traits.hpp"
#include "vfc/core/vfc_static_assert.hpp"
#include "vfc/core/vfc_assert.hpp"



namespace vfc
{
    /// @brief  `vfc::EMemoryOrder` specifies the semantics how load and store operations should be allowed to be
    ///         reordered around an atomic operation.
    ///         It follows the semantics of the C11/C++11 memory model.
    /// @author jat2hi
    /// @ingroup vfc_group_core_misc
    enum EMemoryOrder : vfc::int32_t
    {
        MemoryOrderRelaxed,
        MemoryOrderConsume,
        MemoryOrderAcquire,
        MemoryOrderRelease,
        MemoryOrderAcqRel,
        MemoryOrderSeqCst,
    };
}

// Forward declarations
namespace vfc_cppunit {
    template<class TType>
    class vfc_atomic;
}

namespace vfc {
    template<typename ValueType>
    class TAtomicInt;

    template<typename ValueType>
    class TAtomicPtr;
}

namespace vfc
{
    //-------------------------------------------------------------------------
    /// @defgroup vfc_group_core_atomics
    /// Atomic operations such as compare-exchange
    //-------------------------------------------------------------------------

    /// @brief Overload which uses `vfc::MemoryOrderSeqCst` as default memory barrier.
    ///
    /// @dspecref{1516}
    /// @dsphinx{Atomic Operations - atomic_thread_fence() with sequential consistent memory order, FUNC_SW_VFC_ATOMIC_THREAD_FENCE_SEQ_CST, closed, REQ_SW_VFC_ATOMIC}
    /// @author hsd2lr
    /// @ingroup vfc_group_core_misc
    inline
    void atomic_thread_fence();



    /// @brief Implement a memory barrier.
    ///
    /// Use this function to insert a memory barrier to prevent synchronisation flaws in the sw execution related to
    /// weak memory ordering on ARM hardware.
    /// @dspec{1516}    The SW component "vfc" shall be able to issue a memory barrier.
    /// @dsphinx{Atomic Operations - atomic_thread_fence(), FUNC_SW_VFC_ATOMIC_THREAD_FENCE, closed, REQ_SW_VFC_ATOMIC}
    /// @param[in] memorder Value determining the memory order.
    /// @author jat2hi
    /// @ingroup vfc_group_core_misc
    inline
    void atomic_thread_fence(EMemoryOrder memorder);



    /// @brief Implementation of the atomic compare exchange instruction for `TAtomicInt`.
    ///
    /// Atomic compare exchange consists of two steps which are both executed in one atomic instruction.
    /// First the memory location's (`memory`) content is compared with the expected value (`expected`).
    /// If they compare equal, the content of memory is exchanged with the value given by desired
    /// and `true` is returned.
    /// Otherwise the content of memory is given back to the caller through the value expected
    /// and `false` is returned.
    /// @dspec{2032}    The SW component "vfc" shall execute a weak compare-exchange operation for a given memory
    ///                 location, a given expected value and a given new value in one atomic instruction and return
    ///                 `true` if this exchange succeeds, otherwise it shall return `false` and the current value at
    ///                 the memory location.
    ///                 The atomic compare-exchange instruction consists of two logical stages. First a comparison with
    ///                 the value at the given memory location is done and depending on its outcome the memory location
    ///                 gets modified.
    ///                 Being a weak compare-exchange operation, sporadic failures may occur (bus or cache access
    ///                 conflicts) and cause  compare-exchange not to succeed all the time.
    ///                 -# The value at the given memory location is compared to a given expected value (using a
    ///                    failure memory ordering that should be passed as parameter).
    ///                 -# If the value at the given memory location compares:
    ///                     -# *Equal* to the given expected value and no sporadic failure happened,
    ///                        the memory location is set (using the success memory ordering that should be passed as
    ///                        parameter) to the given new value and returns the
    ///                        former value at the memory location as well as the boolean value `true`.
    ///                     -# *Unequal* to the given expected value or a sporadic failure happened, the value at the
    ///                        memory location stays unchanged and is returned as well as the boolean value `false`.
    /// @dsphinx{Atomic Operations - atomic_compare_exchange_weak() for TAtomicInt, FUNC_SW_VFC_ATOMICINT_COMPARE_EXCHANGE_WEAK, closed, REQ_SW_VFC_ATOMIC, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam ValueType           Type of atomic variable.
    /// @param[in,out] memory       A reference to the atomic which content is compared against the expected value.
    /// @param[in,out] expected     A reference to the value which is expected to reside in the memory location.
    /// @param[in] desired          The value which should be written to memory.
    /// @param[in] successOrder     Memory ordering for the read-modify-write operation if the comparison succeeds.
    ///                             All values are permitted.
    /// @param[in] failureOrder     Memory ordering for the load operation if the comparison fails.
    ///                             Cannot be `vfc::MemoryOrderRelease` or
    ///                             `vfc::MemoryOrderAcqRel` and cannot specify stronger order than `successOrder`.
    /// @return                     `true` if compare exchange was successful, otherwise `false`.
    /// @ingroup vfc_group_core_misc
    template<typename ValueType>
    bool atomic_compare_exchange_weak( TAtomicInt<ValueType>& memory, ValueType& expected, ValueType desired,
                                       EMemoryOrder successOrder, EMemoryOrder failureOrder );



    /// @brief  Overload for `TAtomicInt` which uses `vfc::MemoryOrderSeqCst` as default memory order.
    ///
    /// @dspecref{2032}
    /// @dsphinx{Atomic Operations - atomic_compare_exchange_weak() for TAtomicInt and with sequential consistent memory order, FUNC_SW_VFC_ATOMICINT_COMPARE_EXCHANGE_WEAK_SEQ_CST, closed, REQ_SW_VFC_ATOMIC}
    /// @tparam ValueType           Type of atomic variable.
    /// @param[in,out] memory       A reference to the atomic which content is compared against the expected value.
    /// @param[in,out] expected     A reference to the value which is expected to reside in the memory location.
    /// @param[in] desired          The value which should be written to memory.
    /// @return                     `true` if compare exchange was successful, otherwise `false`.
    /// @author meb2lr
    /// @ingroup vfc_group_core_misc
    template<typename ValueType>
    bool atomic_compare_exchange_weak( TAtomicInt<ValueType>& memory, ValueType& expected, ValueType desired );



    /// @brief Implementation of the atomic exchange instruction for `TAtomicInt`.
    ///
    /// Atomically exchanges the content of `obj` with the value given by `desired`.
    /// @dspec{2033}    The SW component "vfc" shall atomically set the value at a given memory location to a given
    ///                 desired value and shall return the former value at the memory location.
    /// @dsphinx{Atomic Operations - atomic_exchange() for TAtomicInt, FUNC_SW_VFC_ATOMICINT_EXCHANGE, closed, REQ_SW_VFC_ATOMIC}
    /// @tparam ValueType       Type of atomic variable.
    /// @param[in,out] obj      A reference to the atomic which content is exchanged atomically.
    /// @param[in] desired      The value which is atomically written to `obj`.
    /// @param[in] order        Value determining the memory order.
    /// @return                 The content of `obj` before the atomic exchange was executed.
    /// @author meb2lr
    /// @ingroup vfc_group_core_misc
    template<typename ValueType>
    ValueType atomic_exchange( TAtomicInt<ValueType>& obj, ValueType desired, EMemoryOrder order );



    /// @brief Overload for `TAtomicInt` which uses `vfc::MemoryOrderSeqCst` as default memory order.
    ///
    /// @dspecref{2033}
    /// @dsphinx{Atomic Operations - atomic_exchange() for TAtomicInt with sequential consistent memory order, FUNC_SW_VFC_ATOMICINT_EXCHANGE_SEQ_CST, closed, REQ_SW_VFC_ATOMIC}
    /// @tparam ValueType       Type of atomic variable.
    /// @param[in,out] obj      A reference to the atomic which content is exchanged atomically.
    /// @param[in] desired      The value which is atomically written to `obj`.
    /// @return                 The content of `obj` before the atomic exchange was executed.
    /// @author meb2lr
    /// @ingroup vfc_group_core_misc
    template<typename ValueType>
    ValueType atomic_exchange( TAtomicInt<ValueType>& obj, ValueType desired );



    /// @brief Overload for `TAtomicPtr`.
    ///
    /// @dspecref{2032}
    /// @dsphinx{Atomic Operations - atomic_compare_exchange_weak() for TAtomicPtr, FUNC_SW_VFC_ATOMICPTR_COMPARE_EXCHANGE_WEAK, closed, REQ_SW_VFC_ATOMIC, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam ValueType           Type of atomic variable.
    /// @param[in,out] memory       A reference to the atomic which content is compared against the expected value.
    /// @param[in,out] expected     A reference to the value which is expected to reside in the memory location.
    /// @param[in] desired          The value which should be written to memory.
    /// @param[in] successOrder     Memory ordering for the read-modify-write operation if the comparison succeeds.
    ///                             All values are permitted.
    /// @param[in] failureOrder     Memory ordering for the load operation if the comparison fails.
    ///                             Cannot be `vfc::MemoryOrderRelease` or
    ///                             `vfc::MemoryOrderAcqRel` and cannot specify stronger order than `successOrder`.
    /// @return                     `true` if compare exchange was successful, otherwise `false`.
    /// @ingroup vfc_group_core_misc
    template<typename ValueType>
    bool atomic_compare_exchange_weak( TAtomicPtr<ValueType>& memory, ValueType*& expected, ValueType* desired,
                                       EMemoryOrder successOrder, EMemoryOrder failureOrder );


    /// @brief Overload for `TAtomicPtr` which uses `vfc::MemoryOrderSeqCst` as default memory order.
    ///
    /// @dspecref{2032}
    /// @dsphinx{Atomic Operations - atomic_compare_exchange_weak() for TAtomicPtr with sequential consistent memory order, FUNC_SW_VFC_ATOMICPTR_COMPARE_EXCHANGE_WEAK_SEQ_CST, closed, REQ_SW_VFC_ATOMIC}
    /// @tparam ValueType           Type of atomic variable.
    /// @param[in,out] memory       A reference to the atomic which content is compared against the expected value.
    /// @param[in,out] expected     A reference to the value which is expected to reside in the memory location.
    /// @param[in] desired          The value which should be written to memory.
    /// @return                     `true` if compare exchange was successful, otherwise `false`.
    /// @author meb2lr
    /// @ingroup vfc_group_core_misc
    template<typename ValueType>
    bool atomic_compare_exchange_weak( TAtomicPtr<ValueType>& memory, ValueType*& expected, ValueType* desired );



    /// @brief Overload for `TAtomicPtr`.
    ///
    /// @dspecref{2033}
    /// @dsphinx{Atomic Operations - atomic_exchange() for TAtomicPtr, FUNC_SW_VFC_ATOMICPTR_EXCHANGE, closed, REQ_SW_VFC_ATOMIC}
    /// @tparam ValueType       Type of atomic variable.
    /// @param[in,out] obj      A pointer to the atomic which content is exchanged atomically.
    /// @param[in] desired      The value which is atomically written to `obj`.
    /// @param[in] order        Value determining the memory order.
    /// @return                 The content of `obj` before the atomic exchange was executed.
    /// @author meb2lr
    /// @ingroup vfc_group_core_misc
    template<typename ValueType>
    ValueType* atomic_exchange( TAtomicPtr<ValueType>& obj, ValueType* desired, EMemoryOrder order );



    /// @brief Overload which uses `vfc::MemoryOrderSeqCst` as default memory order.
    ///
    /// @dspecref{2033}
    /// @dsphinx{Atomic Operations - atomic_exchange() for TAtomicPtr with sequential consistent memory order, FUNC_SW_VFC_ATOMICPTR_EXCHANGE_SEQ_CST, closed, REQ_SW_VFC_ATOMIC}
    /// @tparam ValueType       Type of atomic variable.
    /// @param[in,out] obj      A pointer to the atomic which content is exchanged atomically.
    /// @param[in] desired      The value which is atomically written to `obj`.
    /// @return                 The content of `obj` before the atomic exchange was executed.
    /// @author meb2lr
    /// @ingroup vfc_group_core_misc
    template<typename ValueType>
    ValueType* atomic_exchange( TAtomicPtr<ValueType>& obj, ValueType* desired );


    /// @class TAtomicInt
    /// @brief Simple atomic container with C++11 like interface, but limited to `uint32_t` and `uint64_t` only.
    ///
    /// Offers atomic loads and stores and is usable with companion functions like `atomic_exchange()`. Since the
    /// operations have to be lock-free, only natively hardware-supported data sizes are supported. If the operation in
    /// the specified width (4 or 8 bytes) is not implemented, a static assertion is issued.
    ///
    /// @par Example Usage
    /// @code
    ///     // Instantiate an atomic:
    ///     vfc::TAtomicInt<vfc::uint32_t>  s_atomic;
    ///     // Atomic store of a new value into the s_atomic:
    ///     s_atomic.store(50);
    ///     // Atomic load of the s_atomic for usage
    ///     vfc::uint32_t local = s_atomic.load();
    /// @endcode
    ///
    /// @tparam ValueType Type augmented with atomic store and load.
    /// @pre    `ValueType` is either `uint32_t` or `uint64_t`.
    template<typename ValueType>
    class TAtomicInt
    {
        static_assert(vfc::TIsSameType<vfc::uint32_t, ValueType>::value ||
                      vfc::TIsSameType<vfc::uint64_t, ValueType>::value ||
                      vfc::TIsSameType<vfc::uintptr_t, ValueType>::value,
                      "ValueType has to be of type vfc::uint32_t, vfc::uint64_t or vfc::uintptr_t.");

    public:

        /// Default constructor.
        /// Does zero initialization of the data member.
        /// @dspec{490}     The SW component "vfc" shall create a new instance of an atomic value of a given type.
        /// @dsphinx{TAtomicInt- Default Constructor, FUNC_SW_VFC_ATOMICINT_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_ATOMIC}
        TAtomicInt() : m_value{0U} {}

        ~TAtomicInt() = default;

        /// Deleted `TAtomicInt` copy constructor.
        /// `TAtomicInt` should not be copyable.
        TAtomicInt(const TAtomicInt&) = delete;

        /// Deleted `TAtomicInt` copy assign operator.
        /// `TAtomicInt` should not be copy-assignable.
        TAtomicInt& operator=(const TAtomicInt&)& = delete;

        /// Value constructor.
        /// @dspec{1517}    The SW component "vfc" shall create a new instance of an atomic value of a given type with
        ///                 a given value.
        /// @dsphinx{TAtomicInt- Value Constructor, FUNC_SW_VFC_ATOMICINT_VALUE_CONSTRUCTOR, closed, REQ_SW_VFC_ATOMIC}
        /// @param[in] value The initial value for TAtomicInt.
        explicit
        TAtomicInt(ValueType value);

        /// Load of the stored value which uses `vfc::MemoryOrderSeqCst` as default memory order.
        /// @dspecref{491}
        /// @dsphinx{TAtomicInt - load() with sequential consistent memory order, FUNC_SW_VFC_ATOMICINT_LOAD_SEQ_CST, closed, REQ_SW_VFC_ATOMIC}
        /// @return The currently stored value.
        ValueType load() const;

        /// Load of the stored value with specified memory barrier.
        /// @dspec{491}     The SW component "vfc" shall load an atomic value using the given memory model and return
        ///                 the read value.
        /// @dsphinx{TAtomicInt - load(), FUNC_SW_VFC_ATOMICINT_LOAD, closed, REQ_SW_VFC_ATOMIC}
        /// @param[in] order  The memory order used to load the currently stored value.
        /// @return The currently stored value.
        ValueType load(EMemoryOrder order) const;

        /// Store of a specified value which uses `vfc::MemoryOrderSeqCst` as default memory order.
        /// @dspecref{492}
        /// @dsphinx{TAtomicInt - store() with sequential consistent memory order, FUNC_SW_VFC_ATOMICINT_STORE_SEQ_CST, closed, REQ_SW_VFC_ATOMIC}
        /// @param[in] value The value to be stored.
        void store(ValueType value);

        /// Store of a specified value with specified memory barrier.
        /// @dspec{492}     The SW component "vfc" shall store a given value to a given atomic value using the given
        ///                 memory model.
        /// @dsphinx{TAtomicInt - store(), FUNC_SW_VFC_ATOMICINT_STORE, closed, REQ_SW_VFC_ATOMIC}
        /// @param[in] value  The value to be stored.
        /// @param[in] order  The memory order used to store the given value.
        void store(ValueType value, EMemoryOrder order);

    private:

        ValueType m_value;

        template<class TType>
        friend class ::vfc_cppunit::vfc_atomic; // PRQA S 2107 # Technical debt L2 id=00c10cddd3645269403f-aede0697cb5925a2

        friend bool
        vfc::atomic_compare_exchange_weak<ValueType>(TAtomicInt<ValueType>& memory, ValueType& expected,
            ValueType desired, EMemoryOrder successOrder, EMemoryOrder failureOrder);

        friend bool
        vfc::atomic_compare_exchange_weak<ValueType>(TAtomicInt<ValueType>& memory, ValueType& expected,
            ValueType desired);

        friend ValueType
        vfc::atomic_exchange<ValueType>(TAtomicInt<ValueType>& obj, ValueType desired, EMemoryOrder order);

        friend ValueType
        vfc::atomic_exchange<ValueType>(TAtomicInt<ValueType>& obj, ValueType desired);
    };




    /// @class TAtomicPtr
    /// @brief Similar to `TAtomicInt`, but containing pointers.
    /// @tparam ValueType Type of the pointee.
    template<typename ValueType>
    class TAtomicPtr
    {
    public:
        /// Default constructor.
        /// Relies on `TAtomicInt` to zero-initialize.
        /// @dspecref{490}
        /// @dsphinx{TAtomicPtr - Default Constructor, FUNC_SW_VFC_ATOMICPTR_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_ATOMIC}
        TAtomicPtr() = default;

        /// Deleted `TAtomicPtr` copy constructor.
        /// `TAtomicPtr` should not be copyable.
        TAtomicPtr(const TAtomicPtr&) = delete;

        /// Deleted `TAtomicPtr` copy assign operator.
        /// `TAtomicPtr` should not be copy-assignable.
        TAtomicPtr& operator=(const TAtomicPtr&)& = delete;

        /// Destructor.
        /// Does not destruct by design.
        ~TAtomicPtr() = default;

        /// Value constructor.
        /// @dspecref{1517}
        /// @dsphinx{TAtomicPtr - Value Constructor, FUNC_SW_VFC_ATOMICPTR_VALUE_CONSTRUCTOR, closed, REQ_SW_VFC_ATOMIC}
        /// @param[in] f_ptr The initial value for TAtomicPtr.
        explicit
        TAtomicPtr(ValueType* f_ptr);

        /// Load of the stored pointer which uses `vfc::MemoryOrderSeqCst` as default memory order.
        /// @dspecref{491}
        /// @dsphinx{TAtomicPtr - load() with sequential consistent memory order, FUNC_SW_VFC_ATOMICPTR_LOAD_SEQ_CST, closed, REQ_SW_VFC_ATOMIC}
        /// @return The currently stored pointer.
        ValueType* load() const;

        /// Load of the stored pointer with specified memory barrier.
        /// @dspecref{491}
        /// @dsphinx{TAtomicPtr - load(), FUNC_SW_VFC_ATOMICPTR_LOAD, closed, REQ_SW_VFC_ATOMIC}
        /// @param[in] order The memory order used to load the currently stored pointer.
        /// @return The currently stored pointer.
        ValueType* load(EMemoryOrder order) const;

        /// Store of a pointer which uses `vfc::MemoryOrderSeqCst` as default memory order.
        /// @dspecref{492}
        /// @dsphinx{TAtomicPtr - store() with sequential consistent memory order, FUNC_SW_VFC_ATOMICPTR_STORE_SEQ_CST, closed, REQ_SW_VFC_ATOMIC}
        /// @param[in] ptr  The pointer to be stored.
        void store(ValueType* ptr);

        /// Store of a pointer with specified memory barrier.
        /// @dspecref{492}
        /// @dsphinx{TAtomicPtr - store(), FUNC_SW_VFC_ATOMICPTR_STORE, closed, REQ_SW_VFC_ATOMIC}
        /// @param[in] value  The value to be stored.
        /// @param[in] order  The memory order used to store the given value.
        void store(ValueType* ptr, EMemoryOrder order);

    private:
        TAtomicInt<vfc::uintptr_t> m_atomicInt;

        template <class TType>
        friend class ::vfc_cppunit::vfc_atomic; // PRQA S 2107 # Technical debt L2 id=00c146aadb1abc5a4d21-aede0697cb5925a2

        friend bool
        vfc::atomic_compare_exchange_weak<ValueType>( TAtomicPtr<ValueType>& memory, ValueType*& expected,
            ValueType* desired, EMemoryOrder successOrder, EMemoryOrder failureOrder );

        friend bool
        vfc::atomic_compare_exchange_weak<ValueType>( TAtomicPtr<ValueType>& memory, ValueType*& expected,
            ValueType* desired );

        friend ValueType*
        vfc::atomic_exchange<ValueType>( TAtomicPtr<ValueType>& obj, ValueType* desired, EMemoryOrder order );

        friend ValueType*
        vfc::atomic_exchange<ValueType>( TAtomicPtr<ValueType>& obj, ValueType* desired );
    };

}   // namespace vfc closed

#include "vfc/core/vfc_atomic.inl"

#endif // RB_VFC_ATOMIC_HPP_INCLUDED
