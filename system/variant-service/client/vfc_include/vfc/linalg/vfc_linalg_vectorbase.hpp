/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_VECTORBASE_HPP_INCLUDED
#define VFC_LINALG_VECTORBASE_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_iterator.hpp"

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //=====================================================================
        /// @class TVectorBase
        /// @brief Vector Base class
        /// @tparam ValueType      Data Type
        /// @tparam DerivedType    Derived Class Type
        /// @tparam ShapeType      Shape Type
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        //=====================================================================
        template<class ValueType, class DerivedType, class ShapeType>
        class TVectorBase
        {
        public:

            ///  Data type of the linalg::TVectorBase.
            using value_type = ValueType;
            ///  Reference type of the linalg::TVectorBase data elements.
            using reference = ValueType&;
            ///  const reference type of the linalg::TVectorBase data elements.
            using const_reference = const ValueType&;
            ///  STL pointer interface.
            using pointer = ValueType*;
            ///  STL const_pointer interface.
            using const_pointer = const ValueType*;
            ///  STL iterator interface.
            using iterator = ValueType*;
            ///  STL const_iterator interface.
            using const_iterator = const ValueType*;
            ///  STL reverse iterator interface.
            using reverse_iterator = vfc::reverse_iterator<iterator>;
            ///  STL const reverse iterator interface.
            using const_reverse_iterator = vfc::reverse_iterator<const_iterator>;
            ///  Derived class type.
            using derived_type = DerivedType;
            ///  Shape type
            using shape_type = ShapeType;
            ///  Size type
            using size_type = vfc::int32_t;

            enum {
                NbRows = shape_type::NbRows,
            };

            //---------------------------------------------------------------------
            /// @param f_row        Row number
            /// @return const ref to element[f_row]
            ///        Coding rule violation for the sake of speed
            /// @author  jat2hi
            //---------------------------------------------------------------------
            const_reference operator[] (size_type f_row) const;

            //---------------------------------------------------------------------
            /// @param f_row        Row number
            /// @returns ref to element[row]
            ///        Coding rule violation for the sake of speed
            /// @author  jat2hi
            //---------------------------------------------------------------------
            reference operator[] (size_type f_row);

            //---------------------------------------------------------------------
            /// @dspec{1155}     The SW component "vfc" shall return the number of entries of a given vector instance.
            /// @dsphinx{TVectorBase - getDim(), FUNC_SW_VFC_LINALG_VECTOR_BASE_GET_DIM, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @return number of rows
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline size_type getDim(void) const // PRQA S 4212 # Technical debt L2 id=00c14eb04bf663e94cd8-21a03031ee681749
            {
                return shape_type::NbRows;
            }

        protected:
            //---------------------------------------------------------------------
            ///  Default constructor
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline
            explicit
            TVectorBase() = default;

            //---------------------------------------------------------------------
            ///  Constructor
            /// @param TVectorBase      Object for TVectorBase
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline
            explicit
            TVectorBase(const TVectorBase<ValueType, DerivedType, ShapeType>&) { }

            //---------------------------------------------------------------------
            ///  Assignment operation
            /// @param f_rhs_r          Object for TVectorBase
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVectorBase<ValueType, DerivedType, ShapeType>&
            operator=(const TVectorBase<ValueType, DerivedType, ShapeType>& f_rhs_r);

            //---------------------------------------------------------------------
            ///  Destroy object of TVectorBase
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline
            ~TVectorBase() = default;
        };

        //=====================================================================
        // TVectorConstRef
        //---------------------------------------------------------------------
        ///  Provides a constant reference to the Vector
        /// @tparam ValueType      Data Type
        /// @tparam DerivedType    Derived Class Type
        /// @tparam ShapeType      Shape Type
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        //=====================================================================
        template <class ValueType, class DerivedType, class ShapeType>
        class TVectorConstRef
        {
        public:

            ///  Data type of the linalg::TVectorBase.
            using value_type = ValueType;
            ///  Reference type of the linalg::TVectorBase data elements.
            using reference = ValueType&;
            ///  const reference type of the linalg::TVectorBase data elements.
            using const_reference = const ValueType&;
            ///  STL iterator interface.
            using iterator = ValueType*;
            ///  STL const_iterator interface.
            using const_iterator = const ValueType*;
            ///  STL reverse iterator interface.
            using reverse_iterator = vfc::reverse_iterator<iterator>;
            ///  STL const reverse iterator interface.
            using const_reverse_iterator = vfc::reverse_iterator<const_iterator>;
            ///  Derived class type.
            using derived_type = DerivedType;
            ///  Shape type
            using shape_type = ShapeType;
            ///  Size type
            using size_type = vfc::int32_t;

            enum {
                NbRows = shape_type::NbRows,
            };

            //---------------------------------------------------------------------
            ///  Constructor, saves refernces of the vector class
            /// @param f_param_r            Object for TVectorBase
            /// @author  jat2hi
            //---------------------------------------------------------------------
            // qacpp-2203-R1: Implicit conversion intended.
            inline
            TVectorConstRef(const TVectorBase<ValueType, DerivedType, ShapeType>& f_param_r) : // PRQA S 2203 # R1
                m_data(&f_param_r[0])
            { }

            ~TVectorConstRef() = default;

            //---------------------------------------------------------------------
            /// @param f_row            Row number
            /// @return const ref to element(row,col). asserts if arguments are invalid.
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline
            const_reference operator[](size_type f_row) const
            {
                VFC_REQUIRE(f_row < NbRows);
                return m_data[f_row];
            }

            //---------------------------------------------------------------------
            /// @return number of rows
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline size_type getDim(void) const // PRQA S 4212 # Technical debt L2 id=00c15832398f10d242a1-21a03031ee681749
            {
                return shape_type::NbRows;
            }

            //---------------------------------------------------------------------
            ///  Default constructor
            /// @param f_rhs_r          Object for TVectorConstRef
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline
            explicit
            TVectorConstRef(const TVectorConstRef<ValueType, DerivedType, ShapeType>& f_rhs_r)
                : m_data(&f_rhs_r[0])
            {
            }

        private:
            const value_type* m_data; /// pointer to the vector data
            explicit
            TVectorConstRef();
            TVectorConstRef operator=(const TVectorConstRef<ValueType, DerivedType, ShapeType>& ); // PRQA S 2074 # Technical debt L2 id=00c1c5702baee2474501-82c196759c89b818

            //Dummy function for suppression of QAC++ msg 2141
            //Msg 2141 : The subscript 'operator []' is not available in a non-const version.
            reference operator[](size_type f_row);

        };

    }   // namespace linalg closed

}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_vectorbase.inl"

#endif // VFC_LINALG_VECTORBASE_HPP_INCLUDED
