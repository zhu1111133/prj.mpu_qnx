/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_VECTORBASE_DYN_HPP_INCLUDED
#define VFC_LINALG_VECTORBASE_DYN_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_iterator.hpp"
#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"
#include "vfc/linalg/vfc_linalg_vectorbase.hpp"

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //=====================================================================
        // TVectorBase
        //---------------------------------------------------------------------
        ///  Specialization of TVectorBase class for dynamic vectors
        /// @tparam ValueType      Data Type
        /// @tparam DerivedType    Data Type
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_vectorbase_dyn.hpp $
        //=====================================================================
        template<class ValueType, class DerivedType>
        class TVectorBase<ValueType, DerivedType, CDynamicRectangle>
        {
        public:

            /// Data type of the linalg::TVectorBase.
            using value_type = ValueType;
            /// Reference type of the linalg::TVectorBase data elements.
            using reference = ValueType&;
            /// const reference type of the linalg::TVectorBase data elements.
            using const_reference = const ValueType&;
            /// STL pointer interface.
            using pointer = ValueType*;
            /// STL const_pointer interface.
            using const_pointer = const ValueType*;
            /// STL iterator interface.
            using iterator = ValueType*;
            /// STL const_iterator interface.
            using const_iterator = const ValueType*;
            /// STL reverse iterator interface.
            using reverse_iterator = vfc::reverse_iterator<iterator>;
            /// STL const reverse iterator interface.
            using const_reverse_iterator = vfc::reverse_iterator<const_iterator>;
            /// Derived class type.
            using derived_type = DerivedType;
            /// Shape type
            using shape_type = CDynamicRectangle;
            /// Size type
            using size_type = vfc::int32_t;

            enum {
                NbRows = 0,
            };

            //---------------------------------------------------------------------
            /// @param f_row            Row number
            /// @returns  A const reference to the element at position f_row in TVectorBase.
            /// @author  jat2hi
            /// $Source: vfc_linalg_vectorbase_dyn.hpp $
            //---------------------------------------------------------------------
            const_reference operator[] (size_type f_row) const;

            //---------------------------------------------------------------------
            /// @param f_row            Row number
            /// @returns A reference to the element at position f_row in TVectorBase.
            /// @author  jat2hi
            /// $Source: vfc_linalg_vectorbase_dyn.hpp $
            //---------------------------------------------------------------------
            reference operator[] (size_type f_row);

            //---------------------------------------------------------------------
            /// @param void
            /// @return Number of rows
            /// @author  jat2hi
            /// $Source: vfc_linalg_vectorbase_dyn.hpp $
            //---------------------------------------------------------------------
            size_type getDim(void) const;

        protected:
            //---------------------------------------------------------------------
            ///  Constructor, saves refernces of the vector class
            /// @param void
            /// @author  jat2hi
            /// $Source: vfc_linalg_vectorbase_dyn.hpp $
            //---------------------------------------------------------------------
            inline
            explicit
            TVectorBase() { } // PRQA S 2628 # Technical debt L2 id=00c1bfcbcfc222d2407b-916351d7d8011fa5

            //---------------------------------------------------------------------
            ///  Constructor, saves refernces of the vector class
            /// @param TVectorBase            Object for TVectorBase
            /// @author  jat2hi
            /// $Source: vfc_linalg_vectorbase_dyn.hpp $
            //---------------------------------------------------------------------
            inline
            explicit
            TVectorBase(
                const TVectorBase<ValueType, DerivedType, CDynamicRectangle>&) { }

            //---------------------------------------------------------------------
            ///  Assignement operation
            /// @param f_rhs_r            Object for TVectorBase
            /// @author  jat2hi
            /// $Source: vfc_linalg_vectorbase_dyn.hpp $
            //---------------------------------------------------------------------
            TVectorBase<ValueType, DerivedType, CDynamicRectangle>&
            operator=(const TVectorBase<ValueType,
                DerivedType, CDynamicRectangle>& f_rhs_r);

            inline
            ~TVectorBase() = default;
        };

        //=====================================================================
        // TVectorConstRef
        //---------------------------------------------------------------------
        ///  Specialization of TVectorConstRef class for dynamic vectors
        /// @tparam ValueType      Data Type
        /// @tparam DerivedType    Data Type
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_vectorbase_dyn.hpp $
        //=====================================================================
        template <class ValueType, class DerivedType>
        class TVectorConstRef<ValueType, DerivedType, CDynamicRectangle>
        {
        public:

            /// Data type of the linalg::TVectorBase.
            using value_type = ValueType;
            /// Reference type of the linalg::TVectorBase data elements.
            using reference = ValueType&;
            /// const reference type of the linalg::TVectorBase data elements.
            using const_reference = const ValueType&;
            /// STL iterator interface.
            using iterator = ValueType*;
            /// STL const_iterator interface.
            using const_iterator = const ValueType*;
            /// STL reverse iterator interface.
            using reverse_iterator = vfc::reverse_iterator<iterator>;
            /// STL const reverse iterator interface.
            using const_reverse_iterator = vfc::reverse_iterator<const_iterator>;
            /// Derived class type.
            using derived_type = DerivedType;
            /// Shape type
            using shape_type = CDynamicRectangle;
            /// Size type
            using size_type = vfc::int32_t;

            enum {
                NbRows = 0,
            };

            //---------------------------------------------------------------------
            ///  Constructor, saves refernces of the vector class
            /// @param f_param_r        Source Object of TVectorBase to copy
            /// @author  jat2hi
            /// $Source: vfc_linalg_vectorbase_dyn.hpp $
            //---------------------------------------------------------------------
            // qacpp-2203-R1: Implicit conversion intended.
            inline
            TVectorConstRef(const TVectorBase<ValueType, DerivedType, // PRQA S 2203 # R1
                CDynamicRectangle > & f_param_r) : m_data(&f_param_r[0]),
                    m_nbRows((static_cast<const derived_type* > (&f_param_r))->getDim()) // PRQA S 3070 # Technical debt L4 id=00c1921699e7610445d8-e0561f111b026e1e
            { }

            ~TVectorConstRef() = default;

            //---------------------------------------------------------------------
            /// @param f_row            Row number
            /// @return A const reference to the element at position f_row in TVectorBase.
            /// @author  jat2hi
            /// $Source: vfc_linalg_vectorbase_dyn.hpp $
            //---------------------------------------------------------------------
            inline
            const_reference operator[](size_type f_row) const
            {
                VFC_REQUIRE( f_row < m_nbRows );
                return m_data[f_row];
            }

            //---------------------------------------------------------------------
            /// @return Number of rows
            /// @author  jat2hi
            /// $Source: vfc_linalg_vectorbase_dyn.hpp $
            //---------------------------------------------------------------------
            inline size_type getDim(void) const
            {
                return m_nbRows;
            }

            //---------------------------------------------------------------------
            ///  Constructor, saves refernces of the vector class
            /// @param f_rhs_r          Object for TVectorConstRef
            /// @author  jat2hi
            /// $Source: vfc_linalg_vectorbase_dyn.hpp $
            //---------------------------------------------------------------------
            inline
            explicit
            TVectorConstRef(const TVectorConstRef<ValueType, DerivedType, CDynamicRectangle>& f_rhs_r)
                : m_data(&f_rhs_r[0]),
                m_nbRows((&f_rhs_r)->getDim())
            {
            }

        private:
            const value_type* m_data;   /// Pointer to the data
            size_type m_nbRows;         /// Number of rows
            explicit
            TVectorConstRef();
            TVectorConstRef operator=(const TVectorConstRef<ValueType, DerivedType, CDynamicRectangle>& ); // PRQA S 2074 # Technical debt L2 id=00c10f0b3157b8b04b5f-1cbda5b83bd34010

            //Dummy function for suppression of QAC++ msg 2141
            //Msg 2141 : The subscript 'operator []' is not available in a non-const version.
            reference operator[](size_type f_row);

        };


    }   // namespace linalg closed


}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_vectorbase_dyn.inl"

#endif // VFC_LINALG_VECTORBASE_DYN_HPP_INCLUDED
