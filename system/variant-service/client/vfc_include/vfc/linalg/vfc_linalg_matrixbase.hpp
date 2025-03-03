/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_MATRIXBASE_HPP_INCLUDED
#define VFC_LINALG_MATRIXBASE_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_iterator.hpp"

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        /// @class TMatrixBase
        /// @brief Matrix base class. Class used only for inheritance.
        ///
        /// @tparam  ValueType     The type of the data the TMatrixBase holds.
        /// @tparam  DerivedType   The type from which TMatrixBase derives.
        /// @tparam  ShapeType     The type which defines `NbRows` and `NbColumns`.
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        template<class ValueType, class DerivedType, class ShapeType>
        class TMatrixBase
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
            using shape_type = ShapeType;
            /// Size type
            using size_type = vfc::int32_t;

            /// @brief Number of rows enum.
            enum {
                NbRows = shape_type::NbRows,
            };

            /// @brief Number of columns enum.
            enum {
                NbColumns = shape_type::NbColumns,
            };

            /// @brief  Function call operator that returns a `const_reference` to element(row,col).
            ///         Asserts if arguments are invalid.
            ///
            /// @warning    Coding rule violation for the sake of speed.
            ///
            /// @dspec{645}     The SW component "vfc" shall return a reference to the entry of a given matrixbase or
            ///                 matrix const reference instance by indexing through a given column and row position.
            /// @dsphinx{TMatrixBase - Function call operator (const), FUNC_SW_VFC_MATRIXBASE_FUNCTION_CALL_OPERATOR_CONST, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @param[in]  f_row       Row number from where to fetch the element from.
            /// @param[in]  f_col       Column number from where to fetch the element from.
            /// @return     Returns a `const_reference` to element(row,col).
            /// @author  jat2hi
            const_reference operator() (size_type f_row, size_type f_col) const;

            /// @brief  Function call operator that returns a `reference` to element(row,col).
            ///         Asserts if arguments are invalid.
            ///
            /// @warning    Coding rule violation for the sake of speed.
            ///
            /// @dspecref{645}
            /// @dsphinx{TMatrixBase - Function call operator, FUNC_SW_VFC_MATRIXBASE_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @param[in]  f_row       Row number from where to fetch the element from.
            /// @param[in]  f_col       Column number from where to fetch the element from.
            /// @return     Returns a `reference` to element(row,col).
            /// @author  jat2hi
            reference operator() (size_type f_row, size_type f_col);

            /// @brief  Returns the number of rows in the matrix.
            ///
            /// @dspec{646}     The SW component "vfc" shall return the number of rows of a given matrixbase instance.
            /// @dsphinx{TMatrixBase - getNbRows(), FUNC_SW_VFC_MATRIXBASE_GET_NUMBER_ROWS, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @return         Returns the number of rows in the matrix.
            /// @author  jat2hi
            inline size_type getNbRows(void) const // PRQA S 4212 # Technical debt L2 id=00c19c35d5c2c0734c8e-8224f2322b55c5fb
            {
                return shape_type::NbRows;
            }

            /// @brief  Returns the number of columns in the matrix.
            /// @dspec{1064}    The SW component "vfc" shall return the number of columns of a given matrixbase instance.
            /// @dsphinx{TMatrixBase - getNbColumns(), FUNC_SW_VFC_MATRIXBASE_GET_NUMBER_COLUMNS, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @return         Returns the number of columns in the matrix.
            /// @author  jat2hi
            inline size_type getNbColumns(void) const // PRQA S 4212 # Technical debt L2 id=00c1e2b64f4849ec4292-50ce7cb46a781933
            {
                return shape_type::NbColumns;
            }


        protected:
            inline
            explicit
            TMatrixBase() = default;

            inline
            explicit
            TMatrixBase(const TMatrixBase<ValueType, DerivedType, ShapeType>&) { }

            TMatrixBase<ValueType, DerivedType, ShapeType>&
            operator=(const TMatrixBase<ValueType, DerivedType, ShapeType>& f_rhs_r);

            inline
            ~TMatrixBase() = default;
        };

        /// @class  TMatrixConstRef
        /// @brief  Provides a constant reference to a matrix class. The class is used by operators.
        ///
        /// @tparam  ValueType     The type of the data the `TMatrixConstRef` holds.
        /// @tparam  DerivedType   The type from which `TMatrixConstRef` derives.
        /// @tparam  ShapeType     The type which defines `NbRows` and `NbColumns`.
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        template <class ValueType, class DerivedType, class ShapeType>
        class TMatrixConstRef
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
            using shape_type = ShapeType;
            /// Size type
            using size_type = vfc::int32_t;

            /// @brief Number of rows enum.
            enum {
                NbRows = shape_type::NbRows,
            };

            /// @brief Number of columns enum.
            enum {
                NbColumns = shape_type::NbColumns,
            };

            /// @brief Copy constructor from a `TMatrixBase` class.
            ///
            /// @dspec{1938}     The SW component "vfc" shall construct a new matrix const reference instance pointing to
            ///                  the same data as a given matrixbase instance.
            /// @dsphinx{TMatrixConstRef - Copy constructor from TMatrixBase, FUNC_SW_VFC_MATRIXCONSTREF_COPY_CONSTRUCTOR_FROM_MATRIXBASE, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @param[in]  f_param_r   Reference to object of `TMatrixBase`.
            /// @author  jat2hi
            // qacpp-2203-R1: Implicit conversion intended.
            inline TMatrixConstRef(const TMatrixBase<ValueType, DerivedType, ShapeType>& f_param_r) : // PRQA S 2203 # R1
                m_data(&f_param_r(0,0))
            { }

            ~TMatrixConstRef() = default;

            /// @brief  Function call operator that returns a `const_reference` to element(row,col).
            ///         Asserts if arguments are invalid.
            ///
            /// @dspecref{645}
            /// @dsphinx{TMatrixConstRef - Function call operator (const), FUNC_SW_VFC_MATRIXCONSTREF_FUNCTION_CALL_OPERATOR_CONST, closed, REQ_SW_VFC_MATRIX_BASE, REQ_SW_VFC_SECURITY_TESTS}
            /// @param[in]  f_row       Row number from where to fetch the element from.
            /// @param[in]  f_col       Column number from where to fetch the element from.
            /// @return     Returns a `const_reference` to element(row,col).
            /// @author  jat2hi
            inline const value_type& operator()(size_type f_row, size_type f_col) const
            {
                VFC_REQUIRE( f_row < NbRows && \
                    f_col < NbColumns );
                return m_data[f_row * NbColumns + f_col];
            }

            /// @brief  Returns the number of rows in the matrix.
            ///
            /// @dspec{1936}     The SW component "vfc" shall return the number of rows of a given matrix const reference instance.
            /// @dsphinx{TMatrixConstRef - getNbRows(), FUNC_SW_VFC_MATRIXCONSTREF_GET_NUMBER_ROWS, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @return  Returns the number of rows in the matrix.
            /// @author  jat2hi
            inline size_type getNbRows(void) const // PRQA S 4212 # Technical debt L2 id=00c10c30adb12a294c03-8224f2322b55c5fb
            {
                return shape_type::NbRows;
            }

            /// @brief  Returns the number of columns in the matrix.
            ///
            /// @dspec{1937}     The SW component "vfc" shall return the number of columns of a given matrix const reference instance.
            /// @dsphinx{TMatrixConstRef - getNbColumns(), FUNC_SW_VFC_MATRIXCONSTREF_GET_NUMBER_COLUMNS, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @return  Returns the number of columns in the matrix.
            /// @author  jat2hi
            inline size_type getNbColumns(void) const // PRQA S 4212 # Technical debt L2 id=00c1145d2b1f6a1f4293-50ce7cb46a781933
            {
                return shape_type::NbColumns;
            }

            /// @brief  Copy constructor.
            ///
            /// @dspec{1939}     The SW component "vfc" shall construct a new matrix const reference instance from a
            ///                  given source matrix const reference instance where the newly created instance will point
            ///                  to the same data as the source instance.
            /// @dsphinx{TMatrixConstRef - Copy constructor, FUNC_SW_VFC_MATRIXCONSTREF_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_MATRIX_BASE}
            /// @param[in]  f_rhs_r     Reference to object `TMatrixConstRef` to copy from.
            /// @author  jat2hi
            inline
            explicit
            TMatrixConstRef(const TMatrixConstRef<ValueType, DerivedType, ShapeType>& f_rhs_r)
                : m_data(&f_rhs_r(0,0))
            {
            }

        private:
            const value_type* m_data; ///< Pointer to the matrix data.
            explicit
            TMatrixConstRef();

            TMatrixConstRef operator=(const TMatrixConstRef<ValueType, DerivedType, ShapeType>& ); // PRQA S 2074 # Technical debt L2 id=00c1b443aac5440e4746-bbfa85fd2e029d6c

        };


    }   // namespace linalg closed


}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_matrixbase.inl"

#endif // VFC_LINALG_MATRIXBASE_HPP_INCLUDED
