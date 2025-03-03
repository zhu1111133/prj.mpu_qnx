/// @copyright Copyright (C) 2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Generic checked iterators as replacement for plain pointer iterators

#ifndef VFC_CHECKED_ITERATOR_HPP_INCLUDED
#define VFC_CHECKED_ITERATOR_HPP_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_builtin_types.hpp" // postfix_operator_tag
#include "vfc/core/vfc_iterator.hpp"
#include "vfc/core/vfc_metaprog.hpp"
#include "vfc/core/vfc_type_traits.hpp"
#include "vfc/core/vfc_util.hpp"
#include <algorithm>
#include <iterator>

namespace vfc
{    // namespace vfc opened

    namespace intern
    {
        // forward declarations
        template<typename IterType, typename ContainerType>
        class TCheckedIterator;
    }

    /// Make a checked iterator from a given iterator and a given container.
    /// @dspec{3006} The SW component "vfc" shall create and return a checked
    ///     iterator from a given iterator and a given container such that the
    ///     checked iterator checks its modifications and accesses for validity and
    ///     reports misuses.
    ///
    /// @tparam IterType Type of iterator
    /// @tparam ContainerType Type of container
    /// @param iter iterator pointing to the given container
    /// @param container container the iterator belongs to
    template<typename IterType, typename ContainerType>
    inline auto make_checked_iterator(const IterType& iter, const ContainerType& container)
        -> intern::TCheckedIterator<IterType, typename TRemoveConst<ContainerType>::type>;

    /// Overload when the iterator is already a TCheckedIterator, actually the identity but
    /// as it is not possible to define typedefs it looks rather wild.
    /// @dspecref{3006}
    /// @tparam IterType Type of iterator
    /// @tparam ContainerType Type of container
    /// @param iter TCheckedIterator pointing to the given container
    /// @param container container the iterator belongs to
    template<typename IterType, typename ContainerType>
    inline auto make_checked_iterator(const intern::TCheckedIterator<IterType,typename TRemoveConst<ContainerType>::type>& iter,
                                      const ContainerType&)
        -> intern::TCheckedIterator<IterType,typename TRemoveConst<ContainerType>::type>;

    /// Overload for unchecked reverse_iterators.
    /// @dspecref{3006}
    /// @tparam IterType Type of iterator
    /// @tparam ContainerType Type of container
    /// @param iter reverse_iterator pointing to the given container
    /// @param container container the iterator belongs to
    template<typename IterType, typename ContainerType>
    inline auto make_checked_iterator(const std::reverse_iterator<IterType>& iter,
                                      const ContainerType&)
        -> std::reverse_iterator<intern::TCheckedIterator<IterType,typename TRemoveConst<ContainerType>::type>>;

    /// Overload for already checked reverse_iterators.
    /// @tparam IterType Type of iterator
    /// @tparam ContainerType Type of container
    /// @param iter checked reverse_iterator pointing to the given container
    /// @param container container the iterator belongs to
    template<typename IterType, typename ContainerType>
    inline auto make_checked_iterator(const std::reverse_iterator<intern::TCheckedIterator<IterType,typename TRemoveConst<ContainerType>::type>>& iter,
                                      const ContainerType&)
        -> std::reverse_iterator<intern::TCheckedIterator<IterType,typename TRemoveConst<ContainerType>::type>>;


    namespace intern
    {
        /// pseudo accessor for container member
        template<typename IType, typename CType>
        auto getContainer(const TCheckedIterator<IType,CType>&) -> const CType* ;

        /// get unchecked iterator when parameter is already unchecked, i.e. identity
        template<typename IType>
        auto getUncheckedIterator(IType) -> IType;

        /// pseudo accessor for unchecked iterator member, fried of TCheckedIterator
        template<typename IType, typename CType>
        auto getUncheckedIterator(const TCheckedIterator<IType,CType>&) -> IType;

        /// Checked generic iterators
        /// When Iterators are implemented as plain pointers it is hard to check if
        /// accesses are valid. To check the upper and lower limits additional
        /// information is needed which requires the use of a struct/class with
        /// overloaded operators that make the iterator behave identically to a
        /// pointer.
        /// Design goals for this implementation were
        ///   * Generic: should be usable with different container classes, const or
        ///     non-const, compatible with std::reverse_iterator
        ///   * Unobtrusive: Should be easy to use and adapt, no ifdef'ing on user
        ///     side
        ///   * Standalone: Should be usable and testable without integration in
        ///     container class
        /// Choosen design:
        ///   * Standalone class used by container classes as optional replacement.
        ///   * Store pointer to original container in checked container.
        /// Design Alternatives:
        ///   * Save two pointers (begin, end) in checked iterator
        ///     - Does not handle resizable containers
        ///     - Uses more runtime/stack memory
        ///   * Global map of iterators to containers
        ///     - Size of map unknown
        ///     - Runtime inpact for common map operations
        ///
        /// @tparam IterType Type of iterator must be a pointer type
        /// @tparam ContainerType Type of container, must provide begin()/end()
        /// @pre IterType must be a pointer type
        template<typename IterType, typename ContainerType>
        class TCheckedIterator final
        {
        public:
            using self_type = TCheckedIterator;

            using iter_value_type = typename TRemoveReference<decltype(*(IterType{}))>::type;

            using value_type = iter_value_type;
            using pointer = iter_value_type*;
            using const_pointer = const iter_value_type*;
            using reference = iter_value_type&;
            using const_reference = const iter_value_type&;
            using iterator_category = vfc::bidirectional_iterator_tag;
            using difference_type = ptrdiff_t;

            /// default constructor: provides no container info, not checkable
            TCheckedIterator();
            /// constructor from plain iterator: provides no container info, not checkable
            TCheckedIterator(IterType iter);

            TCheckedIterator(const TCheckedIterator& iter) = default;
            TCheckedIterator(TCheckedIterator&& iter) = default;

            /// converting constructor, change non-const to const iterators
            template<typename OtherIterType>
            TCheckedIterator(const TCheckedIterator<OtherIterType,ContainerType>& iter);

            /// constructor for checked iterator, prefer make_checked_iterator
            TCheckedIterator(IterType iter, const ContainerType& container);

            TCheckedIterator& operator=(const TCheckedIterator&) = default;
            ~TCheckedIterator() = default;

            /// converting assignment to enable non-const to const conversions
            template<typename OtherIterType>
            auto operator=(const TCheckedIterator<OtherIterType,ContainerType>& iter) -> TCheckedIterator&;

            /// converting assignment to enable non-const to const conversions
            template<typename OtherIterType>
            auto operator=(TCheckedIterator<OtherIterType,ContainerType>&& iter) -> TCheckedIterator&;

            auto operator++()                     -> self_type&;
            auto operator++(postfix_operator_tag) -> self_type;

            auto operator--()                     -> self_type&;
            auto operator--(postfix_operator_tag) -> self_type;

            auto operator += (vfc::int64_t f_step) & -> self_type&;
            auto operator -= (vfc::int64_t f_step) & -> self_type&;

            auto operator+ (vfc::int64_t f_step) const -> self_type;
            auto operator- (vfc::int64_t f_step) const -> self_type;

            auto operator*() const -> const_reference;
            auto operator*() -> reference;

            auto operator->() -> pointer;
            auto operator->() const -> const_pointer;

        private:
            /// Keep only a const pointer as we only need the const begin() and
            /// end() methods.
            const ContainerType* m_container;
            /// This can be a const or a non_const iterator
            IterType             m_iterator;

            using container_const_iterator = typename ContainerType::const_iterator;
            using const_self_type = TCheckedIterator<const value_type*,ContainerType>;

            using const_iter_type = typename TIf<TIsPointer<IterType>::value,
                                                 typename TAddConst<value_type>::type*,
                                                 container_const_iterator>::type;

            /// unwrap non-checked iterator. Used when TCheckedIterator is
            /// used with container with unchecked begin/end
            static auto unwrap(const_iter_type it) -> const_iter_type;
            /// unwrap checked iterator. Used when TCheckedIterator is
            /// used with container with checked begin/end
            static auto unwrap(const const_self_type& it) -> const_iter_type;

            /// pseudo accessor for container member
            // qacpp-2107-R2: Friend Declaration needed for limited, specific access to members.
            template<typename IType, typename CType>
            friend auto getContainer(const TCheckedIterator<IType,CType>&) -> const CType*; // PRQA S 2107 # R2

            /// pseudo accessor for iterator member
            // qacpp-2107-R2: Friend Declaration needed for limited, specific access to members.
            template<typename IType, typename CType>
            friend auto getUncheckedIterator(const TCheckedIterator<IType,CType>&) -> IType; // PRQA S 2107 # R2
        };

        /// difference operator with additional checks for iterator compatibility
        template<typename IterType1, typename IterType2, typename ContainerType>
        inline auto operator-(const TCheckedIterator<IterType1,ContainerType>& it1,
                            const TCheckedIterator<IterType2,ContainerType>& it2)
                    -> decltype(intern::getUncheckedIterator(it1)-intern::getUncheckedIterator(it2));

        template<typename IterType1, typename IterType2,
                typename ContainerType1, typename ContainerType2>
        inline bool operator==(const TCheckedIterator<IterType1,ContainerType1>& it1,
                            const TCheckedIterator<IterType2,ContainerType2>& it2);

        template<typename IterType1, typename IterType2,
                typename ContainerType1, typename ContainerType2>
        inline bool operator!=(const TCheckedIterator<IterType1,ContainerType1>& it1,
                            const TCheckedIterator<IterType2,ContainerType2>& it2);

        template<typename IterType1, typename IterType2,
                typename ContainerType1, typename ContainerType2>
        inline bool operator<(const TCheckedIterator<IterType1,ContainerType1>& it1,
                            const TCheckedIterator<IterType2,ContainerType2>& it2);

        template<typename IterType1, typename IterType2,
                typename ContainerType1, typename ContainerType2>
        inline bool operator>(const TCheckedIterator<IterType1,ContainerType1>& it1,
                            const TCheckedIterator<IterType2,ContainerType2>& it2);

        template<typename IterType1, typename IterType2,
                typename ContainerType1, typename ContainerType2>
        inline bool operator>=(const TCheckedIterator<IterType1,ContainerType1>& it1,
                            const TCheckedIterator<IterType2,ContainerType2>& it2);

        template<typename IterType1, typename IterType2,
                typename ContainerType1, typename ContainerType2>
        inline bool operator<=(const TCheckedIterator<IterType1,ContainerType1>& it1,
                            const TCheckedIterator<IterType2,ContainerType2>& it2);

        /// Internal type to switch between checked and unchecked container iterators.
        /// @sa VFC_CONTAINER_USE_CHECKED_ITERATOR
        using TContainersUseCheckedIterators = vfc::bool_constant_t<VFC_CONTAINER_USE_CHECKED_ITERATOR()>;

        // checkable iterators are used in our containers to switch
        // between checked and unchecked iterators.

        /// unifying alias to give nice name in classes where it is used.
        /// Boils down to plain iterator type if checks are not enabled
        template<typename IterType, typename ContainerType>
        using checkable_iterator = typename TIf<TContainersUseCheckedIterators::value,
                                    TCheckedIterator<IterType, ContainerType>,
                                    IterType>::type;

        /// helper function overload for generating unchecked iterators
        template<typename IterType, typename ContainerType>
        inline auto make_checkable_iterator_intern(const IterType& iter, const ContainerType&, false_t) -> IterType;

        /// helper function overload for generating checked iterators
        /// The container type is always made non-const.
        template<typename IterType, typename ContainerType>
        inline auto make_checkable_iterator_intern(const IterType& iter, const ContainerType& container, true_t)
            -> TCheckedIterator<IterType, typename TRemoveConst<ContainerType>::type>;

        /// helper function to create (possibly) checked iterators
        template<typename IterType, typename ContainerType>
        inline auto make_checkable_iterator(const IterType& iter, const ContainerType& container)
            -> intern::checkable_iterator<IterType, typename TRemoveConst<ContainerType>::type>;

        /// Base template helper for isSameContainerWeak.
        /// Should also be implemented for containers that already have extra
        /// information in their Containers.
        /// @tparam IterType1 first iterator type to compare
        /// @tparam IterType2 second iterator type to compare
        template<typename IterType1, typename IterType2>
        struct TContainerCheck;

        /// partial specialization for \ref TCheckedIterator
        template<typename IterType1, typename IterType2, typename ContainerType1, typename ContainerType2>
        struct TContainerCheck<TCheckedIterator<IterType1,ContainerType1>,
                            TCheckedIterator<IterType2,ContainerType2>>;

    }

}    // namespace vfc closed

#include "vfc_checked_iterator.inl"

#endif //VFC_CHECKED_ITERATOR_HPP_INCLUDED
