/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef RB_VFC_CONTAINER_ZIP_INL_INCLUDED
#define RB_VFC_CONTAINER_ZIP_INL_INCLUDED

#include "vfc/core/vfc_tuple.hpp"   // for TPair
#include <iterator>                 // for std::iterator_traits

namespace vfc
{
    namespace intern
    {
        //=============================================================================
        /// @class TInnerConstPair
        /// @brief Pair that propagates constness of a pair of references
        /// @tparam FirstType       Type of the first element
        /// @tparam SecondType      Type of the second element
        //=============================================================================
        template <class FirstType, class SecondType>
        class TInnerConstPair
        {
        public:
            /// constructor, initializes members with specified values
            TInnerConstPair (const FirstType& f_first, const SecondType& f_second) 
            : m_pair{vfc::make_pair<FirstType, SecondType>(f_first, f_second)} {}

            /// returns the first object (read-only)
            auto first() const -> RefConstType<FirstType>&
            { 
                return m_pair.first();
            }

            /// returns the second object (read-only)
            auto second() const -> RefConstType<SecondType>&
            { 
                return m_pair.second();
            }

            /// returns the first object (read-write)
            auto first() -> FirstType&
            { 
                return m_pair.first();
            }

            /// returns the second object (read-write)
            auto second() -> SecondType&
            { 
                return m_pair.second();
            }

        private:
            vfc::TPair<FirstType, SecondType> m_pair;
        };

        //=============================================================================
        /// @class TZipIterator
        /// @brief Iterator used for `TZip`. `TZipIterator` contains two iterators of
        ///        type `FirstIterType` and `SecondIterType`
        /// @tparam FirstIterType   Type of the first iterator
        /// @tparam SecondIterType  Type of the second iterator
        //=============================================================================
        template<class FirstIterType, class SecondIterType>
        class TZipIterator
        {
            using FirstRefType = typename std::iterator_traits<FirstIterType>::reference;
            using SecondRefType = typename std::iterator_traits<SecondIterType>::reference;

            public:
            // constructors
            TZipIterator(const TZipIterator&) = default;

            TZipIterator(const FirstIterType& f_first_iter, const SecondIterType& f_second_iter, bool f_end_tag = false)
            : m_first{f_first_iter}, m_second{f_second_iter}, m_end_tag{f_end_tag} {}

            // destructor
            ~TZipIterator() = default;

            // prefix increment operator
            TZipIterator& operator++()
            {
                VFC_REQUIRE2(m_end_tag == false, "operator++ cannot be called for the end iterator.");
                ++m_first;
                ++m_second;
                return *this;
            }

            // postfix increment operator
            TZipIterator operator++(int)
            {
                VFC_REQUIRE2(m_end_tag == false, "operator++ cannot be called for the end iterator.");
                const TZipIterator temp{*this};
                ++(*this);
                return temp;
            }

            // indirection operator
            auto operator*() const -> vfc::intern::TInnerConstPair<FirstRefType, SecondRefType>
            {
                VFC_REQUIRE2(m_end_tag == false, "operator* cannot be called for the end iterator.");
                return vfc::intern::TInnerConstPair<FirstRefType, SecondRefType>{*m_first, *m_second};
            }

            // function to access first iterator element
            auto first() const -> FirstIterType
            {
                // qacpp-4626-R1: The pointed-to object is not owned by the object, a return of a mutable handle/pointer is by design.
                return m_first;    // PRQA S 4626 # R1
            }

            // function to access second iterator element
            auto second() const -> SecondIterType
            {
                return m_second;   // PRQA S 4626 # R1
            }

            // function to access end tag value
            bool has_end_tag() const
            {
                return m_end_tag;
            }

            private:
            FirstIterType m_first;
            SecondIterType m_second;
            bool m_end_tag; // tag which marks a zip_iterator as the end iterator (true if at least one of the two iterators is the end/last iterator)
        };

        // TZipIterator equality operator (equal)
        template<class FirstIterType, class SecondIterType>
        inline bool operator==(const TZipIterator<FirstIterType, SecondIterType>& f_lhs, const TZipIterator<FirstIterType, SecondIterType>& f_rhs)
        {
            if(f_lhs.has_end_tag() == false && f_rhs.has_end_tag() == false)
            {
                return(f_lhs.first() == f_rhs.first() && f_lhs.second() == f_rhs.second());
            }
            else
            {
                return(f_lhs.first() == f_rhs.first() || f_lhs.second() == f_rhs.second());
            }
        }
        
        // TZipIterator equality operator (not equal)
        template<class FirstIterType, class SecondIterType>
        inline bool operator!=(const TZipIterator<FirstIterType, SecondIterType>& f_lhs, const TZipIterator<FirstIterType, SecondIterType>& f_rhs)
        {
            return !(f_lhs==f_rhs);
        }

    } // namespace intern closed

} // namespace vfc closed


#endif // RB_VFC_CONTAINER_ZIP_INL_INCLUDED
