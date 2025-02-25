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
///     $Source: vfc_linalg_matrix44.hpp $
///     $Revision: 1.3 $
///     $Author: gaj2kor $
///     $Date: 2008/08/29 15:04:52MESZ $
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

#ifndef VFC_LINALG_MATRIX44_HPP_INCLUDED
#define VFC_LINALG_MATRIX44_HPP_INCLUDED

#include "vfc/linalg/vfc_linalg_matrixmn.hpp"

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //=====================================================================
        /// @class TMatrix44
        /// @brief Special types Matrix class for a 4X4 matrix
        /// @tparam  ValueType     Data Type
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg_tiny
        //=====================================================================
        template <class ValueType>
        class TMatrix44 : public TMatrixMN<ValueType, 4, 4>
        {
        public:

            using base_type = TMatrixMN<ValueType, 4, 4>;
            /// Data type of the linalg::TMatrixMN.
            using value_type = typename base_type::value_type;
            /// Reference type of the linalg::TMatrix44 data elements.
            using reference = typename base_type::reference;
            /// const reference type of the linalg::TMatrix44 data elements.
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
            /// Default constructor. Matrix size will be 4,4. Does not initialize the values to 0.
            /// @dspec{634}     The SW component "vfc" shall construct a matrix44 instance.
            /// @dsphinx{TMatrix44 - Default constructor, FUNC_SW_VFC_MATRIX44_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_4D_MATRIX}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline
            TMatrix44(void) : TMatrixMN<ValueType, 4, 4>() {} // PRQA S 2628 # Technical debt L2 id=00c1e5ca17e0e70a475e-489af1bc27d44f71

            ~TMatrix44() = default;

            //---------------------------------------------------------------------
            /// Constructor for Matrix size of 4,4. Initialize all the values to f_value_r.
            /// @dspec{1852}     The SW component "vfc" shall construct a matrix44 instance where all entries
            ///                  are initialized with the given value.
            /// @dsphinx{TMatrix44 - Constructor with initialization value, FUNC_SW_VFC_MATRIX44_CONSTRUCTOR_VALUE, closed, REQ_SW_VFC_4D_MATRIX}
            /// @param f_value_r        Scalar value
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline
            explicit
            TMatrix44(const ValueType& f_value_r)
                : TMatrixMN<ValueType, 4, 4>(f_value_r){ }

            //---------------------------------------------------------------------
            /// Constructor takes 16 parameters and initializes all data
            /// @dspec{1853}     The SW component "vfc" shall construct a matrix44 instance with the given sixteen
            ///                  scalar values where each entry is initialized with the corresponding given value.
            /// @dsphinx{TMatrix44 - Constructor with individual initialization values, FUNC_SW_VFC_MATRIX44_CONSTRUCTOR_INDIVIDUAL_VALUES, closed, REQ_SW_VFC_4D_MATRIX}
            /// @param f_value00_r      Matrix Value at location 00, of type ValueType
            /// @param f_value01_r      Matrix Value at location 01, of type ValueType
            /// @param f_value02_r      Matrix Value at location 02, of type ValueType
            /// @param f_value03_r      Matrix Value at location 03, of type ValueType
            /// @param f_value10_r      Matrix Value at location 10, of type ValueType
            /// @param f_value11_r      Matrix Value at location 11, of type ValueType
            /// @param f_value12_r      Matrix Value at location 12, of type ValueType
            /// @param f_value13_r      Matrix Value at location 13, of type ValueType
            /// @param f_value20_r      Matrix Value at location 20, of type ValueType
            /// @param f_value21_r      Matrix Value at location 21, of type ValueType
            /// @param f_value22_r      Matrix Value at location 22, of type ValueType
            /// @param f_value23_r      Matrix Value at location 23, of type ValueType
            /// @param f_value30_r      Matrix Value at location 30, of type ValueType
            /// @param f_value31_r      Matrix Value at location 31, of type ValueType
            /// @param f_value32_r      Matrix Value at location 32, of type ValueType
            /// @param f_value33_r      Matrix Value at location 33, of type ValueType
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TMatrix44(const ValueType& f_value00_r, const ValueType& f_value01_r,
                const ValueType& f_value02_r, const ValueType& f_value03_r,
                const ValueType& f_value10_r, const ValueType& f_value11_r,
                const ValueType& f_value12_r, const ValueType& f_value13_r,
                const ValueType& f_value20_r, const ValueType& f_value21_r,
                const ValueType& f_value22_r, const ValueType& f_value23_r,
                const ValueType& f_value30_r, const ValueType& f_value31_r,
                const ValueType& f_value32_r, const ValueType& f_value33_r);

            //---------------------------------------------------------------------
            /// Copy constructor
            /// @dspec{635}     The SW component "vfc" shall construct a matrix44 instance from a given
            ///                 matrix44 instance where the entries should be component-wise identical.
            /// @dsphinx{TMatrix44 - Copy constructor, FUNC_SW_VFC_MATRIX44_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_4D_MATRIX}
            /// @param f_param_r    Object of TMatrix44
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TMatrix44(const TMatrix44<ValueType>& f_param_r);

            //---------------------------------------------------------------------
            /// Constructor copies from the given 2D expression
            /// @dspec{1119}     The SW component "vfc" shall construct a matrix44 instance from a given linalg expression.
            /// @dsphinx{TMatrix44 - Constructor for TExp2D, FUNC_SW_VFC_MATRIX44_TEMPLATE_CONSTRUCTOR_EXP2D, closed, REQ_SW_VFC_4D_MATRIX}
            /// @param f_param_r    Object of TExp2D
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType>
            inline
            explicit
            TMatrix44(const intern::TExp2D<ValueType, OperatorType,
                TStaticRectangle<4, 4> >& f_param_r)
                : TMatrixMN<ValueType, 4, 4>(f_param_r){ }

            //---------------------------------------------------------------------
            /// Constructor copies from TMatrixMN
            /// @dspec{1942}     The SW component "vfc" shall construct a matrix44 instance from a given
            ///                  matrixmn instance where the entries should be component-wise identical.
            /// @dsphinx{TMatrix44 - Constructor for TMatrixMN, FUNC_SW_VFC_MATRIX44_CONSTRUCTOR_MATRIXMN, closed, REQ_SW_VFC_4D_MATRIX}
            /// @param f_param_r    Object of TMatrixMN
            /// @author  jat2hi
            //---------------------------------------------------------------------
            explicit
            TMatrix44(const TMatrixMN<ValueType, 4, 4>& f_param_r);

            TMatrix44& operator=(const TMatrix44&) = default;
            using TMatrixMN<ValueType, 4, 4>::operator=;
            using TMatrixMN<ValueType, 4, 4>::operator();

            using TMatrixMN<ValueType, 4, 4>::set;
            //---------------------------------------------------------------------
            /// Functionality to set the 4X4 matrix
            /// @dspec{1124}     The SW component "vfc" shall set the entries of a given matrix44 instance
            ///                  to the given scalar values.
            /// @dsphinx{TMatrix44 - set(), FUNC_SW_VFC_MATRIX44_SET, closed, REQ_SW_VFC_4D_MATRIX}
            /// @param f_value00_r      Matrix Value at location 00, of type ValueType
            /// @param f_value01_r      Matrix Value at location 01, of type ValueType
            /// @param f_value02_r      Matrix Value at location 02, of type ValueType
            /// @param f_value03_r      Matrix Value at location 03, of type ValueType
            /// @param f_value10_r      Matrix Value at location 10, of type ValueType
            /// @param f_value11_r      Matrix Value at location 11, of type ValueType
            /// @param f_value12_r      Matrix Value at location 12, of type ValueType
            /// @param f_value13_r      Matrix Value at location 13, of type ValueType
            /// @param f_value20_r      Matrix Value at location 20, of type ValueType
            /// @param f_value21_r      Matrix Value at location 21, of type ValueType
            /// @param f_value22_r      Matrix Value at location 22, of type ValueType
            /// @param f_value23_r      Matrix Value at location 23, of type ValueType
            /// @param f_value30_r      Matrix Value at location 30, of type ValueType
            /// @param f_value31_r      Matrix Value at location 31, of type ValueType
            /// @param f_value32_r      Matrix Value at location 32, of type ValueType
            /// @param f_value33_r      Matrix Value at location 33, of type ValueType
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void set(const ValueType& f_value00_r, const ValueType& f_value01_r,
                const ValueType& f_value02_r, const ValueType& f_value03_r,
                const ValueType& f_value10_r, const ValueType& f_value11_r,
                const ValueType& f_value12_r, const ValueType& f_value13_r,
                const ValueType& f_value20_r, const ValueType& f_value21_r,
                const ValueType& f_value22_r, const ValueType& f_value23_r,
                const ValueType& f_value30_r, const ValueType& f_value31_r,
                const ValueType& f_value32_r, const ValueType& f_value33_r);

        };

        using CMatrix44i = linalg::TMatrix44<vfc::int32_t>;
        using CMatrix44f = linalg::TMatrix44<vfc::float32_t>;
#ifdef VFC_ENABLE_FLOAT64_TYPE
        using CMatrix44d = linalg::TMatrix44<vfc::float64_t>;
#endif

    }   // namespace linalg closed

}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_matrix44.inl"

#endif //VFC_LINALG_MATRIX44_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_matrix44.hpp  $
//  Revision 1.3 2008/08/29 15:04:52MESZ gaj2kor
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.2 2008/07/31 14:08:29IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.1 2007/05/09 13:51:21IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================

