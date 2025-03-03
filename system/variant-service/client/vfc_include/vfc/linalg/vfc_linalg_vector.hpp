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
///     $Source: vfc_linalg_vector.hpp $
///     $Revision: 1.10 $
///     $Author: Muehlmann Karsten (CC/EYN2) (MUK2LR) $
///     $Date: 2009/05/28 09:19:06MESZ $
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

#ifndef VFC_LINALG_VECTOR_HPP_INCLUDED
#define VFC_LINALG_VECTOR_HPP_INCLUDED

// libc
#include <vector>

// core
#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_iterator.hpp"

// memory
#include "vfc/memory/vfc_freestore_allocator.hpp"

// linalg
#include "vfc/linalg/vfc_linalg_vectorbase_dyn.hpp"

// forward declarations
namespace vfc
{  // namespace vfc opened

    namespace linalg
    {  // namespace linalg opened

        struct CDynamicRectangle;

        //-------------------------------------------------------------------------
        // conditional doxygen documentation
        /// @cond VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        namespace intern
        {  // namespace intern opened

            template <class ValueType, class OperatorType, class ShapeType>
            class TExp1D;

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        template <class ValueType, vfc::int32_t RowValue>
        class TVectorN;

    }   // namespace linalg closed

}   // namespace vfc closed



namespace vfc
{
    namespace linalg
    {
        //=====================================================================
        /// @class TVector
        /// @brief Dynamic Vector class.
        /// Makes use of the "curiously recurring template pattern" to avoid
        /// virtual function calls when using operators via the TVectorBase type
        /// @tparam ValueType      Data type
        /// @tparam StorageType    Type to store the vector, default is std::vector<ValueType>
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg_dynamic
        //=====================================================================
        template<typename ValueType, typename StorageType = stlalias::vector< ValueType, vfc::TFreeStoreAllocator<ValueType> > >
        class TVector : public TVectorBase<ValueType,
            TVector<ValueType, StorageType>, CDynamicRectangle>
        {
            public:

            using value_type = ValueType;
            /// Reference type of the linalg::TMatrixMN data elements.
            using reference = ValueType&;
            /// const reference type of the linalg::TMatrixMN data elements.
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

            enum {
                NbRows = 0,
            };

            //---------------------------------------------------------------------
            /// Default constructor, Initialize m_nbRows=
            /// @dspecref{700}
            /// @dsphinx{TVector - default constructor, FUNC_SW_VFC_LINALG_VECTOR_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline TVector()
            : TVectorBase<ValueType, TVector<ValueType, StorageType>, CDynamicRectangle>()
            , m_nbRows(0), m_data()
            {}

            ~TVector() = default;

            //---------------------------------------------------------------------
            /// Constructor - initialized Vector elements to f_val
            /// @dspecref{1555}
            /// @dsphinx{TVector - parametrized constructor, FUNC_SW_VFC_LINALG_VECTOR_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_nbRows     Number of rows
            /// @param f_val_r      ValueType()
            /// @author  jat2hi
            //---------------------------------------------------------------------
            explicit
            inline TVector(size_type f_nbRows, // PRQA S 4054 # Technical debt L4 id=00c1e0e0abc80b12401e-ef87fd1cdcb87acd
                const ValueType& f_val_r = ValueType{})
            {
                resize(f_nbRows, f_val_r);
            }

            //---------------------------------------------------------------------
            /// Copy constructor
            /// @dspecref{701}
            /// @dsphinx{TVector - copy constructor, FUNC_SW_VFC_LINALG_VECTOR_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_param_r        Source object of TVector to copy
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVector(const TVector<ValueType, StorageType>& f_param_r);

            //---------------------------------------------------------------------
            /// Constructor copies from given static vector
            /// @dspecref{701}
            /// @dsphinx{TVector - constructor from TVectorN, FUNC_SW_VFC_LINALG_VECTOR_TEMPLATE_CONSTRUCTOR_VECTORN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam RowValue        Number of Row
            /// @param f_param_r        Source object of TVectorN to copy
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<vfc::int32_t RowValue>
            explicit
            TVector(const TVectorN<ValueType, RowValue>& f_param_r);

            //---------------------------------------------------------------------
            /// Constructor - copies from an expression
            /// @dspecref{1153}
            /// @dsphinx{TVector - constructor from 1D expression, FUNC_SW_VFC_LINALG_VECTOR_TEMPLATE_CONSTRUCTOR_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperatorType    Operator type
            /// @tparam ShapeType       Shape Type
            /// @param f_param_r        Source object of TExp1D to copy
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType, class ShapeType>
            explicit
            TVector(const intern::TExp1D<ValueType,OperatorType,ShapeType>& f_param_r);

            //---------------------------------------------------------------------
            /// Resizes the vector to size f_nbRows
            /// @dspec{3143}        The SW component "vfc" shall change the size of a vector to the given number of rows
            ///                     and initialize newly created entries with the given value.
            /// @dsphinx{TVector - resize(), FUNC_SW_VFC_LINALG_VECTOR_RESIZE, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @param f_nbRows     Number of rows
            /// @note               If the container's size is less than the requested size,
            ///                     elements are added to the container until it reaches
            ///                     the requested size. If the container's size is larger than
            ///                     the requested size, the elements closest to the end of the
            ///                     container are deleted until the container reaches the size.
            ///                     If the present size of the container is the same
            ///                     as the requested size, no action is taken.
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void resize (size_type f_nbRows);

            //---------------------------------------------------------------------
            /// Resizes the vector to size f_nbRows and sets the elements to f_val
            /// @dspecref{3143}
            /// @dsphinx{TVector - resize() and set new values, FUNC_SW_VFC_LINALG_VECTOR_RESIZE_WITH_VALUE, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @param f_nbRows     Number of rows
            /// @param f_val_r      Value for initialization
            /// @note               The f_val_r is value of new elements added to the vector,
            ///                     if the new size is larger that the original size.
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void resize (size_type f_nbRows,
                const value_type& f_val_r);

            //---------------------------------------------------------------------
            /// @dspecref{1156}
            /// @dsphinx{TVector - subscript operator, FUNC_SW_VFC_LINALG_VECTOR_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @param pos       Index value
            /// @return  Reference to single element from the Vector
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline reference operator[](size_type pos)
            {
                VFC_REQUIRE(pos < m_nbRows);
                return m_data[pos]; // PRQA S 3000 # Technical debt L2 id=00ddb1c4aa9621ae46e0-a634644939cd37a5
            }

            //---------------------------------------------------------------------
            /// @dspecref{1156}
            /// @param pos       Index value
            /// @return  const reference to single element from the Vector
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline const_reference operator[](size_type pos) const
            {
                VFC_REQUIRE(pos < m_nbRows);
                return m_data[pos]; // PRQA S 3000 # Technical debt L2 id=00dd28b3bc9650aa45a8-a634644939cd37a5
            }

            //---------------------------------------------------------------------
            /// @dspecref{1155}
            /// @dsphinx{TVector - getDim(), FUNC_SW_VFC_LINALG_VECTOR_GET_DIM, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param void
            /// @return  The number of elements in the vector
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline size_type getDim(void) const // PRQA S 2121 # Technical debt L2 id=00c1be445bc954ea4892-8ec4822289d1f91a
            {
                return m_nbRows;
            }

            //---------------------------------------------------------------------
            /// @dspecref{1165}
            /// @dsphinx{TVector - begin(), FUNC_SW_VFC_LINALG_VECTOR_BEGIN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param void
            /// @return  const iterator at vector(0)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            const_iterator  begin   (void) const    {   return m_data.begin(); }

            //---------------------------------------------------------------------
            /// @dspecref{1165}
            /// @param void
            /// @return  iterator at vector(0)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            iterator        begin   (void)          {   return m_data.begin(); }

            //---------------------------------------------------------------------
            /// @dspecref{1164}
            /// @dsphinx{TVector - end(), FUNC_SW_VFC_LINALG_VECTOR_END, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param void
            /// @return  const interator after the last index of vector
            /// @author  jat2hi
            //---------------------------------------------------------------------
            const_iterator  end     (void) const    {   return m_data.end(); }

            //---------------------------------------------------------------------
            /// @dspecref{1164}
            /// @param void
            /// @return  iterator after the last index of vector
            /// @author  jat2hi
            //---------------------------------------------------------------------
            iterator        end     (void)          {   return m_data.end(); }

            //---------------------------------------------------------------------
            /// Assignment operator, assigns a dynamic vector
            /// @dspecref{1562}
            /// @dsphinx{TVector - assignment operator for TVector, FUNC_SW_VFC_LINALG_VECTOR_ASSIGNMENT_OPERATOR_VECTOR, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_rhs_r       Source object for TVector to assign
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVector<ValueType, StorageType>&
            operator=(const TVector<ValueType, StorageType>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Assignment operator, assigns a static vector
            /// @dspecref{1562}
            /// @dsphinx{TVector - assignment operator for TVectorN, FUNC_SW_VFC_LINALG_VECTOR_ASSIGNMENT_OPERATOR_VECTORN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam RowValue        Number of Row
            /// @param f_rhs_r       Source object of TVectorN to assign
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<vfc::int32_t RowValue>
            TVector<ValueType, StorageType>&
            operator=(const TVectorN<ValueType, RowValue>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Assignment operator, assigns a 1D Expression
            /// @dspecref{1562}
            /// @dsphinx{TVector - assignment operator for TExp1D, FUNC_SW_VFC_LINALG_VECTOR_ASSIGNMENT_OPERATOR_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperatorType    Operator type
            /// @tparam ShapeType       Shape Type
            /// @param f_rhs_r       Source object of TExp1D to assign
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType, class ShapeType>
            TVector<ValueType, StorageType>& operator=(const intern::TExp1D<ValueType,
                OperatorType,ShapeType>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Copies the contents of a given dynamic vector
            /// @dspecref{1562}
            /// @dsphinx{TVector - assign() for TVector, FUNC_SW_VFC_LINALG_VECTOR_ASSIGN_VECTOR, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_rhs_r          Source object of TVector to assign
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void assign(const TVector<ValueType, StorageType>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Copies the contents of a given static vector
            /// @dspecref{1562}
            /// @dsphinx{TVector - assign() for TVectorN, FUNC_SW_VFC_LINALG_VECTOR_ASSIGN_VECTORN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam RowValue        Number of Row
            /// @param f_rhs_r          Source object of TVectorN to assign
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <vfc::int32_t RowValue>
            void assign(const TVectorN<ValueType, RowValue>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Copies the contents of a given 1D expression
            /// @dspecref{1562}
            /// @dsphinx{TVector - assign() for TExp1D, FUNC_SW_VFC_LINALG_VECTOR_ASSIGN_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperatorType    Operator type
            /// @tparam ShapeType       Shape Type
            /// @param f_rhs_r       Source object of TExp1D to assign
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperatorType, class ShapeType>
            void assign(const intern::TExp1D<ValueType, OperatorType,
                ShapeType>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Copies its contents to a given dynamic vector
            /// @dspecref{1963}
            /// @dsphinx{TVector - assign_to(), FUNC_SW_VFC_LINALG_VECTOR_ASSIGN_TO, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_rhs_r       Target object of TVector to assign
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void assign_to(TVector<ValueType, StorageType>& f_rhs_r) const;

            //---------------------------------------------------------------------
            /// opassign
            /// @dspecref{1166}
            /// @dsphinx{TVector - opassign() for TVector, FUNC_SW_VFC_LINALG_VECTOR_OPASSIGN_VECTOR, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperationFunctor Operator type
            /// @param f_rhs_r          Object for TVector
            /// @param f_functor_r      Function pointer
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperationFunctor>
            void opassign(const TVector<ValueType, StorageType> & f_rhs_r,
                const OperationFunctor& f_functor_r);

            //---------------------------------------------------------------------
            /// opassign
            /// @dspecref{1166}
            /// @dsphinx{TVector - opassign() for TVectorN, FUNC_SW_VFC_LINALG_VECTOR_OPASSIGN_VECTORN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam RowValue        Number of Row
            /// @tparam OperationFunctor Operator type
            /// @param f_rhs_r          Object for TVectorN
            /// @param f_functor_r      Function pointer
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <vfc::int32_t RowValue, class OperationFunctor>
            void opassign(const TVectorN<ValueType,
                    RowValue> & f_rhs_r,
                const OperationFunctor& f_functor_r);

            //---------------------------------------------------------------------
            /// opassign
            /// @dspecref{1166}
            /// @dsphinx{TVector - opassign() for TExp1D, FUNC_SW_VFC_LINALG_VECTOR_OPASSIGN_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperatorType    Operator type
            /// @tparam ShapeType       Shape Type
            /// @tparam OperationFunctor Operator type
            /// @param f_rhs_r          Object for TExp1D
            /// @param f_functor_r      Function pointer
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperatorType, class ShapeType, class OperationFunctor>
            void opassign(const intern::TExp1D<ValueType, OperatorType,
                    ShapeType>& f_rhs_r,
                const OperationFunctor& f_functor_r);

            //---------------------------------------------------------------------
            /// unaryOpassign
            /// @dspecref{1166}
            /// @dsphinx{TVector - unaryOpassign(), FUNC_SW_VFC_LINALG_VECTOR_UNARY_OPASSIGN, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @tparam OperationFunctor Operator type
            /// @param f_rhs_r           Scalar value
            /// @param f_functor_r       Function pointer
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template <class OperationFunctor>
            void unaryOpassign(const ValueType& f_rhs_r,
                const OperationFunctor& f_functor_r);

            //---------------------------------------------------------------------
            /// Normalizes itself
            /// @dspecref{1171}
            /// @dsphinx{TVector - normalize(), FUNC_SW_VFC_LINALG_VECTOR_NORMALIZE, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void normalize();

            //---------------------------------------------------------------------
            /// Resets the vector elements to 0
            /// @dspecref{1163}
            /// @dsphinx{TVector - zero(), FUNC_SW_VFC_LINALG_VECTOR_ZERO, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void zero();

            //---------------------------------------------------------------------
            /// Set vector elements to user passed value
            /// @dspecref{1157}
            /// @dsphinx{TVector - set(), FUNC_SW_VFC_LINALG_VECTOR_SET, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_value_r    Scalar Value
            /// @author  vmr1kor
            //---------------------------------------------------------------------
            void set(const ValueType& f_value_r);

            //---------------------------------------------------------------------
            /// Adds a given static / dynamic vector to itself. asserts if shape is invalid
            /// @dspecref{1159}
            /// @dsphinx{TVector - addition assignment operator for TVectorBase, FUNC_SW_VFC_LINALG_VECTOR_ADDITION_ASSIGNMENT_OPERATOR_VECTOR, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @tparam VectorType    Vector type
            /// @tparam ShapeType     Shape Type
            /// @param f_rhs_r        Object for TVectorBase
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class VectorType, class ShapeType>
            TVector<ValueType, StorageType>&
            operator+= (const TVectorBase<ValueType, VectorType, ShapeType>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Adds a given 1D expression to itself. asserts if shape is invalid
            /// @dspecref{1159}
            /// @dsphinx{TVector - addition assignment operator for TExp1D, FUNC_SW_VFC_LINALG_VECTOR_ADDITION_ASSIGNMENT_OPERATOR_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @tparam OperatorType    Operator type
            /// @tparam ShapeType       Shape Type
            /// @param f_rhs_r       Object for TExp1D
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType, class ShapeType>
            TVector<ValueType, StorageType>&
            operator+= (const intern::TExp1D<ValueType, OperatorType,
                ShapeType>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Subtracts a given static / dynamic vector from itself. asserts if shape is invalid
            /// @dspecref{1158}
            /// @dsphinx{TVector - subtraction assignment operator for TVectorBase, FUNC_SW_VFC_LINALG_VECTOR_SUBTRACTION_ASSIGNMENT_OPERATOR_VECTOR, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @tparam VectorType    Vector type
            /// @tparam ShapeType     Shape Type
            /// @param f_rhs_r       Object for TVectorBase
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class VectorType, class ShapeType>
            TVector<ValueType, StorageType>&
            operator-= (const TVectorBase<ValueType, VectorType, ShapeType>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Subtracts a given 2D expression from itself. asserts if shape is invalid
            /// @dspecref{1158}
            /// @dsphinx{TVector - subtraction assignment operator for TExp1D, FUNC_SW_VFC_LINALG_VECTOR_SUBTRACTION_ASSIGNMENT_OPERATOR_EXP1D, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @tparam OperatorType  Operator type
            /// @tparam ShapeType     Shape Type
            /// @param f_rhs_r       Object for TExp1D
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType, class ShapeType>
            TVector<ValueType, StorageType>&
            operator-= (const intern::TExp1D<ValueType, OperatorType,
                ShapeType>& f_rhs_r);

            //---------------------------------------------------------------------
            /// Multiplies a given scalar to itself
            /// @dspecref{1161}
            /// @dsphinx{TVector - multiplication assignment operator, FUNC_SW_VFC_LINALG_VECTOR_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_VECTOR_N_DIM}
            /// @param f_value_r       Scalar value for multiplication
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVector<ValueType, StorageType>&
            operator*= (const ValueType& f_value_r);

            //---------------------------------------------------------------------
            /// Divides itself by a given scalar . asserts if value is 0.
            /// @dspecref{1160}
            /// @dsphinx{TVector - division assignment operator, FUNC_SW_VFC_LINALG_VECTOR_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_VECTOR_N_DIM, REQ_SW_VFC_SECURITY_TESTS}
            /// @param f_value_r       Scalar value for Division
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVector<ValueType, StorageType>&
            operator/= (const ValueType& f_value_r);

        protected:

            //---------------------------------------------------------------------
            /// Returns the length of itself
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            ValueType getLength() const;

        private:
            /// Saves the number of rows of the vector
            size_type m_nbRows;
            /// Vector Data
            StorageType m_data;
        };
    }
}
#include "vfc/linalg/vfc_linalg_vector.inl"

#endif //VFC_LINALG_VECTOR_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_vector.hpp  $
//  Revision 1.10 2009/05/28 09:19:06MESZ Muehlmann Karsten (CC/EYN2) (MUK2LR)
//  - replace std:: with stlalias:: (mantis2720)
//  Revision 1.9 2009/03/25 14:48:26CET Gaurav Jain (RBEI/EAC1) (gaj2kor)
//  -Wrap vfc::linalg::intern members with doxygen statements for conditional documentation generation. (mantis 1758)
//  Revision 1.8 2008/09/11 17:25:06IST Gaurav Jain (RBEI/EAE5) (gaj2kor)
//  -Documentation related to the functionality of vfc::linalg::TMatrix, vfc::linalg::TVector : resize()
//  (Mantis : 1727)
//  Revision 1.7 2008/08/29 18:32:40IST Gaurav Jain (RBEI/EAE5) (gaj2kor)
//  Removal of template parameter from set functionality (Mantis :2176)
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.6 2008/08/11 16:33:08IST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - changed std::vector default allocator (mantis2270)
//  Revision 1.5 2008/07/31 13:13:33CEST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  set function doxy comment added(Mantis :- 1744 )
//  Revision 1.4 2008/07/31 14:08:48IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.3 2008/07/21 11:06:23IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  set() function added ( Mantis : 2176 )
//  Revision 1.2 2007/06/22 18:40:01IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  - corrected redeclared function parameter names (mantis 1692)
//  Revision 1.1 2007/05/09 10:21:26CEST Jaeger Thomas (AE-DA/ESA3) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
