/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_MATRIXBASE_DYN_HPP_INCLUDED
#define VFC_LINALG_MATRIXBASE_DYN_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_iterator.hpp"
#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"
#include "vfc/linalg/vfc_linalg_matrixbase.hpp"

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        /// @class TMatrixBase<ValueType, DerivedType, CDynamicRectangle>
        /// @brief Specialization of TMatrixBase class for dynamic matrices.
        ///
        /// @tparam  ValueType     The type of the data the TMatrixBase holds.
        /// @tparam  DerivedType   The type from which TMatrixBase derives.
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        template<class ValueType, class DerivedType>
        class TMatrixBase<ValueType, DerivedType, CDynamicRectangle>
        {
        public:

            /// Data type of the linalg::TMatrixBase.
            using value_type = ValueType;
            /// Reference type of the linalg::TMatrixBase data elements.
            using reference = ValueType&;
            /// const reference type of the linalg::TMatrixBase data elements.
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

            /// @brief Number of rows enum.
            enum {
                NbRows = 0,
            };

            /// @brief Number of columns enum.
            enum {
                NbColumns = 0,
            };

            /// @brief  Function call operator that returns a `const_reference` to element(row,col).
            ///         Asserts if arguments are invalid.
            ///
            /// @dspecref{645}
            /// @dsphinx{TMatrixBase (dynamic) - Function call operator (const), FUNC_SW_VFC_MATRIXBASE_DYN_FUNCTION_CALL_OPERATOR_CONST, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @param[in]  f_row       Row number from where to fetch the element from.
            /// @param[in]  f_col       Column number from where to fetch the element from.
            /// @return     Returns a `const_reference` to element(row,col).
            /// @author  jat2hi
            const_reference operator() (size_type f_row, size_type f_col) const;

            /// @brief  Function call operator that returns a `reference` to element(row,col).
            ///         Asserts if arguments are invalid.
            ///
            /// @dspecref{645}
            /// @dsphinx{TMatrixBase (dynamic) - Function call operator, FUNC_SW_VFC_MATRIXBASE_DYN_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @param[in]  f_row       Row number from where to fetch the element from.
            /// @param[in]  f_col       Column number from where to fetch the element from.
            /// @return     Returns a `reference` to element(row,col).
            /// @author  jat2hi
            reference operator() (size_type f_row, size_type f_col);

            /// @brief  Returns the number of rows in the matrix.
            ///
            /// @dspecref{646}
            /// @dsphinx{TMatrixBase (dynamic) - getNbRows(), FUNC_SW_VFC_MATRIXBASE_DYN_GET_NUMBER_ROWS, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @return         Returns the number of rows in the matrix.
            /// @author  jat2hi
            size_type getNbRows(void) const;

            /// @brief  Returns the number of columns in the matrix.
            /// @dspecref{1064}
            /// @dsphinx{TMatrixBase (dynamic) - getNbColumns(), FUNC_SW_VFC_MATRIXBASE_DYN_GET_NUMBER_COLUMNS, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @return         Returns the number of columns in the matrix.
            /// @author  jat2hi
            size_type getNbColumns(void) const;

        protected:
            inline explicit
            TMatrixBase() { } // PRQA S 2628 # Technical debt L2 id=00c16c7e92b1a8e04c8e-145fc49b43aa6ab7

            inline
            explicit
            TMatrixBase(
                const TMatrixBase<ValueType, DerivedType, CDynamicRectangle>&) { }

            TMatrixBase<ValueType, DerivedType, CDynamicRectangle>&
            operator=(const TMatrixBase<ValueType,
                DerivedType, CDynamicRectangle>& f_rhs_r);

            inline
            ~TMatrixBase() = default;
        };

        /// @class  TMatrixConstRef<ValueType, DerivedType, CDynamicRectangle>
        /// @brief  Specialization of `TMatrixConstRef` class for dynamic matrices.
        ///
        /// @tparam  ValueType     The type of the data the `TMatrixConstRef` holds.
        /// @tparam  DerivedType   The type from which `TMatrixConstRef` derives.
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        template <class ValueType, class DerivedType>
        class TMatrixConstRef<ValueType, DerivedType, CDynamicRectangle>
        {
        public:

            /// Data type of the linalg::TMatrixBase.
            using value_type = ValueType;
            /// Reference type of the linalg::TMatrixBase data elements.
            using reference = ValueType&;
            /// const reference type of the linalg::TMatrixBase data elements.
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

            /// @brief Number of rows enum.
            enum {
                NbRows = 0,
            };

            /// @brief Number of columns enum.
            enum {
                NbColumns = 0,
            };

            /// @brief Copy constructor from a `TMatrixBase` class.
            ///
            /// @dspecref{1938}
            /// @dsphinx{TMatrixConstRef (dynamic) - Copy constructor from TMatrixBase, FUNC_SW_VFC_MATRIXCONSTREF_DYN_COPY_CONSTRUCTOR_FROM_MATRIXBASE, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @param[in]  f_param_r   Reference to object of `TMatrixBase`.
            /// @author  jat2hi
            // qacpp-2203-R1: Implicit conversion intended.
            inline TMatrixConstRef(const TMatrixBase<ValueType, DerivedType, // PRQA S 2203 # R1
                CDynamicRectangle>& f_param_r) : m_data(&f_param_r(0,0)),
                    m_nbRows(static_cast<const derived_type*>(&f_param_r)->getNbRows()), // PRQA S 3070 # Technical debt L4 id=00c1b5916f2e6cd748d0-da5005d1e3a5b4fb
                    m_nbColumns(static_cast<const derived_type*>(&f_param_r)->getNbColumns()) // PRQA S 3070 # Technical debt L4 id=00c1278889f582194b08-8ecdee256298106d
            { }

            ~TMatrixConstRef() = default;

            /// @brief  Function call operator that returns a `const_reference` to element(row,col).
            ///         Asserts if arguments are invalid.
            ///
            /// @dspecref{645}
            /// @dsphinx{TMatrixConstRef (dynamic) - Function call operator (const), FUNC_SW_VFC_MATRIXCONSTREF_DYN_FUNCTION_CALL_OPERATOR_CONST, closed, REQ_SW_VFC_MATRIX_BASE, REQ_SW_VFC_SECURITY_TESTS}
            /// @param[in]  f_row       Row number from where to fetch the element from.
            /// @param[in]  f_col       Column number from where to fetch the element from.
            /// @return     Returns a `const_reference` to element(row,col).
            /// @author  jat2hi
            inline const value_type& operator()(size_type f_row, size_type f_col) const
            {
                VFC_REQUIRE( f_row < m_nbRows && \
                    f_col < m_nbColumns );
                return m_data[f_row * m_nbColumns + f_col];
            }

            /// @brief  Returns the number of rows in the matrix.
            ///
            /// @dspecref{1936}
            /// @dsphinx{TMatrixConstRef (dynamic) - getNbRows(), FUNC_SW_VFC_MATRIXCONSTREF_DYN_GET_NUMBER_ROWS, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @return  Returns the number of rows in the matrix.
            /// @author  jat2hi
            inline size_type getNbRows(void) const
            {
                return m_nbRows;
            }

            /// @brief  Returns the number of columns in the matrix.
            ///
            /// @dspecref{1937}
            /// @dsphinx{TMatrixConstRef (dynamic) - getNbColumns(), FUNC_SW_VFC_MATRIXCONSTREF_DYN_GET_NUMBER_COLUMNS, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @return  Returns the number of columns in the matrix.
            /// @author  jat2hi
            inline size_type getNbColumns(void) const
            {
                return m_nbColumns;
            }

            /// @brief  Copy constructor.
            ///
            /// @dspecref{1939}
            /// @dsphinx{TMatrixConstRef (dynamic) - Copy constructor, FUNC_SW_VFC_MATRIXCONSTREF_DYN_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @param[in]  f_rhs_r     Reference to object `TMatrixConstRef` to copy from.
            /// @author  jat2hi
            inline
            explicit
                TMatrixConstRef(const TMatrixConstRef<ValueType, DerivedType, CDynamicRectangle>& f_rhs_r)
                : m_data(&f_rhs_r(0,0)),
                m_nbRows((&f_rhs_r)->getNbRows()),
                    m_nbColumns((&f_rhs_r)->getNbColumns())
            {
            }

        private:
            const value_type* m_data;   ///< Pointer to the matrix data.
            size_type m_nbRows;         ///< Number of rows in the matrix.
            size_type m_nbColumns;      ///< Number of columns in the matrix.
            explicit
            TMatrixConstRef();

            TMatrixConstRef operator=(const TMatrixConstRef<ValueType, DerivedType, CDynamicRectangle>& ); // PRQA S 2074 # Technical debt L2 id=00c19dae590ba0b342ee-b2fbf2018000bf31

        };


    }   // namespace linalg closed


}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_matrixbase_dyn.inl"

#endif // VFC_LINALG_MATRIXBASE_DYN_HPP_INCLUDED
