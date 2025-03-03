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
///     $Source: vfc_linalg_vectorn.hpp $
///     $Revision: 1.6 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2014/08/18 16:25:04MESZ $
///     $Locker:  $
///     $Name:  $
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

#ifndef VFC_LINALG_VECTORN_HPP_INCLUDED
#define VFC_LINALG_VECTORN_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"
#include "vfc/linalg/vfc_linalg_vectorbase.hpp"
#include "vfc/linalg/vfc_linalg_chunked.hpp"
#include "vfc/core/vfc_util.hpp" // for nop
#include "vfc/container/vfc_carray.hpp"
#include <iterator>

// forward declarations
namespace vfc
{  // namespace vfc opened

    namespace linalg
    {  // namespace linalg opened

        template <vfc::int32_t RowValue, vfc::int32_t ColValue>
        struct TStaticRectangle;

        //-------------------------------------------------------------------------
        // conditional doxygen documentation
        /// @cond VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        namespace intern
        {   // namespace intern opened

            template <class ValueType, class OperatorType, class ShapeType>
            class TExp1D;

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed


namespace vfc
{   //namespace vfc opened

    namespace linalg
    {   //namespace linalg opened

        //=====================================================================
        /// @class TVectorN
        /// @brief Static vector class.
        /// Makes use of the "curiously recurring template pattern" to avoid
        /// virtual function calls when using operators via the TVectorBase type.
        /// @tparam ValueType      Data Type
        /// @tparam DerivedType    Derived Class Type
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg_fixed
        //=====================================================================
        template <class ValueType, vfc::int32_t RowValue>
        class TVectorN : public TVectorBase<ValueType,
            TVectorN<ValueType, RowValue>,
            TStaticRectangle<RowValue, 1> >
        {
        public:
            using base_type = TVectorBase<ValueType,
                    TVectorN<ValueType, RowValue>,
                    TStaticRectangle<RowValue, 1> >;
            /// Data type of the linalg::TVectorN.
            using value_type = typename base_type::value_type;
            /// Reference type of the linalg::TVectorN data elements.
            using reference = typename base_type::reference;
            /// const reference type of the linalg::TVectorN data elements.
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

            //---------------------------------------------------------------------
            /// Default constructor. Does not do any operation
            /// @dspec{700}      The SW component "vfc" shall construct a vector instance.
            /// @dsphinx{TVectorN - default constructor, FUNC_SW_VFC_LINALG_VECTORN_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVectorN() = default;

            ~TVectorN() = default;

            //---------------------------------------------------------------------
            /// Defaults the elements of the Vector to f_default while construction
            /// @dspec{1555}     The SW component "vfc" shall construct a vector instance where the
            ///                  given number of rows are initialized with a given default value.
            /// @dsphinx{TVectorN - parametrized constructor, FUNC_SW_VFC_LINALG_VECTORN_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @param f_nbRows            Number of rows
            /// @param f_default           ValueType()
            /// @author  jat2hi
            //---------------------------------------------------------------------
            explicit
            TVectorN(size_type f_nbRows,
                ValueType f_default = ValueType{});


            //---------------------------------------------------------------------
            /// Constructor copies from given 1D expression
            /// @dspec{1153}     The SW component "vfc" shall construct a vector instance where each
            ///                  entry is initialized from a given 1D linear algebra expression.
            /// @dsphinx{TVectorN - constructor from 1D expression, FUNC_SW_VFC_LINALG_VECTORN_TEMPLATE_CONSTRUCTOR_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperatorType    Operator type
            /// @param f_param_r            Source object for TExp1D to copy
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType>
            explicit
            TVectorN(const intern::TExp1D<ValueType, OperatorType,
                TStaticRectangle<RowValue, 1 > >& f_param_r);

            //---------------------------------------------------------------------
            /// Copy constructor
            /// @dspec{701}      The SW component "vfc" shall construct a vector instance from a given
            ///                  vector instance where the entries should be component-wise identical.
            /// @dsphinx{TVectorN - copy constructor, FUNC_SW_VFC_LINALG_VECTORN_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_param_r            Source object for TVectorN to copy
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline TVectorN(const TVectorN<ValueType, RowValue>& f_param_r)
                : TVectorBase<ValueType, TVectorN<ValueType, RowValue>, TStaticRectangle<RowValue, 1> >()
                , m_data(f_param_r.m_data)
            {
            }

            //---------------------------------------------------------------------
            /// Constructs a vector given a TCArray with same ValueType
            /// @dspec{3113}               The SW component "vfc" shall construct a TVectorN instance from a given TCArray.
            /// @dsphinx{TVectorN - constructor from TCArray, FUNC_SW_VFC_LINALG_VECTORN_CONSTRUCTOR_C_ARRAY, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_array             TCArray<ValueType, RowValue>
            //---------------------------------------------------------------------
            explicit
            TVectorN(const TCArray<ValueType, RowValue>& f_array);

            //---------------------------------------------------------------------
            /// Utility which constructs a vector given a TCArray with same ValueType
            /// @dspecref{3113}
            /// @dsphinx{TVectorN - fromArray(), FUNC_SW_VFC_LINALG_VECTORN_FROM_ARRAY, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_array             TCArray<ValueType, RowValue>
            //---------------------------------------------------------------------
            static
            TVectorN fromArray(const TCArray<ValueType, RowValue>& f_array);

            //---------------------------------------------------------------------
            /// Returns const ref to element[row]. asserts if invalid dimension is provided
            /// @dspec{1156}     The SW component "vfc" shall return a reference to the entry at given
            ///                  positions of a given vector instance.
            /// @dsphinx{TVectorN - subscript operator, FUNC_SW_VFC_LINALG_VECTORN_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @param pos            Index value
            /// @return  Returns const ref to element[row].
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline const_reference operator[](size_type pos)  const
            {
                VFC_REQUIRE(pos < NbRows);
                return m_data[pos];
            }

            //---------------------------------------------------------------------
            /// Returns ref to element[row]. asserts if invalid dimension is provided
            /// @dspecref{1156}
            /// @param pos            Index value
            /// @return  Returns ref to element[row].
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline reference operator[](size_type pos)
            {
                VFC_REQUIRE(pos < NbRows);
                return m_data[pos];
            }

            //---------------------------------------------------------------------
            /// Returns value at vector(0)
            /// @dspec{1165}     The SW component "vfc" shall return an interator to the first entry
            ///                  of a given vector instance.
            /// @dsphinx{TVectorN - begin(), FUNC_SW_VFC_LINALG_VECTORN_BEGIN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param void
            /// @return Returns value at vector(0)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            const_iterator  begin   (void) const    {   return &m_data[0]; }
            //---------------------------------------------------------------------
            /// Returns value at vector(0)
            /// @dspecref{1165}
            /// @param void
            /// @return Returns value at vector(0)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            iterator        begin   (void)          {   return &m_data[0]; }

            //---------------------------------------------------------------------
            /// Returns value at last index of vector
            /// @dspec{1164}     The SW component "vfc"shall return an interator to the entry after
            ///                  the last of a given vector instance.
            /// @dsphinx{TVectorN - end(), FUNC_SW_VFC_LINALG_VECTORN_END, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param void
            /// @return Returns value at last index of vector
            /// @author  jat2hi
            //---------------------------------------------------------------------
            const_iterator  end     (void) const    {   return begin()+NbRows; } // PRQA S 3705 # Technical debt L2 id=01c0196ce4e8c4cd44f7-ae98f71af88cd674
            //---------------------------------------------------------------------
            /// Returns value at last index of vector
            /// @dspecref{1164}
            /// @param void
            /// @return Returns value at last index of vector
            /// @author  jat2hi
            //---------------------------------------------------------------------
            iterator        end     (void)          {   return begin()+NbRows; } // PRQA S 3705 # Technical debt L2 id=01c0d12a454293774359-471a74ef558cd193

            //---------------------------------------------------------------------
            /// Assignment operator, assigns a 1D expression vector
            /// @dspec{1562}     The SW component "vfc" shall set the entries of the first given vector
            ///                  instance to the values of a the second given vector instance or the given
            ///                  1D linear algebra expression.
            /// @dsphinx{TVectorN - assignment operator for TExp1D, FUNC_SW_VFC_LINALG_VECTORN_ASSIGNMENT_OPERATOR_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperatorType    Operator type
            /// @param f_rhs_r            Source object for TExp1D to assign
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperatorType>
            TVectorN& operator=(
                const intern::TExp1D<ValueType, OperatorType,
                    TStaticRectangle<RowValue, 1> >& f_rhs_r);

            //---------------------------------------------------------------------
            /// Assignment operator, assigns a static vector
            /// @dspecref{1562}
            /// @dsphinx{TVectorN - assignment operator for TVectorN, FUNC_SW_VFC_LINALG_VECTORN_ASSIGNMENT_OPERATOR_VECTORN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_rhs_r            Source object for TVectorN to assign
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVectorN& operator=(const TVectorN<ValueType,
                RowValue>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Copies the contents of a static vector to itself
            /// @dspecref{1562}
            /// @dsphinx{TVectorN - assign() for TVectorN, FUNC_SW_VFC_LINALG_VECTORN_ASSIGN_VECTORN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_rhs_r            Source object for TVectorN to copy
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void assign(const TVectorN<ValueType, RowValue>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Copies the contents of a 1D Expression to itself
            /// @dspecref{1562}
            /// @dsphinx{TVectorN - assign() for TExp1D, FUNC_SW_VFC_LINALG_VECTORN_ASSIGN_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperatorType    Operator type
            /// @param f_rhs_r            Source object for TExp1D to assign
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperatorType>
            void assign(const intern::TExp1D<ValueType, OperatorType,
                TStaticRectangle<RowValue, 1> >& f_rhs_r);

            //---------------------------------------------------------------------
            /// Copies the contents of itself to a Static Vector
            /// @dspec{1963}     The SW component "vfc" shall set the entries of the second given vectorn
            ///                  instance to the corresponding values of the first given vectorn instance.
            /// @dsphinx{TVectorN - assign_to(), FUNC_SW_VFC_LINALG_VECTORN_ASSIGN_TO, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_rhs_r            Target object for TVectorN to assign
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void assign_to(
            TVectorN<value_type, RowValue >& f_rhs_r) const;

            //---------------------------------------------------------------------
            /// Performs the binary operation specified with the given vector to itself
            /// @dspec{1166}     The SW component "vfc" shall set the entries of the first given vector instance
            ///                  to the resulting entries of applying the given operator to the entries of a given
            ///                  vector instance or a given 1D linear algebra expression.
            /// @dsphinx{TVectorN - opassign() for TVectorN, FUNC_SW_VFC_LINALG_VECTORN_OPASSIGN_VECTORN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperationFunctor    Operator type
            /// @param f_rhs_r            Object for TVectorN
            /// @param f_func_r           Function pointer
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperationFunctor>
            void opassign(
                const TVectorN<ValueType, RowValue>& f_rhs_r,
                const OperationFunctor& f_func_r);

            //---------------------------------------------------------------------
            /// Performs the binary operation specified with the given 1d expr to itself
            /// @dspecref{1166}
            /// @dsphinx{TVectorN - opassign() for TExp1D, FUNC_SW_VFC_LINALG_VECTORN_OPASSIGN_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperatorType    Operator type
            /// @tparam OperationFunctor    Operator type
            /// @param f_rhs_r            Object for TExp1D
            /// @param f_func_r           Function pointer
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperatorType, class OperationFunctor>
            void opassign(
                const intern::TExp1D<ValueType, OperatorType,
                    TStaticRectangle<RowValue, 1> >& f_rhs_r,
                const OperationFunctor& f_func_r);

            //---------------------------------------------------------------------
            /// Performs the unary operation specified with the given value to itself
            /// @dspecref{1166}
            /// @dsphinx{TVectorN - unaryOpassign(), FUNC_SW_VFC_LINALG_VECTORN_UNARY_OPASSIGN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperationFunctor    Operator type
            /// @param f_rhs_r            Scalar value
            /// @param f_func_r           Function pointer
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperationFunctor>
            void unaryOpassign(const ValueType& f_rhs_r,
                const OperationFunctor& f_func_r);

            //---------------------------------------------------------------------
            /// Normalizes itself
            /// @dspec{1171}     The SW component "vfc" shall normalize the length of a given vector.
            /// @dsphinx{TVectorN - normalize(), FUNC_SW_VFC_LINALG_VECTORN_NORMALIZE, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void normalize();

            //---------------------------------------------------------------------
            /// Resets every element to 0
            /// @dspec{1163}     The SW component "vfc" shall set all entries of a given vector to zero.
            /// @dsphinx{TVectorN - zero(), FUNC_SW_VFC_LINALG_VECTORN_ZERO, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void zero();

            //---------------------------------------------------------------------
            /// Set every element
            /// @dspec{1157}     The SW component "vfc" shall set all the entries of a given vector instance
            ///                  to a given scalar value.
            /// @dsphinx{TVectorN - set(), FUNC_SW_VFC_LINALG_VECTORN_SET, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam InitType         Scalar value type
            /// @param f_value           Scalar value for initialization
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class InitType>
            void set(const InitType& f_value);

            //---------------------------------------------------------------------
            /// Adds a static vector to itself
            /// @dspec{1159}     The SW component "vfc" shall add two given vectors component-wise and return
            ///                  the resulting vector.
            /// @dsphinx{TVectorN - addition assignment operator for TVectorN, FUNC_SW_VFC_LINALG_VECTORN_ADDITION_ASSIGNMENT_OPERATOR_VECTORN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_rhs_r            Object for TVectorN
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVectorN& operator+=(const TVectorN<ValueType,
                RowValue>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Adds a 1D Expression to itself
            /// @dspecref{1159}
            /// @dsphinx{TVectorN - addition assignment operator for TExp1D, FUNC_SW_VFC_LINALG_VECTORN_ADDITION_ASSIGNMENT_OPERATOR_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperatorType    Operator type
            /// @param f_rhs_r            Object for TExp1D
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType>
            TVectorN<ValueType, RowValue>&
            operator+= (const intern::TExp1D<ValueType, OperatorType,
                TStaticRectangle<RowValue, 1> >& f_rhs_r);

            //---------------------------------------------------------------------
            /// Subtracts a Static Vector from itself
            /// @dspec{1158}     The SW component "vfc" shall subtract one given vector from another given vector
            ///                  component-wise and return the resulting vector.
            /// @dsphinx{TVectorN - subtraction assignment operator for TVectorN, FUNC_SW_VFC_LINALG_VECTORN_SUBTRACTION_ASSIGNMENT_OPERATOR_VECTORN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_rhs_r            Object for TVectorN
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVectorN& operator-=(const TVectorN<ValueType,
                RowValue>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Subtracts a 1D Expression from itself
            /// @dspecref{1158}
            /// @dsphinx{TVectorN - subtraction assignment operator for TExp1D, FUNC_SW_VFC_LINALG_VECTORN_SUBTRACTION_ASSIGNMENT_OPERATOR_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperatorType    Operator type
            /// @param f_rhs_r            Object for TExp1D
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType>
            TVectorN<ValueType, RowValue>&
            operator-= (const intern::TExp1D<ValueType, OperatorType,
                TStaticRectangle<RowValue, 1> >& f_rhs_r);

            //---------------------------------------------------------------------
            /// Multiplies a Scalar to itself
            /// @dspec{1161}     The SW component "vfc" shall multiply a given vector by a given scalar value and
            ///                  return the resulting vector.
            /// @dsphinx{TVectorN - multiplication assignment operator, FUNC_SW_VFC_LINALG_VECTORN_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_value_r            Scalar value for multiplication
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVectorN<ValueType, RowValue>&
            operator*= (
                const ValueType& f_value_r);

            //---------------------------------------------------------------------
            /// Divides itself by a Scalar
            /// @dspec{1160}     The SW component "vfc" shall divide a given vector by a given scalar value and
            ///                  return the resulting vector.
            /// @dsphinx{TVectorN - division assignment operator, FUNC_SW_VFC_LINALG_VECTORN_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @param f_value_r            Scalar value for division
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVectorN<ValueType, RowValue>&
            operator/= (
                const ValueType& f_value_r);

        private:
            /// Returns the Length of the Vector
            value_type getLength() const;

            /// Array of the vector elements
            intern::ChunkedArray<value_type, RowValue> m_data;
        };

    }   //namespace linalg closed

}   //namespace vfc closed

#include "vfc/linalg/vfc_linalg_vectorn.inl"

#endif //VFC_LINALG_VECTORN_HPP_INCLUDED
