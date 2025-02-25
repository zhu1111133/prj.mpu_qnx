//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2006 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorised copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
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
///     $Source: vfc_linalg_matrixmn.hpp $
///     $Revision: 1.4 $
///     $Author: gaj2kor $
///     $Date: 2009/03/25 14:48:22MEZ $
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

#ifndef VFC_LINALG_MATRIXMN_HPP_INCLUDED
#define VFC_LINALG_MATRIXMN_HPP_INCLUDED

#include <iterator>
#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_static_assert.hpp"
#include "vfc/linalg/vfc_linalg_matrixbase.hpp"
#include "vfc/linalg/vfc_linalg_chunked.hpp"
#include "vfc/core/vfc_util.hpp" // for nop

// forward declarations
namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        template <vfc::int32_t RowValue, vfc::int32_t ColValue>
        struct TStaticRectangle;

        //-------------------------------------------------------------------------
        // conditional doxygen documentation
        /// @cond VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        namespace intern
        {   // namespace intern opened

            template <class ValueType, class OperatorType, class ShapeType>
            class TExp2D;

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //=====================================================================
        /// @class TMatrixMN
        /// @brief Static matrix class
        /// Makes use of the "curiously recurring template pattern" to avoid
        /// virtual function calls when using operators via the TMatrixBase type.
        /// @tparam ValueType     Data Type
        /// @tparam RowValue      Number of rows
        /// @tparam ColValue      Number of columns
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg_fixed
        //=====================================================================
        template <class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
        class TMatrixMN : public TMatrixBase<ValueType,
            TMatrixMN<ValueType, RowValue, ColValue>,
            TStaticRectangle<RowValue, ColValue> >
        {

            VFC_STATIC_ASSERT( (0 <= RowValue) && (0 <= ColValue) );

        public:

            using base_type = TMatrixBase<ValueType,
                    TMatrixMN<ValueType, RowValue, ColValue>,
                    TStaticRectangle<RowValue, ColValue> >;
            /// Data type of the linalg::TMatrixMN.
            using value_type = typename base_type::value_type;
            /// Reference type of the linalg::TMatrixMN data elements.
            using reference = typename base_type::reference;
            /// const reference type of the linalg::TMatrixMN data elements.
            using const_reference = typename base_type::const_reference;
            /// STL pointer interface.
            using pointer = typename base_type::pointer;
            /// STL const_pointer interface.
            using const_pointer = typename base_type::const_pointer;
            /// STL iterator interface.
            using iterator = typename base_type::iterator;
            /// STL const_iterator interface.
            using const_iterator = typename base_type::const_iterator;
            /// STL reverse iterator interface.
            using reverse_iterator = typename base_type::reverse_iterator;
            /// STL const reverse iterator interface.
            using const_reverse_iterator = typename base_type::const_reverse_iterator;
            /// Shape type
            using shape_type = typename base_type::shape_type;
            /// Size type
            using size_type = typename base_type::size_type;

            enum {
                NbRows = shape_type::NbRows,
            };

            enum {
                NbColumns = shape_type::NbColumns,
            };

            //---------------------------------------------------------------------
            /// Default constructor. Does not do any operation
            /// @dspec{656}     The SW component "vfc" shall construct a matrixmn instance.
            /// @dsphinx{TMatrixMN - Default constructor, FUNC_SW_VFC_MATRIXMN_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline TMatrixMN() = default;

            ~TMatrixMN() = default;

            //---------------------------------------------------------------------
            /// Constructor which takes two ints.
            /// For interface compatibility with the dynamic matrix.
            /// Does nothing, asserts that the dimensions match.
            /// @dspec{657}     The SW component "vfc" shall construct a matrixmn instance with a given number of
            ///                 rows and a given number of columns.
            /// @dsphinx{TMatrixMN - Constructor with size parameters, FUNC_SW_VFC_MATRIXMN_CONSTRUCTOR_SIZE, closed, REQ_SW_VFC_MATRIX_MxN_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @param f_rows       Number of rows
            /// @param f_cols       Number of columns
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline TMatrixMN(vfc::int32_t f_rows, vfc::int32_t f_cols) // PRQA S 4054 # Technical debt L4 id=00c15ed6e8d9506e441d-95a30bc8daa021c8
            {
                VFC_REQUIRE( (NbRows == f_rows) && (NbColumns == f_cols) );
                vfc::nop(f_rows);
                vfc::nop(f_cols);
            }

            //---------------------------------------------------------------------
            /// Constructor which takes two ints and a default value.
            /// For interface compatibility with the dynamic matrix.
            /// Constructor initializes the matrix with the value provided.
            /// @dspec{1563}     The SW component "vfc" shall construct a matrixmn instance from a given number of
            ///                  rows and a given number of columns and a given default value.
            /// @dsphinx{TMatrixMN - Constructor with size parameters and initialization value, FUNC_SW_VFC_MATRIXMN_CONSTRUCTOR_SIZE_AND_VALUE, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_rows       Number of rows
            /// @param f_cols       Number of columns
            /// @param f_value_r    Data for initialization of matrix
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline TMatrixMN(vfc::int32_t f_rows, vfc::int32_t f_cols, ValueType f_value_r);

            //---------------------------------------------------------------------
            /// Copy constructor
            /// @dspec{1097}     The SW component "vfc" shall construct a matrixmn instance from a given matrixmn
            ///                  instance with the same number of rows and columns.
            /// @dsphinx{TMatrixMN - Copy constructor, FUNC_SW_VFC_MATRIXMN_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_param_r    Object of TMatrixMN
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TMatrixMN(const TMatrixMN<ValueType, RowValue, ColValue>& f_param_r);

            //---------------------------------------------------------------------
            /// Constructor initializes the matrix with the value provided.
            /// @dsphinx{TMatrixMN - Constructor with initialization value, FUNC_SW_VFC_MATRIXMN_CONSTRUCTOR_VALUE, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_value_r    Data for initialization of matrix
            /// @author  jat2hi
            //---------------------------------------------------------------------
            explicit
            TMatrixMN(ValueType f_value_r);

            //---------------------------------------------------------------------
            /// Constructor copies from given 2D expression.
            /// @dspec{1096}     The SW component "vfc" shall construct a matrixmn instance from a given linalg 2D expression.
            /// @dsphinx{TMatrixMN - Constructor for TExp2D, FUNC_SW_VFC_MATRIXMN_TEMPLATE_CONSTRUCTOR_EXP2D, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_param_r    Object of TExp2D
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType>
            explicit
            TMatrixMN(const intern::TExp2D<ValueType, OperatorType,
                TStaticRectangle<RowValue, ColValue> >& f_param_r);

            //---------------------------------------------------------------------
            /// Constructs a vector given a 2D TCArray with same ValueType
            /// @dspec{3112}     The SW component "vfc" shall construct a matrixmn instance from a given TCArray2d.
            /// @dsphinx{TMatrixMN - Constructor for TCArray2d, FUNC_SW_VFC_MATRIXMN_CONSTRUCTOR_CARRAY2D, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_array    TCArray2d<ValueType, RowValue, ColValue>
            //---------------------------------------------------------------------
            explicit
            TMatrixMN(const TCArray2d<ValueType, RowValue, ColValue>& f_array);

            // ---------------------------------------------------------------------
            /// Utility function which constructs a vector given a 2D TCArray with same ValueType
            /// @dspecref{3112}
            /// @dsphinx{TMatrixMN - fromArray(), FUNC_SW_VFC_MATRIXMN_FROM_ARRAY, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_array    TCArray2d<ValueType, RowValue, ColValue>
            // ---------------------------------------------------------------------
            static
            TMatrixMN fromArray(const TCArray2d<ValueType, RowValue, ColValue>& f_array);

            //---------------------------------------------------------------------
            /// Returns const ref to element(row,col)). asserts if invalid dimension is provided
            /// @dspec{1095}     The SW component "vfc" shall return a reference to the entry of a given matrixmn
            ///                  instance by indexing through a given column and a given row position.
            /// @dsphinx{TMatrixMN - Function call operator const, FUNC_SW_VFC_MATRIXMN_FUNCTION_CALL_OPERATOR_CONST, closed, REQ_SW_VFC_MATRIX_MxN_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @param f_row    Number of rows
            /// @param f_col    Number of columns
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline const_reference operator() (size_type f_row, size_type f_col) const
            {
                VFC_REQUIRE( f_row < NbRows && \
                    f_col < NbColumns );
                return m_data[f_row*NbColumns+f_col];
            }

            //---------------------------------------------------------------------
            /// Returns ref to element(row,col)). asserts if invalid dimension is provided
            /// @dspecref{1095}
            /// @dsphinx{TMatrixMN - Function call operator, FUNC_SW_VFC_MATRIXMN_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_MATRIX_MxN_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @param f_row    Number of rows
            /// @param f_col    Number of columns
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline reference operator() (size_type f_row, size_type f_col)
            {
                VFC_REQUIRE( f_row < NbRows && \
                    f_col < NbColumns );
                return m_data[f_row*NbColumns+f_col];
            }

            //---------------------------------------------------------------------
            /// Returns const_iterator at matrix(0,0)
            /// @dspec{1092}     The SW component "vfc" shall return an iterator to the first entry of a given matrixmn instance.
            /// @dsphinx{TMatrixMN - begin() const, FUNC_SW_VFC_MATRIXMN_BEGIN_CONST, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param void
            /// @return Returns const_iterator at  matrix(0,0)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            const_iterator  begin   (void) const    {   return &m_data[0]; }

            //---------------------------------------------------------------------
            /// Returns value at matrix(0,0)
            /// @dspecref{1092}
            /// @dsphinx{TMatrixMN - begin(), FUNC_SW_VFC_MATRIXMN_BEGIN, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param void
            /// @return Returns value at matrix(0,0)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            iterator        begin   (void)          {   return &m_data[0]; }

            //---------------------------------------------------------------------
            /// Returns const_iterator pointing after the last stored item.
            /// @dspec{1091}     The SW component "vfc" shall return an iterator to the entry after the last of a
            ///                  given matrixmn instance.
            /// @dsphinx{TMatrixMN - end() const, FUNC_SW_VFC_MATRIXMN_END_CONST, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param void
            /// @return Returns const_iterator pointing after the last stored item.
            /// @author  jat2hi
            //---------------------------------------------------------------------
            const_iterator  end     (void) const    {   return begin()+DataSize; } // PRQA S 3705 # Technical debt L2 id=01c08941a47e947e4225-a7820b5dff73843b

            //---------------------------------------------------------------------
            /// Returns iterator pointing after the last stored item.
            /// @dspecref{1091}
            /// @dsphinx{TMatrixMN - end(), FUNC_SW_VFC_MATRIXMN_END, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param void
            /// @return Returns iterator pointing after the last stored item.
            /// @author  jat2hi
            //---------------------------------------------------------------------
            iterator        end     (void)          {   return begin()+DataSize; } // PRQA S 3705 # Technical debt L2 id=01c0ecbd10f8ece44279-4db12d37f9471268

            //---------------------------------------------------------------------
            /// Assignment operator, assigns a static matrix
            /// @dspec{1574}     The SW component "vfc" shall assign all entries of a given matrixmn instance from
            ///                  another given matrixmn instance.
            /// @dsphinx{TMatrixMN - Assignment operator, FUNC_SW_VFC_MATRIXMN_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_rhs_r      Object of TMatrixMN
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TMatrixMN<ValueType, RowValue, ColValue>&
            operator=(const TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r);

            //---------------------------------------------------------------------
            /// assignment operator, assigns a 2D expression matrix.
            /// This assignment operator can not be used to write expressions, which
            /// resemble this example:
            /// \code vfc::linalg::TMatrixMN<vfc::float64_t,4,4> A = B * C; \endcode
            /// Such code will give a compiler error. @par
            /// The reason is that this is not a constructor call followed by an
            /// assignment operator call. As this is not an assignment, but an initialisation,
            /// the constructor taking an expression type as argument is called by the compiler:
            /// vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>::TMatrixMN(const TExp2D<ValueType, OperatorType,
            /// TStaticRectangle<RowValue, ColValue> >&)
            /// The compiler generates an error here, as the implicitly needed constructor
            /// is made explicit (by design).
            /// @dspec{1575}     The SW component "vfc" shall assign all entries of a given matrixmn instance from given linalg
            ///                  2D expression.
            /// @dsphinx{TMatrixMN - Assignment operator for TExp2D, FUNC_SW_VFC_MATRIXMN_ASSIGNMENT_OPERATOR_EXP2D, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @tparam OperatorType      Type of operator
            /// @par
            /// To use an initialisation with an expression, do not use the assignment operator,
            /// but explicitly call the constructor instead:
            /// \code vfc::linalg::TMatrixMN<vfc::float64_t,4,4> A(B * C); \endcode.
            /// @param f_rhs_r      Object of TExp2D
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperatorType>
            TMatrixMN<ValueType, RowValue, ColValue>&
            operator=(const intern::TExp2D<ValueType, OperatorType,
                TStaticRectangle<RowValue, ColValue> >& f_rhs_r);

            //---------------------------------------------------------------------
            /// Copies the contents of a given static matrix to this after a temporary copy
            /// @dspecref{1574}
            /// @dsphinx{TMatrixMN - assign(), FUNC_SW_VFC_MATRIXMN_ASSIGN, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_rhs_r      Object of TMatrixMN
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void assign(const TMatrixMN<ValueType,
                RowValue, ColValue>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Copies the contents of a 2D expression to this after a temporary copy
            /// @dspecref{1575}
            /// @dsphinx{TMatrixMN - assign() for TExp2D, FUNC_SW_VFC_MATRIXMN_ASSIGN_EXP2D, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @tparam  OperatorType Type of operator
            /// @param   f_rhs_r      Object of TExp2D
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperatorType>
            void assign(const intern::TExp2D<ValueType, OperatorType,
                TStaticRectangle<RowValue, ColValue> >& f_rhs_r);

            //---------------------------------------------------------------------
            /// Copies the contents of a TMatrixMN expression to this after a temporary copy
            /// @dspecref{1574}
            /// @dsphinx{TMatrixMN - assign_to(), FUNC_SW_VFC_MATRIXMN_ASSIGN_TO, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_rhs_r      Object of TMatrixMN
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void assign_to(TMatrixMN<ValueType,
                RowValue, ColValue>& f_rhs_r) const;

            //---------------------------------------------------------------------
            /// Performs the binary operation specified with the given matrix to this
            /// @dspec{1090}     The SW component "vfc" shall apply a given operator the entries of a given
            ///                  matrixmn instance or a given linalg 2D expression instance and assign the
            ///                  results of the operator back to the same matrix instance.
            /// @dsphinx{TMatrixMN - opassign(), FUNC_SW_VFC_MATRIXMN_OPASSIGN, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @tparam OperationFunctor  Function overloaded for a specific operator
            /// @param f_rhs_r            Object of TMatrixMN
            /// @param f_functor_r        Function pointer of type OperationFunctor
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperationFunctor>
            void opassign(const TMatrixMN<ValueType,
                RowValue, ColValue>& f_rhs_r,
                const OperationFunctor& f_functor_r);

            //---------------------------------------------------------------------
            /// Performs the operation specified with the given 2D expression to this
            /// @dspecref{1090}
            /// @dsphinx{TMatrixMN - opassign() for TExp2D, FUNC_SW_VFC_MATRIXMN_OPASSIGN_EXP2D, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @tparam  OperatorType      Type of operator
            /// @tparam  OperationFunctor  Function overloaded for a specific operator
            /// @param   f_rhs_r           Object of TExp2D
            /// @param   f_functor_r       Function pointer of type OperationFunctor
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperatorType, class OperationFunctor>
            void opassign(const intern::TExp2D<ValueType, OperatorType,
                TStaticRectangle<RowValue, ColValue> >& f_rhs_r,
                const OperationFunctor& f_functor_r);

            //---------------------------------------------------------------------
            /// Performs the unary operation specified with the given value to this
            /// @dspec{1632}     The SW component "vfc" shall apply a given unary operator to a given matrixmn instance
            ///                  and assign the result of the operator back to the same matrix instance.
            /// @dsphinx{TMatrixMN - unaryOpassign(), FUNC_SW_VFC_MATRIXMN_UNARY_OPASSIGN, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @tparam  OperationFunctor  Function overloaded for a specific operator
            /// @param   f_rhs_r           Value for initialization
            /// @param   f_functor_r       Function pointer of type OperationFunctor
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperationFunctor>
            void unaryOpassign(const ValueType& f_rhs_r,
                const OperationFunctor& f_functor_r);

            //---------------------------------------------------------------------
            /// Makes the matrix an identity matrix. does not check for square matrices
            /// @dspec{1088}     The SW component "vfc" shall set the entries of a given matrixmn instance to
            ///                  represent the identity mapping.
            /// @dsphinx{TMatrixMN - identity(), FUNC_SW_VFC_MATRIXMN_IDENTITY, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void identity();

            //---------------------------------------------------------------------
            /// Fills the matrix with 0's
            /// @dspec{1089}     The SW component "vfc" shall set all entries of a given matrixmn to zero.
            /// @dsphinx{TMatrixMN - zero(), FUNC_SW_VFC_MATRIXMN_ZERO, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void zero();

            //---------------------------------------------------------------------
            /// Set every element
            /// @dspec{1576}     The SW component "vfc" shall set all entries of a given matrixmn instance to a given entry value.
            /// @dsphinx{TMatrixMN - set(), FUNC_SW_VFC_MATRIXMN_SET, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @tparam  InitType   specified class type
            /// @param f_value      Value for initialization
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class InitType>
            void set(InitType f_value);

            //---------------------------------------------------------------------
            /// Adds a given TMatrixMN to this
            /// @dspec{1085}     The SW component "vfc" shall add each entry of the first given matrix instance to
            ///                  the second given matrix instance component-wise and assign the each result to the
            ///                  corresponding entry of the first given matrix.
            /// @dsphinx{TMatrixMN - Addition assignment operator, FUNC_SW_VFC_MATRIXMN_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_rhs_r      Object of TMatrixMN for addition
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TMatrixMN<ValueType, RowValue, ColValue>&
            operator+= (const TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Adds a given TExp2D to this
            /// @dspec{1577}     The SW component "vfc" shall add each entry of given matrix instance to the
            ///                  corresponding entry of a given linalg 2D expression instance and assign each
            ///                  result to the corresponding matrix entry.
            /// @dsphinx{TMatrixMN - Addition assignment operator for TExp2D, FUNC_SW_VFC_MATRIXMN_ADDITION_ASSIGNMENT_OPERATOR_EXP2D, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @tparam  OperatorType      Type of operator
            /// @param   f_rhs_r           Object of TExp2D for addition
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType>
            TMatrixMN<ValueType, RowValue, ColValue>&
            operator+= (const intern::TExp2D<ValueType, OperatorType,
                TStaticRectangle<RowValue, ColValue> >& f_rhs_r);

            //---------------------------------------------------------------------
            /// Subtracts a given TMatrixMN from this
            /// @dspec{1084}     The SW component "vfc" shall subtract from each enty of a given matrix the entries
            ///                  of another given matrixmn instance and assign each resulting difference back to the
            ///                  corresponding first matrix entry.
            /// @dsphinx{TMatrixMN - Subtraction assignment operator, FUNC_SW_VFC_MATRIXMN_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_rhs_r      Object of TMatrixMN for subtraction
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TMatrixMN<ValueType, RowValue, ColValue>&
            operator-= (const TMatrixMN<ValueType, RowValue, ColValue>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Subtracts a given TExp2D from this
            /// @dspec{1578}     The SW component "vfc" shall subtract from each entry of given matrix instance the
            ///                  corresponding entry of a given linalg 2D expression instance and assign each result
            ///                  to the corresponding matrix entry.
            /// @dsphinx{TMatrixMN - Subtraction assignment operator for TExp2D, FUNC_SW_VFC_MATRIXMN_SUBTRACTION_ASSIGNMENT_OPERATOR_EXP2D, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @tparam  OperatorType      Type of operator
            /// @param   f_rhs_r           Object of TExp2D for subtraction
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType>
            TMatrixMN<ValueType, RowValue, ColValue>&
            operator-= (const intern::TExp2D<ValueType, OperatorType,
                TStaticRectangle<RowValue, ColValue> >& f_rhs_r);

            //---------------------------------------------------------------------
            /// Multiplies a given scalar to this
            /// @dspec{1087}     The SW component "vfc" shall multiply all entries of a given matrixmn by a given
            ///                  scalar value and assign each resulting value back to the originating entry.
            /// @dsphinx{TMatrixMN - Multiplication assignment operator, FUNC_SW_VFC_MATRIXMN_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_value_r      Scalar value for multiplication
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TMatrixMN<ValueType, RowValue, ColValue>&
            operator*= (const ValueType& f_value_r);

            //---------------------------------------------------------------------
            /// Divides a given scalar to this. asserts if f_value_r is 0
            /// @dspec{1086}     The SW component "vfc" shall divide all entries of a given matrixmn by a given scalar
            ///                  value and assign each resulting value back to the originating entry.
            /// @dsphinx{TMatrixMN - Division assignment operator, FUNC_SW_VFC_MATRIXMN_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_MATRIX_MxN_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @param f_value_r      Scalar value for division
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TMatrixMN<ValueType, RowValue, ColValue>&
            operator/= (const ValueType& f_value_r);

            //-------------------------------------------------------------------------------------------------
            /// @brief Swap two matrix rows.
            ///
            /// @dsphinx{TMatrixMN - swapRows(), FUNC_SW_VFC_MATRIXMN_SWAP_ROWS, closed, REQ_SW_VFC_MATRIX_MxN_DIM}
            /// @param f_rowIdx1: The first row
            /// @param f_rowIdx2: The second row.
            //-------------------------------------------------------------------------------------------------
            void swapRows(vfc::int32_t f_rowIdx1, vfc::int32_t f_rowIdx2);

        private:
            enum {
                DataSize = RowValue * ColValue,
            };

            /// array containing the matrix data
            intern::ChunkedArray<value_type, DataSize> m_data;
        };

    }   // namespace linalg closed


}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_matrixmn.inl"

#endif //VFC_LINALG_MATRIXMN_HPP_INCLUDED
