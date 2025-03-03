/// @copyright Copyright (C) 2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Generic checked iterators as replacement for plain pointer iterators

#ifndef VFC_CHECKED_ITERATOR_INL_INCLUDED
#define VFC_CHECKED_ITERATOR_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_iterator.hpp"
#include "vfc/core/vfc_metaprog.hpp"
#include "vfc/core/vfc_type_traits.hpp"
#include "vfc/core/vfc_util.hpp"
#include <algorithm>
#include <iterator>

namespace vfc
{    // namespace vfc opened

    // API functions

    template<typename IterType, typename ContainerType>
    inline auto make_checked_iterator(const IterType& iter, const ContainerType& container)
        -> intern::TCheckedIterator<IterType, typename TRemoveConst<ContainerType>::type>
    {
        return intern::TCheckedIterator<IterType, typename TRemoveConst<ContainerType>::type>{iter, container};
    }

    template<typename IterType, typename ContainerType>
    inline auto make_checked_iterator(const intern::TCheckedIterator<IterType,typename TRemoveConst<ContainerType>::type>& iter,
                                      const ContainerType&)
        -> intern::TCheckedIterator<IterType,typename TRemoveConst<ContainerType>::type>
    {
        return iter;
    }

    template<typename IterType, typename ContainerType>
    inline auto make_checked_iterator(const std::reverse_iterator<IterType>& iter,
                                      const ContainerType& container)
        -> std::reverse_iterator<intern::TCheckedIterator<IterType,typename TRemoveConst<ContainerType>::type>>
    {
        using res_type = std::reverse_iterator<intern::TCheckedIterator<IterType,typename TRemoveConst<ContainerType>::type>>;
        return static_cast<res_type>(make_checked_iterator(iter.base(), container));
    }

    template<typename IterType, typename ContainerType>
    inline auto make_checked_iterator(const std::reverse_iterator<intern::TCheckedIterator<IterType,
                                        typename TRemoveConst<ContainerType>::type>>& iter,
                                      const ContainerType&)
        -> std::reverse_iterator<intern::TCheckedIterator<IterType,typename TRemoveConst<ContainerType>::type>>
    {
        return iter;
    }

namespace intern
{
    // implementations of members
    template<typename IterType, typename ContainerType>
    TCheckedIterator<IterType,ContainerType>::TCheckedIterator() :
        m_container{nullptr}, m_iterator{}
    {
    }
    // qacpp-2203-R1: Implicit conversion intended.
    template<typename IterType, typename ContainerType>
    TCheckedIterator<IterType,ContainerType>::TCheckedIterator(IterType iter) : // PRQA S 2203 # R1
        m_container{nullptr}, m_iterator{iter}
    {
    }

    // converting constructor, change non-const to const iterators
    // qacpp-2203-R1: Implicit conversion intended.
    template<typename IterType, typename ContainerType>
    template<typename OtherIterType>
    TCheckedIterator<IterType,ContainerType>::TCheckedIterator(const TCheckedIterator<OtherIterType,ContainerType>& iter) : // PRQA S 2203 # R1
        m_container{getContainer(iter)}, m_iterator{getUncheckedIterator(iter)}
    {
    }

    // qacpp-2516: Lifetime issue still exists when iterators outlive their containers.
    // It is not possible to prove or disprove correctness locally.
    // qacpp-2009-R2: Size of argument unknown in template context.
    template<typename IterType, typename ContainerType>
    TCheckedIterator<IterType,ContainerType>::TCheckedIterator(IterType iter, const ContainerType& container): // PRQA S 2009 # R2
        m_container{&container}, m_iterator{iter} // PRQA S 2516
    {
    }

    template<typename IterType, typename ContainerType>
    template<typename OtherIterType>
    auto TCheckedIterator<IterType,ContainerType>::operator=(const TCheckedIterator<OtherIterType,ContainerType>& iter)
        -> TCheckedIterator<IterType,ContainerType>&
    {
        m_container = getContainer(iter);
        m_iterator = getUncheckedIterator(iter);
        return *this;
    }

    // qacpp-2637: The default copy constructor is sufficient.
    template<typename IterType, typename ContainerType>
    template<typename OtherIterType>
    auto TCheckedIterator<IterType,ContainerType>::operator=(TCheckedIterator<OtherIterType,ContainerType>&& iter) // PRQA S 2637
        -> self_type&
    {
        m_container = getContainer(iter);
        m_iterator = getUncheckedIterator(iter);
        return *this;
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator++()
        -> self_type&
    {
        VFC_ASSERT2(m_iterator!=unwrap(m_container->end()), "Iteration beyond end() attempted");
        ++m_iterator;
        return *this;
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator++(vfc::postfix_operator_tag)
        -> self_type
    {
        IterType iterBefore{m_iterator};
        VFC_ASSERT2(m_iterator!=unwrap(m_container->end()), "Iteration beyond end() attempted");
        m_iterator++;
        return self_type{iterBefore, *m_container};
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator--()
        -> self_type&
    {
        VFC_ASSERT2(m_iterator!=unwrap(m_container->begin()), "Iteration before begin() attempted");
        --m_iterator;
        return *this;
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator--(vfc::postfix_operator_tag)
        -> self_type
    {
        IterType iterBefore{m_iterator};
        VFC_ASSERT2(m_iterator!=unwrap(m_container->begin()), "Iteration before begin() attempted");
        m_iterator--;
        return self_type{iterBefore, *m_container};
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator += (vfc::int64_t f_step) &
        -> self_type&
    {
        const_iter_type cIt = static_cast<const_iter_type>(m_iterator);
        const_iter_type endIt = unwrap(m_container->end());
        const int64_t distToEnd = static_cast<int64_t>(std::distance(cIt, endIt));
        VFC_ASSERT2(f_step <= distToEnd, "Creation of iterator after end() attempted via +=");
        vfc::nop(distToEnd);
        const_iter_type beginIt = unwrap(m_container->begin());
        const int64_t distFromBegin = static_cast<int64_t>(std::distance(beginIt, cIt));
        VFC_ASSERT2(-f_step <= distFromBegin, "Creation of iterator before begin() attempted via +=");
        vfc::nop(distFromBegin);
        m_iterator += f_step; // PRQA S 3705 # Technical debt L2 id=0158c4dfc7122aad4c24-7a59f26c31033225
        return *this;
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator -= (vfc::int64_t f_step) &
        -> self_type&
    {
        const_iter_type cIt = static_cast<const_iter_type>(m_iterator);
        const_iter_type beginIt = unwrap(m_container->begin());
        const int64_t distFromBegin = static_cast<int64_t>(std::distance(beginIt, cIt));
        VFC_ASSERT2(f_step <= distFromBegin, "Creation of iterator before begin() attempted via -=");
        vfc::nop(distFromBegin);
        const_iter_type endIt = unwrap(m_container->end());
        const int64_t distToEnd = static_cast<int64_t>(std::distance(cIt, endIt));
        VFC_ASSERT2(-f_step <= distToEnd, "Creation of iterator after end() attempted via -=");
        vfc::nop(distToEnd);
        m_iterator -= f_step; // PRQA S 3705 # Technical debt L2 id=0158b000b9e52b204697-e1c1d8cb342ce64e
        return *this;
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator+ (vfc::int64_t f_step) const
        -> self_type
    {
        self_type it{*this};
        it += f_step;
        return it;
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator- (vfc::int64_t f_step) const
        -> self_type
    {
        self_type it{*this};
        it -= f_step;
        return it;
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator*() const -> const_reference
    {
        VFC_ASSERT2(m_container != nullptr, "Dereference of iterator without valid container");
        VFC_ASSERT2(m_iterator!=unwrap(m_container->end()), "Dereference of end() iterator attempted");
        return *m_iterator;
    }

    // qacpp-4211: Method is non-const because it returns a non-const reference.
    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator*() -> reference // PRQA S 4211
    {
        VFC_ASSERT2(m_container != nullptr, "Dereference of iterator without valid container");
        VFC_ASSERT2(m_iterator!=unwrap(m_container->end()), "Dereference of end() iterator attempted");
        return *m_iterator;
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator->() -> pointer // PRQA S 4211 # Technical debt L4 id=012704d8da1898b64621-4b56c4f6a6ea7ac7
    {
        VFC_ASSERT2(m_container != nullptr, "Dereference of iterator without valid container");
        VFC_ASSERT2(m_iterator!=unwrap(m_container->end()), "Dereference of end() iterator attempted");
        return &*m_iterator;
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::operator->() const -> const_pointer
    {
        VFC_ASSERT2(m_container != nullptr, "Dereference of iterator without valid container");
        VFC_ASSERT2(m_iterator!=unwrap(m_container->end()), "Dereference of end() iterator attempted");
        return &*m_iterator;
    }

    // qacpp-2009-R2: Size of argument unknown in template context.
    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::unwrap(const_iter_type it) // PRQA S 2009 # R2
        -> const_iter_type
    {
        return it;
    }

    template<typename IterType, typename ContainerType>
    auto TCheckedIterator<IterType,ContainerType>::unwrap(const const_self_type& it)
        -> const_iter_type
    {
        return getUncheckedIterator(it);
    }

    // free functions

    template<typename IterType1, typename IterType2, typename ContainerType>
    inline auto operator-(const TCheckedIterator<IterType1,ContainerType>& it1, // PRQA S 4222 # Technical debt L2 id=01277a8811fd8d5e4f83-7d3cd7fef20cf6a5
                          const TCheckedIterator<IterType2,ContainerType>& it2)
                -> decltype(intern::getUncheckedIterator(it1)-intern::getUncheckedIterator(it2))
    {
        // qacpp-3705-R4: This is pointer arithmetic because the iterator happens to be a raw pointer.
        //                A valid pointer is ensured (either at runtime or by assertion) before calculation happens.
        return intern::getUncheckedIterator(it1) - intern::getUncheckedIterator(it2); // PRQA S 3705 # R4
    }

    template<typename IterType1, typename IterType2,
             typename ContainerType1, typename ContainerType2>
    inline bool operator==(const TCheckedIterator<IterType1,ContainerType1>& it1,
                           const TCheckedIterator<IterType2,ContainerType2>& it2)
    {
        VFC_REQUIRE2(vfc::isSameContainerWeak(it1, it2), "Can only compare iterators from same container");
        return intern::getUncheckedIterator(it1) == intern::getUncheckedIterator(it2);
    }

    template<typename IterType1, typename IterType2,
             typename ContainerType1, typename ContainerType2>
    inline bool operator!=(const TCheckedIterator<IterType1,ContainerType1>& it1,
                           const TCheckedIterator<IterType2,ContainerType2>& it2)
    {
        return !(it1==it2);
    }

    template<typename IterType1, typename IterType2,
             typename ContainerType1, typename ContainerType2>
    inline bool operator<(const TCheckedIterator<IterType1,ContainerType1>& it1,
                          const TCheckedIterator<IterType2,ContainerType2>& it2)
    {
        VFC_REQUIRE2(vfc::isSameContainerWeak(it1, it2), "Can only compare iterators from same container");
        return intern::getUncheckedIterator(it1) < intern::getUncheckedIterator(it2);
    }

    template<typename IterType1, typename IterType2,
             typename ContainerType1, typename ContainerType2>
    inline bool operator>(const TCheckedIterator<IterType1,ContainerType1>& it1,
                          const TCheckedIterator<IterType2,ContainerType2>& it2)
    {
        return (it2 < it1);
    }

    template<typename IterType1, typename IterType2,
             typename ContainerType1, typename ContainerType2>
    inline bool operator>=(const TCheckedIterator<IterType1,ContainerType1>& it1,
                           const TCheckedIterator<IterType2,ContainerType2>& it2)
    {
        return !(it1 < it2);
    }

    template<typename IterType1, typename IterType2,
             typename ContainerType1, typename ContainerType2>
    inline bool operator<=(const TCheckedIterator<IterType1,ContainerType1>& it1,
                           const TCheckedIterator<IterType2,ContainerType2>& it2)
    {
        return !(it1 > it2);
    }

    template<typename IterType>
    IterType getUncheckedIterator(IterType it)
    {
        return it;
    }

    template<typename IterType, typename ContainerType>
    IterType getUncheckedIterator(const TCheckedIterator<IterType,ContainerType>& it)
    {
        // qacpp-4625-R1: The pointed-to object is not owned by the object,
        // a return of a mutable handle/pointer is by design.
        return it.m_iterator; // PRQA S 4625 # R1
    }

    template<typename IterType, typename ContainerType>
    const ContainerType* getContainer(const TCheckedIterator<IterType,ContainerType>& it)
    {
        return it.m_container;
    }

    // specialization of template defined in vfc_iterator.hpp
    template<typename IterType1, typename IterType2, typename ContainerType1, typename ContainerType2>
    struct TContainerCheck<TCheckedIterator<IterType1,ContainerType1>,
                        TCheckedIterator<IterType2,ContainerType2>>
    {
        /// Checked iterators are only compatible if they point to the same container.
        static inline bool isSame(TCheckedIterator<IterType1,ContainerType1> it1, // PRQA S 2009 # Technical debt L2 id=00c1f61b0ead88654789-c80294f2ca1a9a19
                                    TCheckedIterator<IterType2,ContainerType2> it2) // PRQA S 2009 # Technical debt L2 id=00c1204cb4b89aac4f27-226c387f0f0e3430
        {
            return getContainer(it1)==getContainer(it2);
        }
    };

    /// Generic function for checking if two iterators are pointing to the same
    /// container. If it can not be determined due to missing information the
    /// is "true".
    /// It is meant to be used in assertions where two iterators should be
    /// assumed to be from the same container.
    template<typename IterType1, typename IterType2>
    inline bool isSameContainerWeak(IterType1 it1, IterType2 it2) // PRQA S 2009 # Technical debt L2 id=00c1a8ecb54aee634ca8-382ea6d1b38f881c
    {
        return TContainerCheck<IterType1,IterType2>::isSame(it1, it2);
    }


    /// helper function overload for generating unchecked iterators
    template<typename IterType, typename ContainerType>
    inline auto make_checkable_iterator_intern(const IterType& iter, const ContainerType&, false_t) -> IterType
    {
        return iter;
    }

    /// helper function overload for generating checked iterators
    /// The container type is always made non-const.
    template<typename IterType, typename ContainerType>
    inline auto make_checkable_iterator_intern(const IterType& iter, const ContainerType& container, true_t)
        -> TCheckedIterator<IterType, typename TRemoveConst<ContainerType>::type>
    {
        return make_checked_iterator(iter, container);
    }

    /// helper function to create (possibly) checked iterators
    template<typename IterType, typename ContainerType>
    inline auto make_checkable_iterator(const IterType& iter, const ContainerType& container)
        -> checkable_iterator<IterType, typename TRemoveConst<ContainerType>::type>
    {
        return make_checkable_iterator_intern(iter, container,
                                            TContainersUseCheckedIterators{});
    }

} // namespace intern closed
} // namespace vfc closed

#endif //VFC_CHECKED_ITERATOR_INL_INCLUDED
