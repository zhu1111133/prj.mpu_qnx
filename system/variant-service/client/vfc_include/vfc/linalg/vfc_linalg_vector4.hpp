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
///     $Source: vfc_linalg_vector4.hpp $
///     $Revision: 1.4 $
///     $Author: gaj2kor $
///     $Date: 2008/08/29 15:05:06MESZ $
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

#ifndef VFC_LINALG_VECTOR4_HPP_INCLUDED
#define VFC_LINALG_VECTOR4_HPP_INCLUDED

#include "vfc/linalg/vfc_linalg_vectorn.hpp"

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //=====================================================================
        /// @class TVector4
        /// @brief Special types Vector class for a 4 element Vector
        /// @tparam ValueType      Data type
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg_tiny
        //=====================================================================
        template <class ValueType>
        class TVector4 : public TVectorN<ValueType, 4>
        {
        public:
            using base_type = TVectorN<ValueType, 4>;
            /// Data type of the linalg::TVector4.
            using value_type = typename base_type::value_type;
            /// Reference type of the linalg::TVector4 data elements.
            using reference = typename base_type::reference;
            /// const reference type of the linalg::TVector4 data elements.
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
            /// Default constructor
            /// @dspec{733}     The SW component "vfc" shall construct a vector4 instance.
            /// @dsphinx{TVector4 - default constructor, FUNC_SW_VFC_LINALG_VECTOR4_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_4D_VECTOR}
            /// @param void
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline
            TVector4() : TVectorN<ValueType, 4>() {} // PRQA S 2628 # Technical debt L2 id=00c17b3accd160834d8b-c8a6196efe32e00a

            ~TVector4() = default;

            //---------------------------------------------------------------------
            /// Defaults the elements of the Vector to f_value_r while construction
            /// @dspec{1949}     The SW component "vfc" shall construct a vector4 instance where all entries
            ///                  are set to the given scalar value.
            /// @dsphinx{TVector4 - parametrized constructor with all entries set to same default value, FUNC_SW_VFC_LINALG_VECTOR4_PARAMETRIZED_CONSTRUCTOR_ALL_DEFAULTED, closed, REQ_SW_VFC_4D_VECTOR}
            /// @param f_value_r        Scalar value for initialization
            /// @author  jat2hi
            //---------------------------------------------------------------------
            inline
            explicit
            TVector4(const ValueType& f_value_r)
            : TVectorN<ValueType, 4>(4, f_value_r){ }

            //---------------------------------------------------------------------
            /// Constructor takes 4 parameters and initializes all data
            /// @dspec{1950}     The SW component "vfc" shall construct a vector4 instance where the entries
            ///                  are set to the given four scalar values.
            /// @dsphinx{TVector4 - parametrized constructor with each entry set to different default value, FUNC_SW_VFC_LINALG_VECTOR4_PARAMETRIZED_CONSTRUCTOR_SINGLE_DEFAULTED, closed, REQ_SW_VFC_4D_VECTOR}
            /// @param f_value0_r        Scalar value for initialization
            /// @param f_value1_r        Scalar value for initialization
            /// @param f_value2_r        Scalar value for initialization
            /// @param f_value3_r        Scalar value for initialization
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVector4(const ValueType& f_value0_r, const ValueType& f_value1_r,
                    const ValueType& f_value2_r, const ValueType& f_value3_r);

            //---------------------------------------------------------------------
            /// Copy constructor
            /// @dspec{734}     The SW component "vfc" shall construct a vector4 instance from a given
            ///                 vector4 instance where the entries should be component-wise identical.
            /// @dsphinx{TVector4 - copy constructor, FUNC_SW_VFC_LINALG_VECTOR4_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_4D_VECTOR}
            /// @param f_param_r        Source object of TVector4 to copy
            /// @author  jat2hi
            //---------------------------------------------------------------------
            TVector4(const TVector4<ValueType>& f_param_r);

            //---------------------------------------------------------------------
            /// Constructor copies from given 1D expression
            /// @dspec{1192}     The SW component "vfc" shall construct a vector4 instance from a given 1D linalg expression.
            /// @dsphinx{TVector4 - constructor from 1D expression, FUNC_SW_VFC_LINALG_VECTOR4_TEMPLATE_CONSTRUCTOR_EXP1D, closed, REQ_SW_VFC_4D_VECTOR}
            /// @param f_param_r        Source object of TExp1D to copy
            /// @author  jat2hi
            //---------------------------------------------------------------------
            template<class OperatorType>
            inline
            explicit
            TVector4(const intern::TExp1D<value_type,OperatorType,TStaticRectangle<4,1 > >& f_param_r)
            : TVectorN<ValueType, 4>(f_param_r)
            {
            }

            //---------------------------------------------------------------------
            /// Constructor copies from TVectorN
            /// @dspec{1951}     The SW component "vfc" shall construct a vector4 instance where the entries
            ///                  are set to the corresponding entries of a given vector instance.
            /// @dsphinx{TVector4 - constructor from TVectorN, FUNC_SW_VFC_LINALG_VECTOR4_TEMPLATE_CONSTRUCTOR_VECTORN, closed, REQ_SW_VFC_4D_VECTOR}
            /// @param f_param_r        Source object of TVectorN to copy
            /// @author  jat2hi
            //---------------------------------------------------------------------
            explicit
            TVector4(const TVectorN<ValueType,4>& f_param_r);

            //---------------------------------------------------------------------
            /// Returns value at vector(0)
            /// @dspec{1190}     The SW component "vfc" shall return a reference to the entry at the given
            ///                  position of the given vector4 instance.
            /// @dsphinx{TVector4 - x(), FUNC_SW_VFC_LINALG_VECTOR4_X, closed, REQ_SW_VFC_4D_VECTOR}
            /// @param void
            /// @return Returns value at vector(0)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            const    value_type&    x(void)    const    {    return operator [](0);}
            //---------------------------------------------------------------------
            /// Returns value at vector(0)
            /// @dspecref{1190}
            /// @param void
            /// @return Returns value at vector(0)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            value_type&             x(void)            {    return operator [](0);}

            //---------------------------------------------------------------------
            /// Returns value at vector(1)
            /// @dspecref{1190}
            /// @dsphinx{TVector4 - y(), FUNC_SW_VFC_LINALG_VECTOR4_Y, closed, REQ_SW_VFC_4D_VECTOR}
            /// @param void
            /// @return Returns value at vector(1)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            const    value_type&    y(void)    const    {    return operator [](1);}
            //---------------------------------------------------------------------
            /// Returns value at vector(1)
            /// @dspecref{1190}
            /// @param void
            /// @return Returns value at vector(1)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            value_type&             y(void)            {    return operator [](1);}

            //---------------------------------------------------------------------
            /// Returns value at vector(2)
            /// @dspecref{1190}
            /// @dsphinx{TVector4 - z(), FUNC_SW_VFC_LINALG_VECTOR4_Z, closed, REQ_SW_VFC_4D_VECTOR}
            /// @param void
            /// @return Returns value at vector(2)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            const    value_type&    z(void)    const    {    return operator [](2);}
            //---------------------------------------------------------------------
            ///  Returns value at vector(2)
            /// @dspecref{1190}
            /// @param void
            /// @return Returns value at vector(2)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            value_type&             z(void)            {    return operator [](2);}

            //---------------------------------------------------------------------
            /// Returns value at vector(3)
            /// @dspecref{1190}
            /// @dsphinx{TVector4 - w(), FUNC_SW_VFC_LINALG_VECTOR4_W, closed, REQ_SW_VFC_4D_VECTOR}
            /// @param void
            /// @return Returns value at vector(3)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            const    value_type&    w(void)    const    {    return operator [](3);}
            //---------------------------------------------------------------------
            /// Returns value at vector(3)
            /// @dspecref{1190}
            /// @param void
            /// @return Returns value at vector(3)
            /// @author  jat2hi
            //---------------------------------------------------------------------
            value_type&             w(void)            {    return operator [](3);}

            TVector4& operator=(const TVector4&) = default;
            using TVectorN<ValueType,4>::operator=;
            using TVectorN<ValueType,4>::operator[];

            using TVectorN<ValueType,4>::set;
            //---------------------------------------------------------------------
            /// Set function for initializing vector
            /// @dspec{1191}     The SW component "vfc" shall set the entries of a given vector4 instance to
            ///                  the four given scalar values.
            /// @dsphinx{TVector4 - set(), FUNC_SW_VFC_LINALG_VECTOR4_SET, closed, REQ_SW_VFC_4D_VECTOR}
            /// @param f_value0_r        Value for initialization at 0
            /// @param f_value1_r        Value for initialization at 1
            /// @param f_value2_r        Value for initialization at 2
            /// @param f_value3_r        Value for initialization at 3
            /// @author  jat2hi
            //---------------------------------------------------------------------
            void set(const ValueType& f_value0_r, const ValueType& f_value1_r,
                    const ValueType& f_value2_r, const ValueType& f_value3_r);

        };

        using CVector4i = linalg::TVector4<vfc::int32_t>;
        using CVector4f = linalg::TVector4<vfc::float32_t>;
#ifdef VFC_ENABLE_FLOAT64_TYPE
        using CVector4d = linalg::TVector4<vfc::float64_t>;
#endif

    }   // namespace linalg closed

}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_vector4.inl"

#endif //VFC_LINALG_VECTOR4_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_vector4.hpp  $
//  Revision 1.4 2008/08/29 15:05:06MESZ gaj2kor
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.3 2008/07/31 14:08:53IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.2 2007/06/22 18:40:01IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  - corrected redeclared function parameter names (mantis 1692)
//  Revision 1.1 2007/05/09 10:21:28CEST Jaeger Thomas (AE-DA/ESA3) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
