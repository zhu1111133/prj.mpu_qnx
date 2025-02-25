/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef RB_VFC_CONTAINER_ZIP_HPP_INCLUDED
#define RB_VFC_CONTAINER_ZIP_HPP_INCLUDED

#include "vfc/core/vfc_metaprog.hpp"
#include "vfc/core/vfc_types.hpp"


namespace vfc
{

    namespace intern
    {
        // helper template to deduce iterator type (const_iterator or iterator) from given container type
        template<typename ContainerType>
        struct TDeduceIteratorTypeFromContainerType
        {
            using type = typename vfc::TIf<vfc::TIsConst<typename vfc::TRemoveReference<ContainerType>::type>::value, 
                                                         typename ContainerType::const_iterator, 
                                                         typename ContainerType::iterator>::type;
        };

        // create reference
        template<typename Type>
        using RefType = Type&;

        // create const type
        template<typename Type>
        using ConstType = const Type;

        // create const reference
        template<typename Type>
        using RefConstType = RefType<ConstType<typename vfc::TRemoveReference<Type>::type>>;

        // forward declaration of TInnerConstPair - see implementation in .inl
        template <class FirstType, class SecondType>
        class TInnerConstPair;

        // forward declaration of TZipIterator - see implementation in .inl
        template<class FirstIterType, class SecondIterType>
        class TZipIterator;
    }

    // forward declaration of TZip - see implementation below
    template<class FirstIterType, class SecondIterType> 
    class TZip;

    //-------------------------------------------------------------------------
    /// @brief          Zips two containers and returns an object of type `TZip`.
    ///
    /// @dspec{4021}    The SW component "vfc" shall create a Zip view instance that provides a view on the
    ///                 two given containers whose `i`th item is a pair consisting of the `i`th elements of
    ///                 the two given containers.
    /// @dsphinx{Zip - zip() of two containers, FUNC_SW_VFC_VIEWS_ZIP_TWO_CONTAINERS, closed, REQ_SW_VFC_VIEWS}
    /// @details        This function allows you to provide a view on two containers which can be of
    ///                 different size and type. This allows you to easily loop over two containers
    ///                 simultaneously in a range-based for loop, extracting the container 
    ///                 elements at the same indices.
    /// @tparam         FirstContainer    Type of the first container
    /// @tparam         SecondContainer   Type of the second container
    /// @param          f_first_cont      Reference to first container
    /// @param          f_second_cont     Reference to second container
    /// @return         An iterable object allowing access to pairs of items from the input sequences.
    /// @note           The input containers must have a longer lifetime than `TZip`.
    /// @note           The structure of the input containers must not be changed during the usage 
    ///                 of the generated Zip view.
    /// @note           The size of the Zip view is the minimum of sizes of all input containers.
    /// @note           When used in a for loop, the iteration will only iterate over the length of the
    ///                 shorter sequence.
    /// @note           For performance reasons, the end iterator of `TZip` contains the end iterators of 
    ///                 both containers and thus does not depend on the smallest container size.
    /// @warning        Comparing iterators of different `TZip` view instances can lead to unexpected results.
    //-------------------------------------------------------------------------
    template<class FirstContainer, class SecondContainer>
    auto zip(FirstContainer& f_first_cont, SecondContainer& f_second_cont) 
        -> TZip<typename intern::TDeduceIteratorTypeFromContainerType<FirstContainer>::type,
                typename intern::TDeduceIteratorTypeFromContainerType<SecondContainer>::type>
    {
        using FirstIterType = typename intern::TDeduceIteratorTypeFromContainerType<FirstContainer>::type;
        using SecondIterType = typename intern::TDeduceIteratorTypeFromContainerType<SecondContainer>::type;
        return TZip<FirstIterType, SecondIterType>(f_first_cont.begin(), f_first_cont.end(), f_second_cont.begin(), f_second_cont.end());
    }

    //-------------------------------------------------------------------------
    /// @brief          Zips two iterator ranges and returns an object of type `TZip`.
    ///
    /// @dspec{4022}    The SW component "vfc" shall create a Zip view instance that provides a view on the
    ///                 two given iterator ranges whose `i`th item is a pair consisting of the `i`th elements of
    ///                 the two given iterator ranges.
    /// @dsphinx{Zip - zip() of two iterator ranges, FUNC_SW_VFC_VIEWS_ZIP_TWO_ITERATOR_RANGES, closed, REQ_SW_VFC_VIEWS}
    /// @details        This function allows you to provide a view on two iterator ranges which can be of different
    ///                 size and type.
    /// @tparam         FirstIterType     Type of the first iterator
    /// @tparam         SecondIterType    Type of the second second iterator
    /// @param          f_first_begin     First iterator of the first iterator range
    /// @param          f_first_end       Last iterator of the first iterator range
    /// @param          f_second_begin    First iterator of the second iterator range
    /// @param          f_second_end      Last iterator of the second iterator range
    /// @return         An iterable object allowing access to pairs of items from the input sequences.
    /// @note           The last iterator is an iterator that is after the last element to be considered.
    /// @note           Please make sure that the iterators are pointing to a valid position.
    /// @note           When used in a for loop, the iteration will only iterate over the length of the
    ///                 shorter sequence.
    /// @warning        Comparing iterators of different `TZip` view instances can lead to unexpected results.
    //-------------------------------------------------------------------------
    template<class FirstIterType, class SecondIterType>
    auto zip(const FirstIterType& f_first_begin, const FirstIterType& f_first_end, 
            const SecondIterType& f_second_begin, const SecondIterType& f_second_end)
        -> TZip<FirstIterType, SecondIterType>
    {
        return TZip<FirstIterType, SecondIterType>(f_first_begin, f_first_end, f_second_begin, f_second_end);
    }

    //=============================================================================
    /// @class      TZip
    /// @brief      TZip provides the possibility to create a Zip view instance of two iterator
    ///             ranges which can be of different type and size.
    /// @tparam     FirstIterType   Type of the first iterator
    /// @tparam     SecondIterType  Type of the second iterator
    /// @note       `TZip` should in general not be used directly but instead the `zip()` functions should be used.
    /// @warning    Comparing iterators of different `TZip` view instances can lead to unexpected results.
    /// @ingroup    vfc_group_containers
    //=============================================================================
    template<class FirstIterType, class SecondIterType> 
    class TZip final
    {
        public:
        using zip_iterator = intern::TZipIterator<FirstIterType, SecondIterType>;

        // disallow copying or moving into previously constructed object
        TZip(const TZip&) = delete;
        TZip(TZip&&) = default;
        TZip& operator=(const TZip&) = delete;
        TZip& operator=(TZip&&) = delete;
        ~TZip() = default;

        //-------------------------------------------------------------------------
        /// @dspec{4017}    The SW component "vfc" shall be able to initialize a given Zip view instance
        ///                 with the given first and last iterators of two iterator ranges.
        /// @dsphinx{TZip - constructor, FUNC_SW_VFC_VIEWS_ZIP_CONSTRUCTOR, closed, REQ_SW_VFC_VIEWS}
        //-------------------------------------------------------------------------
        TZip(const FirstIterType& f_first_begin, const FirstIterType& f_first_end, 
             const SecondIterType& f_second_begin, const SecondIterType& f_second_end)
            : m_begin{zip_iterator{f_first_begin, f_second_begin}}, 
              m_end{zip_iterator{f_first_end, f_second_end, true}} {}

        //-------------------------------------------------------------------------
        /// @dspec{4018}    The SW component "vfc" shall return the iterator to the first item of the
        ///                 given Zip view instance.
        /// @dsphinx{TZip - begin(), FUNC_SW_VFC_VIEWS_ZIP_BEGIN, closed, REQ_SW_VFC_VIEWS}
        /// @return         An object of type `TZipIterator` addressing the first element of `TZip`
        //-------------------------------------------------------------------------
        auto begin() const -> zip_iterator
        {
            return m_begin;
        }

        //-------------------------------------------------------------------------
        /// @dspec{4019}    The SW component "vfc" shall return the iterator after the last item of the
        ///                 given Zip view instance.
        /// @dsphinx{TZip - end(), FUNC_SW_VFC_VIEWS_ZIP_END, closed, REQ_SW_VFC_VIEWS}
        /// @return         An object of type `TZipIterator` pointing after the last stored element of `TZip`
        /// @note           For performance reasons, the end iterator does not depend on the smallest sized 
        ///                 iterator range but is made up of the two last iterators of the iterator ranges.
        /// @note           Attention: The end iterator always points at least partly to unallocated and 
        ///                 potentially uninitialized memory, therefore it shall never be dereferenced.
        //-------------------------------------------------------------------------
        auto end() const -> zip_iterator
        {
            return m_end;
        }

        //-------------------------------------------------------------------------
        /// @dspec{4020}    The SW component "vfc" shall return the current size of the given Zip view
        ///                 instance.
        /// @dsphinx{TZip - size(), FUNC_SW_VFC_VIEWS_ZIP_SIZE, closed, REQ_SW_VFC_VIEWS, REQ_SW_VFC_SECURITY_TESTS}
        /// @return         Current number of elements in `TZip`
        /// @note           The size of the zipped container is the minimum of sizes of all input iterator ranges.
        /// @pre            The function can only be called if all iterator types are of random access iterator type.
        /// @pre            The difference between the respective first and last iterators of `TZip` should not be 
        ///                 greater than the maximum value which can be represented by the return type of `size` (int32_t).
        //-------------------------------------------------------------------------
        vfc::int32_t size() const
        {
            static_assert(vfc::TIsBaseOf<vfc::random_access_iterator_tag, typename std::iterator_traits<FirstIterType>::iterator_category>::value &&
                          vfc::TIsBaseOf<vfc::random_access_iterator_tag, typename std::iterator_traits<SecondIterType>::iterator_category>::value, 
                          "size() can only be called for random-access iterators as performance is very low otherwise.");
            typename std::iterator_traits<FirstIterType>::difference_type first_size = vfc::distance(m_begin.first(), m_end.first());
            typename std::iterator_traits<SecondIterType>::difference_type second_size = vfc::distance(m_begin.second(), m_end.second());
            VFC_REQUIRE2((vfc::numeric_limits<vfc::int32_t>::max() >= first_size) && (vfc::numeric_limits<vfc::int32_t>::max() >= second_size), 
                "The difference between the first and last iterator is greater than the maximum value which can be represented by the return type (int32_t).");
            return vfc::min(static_cast<vfc::int32_t>(first_size), static_cast<vfc::int32_t>(second_size));
        }

        private:
        zip_iterator m_begin;
        zip_iterator m_end; // end iterator is not based on a common end, however it contains the two last iterators of the iterator ranges
    };

} // namespace vfc closed

#include "vfc/container/vfc_views.inl"

#endif // RB_VFC_CONTAINER_ZIP_HPP_INCLUDED
