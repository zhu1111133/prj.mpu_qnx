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
///     $Source: vfc_linalg_matrix22.hpp $
///     $Revision: 1.3 $
///     $Author: gaj2kor $
///     $Date: 2008/08/29 15:04:48MESZ $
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

#ifndef VFC_LINALG_MATRIX22_HPP_INCLUDED
#define VFC_LINALG_MATRIX22_HPP_INCLUDED

#include "vfc/linalg/vfc_linalg_matrixmn.hpp"

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //=====================================================================
        /// @class TMatrix22
        /// @brief Special types Matrix class for a 2X2 matrix
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg_tiny
        /// @tparam ValueType The type of the data the TMatrix22 holds
        //=====================================================================
        template <class ValueType>
        class TMatrix22 : public TMatrixMN<ValueType, 2, 2>
        {
        public:

            using base_type = TMatrixMN<ValueType, 2, 2>;
            /// Data type of the linalg::TMatrix22.
            using value_type = typename base_type::value_type;
            /// Reference type of the linalg::TMatrix22 data elements.
            using reference = typename base_type::reference;
            /// const reference type of the linalg::TMatrix22 data elements.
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
            /// Default constructor. Matrix size will be 2, 2. Does not initialize the values to 0.
            /// @dspec{623}     The SW component "vfc" shall construct a matrix22 instance.
            /// @dsphinx{TMatrix22 - Default constructor, FUNC_SW_VFC_MATRIX22_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_2D_MATRIX}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline TMatrix22(void) : TMatrixMN<ValueType, 2, 2>() { } // PRQA S 2628 # Technical debt L2 id=00c13d676ed1b95a4201-7ad5f50497cc5662

            ~TMatrix22() = default;

            //---------------------------------------------------------------------
            /// Constructor. Matrix size will be 2, 2. Initializes the values to f_value_r.
            /// @dspec{1579}     The SW component "vfc" shall construct a matrix22 instance where all entries are
            ///                  initialized with the given value.
            /// @dsphinx{TMatrix22 - Constructor with initialization value, FUNC_SW_VFC_MATRIX22_CONSTRUCTOR_VALUE, closed, REQ_SW_VFC_2D_MATRIX}
            /// @param f_value_r    Scalar value for initialization
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline
            explicit
            TMatrix22(const ValueType& f_value_r)
                : TMatrixMN<ValueType, 2, 2>(f_value_r){ }

            //---------------------------------------------------------------------
            /// Constructor takes 4 parameters and initializes all data
            /// @dspec{1108}     The SW component "vfc" shall construct a matrix22 instance with the given scalar four values.
            /// @dsphinx{TMatrix22 - Constructor with individual initialization values, FUNC_SW_VFC_MATRIX22_CONSTRUCTOR_INDIVIDUAL_VALUES, closed, REQ_SW_VFC_2D_MATRIX}
            /// @param f_value00_r      Matrix Value at location 00, of type ValueType
            /// @param f_value01_r      Matrix Value at location 01, of type ValueType
            /// @param f_value10_r      Matrix Value at location 10, of type ValueType
            /// @param f_value11_r      Matrix Value at location 11, of type ValueType
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TMatrix22(const ValueType& f_value00_r, const ValueType& f_value01_r,
                const ValueType& f_value10_r, const ValueType& f_value11_r);

            //---------------------------------------------------------------------
            /// Copy constructor
            /// @dspec{624}     The SW component "vfc" shall construct a matrix22 instance from a given matrix22
            ///                 instance where the entries should be component-wise identical.
            /// @dsphinx{TMatrix22 - Copy constructor, FUNC_SW_VFC_MATRIX22_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_2D_MATRIX}
            /// @param f_param_r      Object of TMatrix22
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TMatrix22(const TMatrix22<ValueType>& f_param_r);

            //---------------------------------------------------------------------
            /// Constructor copies from the given 2D expression
            /// @dspec{1110}     The SW component "vfc" shall construct a matrix22 instance from a given linalg 2D expression.
            /// @dsphinx{TMatrix22 - Constructor for TExp2D, FUNC_SW_VFC_MATRIX22_TEMPLATE_CONSTRUCTOR_EXP2D, closed, REQ_SW_VFC_2D_MATRIX}
            /// @tparam OperatorType  type of operator
            /// @param f_param_r      Object of TExp2D
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType>
            inline
            explicit
            TMatrix22(const intern::TExp2D<ValueType, OperatorType,
                TStaticRectangle<2, 2> >& f_param_r)
                : TMatrixMN<ValueType, 2, 2>(f_param_r){ }

            //---------------------------------------------------------------------
            /// Constructor copies from TMatrixMN
            /// @dspec{1940}     The SW component "vfc" shall construct a matrix22 instance from a given matrixmn instance
            ///                  where the entries should be component-wise identical.
            /// @dsphinx{TMatrix22 - Constructor for TMatrixMN, FUNC_SW_VFC_MATRIX22_CONSTRUCTOR_MATRIXMN, closed, REQ_SW_VFC_2D_MATRIX}
            /// @param f_param_r      Object of TMatrixMN
            /// @author  jat2hi
            //---------------------------------------------------------------------
            explicit
            TMatrix22(const TMatrixMN<ValueType, 2, 2>& f_param_r);

            TMatrix22& operator=(const TMatrix22&) = default;
            using TMatrixMN<ValueType,2,2>::operator=;
            using TMatrixMN<ValueType,2,2>::operator();

            using TMatrixMN<ValueType, 2, 2>::set;

            //---------------------------------------------------------------------
            /// Set function for initialization of 2X2 matrix.
            /// @dspec{1580}     The SW component "vfc" shall set a given matrix22 instance with the given scalar four values.
            /// @dsphinx{TMatrix22 - set(), FUNC_SW_VFC_MATRIX22_SET, closed, REQ_SW_VFC_2D_MATRIX}
            /// @param f_value00_r      Matrix Value at location 00, of type ValueType
            /// @param f_value01_r      Matrix Value at location 01, of type ValueType
            /// @param f_value10_r      Matrix Value at location 10, of type ValueType
            /// @param f_value11_r      Matrix Value at location 11, of type ValueType
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void set(const ValueType& f_value00_r, const ValueType& f_value01_r,
                const ValueType& f_value10_r, const ValueType& f_value11_r);

        };

        using CMatrix22i = linalg::TMatrix22<vfc::int32_t>;
        using CMatrix22f = linalg::TMatrix22<vfc::float32_t>;
#ifdef VFC_ENABLE_FLOAT64_TYPE
        using CMatrix22d = linalg::TMatrix22<vfc::float64_t>;
#endif

    }   // namespace linalg closed

}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_matrix22.inl"

#endif //VFC_LINALG_MATRIX22_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_matrix22.hpp  $
//  Revision 1.3 2008/08/29 15:04:48MESZ gaj2kor
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.2 2008/07/31 14:08:26IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.1 2007/05/09 13:51:20IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
