/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname:
//          Synopsis:
//  Target system(s):
//       Compiler(s): VS7.1
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: dkn2kor
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_linalg_matrix.hpp $
///     $Revision: 1.8 $
///     $Author: Muehlmann Karsten (CC/EYN2) (MUK2LR) $
///     $Date: 2009/05/28 09:19:05MESZ $
///     $Locker:  $
///     $Name: 0032 RC1  $
///     $State: in_work $
///
/// @par Review Information:
/// - Reviewed version:
/// - Type (use 'X' to mark):
///     - [ ] Formal Review
///     - [ ] Walkthrough
///     - [ ] Inspection
/// - State including date (DD.MM.YYYY)
///     - [--.--.----] Preparation
///     - [--.--.----] Review audit
///     - [--.--.----] Integration of findings
///     - [--.--.----] Test
///     - [--.--.----] Verification of integration of findings
///     - [--.--.----] Review release
/// - Responsible:
/// - Review-Document:
//=============================================================================

#ifndef VFC_LINALG_MATRIX_HPP_INCLUDED
#define VFC_LINALG_MATRIX_HPP_INCLUDED


// libc
#include <vector>

// core
#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_iterator.hpp"

// memory
#include "vfc/memory/vfc_freestore_allocator.hpp"
// linalg
#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"
#include "vfc/linalg/vfc_linalg_matrixbase_dyn.hpp"
#include "vfc/linalg/vfc_linalg_matrixmn.hpp" // for ctor/assignment from static matrix

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //=====================================================================
        /// @class TMatrix
        /// @brief Dynamic matrix class.
        ///
        /// Makes use of the *curiously recurring template pattern* to avoid
        /// virtual function calls when using operators via the TMatrixBase type.
        /// @tparam  ValueType     Data Type.
        /// @tparam  StorageType   `std::vector<ValueType>`.
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg_dynamic
        template <class ValueType, class StorageType = stlalias::vector< ValueType, vfc::TFreeStoreAllocator<ValueType> > >
        class TMatrix : public TMatrixBase<ValueType, TMatrix<ValueType, StorageType>,
            CDynamicRectangle>
        {
        public:

            /// Data type of the linalg::TMatrix.
            using value_type = ValueType;
            /// Reference type of the linalg::TMatrix data elements.
            using reference = ValueType&;
            /// const reference type of the linalg::TMatrix data elements.
            using const_reference = const ValueType&;
            /// STL pointer interface.
            using pointer = ValueType*;
            /// STL const_pointer interface.
            using const_pointer = const ValueType*;
            /// STL iterator interface.
            using iterator = typename StorageType::iterator;
            /// STL const_iterator interface.
            using const_iterator = typename StorageType::const_iterator;
            /// STL reverse iterator interface.
            using reverse_iterator = vfc::reverse_iterator<iterator>;
            /// STL const reverse iterator interface.
            using const_reverse_iterator = vfc::reverse_iterator<const_iterator>;
            /// Shape type
            using shape_type = CDynamicRectangle;
            /// Size type
            using size_type = vfc::int32_t;
            /// Storage type
            using storage_type = StorageType;

            /// @brief Number of rows enum.
            enum {
                NbRows = 0,
            };

            /// @brief Number of columns enum.
            enum {
                NbColumns = 0,
            };


            /// @brief Default constructor.
            ///
            /// Matrix size will be 0 x 0.
            /// Does not initialize the values to 0.
            /// @dspec{601}     The SW component "vfc" shall construct a matrix instance.
            /// @dsphinx{TMatrix - Default constructor, FUNC_SW_VFC_MATRIX_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_MATRIX}
            /// @author  jat2hi
            inline TMatrix(void)
                : TMatrixBase<ValueType, TMatrix<ValueType, StorageType>, CDynamicRectangle>()
                , m_nbRows(0), m_nbColumns(0), m_data()
            {
            }

            /// @brief defaulted destructor
            ~TMatrix() = default;

            /// @brief Constructor that creates a matrix of the specified size and initializes it with the provided value.
            ///
            /// @dspec{1546}     The SW component "vfc" shall construct a matrix instance with a given number of rows,
            ///                  a given number of columns and one given value for all entries.
            /// @dsphinx{TMatrix - Constructor for initialized matrix, FUNC_SW_VFC_MATRIX_CONSTRUCTOR_INITIALIZED, closed, REQ_SW_VFC_MATRIX}
            /// @param[in] f_nbRows     Number of rows.
            /// @param[in] f_nbCols     Number of columns.
            /// @param[in] f_val        Value for the initialization of the matrix's elements.
            /// @author  jat2hi
            inline TMatrix(size_type f_nbRows, size_type f_nbCols, const ValueType& f_val = ValueType{}) // PRQA S 4054 # Technical debt L4 id=01bebce2d7682f4546a9-3748304bbae1e6e6
            {
                resize(f_nbRows, f_nbCols, f_val);
            }

            /// @brief Copy constructor.
            ///
            /// @dspec{602}     The SW component "vfc" shall construct a matrix instance from a given matrix instance
            ///                 where the entries should be component-wise identical.
            /// @dsphinx{TMatrix - Copy constructor, FUNC_SW_VFC_MATRIX_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_MATRIX}
            /// @param[in] f_param_r     Object of TMatrix.
            /// @author  jat2hi
            TMatrix(const TMatrix<ValueType, StorageType>& f_param_r);

            /// @brief Constructor copies from given static matrix.
            ///
            /// @dspec{1059}     The SW component "vfc" shall convert a matrix instance from a given matrix instance of another type.
            /// @dsphinx{TMatrix - Constructor for TMatrixMN, FUNC_SW_VFC_MATRIX_TEMPLATE_CONSTRUCTOR_MATRIXMN, closed, REQ_SW_VFC_MATRIX}
            /// @tparam  RowValue           Value of rows.
            /// @tparam  ColValue           Value of columns.
            /// @param[in]  f_param_r       Object of `TMatrixMN`.
            /// @author  jat2hi
            template<vfc::int32_t RowValue, vfc::int32_t ColValue>
            TMatrix(const TMatrixMN<ValueType, RowValue, ColValue>& f_param_r);

            /// @brief Constructor copies from given 2D expression.
            ///
            /// @dspec{1058}     The SW component "vfc" shall construct a matrix instance from a given linalg 2D expression.
            /// @dsphinx{TMatrix - Constructor for TExp2D, FUNC_SW_VFC_MATRIX_TEMPLATE_CONSTRUCTOR_EXP2D, closed, REQ_SW_VFC_MATRIX}
            /// @tparam  OperatorType
            /// @tparam  ShapeType
            /// @param[in]   f_param_r     Object of `TExp2D`.
            /// @author  jat2hi
            template<class OperatorType, class ShapeType>
            explicit
            TMatrix(const intern::TExp2D<ValueType, OperatorType, ShapeType>& f_param_r);

            /// @brief Resizes the matrix.
            ///
            /// @dspec{1057}     The SW component "vfc" shall change the size of a matrix to the given number of rows and
            ///                  given number of columns and initialize newly created entries with the given value where
            ///                  existing entries may be reordered if the number of rows or columns changes from its previous value.
            /// @dsphinx{TMatrix - resize(), FUNC_SW_VFC_MATRIX_RESIZE, closed, REQ_SW_VFC_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
            /// @param[in] f_nbRows     Number of rows.
            /// @param[in] f_nbCols     Number of columns.
            /// @note               If the container's size is less than the requested size,
            ///                     elements are added to the container until it reaches
            ///                     the requested size. If the container's size is larger than
            ///                     the requested size, the elements closest to the end of the
            ///                     container are deleted until the container reaches the size.
            ///                     If the present size of the container is the same
            ///                     as the requested size, no action is taken.
            /// @author  jat2hi
            void resize (size_type f_nbRows, size_type f_nbCols);

            /// @brief Resizes the matrix and assigns them to the specified value.
            ///
            /// @dspecref{1057}
            /// @dsphinx{TMatrix - resize() and set new values, FUNC_SW_VFC_MATRIX_RESIZE_WITH_VALUE, closed, REQ_SW_VFC_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
            /// @param[in] f_nbRows     Number of rows.
            /// @param[in] f_nbCols     Number of columns.
            /// @param[in] f_val        Specified scalar value.
            /// @note               `f_val` is the value of the new elements added to the matrix,
            ///                     if the new size is larger that the original size.
            /// @author  jat2hi
            void resize (size_type f_nbRows, size_type f_nbCols,
                const value_type& f_val);

            /// @brief Returns a `const` reference to element(row,col). Asserts if an invalid dimension is provided.
            ///
            /// @dspec{1051}     The SW component "vfc" shall return a reference to the entry of a given matrix to given
            ///                  column and row positions.
            /// @dsphinx{TMatrix - Function call operator const, FUNC_SW_VFC_MATRIX_FUNCTION_CALL_OPERATOR_CONST, closed, REQ_SW_VFC_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
            /// @param[in]   f_row   Row number.
            /// @param[in]   f_col   Column number.
            /// @return  Returns a `const` reference to element(row,col). Asserts if an invalid dimension is provided.
            /// @author  jat2hi
            inline const_reference operator() (size_type f_row, size_type f_col) const
            {
                VFC_REQUIRE( f_row < m_nbRows && \
                    f_col < m_nbColumns );
                return m_data[f_row*m_nbColumns+f_col]; // PRQA S 3000 # Technical debt L2 id=00dd50985a6ba97c43ea-4d0d4a0c27301070
            }

            /// @brief Returns a reference to element(row,col). Asserts if an invalid dimension is provided.
            ///
            /// @dspecref{1051}
            /// @dsphinx{TMatrix - Function call operator, FUNC_SW_VFC_MATRIX_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
            /// @param[in]   f_row   Row number.
            /// @param[in]   f_col   Column number.
            /// @return  Returns a reference to element(row,col). Asserts if an invalid dimension is provided.
            /// @author  jat2hi
            inline reference operator() (size_type f_row, size_type f_col)
            {
                VFC_REQUIRE( f_row < m_nbRows && \
                    f_col < m_nbColumns );
                return m_data[f_row*m_nbColumns+f_col]; // PRQA S 3000 # Technical debt L2 id=00dd471f5b9e5eab42d6-4d0d4a0c27301070
            }

            /// @brief Returns the number of rows of the matrix.
            ///
            /// @dspec{1050}     The SW component "vfc" shall return the number of rows of a given matrix instance.
            /// @dsphinx{TMatrix - getNbRows(), FUNC_SW_VFC_MATRIX_GET_NUMBER_ROWS, closed, REQ_SW_VFC_MATRIX}
            /// @return Returns the number of rows of the matrix.
            /// @author  jat2hi
            inline size_type getNbRows(void) const // PRQA S 2121 # Technical debt L2 id=00c1a09923cf82814846-c793eea797d9be4e
            {
                return m_nbRows;
            }

            /// @brief Returns the number of columns of the matrix.
            ///
            /// @dspec{1049}     The SW component "vfc" shall return the number of columns of a given matrix instance.
            /// @dsphinx{TMatrix - getNbColumns(), FUNC_SW_VFC_MATRIX_GET_NUMBER_COLUMNS, closed, REQ_SW_VFC_MATRIX}
            /// @return Returns the number of columns of the matrix.
            /// @author  jat2hi
            inline size_type getNbColumns(void) const // PRQA S 2121 # Technical debt L2 id=00c13a00840807634006-2e961028e5df45c7
            {
                return m_nbColumns;
            }

            /// @brief Returns value at Matrix(0,0).
            ///
            /// @dspec{1063}     The SW component "vfc" shall return an iterator to the first entry of a given matrix instance.
            /// @dsphinx{TMatrix - begin() const, FUNC_SW_VFC_MATRIX_BEGIN_CONST, closed, REQ_SW_VFC_MATRIX}
            /// @return Returns value at Matrix(0,0).
            /// @author  jat2hi
            const_iterator  begin   (void) const    {   return m_data.begin(); }

            /// @brief Returns value at Matrix(0,0).
            ///
            /// @dspecref{1063}
            /// @dsphinx{TMatrix - begin(), FUNC_SW_VFC_MATRIX_BEGIN, closed, REQ_SW_VFC_MATRIX}
            /// @return Returns value at Matrix(0,0).
            /// @author  jat2hi
            iterator        begin   (void)          {   return m_data.begin(); }

            /// @brief Returns a `const_iterator` pointing after the last matrix's entry.
            ///
            /// @warning This iterator must never be dereferenced.
            ///
            /// @dspec{1062}     The SW component "vfc" shall return an iterator to the entry after the last of a
            ///                  given matrix instance.
            /// @dsphinx{TMatrix - end() const, FUNC_SW_VFC_MATRIX_END_CONST, closed, REQ_SW_VFC_MATRIX}
            /// @return Returns a `const_iterator` pointing after the last matrix's entry.
            /// @author  jat2hi
            const_iterator  end     (void) const    {   return m_data.end(); }

            /// @brief Returns an `iterator` pointing after the last matrix's entry.
            ///
            /// @warning This iterator must never be dereferenced.
            ///
            /// @dspecref{1062}
            /// @dsphinx{TMatrix - end(), FUNC_SW_VFC_MATRIX_END, closed, REQ_SW_VFC_MATRIX}
            /// @return Returns an `iterator` pointing after the last matrix's entry.
            /// @author  jat2hi
            iterator        end     (void)          {   return m_data.end(); }

            /// @brief Assignment operator, assigns a dynamic matrix.
            ///
            /// @dspec{1933}     The SW component "vfc" shall compute component-wise the values of a given matrix
            ///                  instance or a given linalg expression and assign them to a given target matrix instance.
            /// @dsphinx{TMatrix - Assignment operator, FUNC_SW_VFC_MATRIX_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_MATRIX}
            /// @param[in] f_rhs_r      Object of `TMatrix`.
            /// @author  jat2hi
            TMatrix<ValueType, StorageType>&
            operator=(const TMatrix<ValueType, StorageType>& f_rhs_r);

            /// @brief Assignment operator, assigns a static matrix.
            ///
            /// @dspecref{1933}
            /// @dsphinx{TMatrix - Assignment operator for TMatrixMN, FUNC_SW_VFC_MATRIX_ASSIGNMENT_OPERATOR_MATRIXMN, closed, REQ_SW_VFC_MATRIX}
            /// @param[in] f_rhs_r      Object of `TMatrixMN`.
            /// @author  jat2hi
            template<vfc::int32_t RowValue, vfc::int32_t ColValue>
            TMatrix<ValueType, StorageType>&
            operator=(const TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r);

            /// @brief Assignment operator, assigns a 2D expression.
            ///
            /// @dspecref{1933}
            /// @dsphinx{TMatrix - Assignment operator for TExp2D, FUNC_SW_VFC_MATRIX_ASSIGNMENT_OPERATOR_EXP2D, closed, REQ_SW_VFC_MATRIX}
            /// @param[in] f_rhs_r      Object of `TExp2D`.
            /// @author  jat2hi
            template <class OperatorType, class ShapeType>
            TMatrix<ValueType, StorageType>&
            operator=(const intern::TExp2D<ValueType, OperatorType, ShapeType>& f_rhs_r);

            /// @brief Copies the contents of a given dynamic matrix to itself after a temporary copy.
            ///
            /// @dspecref{1933}
            /// @dsphinx{TMatrix - assign(), FUNC_SW_VFC_MATRIX_ASSIGN, closed, REQ_SW_VFC_MATRIX}
            /// @param[in] f_rhs_r      Object of `TMatrix`.
            /// @author  jat2hi
            void assign(const TMatrix<ValueType, StorageType>& f_rhs_r);

            /// @brief Copies the contents of a given static matrix to itself after a temporary copy.
            ///
            /// @dspecref{1933}
            /// @dsphinx{TMatrix - assign() for TMatrixMN, FUNC_SW_VFC_MATRIX_ASSIGN_MATRIXMN, closed, REQ_SW_VFC_MATRIX}
            /// @param[in] f_rhs_r      Object of `TMatrixMN`.
            /// @author  jat2hi
            template<vfc::int32_t RowValue, vfc::int32_t ColValue>
            void assign(const TMatrixMN<ValueType, RowValue,
                ColValue>& f_rhs_r);

            /// @brief Copies the contents of a given 2D expression to itself after a temporary copy.
            ///
            /// @dspecref{1933}
            /// @dsphinx{TMatrix - assign() for TExp2D, FUNC_SW_VFC_MATRIX_ASSIGN_EXP2D, closed, REQ_SW_VFC_MATRIX}
            /// @param[in] f_rhs_r      Object of `TExp2D`.
            /// @author  jat2hi
            template <class OperatorType, class ShapeType>
            void assign(const intern::TExp2D<ValueType, OperatorType,
                ShapeType>& f_rhs_r);

            /// @brief Copies its contents to a given dynamic matrix.
            ///
            /// @dspec{1934}     The SW component "vfc" shall assign all entries of a given source matrix to the
            ///                  corresponding entries of a given destination matrix.
            /// @dsphinx{TMatrix - assign_to(), FUNC_SW_VFC_MATRIX_ASSIGN_TO, closed, REQ_SW_VFC_MATRIX}
            /// @param[out] f_rhs_r      Object of `TMatrix`
            /// @author  jat2hi
            void assign_to(TMatrix<ValueType, StorageType>& f_rhs_r) const;

            /// @brief Performs the binary operation specified with the given dynamic matrix to itself.
            ///
            /// @dspec{1048}     The SW component "vfc" shall apply a given operator the entries of a given matrix instance
            ///                  and assign the results of the operator back to the same matrix instance.
            /// @dsphinx{TMatrix - opassign(), FUNC_SW_VFC_MATRIX_OPASSIGN, closed, REQ_SW_VFC_MATRIX}
            /// @tparam OperationFunctor        Function definition of the specified operator.
            /// @param[in]  f_rhs_r             Object of `TMatrix`.
            /// @param[in]  f_functor_r         Function pointer of type `OperationFunctor`.
            /// @author  jat2hi
            template <class OperationFunctor>
            void opassign(const TMatrix<ValueType, StorageType>& f_rhs_r,
                const OperationFunctor& f_functor_r);

            /// @brief Performs the binary operation specified with the given static matrix to itself.
            ///
            /// @dspecref{1048}
            /// @dsphinx{TMatrix - opassign() for TMatrixMN, FUNC_SW_VFC_MATRIX_OPASSIGN_MATRIXMN, closed, REQ_SW_VFC_MATRIX}
            /// @tparam RowValue                Value of the row.
            /// @tparam ColValue                Value of the column.
            /// @tparam OperationFunctor        Function definition of the specified operator.
            /// @param[in]  f_rhs_r             Object of `TMatrixMN`.
            /// @param[in]  f_functor_r         Function pointer of type `OperationFunctor`.
            /// @author  jat2hi
            template <vfc::int32_t RowValue, vfc::int32_t ColValue, class OperationFunctor>
            void opassign(const TMatrixMN<ValueType, RowValue,
                ColValue>& f_rhs_r, const OperationFunctor& f_functor_r);

            /// @brief Performs the binary operation specified with the given 2D expression to itself.
            ///
            /// @dspecref{1048}
            /// @dsphinx{TMatrix - opassign() for TExp2D, FUNC_SW_VFC_MATRIX_OPASSIGN_EXP2D, closed, REQ_SW_VFC_MATRIX}
            /// @tparam OperatorType        Type of operator.
            /// @tparam ShapeType           Type of shape.
            /// @tparam OperationFunctor    Function definition of the specified operator.
            /// @param[in]  f_rhs_r         Object of `TExp2D`
            /// @param[in]  f_functor_r     Function pointer of type `OperationFunctor`.
            /// @author  jat2hi
            template <class OperatorType, class ShapeType, class OperationFunctor>
            void opassign(const intern::TExp2D<ValueType, OperatorType,
                ShapeType>& f_rhs_r, const OperationFunctor& f_functor_r);

            /// @brief Performs the unary operation specified with the given value to itself.
            ///
            /// @dspec{1935}     The SW component "vfc" shall apply a given binary operator with a given constant to
            ///                  the each entry of a given matrix instance and assign the results of the operator back
            ///                  to the source entry of the matrix instance.
            /// @dsphinx{TMatrix - unaryOpassign(), FUNC_SW_VFC_MATRIX_UNARY_OPASSIGN, closed, REQ_SW_VFC_MATRIX}
            /// @tparam OperationFunctor    Function definition of the specified operator.
            /// @param[in]  f_rhs_r         Scalar value.
            /// @param[in]  f_functor_r     Function pointer of type `OperationFunctor`.
            /// @author  jat2hi
            template <class OperationFunctor>
            void unaryOpassign(const ValueType& f_rhs_r,
                const OperationFunctor& f_functor_r);

            /// @brief Makes the matrix an identity matrix. Does not check for square matrices.
            ///
            /// @dspec{1060}     The SW component "vfc" shall set the entries of a given matrix instance to represent the
            ///                  identity mapping.
            /// @dsphinx{TMatrix - identity(), FUNC_SW_VFC_MATRIX_IDENTITY, closed, REQ_SW_VFC_MATRIX}
            /// @author  jat2hi
            void identity();

            /// @brief Fills the matrix with 0s.
            ///
            /// @dspec{1061}     The SW component "vfc" shall set all entries of a given matrix to zero.
            /// @dsphinx{TMatrix - zero(), FUNC_SW_VFC_MATRIX_ZERO, closed, REQ_SW_VFC_MATRIX}
            /// @author  jat2hi
            void zero();

            /// @brief Sets the matrix with specified user value.
            ///
            /// @dspec{1052}     The SW component "vfc" shall set all entries of a given matrix instance to a given scalar value.
            /// @dsphinx{TMatrix - set(), FUNC_SW_VFC_MATRIX_SET, closed, REQ_SW_VFC_MATRIX}
            /// @param[in]  f_value_r       Scalar value.
            /// @author  vmr1kor
            void set(const ValueType& f_value_r);

            /// @brief Adds a given static / dynamic matrix to itself. Asserts if the shape is invalid.
            ///
            /// @dspec{1054}     The SW component "vfc" shall add two given matrix instances component-wise and return the
            ///                  resulting matrix.
            /// @dsphinx{TMatrix - Addition assignment operator, FUNC_SW_VFC_MATRIX_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
            /// @tparam MatrixType      Class of `MatrixType`.
            /// @tparam ShapeType       Class of `ShapeType`.
            /// @param[in]  f_rhs_r     Object of `TMatrixBase`.
            /// @author  jat2hi
            template<class MatrixType, class ShapeType>
            TMatrix<ValueType, StorageType>&
            operator+= (const TMatrixBase<ValueType, MatrixType, ShapeType>& f_rhs_r);

            /// @brief Adds a given 2D expression to itself. Asserts if the shape is invalid.
            ///
            /// @dspec{1548}     The SW component "vfc" shall add the values resulting from a given linalg expression to a
            ///                  given matrix instance component-wise and return the resulting matrix.
            /// @dsphinx{TMatrix - Addition assignment operator for TExp2D, FUNC_SW_VFC_MATRIX_ADDITION_ASSIGNMENT_OPERATOR_EXP2D, closed, REQ_SW_VFC_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
            /// @tparam OperatorType    Class of `OperatorType`.
            /// @tparam ShapeType       Class of `ShapeType`.
            /// @param[in]  f_rhs_r     Object of `TExp2D`.
            /// @author  jat2hi
            template<class OperatorType, class ShapeType>
            TMatrix<ValueType, StorageType>&
            operator+= (const intern::TExp2D<ValueType, OperatorType,
                ShapeType>& f_rhs_r);

            /// @brief Subtracts a given static / dynamic matrix from itself. Asserts if the shape is invalid.
            ///
            /// @dspec{1053}     The SW component "vfc" shall subtract one given matrix from another given matrix component-wise
            ///                  and return the resulting matrix.
            /// @dsphinx{TMatrix - Subtraction assignment operator, FUNC_SW_VFC_MATRIX_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
            /// @tparam MatrixType      Class of `MatrixType`.
            /// @tparam ShapeType       Class of `ShapeType`.
            /// @param[in]  f_rhs_r     Object of `TMatrixBase`.
            /// @author  jat2hi
            template<class MatrixType, class ShapeType>
            TMatrix<ValueType, StorageType>&
            operator-= (const TMatrixBase<ValueType, MatrixType, ShapeType>& f_rhs_r);

            /// @brief Subtracts a given 2D expression from itself. Asserts if shape is invalid.
            ///
            /// @dspec{1549}     The SW component "vfc" shall subtract one given linalg expression from a given matrix
            ///                  component-wise and return the resulting matrix.
            /// @dsphinx{TMatrix - Subtraction assignment operator for TExp2D, FUNC_SW_VFC_MATRIX_SUBTRACTION_ASSIGNMENT_OPERATOR_EXP2D, closed, REQ_SW_VFC_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
            /// @tparam OperatorType    Class of `OperatorType`.
            /// @tparam ShapeType       Class of `ShapeType`.
            /// @param[in]  f_rhs_r     Object of `TExp2D`.
            /// @author  jat2hi
            template<class OperatorType, class ShapeType>
            TMatrix<ValueType, StorageType>&
            operator-= (const intern::TExp2D<ValueType, OperatorType,
                ShapeType>& f_rhs_r);

            /// @brief Multiplies a given scalar to itself.
            ///
            /// @dspec{1056}     The SW component "vfc" shall multiply a given matrix by a given scalar value and return
            ///                  the resulting matrix.
            /// @dsphinx{TMatrix - Multiplication assignment operator, FUNC_SW_VFC_MATRIX_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_MATRIX}
            /// @param[in]  f_value_r   Scalar value.
            /// @author  jat2hi
            TMatrix<ValueType, StorageType>&
            operator*= (const ValueType& f_value_r);

            /// @brief Divides a given scalar to itself. Asserts if value is 0.
            ///
            /// @dspec{1055}     The SW component "vfc" shall divide a given matrix by a given scalar value and return the
            ///                  resulting matrix.
            /// @dsphinx{TMatrix - Division assignment operator, FUNC_SW_VFC_MATRIX_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
            /// @param[in]  f_value_r   Scalar value.
            /// @author  jat2hi
            TMatrix<ValueType, StorageType>&
            operator/= (const ValueType& f_value_r);

        protected:
            size_type m_nbRows;              ///< @brief Number of rows.
            size_type m_nbColumns;           ///< @brief Number of columns.
            StorageType m_data;              ///< @brief Vector containing the matrix data.
        };

    }   // namespace linalg closed

}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_matrix.inl"

#endif //VFC_LINALG_MATRIX_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_matrix.hpp  $
//  Revision 1.8 2009/05/28 09:19:05MESZ Muehlmann Karsten (CC/EYN2) (MUK2LR)
//  - replace std:: with stlalias:: (mantis2720)
//  Revision 1.7 2008/09/11 13:55:05CEST Gaurav Jain (RBEI/EAC1) (gaj2kor)
//  -Documentation related to the functionality of vfc::linalg::TMatrix, vfc::linalg::TVector : resize()
//  (Mantis : 1727)
//  Revision 1.6 2008/08/29 18:32:39IST Gaurav Jain (RBEI/EAE5) (gaj2kor)
//  Removal of template parameter from set functionality (Mantis :2176)
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.5 2008/08/11 16:33:05IST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - changed std::vector default allocator (mantis2270)
//  Revision 1.4 2008/07/31 13:13:34CEST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  set function doxy comment added(Mantis :- 1744 )
//  Revision 1.3 2008/07/31 14:08:24IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.2 2008/07/21 11:06:22IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  set() function added ( Mantis : 2176 )
//  Revision 1.1 2007/05/09 13:51:20IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================

