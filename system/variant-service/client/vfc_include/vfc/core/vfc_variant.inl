/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains the implementation of TVariant
/// @swcomponent vfc
/// @author Dourecannou Saravanacoumar (ETAS-VOS/XPC-Yo1) (dos1yok)

#ifndef RB_VFC_VARIANT_INL_INCLUDED
#define RB_VFC_VARIANT_INL_INCLUDED

namespace vfc
{
    namespace internal
    {
        template<vfc::int32_t Index, typename Head, typename... TailList>
        class VariantComparator
        {
        public:
            template<typename StorageType>
            static bool compare(const StorageType &lhs, const StorageType &rhs, vfc::int32_t idx)
            {
                if (idx == Index)
                {
                    return isEqual(lhs.m_head, rhs.m_head);
                }
                else
                {
                    return VariantComparator<Index + 1, TailList...>::compare(lhs.m_tail, rhs.m_tail, idx);
                }
            }
        };

        template<vfc::int32_t Index, typename Head>
        class VariantComparator<Index, Head>
        {
        public:
            template<typename StorageType>
            static bool compare(const StorageType &lhs, const StorageType &rhs, vfc::int32_t idx)
            {
                VFC_ASSERT2(idx == Index, "Index not same");
                vfc::nop(idx);
                {
                    return isEqual(lhs.m_head, rhs.m_head);
                }
            }
        };

        /// The below class is treated like a base class template interface so the
        /// `execute()` function is never implemented, the template specialization
        /// is applied on all possible enum types such that the base interface type
        /// is never instantiated. This method of specialization allow us to have
        /// compile-time call binding which is preferred over run-time instantiation
        /// of the specific type.
        enum class Operation : vfc::int32_t { CopyConstruct, CopyAssign, MoveConstruct, MoveAssign };
        template <Operation operation>
        class OperationManager
        {
        public:
            template<typename StorageTypeSource, typename StorageTypeDestination>
            static void execute(StorageTypeSource&& source, StorageTypeDestination&& destination);
        };

        /// Specialization for CopyConstruction
        template <>
        class OperationManager<Operation::CopyConstruct>
        {
        public:
            template<typename StorageTypeSource, typename StorageTypeDestination>
            static void execute(StorageTypeSource&& source, StorageTypeDestination&& destination)
            {
                using Head = vfc::remove_cvref_t<decltype(destination.m_head)>;
                vfc::ignoreReturn(new(&destination.m_head) Head{source.m_head});
            }
        };

        /// Specialization for Copy Assignment
        template <>
        class OperationManager<Operation::CopyAssign>
        {
        public:
            template<typename StorageTypeSource, typename StorageTypeDestination>
            static void execute(StorageTypeSource&& source, StorageTypeDestination&& destination)
            {
                destination.m_head = source.m_head;
            }
        };

        /// Specialization for MoveConstruction
        template <>
        class OperationManager<Operation::MoveConstruct>
        {
        public:
            template<typename StorageTypeSource, typename StorageTypeDestination>
            static void execute(StorageTypeSource&& source, StorageTypeDestination&& destination)
            {
                using Head = vfc::remove_cvref_t<decltype(destination.m_head)>;
                vfc::ignoreReturn(new(&destination.m_head) Head{vfc::move(source.m_head)});
            }
        };

        /// Specialization for Copy Assignment
        template <>
        class OperationManager<Operation::MoveAssign>
        {
        public:
            template<typename StorageTypeSource, typename StorageTypeDestination>
            static void execute(StorageTypeSource&& source, StorageTypeDestination&& destination)
            {
                destination.m_head = vfc::move(source.m_head);
            }
        };

        /// The class that is responsible for recursion for the depth until Index.
        /// The actual operation is performed by OperationManager class for the enum specialization.
        template<vfc::int32_t Index, Operation operation, typename Head, typename... TailList>
        class VariantOperation
        {
        public:
            template<typename StorageTypeSource, typename StorageTypeDestination>
            static void execute(StorageTypeSource&& source, StorageTypeDestination&& destination, vfc::int32_t idx)
            {
                if (idx == Index)
                {
                    OperationManager<operation>::execute(source, destination);
                }
                else
                {
                    VariantOperation<Index + 1, operation, TailList...>::execute(source.m_tail, destination.m_tail, idx);
                }
            }
        };

        template<vfc::int32_t Index, Operation operation, typename Head>
        class VariantOperation<Index, operation, Head>
        {
        public:
            template<typename StorageTypeSource, typename StorageTypeDestination>
            static void execute(StorageTypeSource&& source, StorageTypeDestination&& destination, vfc::int32_t idx)
            {
                VFC_ASSERT2(idx == Index, "Index not same");
                vfc::nop(idx);
                {
                    OperationManager<operation>::execute(source, destination);
                }
            }
        };

        template<typename StorageType, typename TypeToDetect, typename Head, typename... TailList>
        class VariantStorageGetter
        {
        public:
            static TypeToDetect& fetch(StorageType &storage) // PRQA S 2446 # Tool issue, see CDF-1530
            {
                using TailType = typename TRemoveCVReference<decltype(storage.m_tail)>::type;
                return VariantStorageGetter<TailType, TypeToDetect, TailList...>::fetch(storage.m_tail);
            }
        };

        template<typename StorageType, typename TypeToDetect, typename... TailList>
        class VariantStorageGetter<StorageType, TypeToDetect, TypeToDetect, TailList...>
        {
        public:
            static TypeToDetect& fetch(StorageType &storage) // PRQA S 2446 # Tool issue, see CDF-1530
            {
                // qacpp-4024-R1: Providing full access to internal private member is by design and intentional.
                return storage.m_head;  // PRQA S 4024 # R1
            }
        };

        template <typename TypeToBeDestroyed>
        // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
        void destruct(TypeToBeDestroyed&&, true_t) // PRQA S 2023 # R4
        {

        }

        template <typename TypeToBeDestroyed>
        // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
        void destruct(TypeToBeDestroyed&& instanceToBeDestroyed, false_t) // PRQA S 2023 # R4
        {
            using plainType = remove_cvref_t<TypeToBeDestroyed>;
            instanceToBeDestroyed.~plainType();
        }

        // This function is introduced to handle Cantata, which
        // cannot handle calling destructor manually on plain-old-data types.
        template <typename TypeToBeDestroyed>
        void destroyInternal(TypeToBeDestroyed&& instanceToBeDestroyed)
        {
            using Type = remove_cvref_t<TypeToBeDestroyed>;
            using hasTrivialDTor_t = typename TInt2Boolean<THasTrivialDTor<Type>::value>::type;
            destruct(vfc::forward<TypeToBeDestroyed>(instanceToBeDestroyed), hasTrivialDTor_t());
        }

        template<vfc::int32_t Index, typename StorageType, typename Type, typename... Args>
        class VariantDestructor
        {
        public:
            static void destroy(StorageType &storage, vfc::int32_t idx)
            {
                if (idx == Index)
                {
                    destroyInternal(storage.m_head);
                }
                else
                {
                    using TailType = typename TRemoveCVReference<decltype(storage.m_tail)>::type;
                    VariantDestructor<Index + 1, TailType, Args...>::destroy(storage.m_tail, idx);
                }
            }
        };

        template<vfc::int32_t Index, typename StorageType, typename Head>
        class VariantDestructor<Index, StorageType, Head>
        {
        public:
            /// qacpp-4283-R2: Parameter is logically non-const.
            static void destroy(StorageType &storage, vfc::int32_t idx)  // PRQA S 4283 # R2
            {
                VFC_ASSERT2(idx == Index, "Type doesn't match");
                vfc::nop(idx);
                {
                    destroyInternal(storage.m_head);
                }
            }
        };
    }
    template<typename... TypeList>
    inline TVariant<TypeList...>::TVariant() VFC_NOEXCEPT
    {
        using FirstType = TypeAtIndex_t<0, TypeList...>;
        static_assert(TIsDefaultConstructible<FirstType>::value, "The First alternative type is not default constructible!");
        *this = FirstType{};
    }

    template<typename... TypeList>
    template<typename ValueType>
    inline TVariant<TypeList...>::TVariant(const ValueType &value) VFC_NOEXCEPT
    {
        static_assert(TContainsType<ValueType, TypeList...>::value, "ValueType is not in Variant alternative types list!");
        ValueType &memory = internal::VariantStorageGetter<decltype(m_storage), ValueType, TypeList...>::fetch(m_storage);
        vfc::ignoreReturn(new(&memory) ValueType{value}); // PRQA S 2446 # Tool issue, see CDF-1530
        m_index = IndexOfType<ValueType, TypeList...>::value;
    }

    template<typename... TypeList>
    inline TVariant<TypeList...>::TVariant(const TVariant &other)
    {
        if (other.hasValue())
        {
            internal::VariantOperation<0, internal::Operation::CopyConstruct, TypeList...>::execute(other.m_storage, m_storage, other.m_index);
            m_index = other.m_index;
        }
    }

    template<typename... TypeList>
    inline TVariant<TypeList...>& TVariant<TypeList...>::operator=(const TVariant &other)
    {
        if (&other == this)
        {
            return *this;
        }
        if (other.hasValue())
        {
            if (m_index == other.m_index)
            {
                internal::VariantOperation<0, internal::Operation::CopyAssign, TypeList...>::execute(other.m_storage, m_storage, other.m_index);
            }
            else
            {
                reset();
                internal::VariantOperation<0, internal::Operation::CopyConstruct, TypeList...>::execute(other.m_storage, m_storage, other.m_index);
                m_index = other.m_index;
            }
        }
        else
        {
            reset();
        }
        return *this;
    }

    template<typename... TypeList>
    inline TVariant<TypeList...>::TVariant(TVariant &&other)
    {
        if (other.hasValue())
        {
            internal::VariantOperation<0, internal::Operation::MoveConstruct, TypeList...>::execute(other.m_storage, m_storage, other.m_index);
            m_index = other.m_index;
            other.reset();
        }
    }

    template<typename... TypeList>
    inline TVariant<TypeList...>& TVariant<TypeList...>::operator=(TVariant &&other)
    {
        if (&other == this)
        {
            return *this;
        }
        if (other.hasValue())
        {
            if (m_index == other.m_index)
            {
                internal::VariantOperation<0, internal::Operation::MoveAssign, TypeList...>::execute(other.m_storage, m_storage, other.m_index);
            }
            else
            {
                reset();
                internal::VariantOperation<0, internal::Operation::MoveConstruct, TypeList...>::execute(other.m_storage, m_storage, other.m_index);
                m_index = other.m_index;
            }
            other.reset();
        }
        else
        {
            reset();
        }
        return *this;
    }

    template<typename... TypeList>
    template<typename AssigneeType>
    inline TVariant<TypeList...>& TVariant<TypeList...>::operator=(const AssigneeType &assignee) VFC_NOEXCEPT
    {
        static_assert(TContainsType<AssigneeType, TypeList...>::value,
                "AssigneeType is not a part of alternative types declared on the given variant!");
        static constexpr vfc::int32_t index = IndexOfType<AssigneeType, TypeList...>::value;
        using StorageGetter = internal::VariantStorageGetter<   decltype(m_storage),
                                                                    AssigneeType, TypeList...>;
        if (m_index == index)
        {
            AssigneeType &memory = StorageGetter::fetch(m_storage);
            memory = assignee;
        }
        else
        {
            reset();
            AssigneeType &memory = StorageGetter::fetch(m_storage);
            vfc::ignoreReturn(new(&memory) AssigneeType{assignee});
            m_index = index;
        }
        return *this;
    }

    template<typename... TypeList>
    template<typename ValueType, typename... Args>
    inline void TVariant<TypeList...>::emplace(Args &&... args) VFC_NOEXCEPT// PRQA S 2023 # R4
    {
        static_assert(TContainsType<ValueType, TypeList...>::value,
                      "Emplacement ValueType is not a part of alternative types declared on the given variant!");
        static constexpr vfc::int32_t index = IndexOfType<ValueType, TypeList...>::value;

        using storageGetter = internal::VariantStorageGetter<   decltype(m_storage),
                                                                    ValueType, TypeList...>;
        if (index != getIndex())
        {
            reset();
            ValueType &memory = storageGetter::fetch(m_storage);
            vfc::ignoreReturn(new(&memory) ValueType{vfc::forward<Args>(args)...});// PRQA S 3840 # Tool issue, see CDF-890
            m_index = index;
        }
        else
        {
            ValueType &memory = storageGetter::fetch(m_storage);
            internal::destroyInternal(memory);
            vfc::ignoreReturn(new(&memory) ValueType{vfc::forward<Args>(args)...});// PRQA S 3840 # Tool issue, see CDF-890
        }
    }

    template<typename... TypeList>
    template<int32_t Index, typename... Args>
    // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
    inline void TVariant<TypeList...>::emplace(Args &&... args) VFC_NOEXCEPT // PRQA S 2023 # R4
    {
        static_assert(Index < sizeof...(TypeList), "Index is out of range for zero-based alternative types list!");
        using ReturnType = TypeAtIndex_t<Index, TypeList...>;
        emplace < ReturnType, Args...>(vfc::forward<Args>(args)...);
    }

    template<typename... TypeList>
    inline TVariant<TypeList...>::~TVariant() VFC_NOEXCEPT
    {
        reset();
    }

    template<typename... TypeList>
    inline bool TVariant<TypeList...>::hasValue() const VFC_NOEXCEPT
    {
        return m_index != EmptyVariantIndex::value;
    }

    template<typename... TypeList>
    template<typename Type>
    inline Type &TVariant<TypeList...>::get() &
    {
        // Because of the nature of this function, it was decided to mark it QM rather than Asil-B
        vfc::attributes::SoftwareQualification::Qm();
        return getInternal<Type>();
    }

    template<typename... TypeList>
    template<typename ExpectedType, typename Callable>
    // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
    void vfc::TVariant<TypeList...>::callIfHoldsType(Callable&& callable) & VFC_NOEXCEPT  // PRQA S 2023 # R4
    {
        if (holdsType<ExpectedType>(*this))
        {
            vfc::forward<Callable>(callable)(getInternal<ExpectedType>());
        }
    }

    template<typename... TypeList>
    template<typename ExpectedType, typename Callable>
    // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
    void vfc::TVariant<TypeList...>::callIfHoldsType(Callable&& callable) && VFC_NOEXCEPT  // PRQA S 2023 # R4
    {
        if (holdsType<ExpectedType>(*this))
        {
            vfc::forward<Callable>(callable)(vfc::move(getInternal<ExpectedType>()));
        }
    }

    template<typename... TypeList>
    template<typename Type>
    inline Type& TVariant<TypeList...>::getInternal() &
    {
        static_assert(TContainsType<Type, TypeList...>::value, "Type to get() is not a part of the alternatives provided!");
        VFC_REQUIRE2(holdsType<Type>(*this), "Not holding the requested type!");
        using storageGetter = internal::VariantStorageGetter<decltype(m_storage), Type, TypeList...>;
        return storageGetter::fetch(m_storage);
    }

    template<typename... TypeList>
    inline constexpr int32_t TVariant<TypeList...>::getIndex() const VFC_NOEXCEPT
    {
        return m_index;
    }

    template<typename... VariantTypeList>
    inline bool operator==(const TVariant<VariantTypeList...>& lhs, const TVariant<VariantTypeList...>& rhs) VFC_NOEXCEPT
    {
        if (lhs.getIndex() == rhs.getIndex())
        {
            if (lhs.getIndex() == TVariant<VariantTypeList...>::EmptyVariantIndex::value)
            {
                return true;
            }
            else
            {
                return internal::VariantComparator<0, VariantTypeList...>::compare(rhs.m_storage, lhs.m_storage, rhs.m_index);
            }
        }
        else
        {
            return false;
        }
    }


    template<typename... TypeList>
    inline void TVariant<TypeList...>::reset() VFC_NOEXCEPT
    {
        if (hasValue())
        {
            internal::VariantDestructor<0, decltype(m_storage), TypeList...>::destroy(m_storage, m_index);
            m_index = TVariant<TypeList...>::EmptyVariantIndex::value;
        }
    }

    template< typename ReturnType, typename... Types >
    constexpr ReturnType& get( TVariant<Types...>& variant )
    {
        return variant.template get<ReturnType>();
    }

    template< int32_t Index, typename... Types >
    constexpr TypeAtIndex_t<Index, Types...>& get( TVariant<Types...>& variant)
    {
        using ReturnType = TypeAtIndex_t<Index, Types...>;
        return get<ReturnType>(variant);
    }

    template <typename Type, typename... Args>
    bool holdsType(const TVariant<Args...>& variant) VFC_NOEXCEPT
    {
        return variant.getIndex() == IndexOfType<Type, Args...>::value;
    }
}
#endif
