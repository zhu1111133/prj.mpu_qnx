/********************************************************************
* C O P Y R I G H T
*--------------------------------------------------------------------
* Copyright (c) 2005 by Robert Bosch GmbH. All rights reserved.
*
* This file is property of Robert Bosch GmbH. Any unauthorised copy,
* use or distribution is an offensive act against international law
* and may me prosecuted under federal law. Its content is company
* confidential.
*--------------------------------------------------------------------
* D E S C R I P T I O N
*--------------------------------------------------------------------
*   Projectname: vfc/geo
*      Synopsis:
* Target system:
*      Compiler: VS7.1
*--------------------------------------------------------------------
* N O T E S
*--------------------------------------------------------------------
* Notes:
*--------------------------------------------------------------------
* I N I T I A L   A U T H O R   I D E N T I T Y
*--------------------------------------------------------------------
*       Name:
* Department:
*--------------------------------------------------------------------
* R E V I S I O N   I N F O R M A T I O N
*------------------------------------------------------------------*/
/*!   \file
*     \par Revision History
*     $Source: vfc_conics_util.hpp $
*     $Revision: 1.8 $
*     $Author: Zitzewitz Henning von (CR/AEM5) (zvh2hi) $
*     $Date: 2007/07/23 09:39:22MESZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_CONICS_UTIL_HPP_INCLUDED
#define VFC_CONICS_UTIL_HPP_INCLUDED


#include "vfc/core/vfc_trig.hpp"

namespace vfc
{    // namespace vfc opened
    //-----------------------------------------------------------------------------
    /// calculates a geometric description of an ellipse from conic section
    /// parameters.
    /// general equitation of a conic section is: Ax2+Bxy+Cy2+Dx+Ey+F=0
    /// @dspec{502}     The SW component "vfc" shall convert given conic section parameters
    ///                 to ellipse parameters and store the ellipse parameters in the given
    ///                 ellipse parameter references and return the boolean "true" if the conversion
    ///                 is possible or return the boolean "false" it is not possible.
    /// @dsphinx{Conics Util - calcEllipseFromGeneralConic(), FUNC_SW_VFC_CONICS_UTILS_CALC_ELLIPSE_FROM_GENERAL_CONIC, closed, REQ_SW_VFC_CONIC_SECTION}
    /// @return false, if given conic does not fulfill ellipse constraints
    /// @author zvh2hi
    /// @ingroup vfc_group_geo_conics
    /// @tparam ValueType The type of the data that a conic section holds
    /// @param coeffA conic section coefficient A
    /// @param coeffB conic section coefficient B
    /// @param coeffC conic section coefficient C
    /// @param coeffD conic section coefficient D
    /// @param coeffE conic section coefficient E
    /// @param coeffF conic section coefficient F
    /// @param[out] ellipse center x
    /// @param[out] ellipse center y
    /// @param[out] ellipse semi-major axis
    /// @param[out] ellipse semi-minor axis
    /// @param[out] ellipse rotation angle [rad]
    /// @note The numerical accuracy can change for different input values and thus, no absolute error bounds can be guaranteed
    //-----------------------------------------------------------------------------
    template <class ValueType>
    bool calcEllipseFromGeneralConic
    (
        const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC, const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF,
        ValueType& xc,
        ValueType& yc,
        ValueType& a,
        ValueType& b,
        TRadian<ValueType>& theta
    );

    //-------------------------------------------------------------------------
    /// Specialisation of calcEllipseFromGeneralConic to switch between 64 and 32 bit calculation
    /// @dspecref{205}
    /// @dsphinx{Conics Util - calcEllipseFromGeneralConic() templated, FUNC_SW_VFC_CONICS_UTILS_CALC_ELLIPSE_FROM_GENERAL_CONIC_TEMPLATE, closed, REQ_SW_VFC_CONIC_SECTION}
    /// @tparam ValueType The type of the data that a conic section holds
    /// @tparam atan2_func atan function taking two data of type T and returning a TRadian<T>
    /// @param coeffA conic section coefficient A
    /// @param coeffB conic section coefficient B
    /// @param coeffC conic section coefficient C
    /// @param coeffD conic section coefficient D
    /// @param coeffE conic section coefficient E
    /// @param coeffF conic section coefficient F
    /// @param[out] ellipse center x
    /// @param[out] ellipse center y
    /// @param[out] ellipse semi-major axis
    /// @param[out] ellipse semi-minor axis
    /// @param[out] ellipse rotation angle [rad]
    /// @note The numerical accuracy can change for different input values and thus, no absolute error bounds can be guaranteed
    //-------------------------------------------------------------------------
    template <class ValueType, TRadian<ValueType>(atan2_func)(const ValueType&, const ValueType&)>
    bool calcEllipseFromGeneralConic
    (
        const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC, const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF,
        ValueType& xc,
        ValueType& yc,
        ValueType& a,
        ValueType& b,
        TRadian<ValueType>& theta
    );

    //-------------------------------------------------------------------------
    /// calculates general conic section coeffs from geometric ellipse
    /// description.
    /// @author zvh2hi
    /// @dspec{503}     The SW component "vfc" shall convert a given ellipse parameters to
    ///                 conic section parameters and store them in the given conic section
    ///                 parameter references.
    /// @dsphinx{Conics Util - calcGeneralConicFromEllipse(), FUNC_SW_VFC_CONICS_UTILS_CALC_GENERAL_CONIC_FROM_ELLIPSE, closed, REQ_SW_VFC_CONIC_SECTION}
    /// @ingroup vfc_group_geo_conics
    /// @tparam ValueType The type of the data that a conic section holds
    /// @param ellipse center x
    /// @param ellipse center y
    /// @param ellipse semi-major axis
    /// @param ellipse semi-minor axis
    /// @param ellipse rotation angle [rad]
    /// @param[out] coeffA conic section coefficient A
    /// @param[out] coeffB conic section coefficient B
    /// @param[out] coeffC conic section coefficient C
    /// @param[out] coeffD conic section coefficient D
    /// @param[out] coeffE conic section coefficient E
    /// @param[out] coeffF conic section coefficient F
    /// @note The numerical accuracy can change for different input values and thus, no absolute error bounds can be guaranteed
    //-------------------------------------------------------------------------
    template <class ValueType>
    void calcGeneralConicFromEllipse
    (
        const ValueType& xc,
        const ValueType& yc,
        const ValueType& a,
        const ValueType& b,
        const TRadian<ValueType>& theta,
        ValueType& coeffA, ValueType& coeffB, ValueType& coeffC, ValueType& coeffD, ValueType& coeffE, ValueType& coeffF
    );

    //-------------------------------------------------------------------------
    /// Specialisation of calcGeneralConicFromEllipse to switch between 64 and 32 bit calculation
    /// @dspecref{503}
    /// @dsphinx{Conics Util - calcGeneralConicFromEllipse() templated, FUNC_SW_VFC_CONICS_UTILS_CALC_GENERAL_CONIC_FROM_ELLIPSE_TEMPLATE, closed, REQ_SW_VFC_CONIC_SECTION}
    /// @tparam ValueType The type of the data that a conic section holds
    /// @tparam cos_func cos function taking a TRadian<ValueType> and returning a data of type ValueType
    /// @tparam sin_func sin function taking a TRadian<ValueType> and returning a data of type ValueType
    /// @param ellipse center x
    /// @param ellipse center y
    /// @param ellipse semi-major axis
    /// @param ellipse semi-minor axis
    /// @param ellipse rotation angle [rad]
    /// @param[out] coeffA conic section coefficient A
    /// @param[out] coeffB conic section coefficient B
    /// @param[out] coeffC conic section coefficient C
    /// @param[out] coeffD conic section coefficient D
    /// @param[out] coeffE conic section coefficient E
    /// @param[out] coeffF conic section coefficient F
    /// @note The numerical accuracy can change for different input values and thus, no absolute error bounds can be guaranteed
    //-------------------------------------------------------------------------
    template <class ValueType, ValueType(cos_func)(const TRadian<ValueType>&), ValueType(sin_func)(const TRadian<ValueType>&)>
    void calcGeneralConicFromEllipse
    (
        const ValueType& xc,
        const ValueType& yc,
        const ValueType& a,
        const ValueType& b,
        const TRadian<ValueType>& theta,
        ValueType& coeffA, ValueType& coeffB, ValueType& coeffC, ValueType& coeffD, ValueType& coeffE, ValueType& coeffF
    );

    //-------------------------------------------------------------------------
    /// calculates axis-aligned bounding box (AABB) from arbitrary rotated
    /// ellipse with conic section coeff E(A,B,C,D,E,F).
    /// general equitation of a conic section is: Ax2+Bxy+Cy2+Dx+Ey+F=0
    /// @dspec{878}     The SW component "vfc" shall calculate an axis-aligned bounding box
    ///                 from given conic section parameters and store the min and max coordinates
    ///                 of the bounding box in the given references and return the boolean value "true"
    ///                 if the conic section parameters are describing an ellipse otherwise it shall
    ///                 return the boolean value "false".
    /// @dsphinx{Conics Util - calcAABBFromGeneralConicEllipse(), FUNC_SW_VFC_CONICS_UTILS_CALC_AABB_FROM_GENERAL_CONIC_ELLIPSE, closed, REQ_SW_VFC_CONIC_SECTION}
    /// @return false, if given conic does not fulfill ellipse constraints
    /// @author zvh2hi
    /// @ingroup vfc_group_geo_conics
    /// @tparam ValueType The type of the data that a conic section holds
    /// @param coeffA conic section coefficient A
    /// @param coeffB conic section coefficient B
    /// @param coeffC conic section coefficient C
    /// @param coeffD conic section coefficient D
    /// @param coeffE conic section coefficient E
    /// @param coeffF conic section coefficient F
    /// @param[out] minx of aabb
    /// @param[out] miny of aabb
    /// @param[out] maxx of aabb
    /// @param[out] maxx of aabb
    /// @note The numerical accuracy can change for different input values and thus, no absolute error bounds can be guaranteed
    //-------------------------------------------------------------------------
    template <class ValueType>
    bool calcAABBFromGeneralConicEllipse
    (
        const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC, const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF,
        ValueType&     minx,
        ValueType&     miny,
        ValueType&     maxx,
        ValueType&     maxy
     );

    //-------------------------------------------------------------------------
    /// calculates axis-aligned bounding box (AABB) from arbitrary rotated
    /// ellipse E(cx,cy,a,b,phi).
    /// @author zvh2hi
    /// @dspec{879}     The SW component "vfc" shall calculate an axis-aligned bounding box
    ///                 from given ellipse parameters and store the min and max coordinates of
    ///                 the bounding box in the given references.
    /// @dsphinx{Conics Util - calcAABBFromEllipse(), FUNC_SW_VFC_CONICS_UTILS_CALC_AABB_FROM_ELLIPSE, closed, REQ_SW_VFC_CONIC_SECTION}
    /// @ingroup vfc_group_geo_conics
    /// @tparam ValueType The type of the data that an ellipse holds
    /// @param ellipse center x
    /// @param ellipse center y
    /// @param ellipse semi-major axis
    /// @param ellipse semi-minor axis
    /// @param ellipse rotation angle [rad]
    /// @param[out] minx of aabb
    /// @param[out] miny of aabb
    /// @param[out] maxx of aabb
    /// @param[out] maxx of aabb
    /// @note The numerical accuracy can change for different input values and thus, no absolute error bounds can be guaranteed
    //-------------------------------------------------------------------------
    template <class ValueType>
    void calcAABBFromEllipse
    (
        const ValueType&        cx,
        const ValueType&        cy,
        const ValueType&        a,
        const ValueType&        b,
        const TRadian<ValueType>&  theta_rad,
        ValueType&     minx,
        ValueType&     miny,
        ValueType&     maxx,
        ValueType&     maxy
     );

    //-------------------------------------------------------------------------
    /// Specialisation of calcGeneralConicFromEllipse to switch between 64 and 32 bit calculation
    /// @dspecref{879}
    /// @dsphinx{Conics Util - calcAABBFromEllipse() templated, FUNC_SW_VFC_CONICS_UTILS_CALC_AABB_FROM_ELLIPSE_TEMPLATE, closed, REQ_SW_VFC_CONIC_SECTION}
    /// @tparam ValueType The type of the data that an ellipse holds
    /// @tparam cos_func cos function taking  a TRadian<ValueType> and returning a data of type ValueType
    /// @tparam sin_func sin function taking  a TRadian<ValueType> and returning a data of type ValueType
    /// @param ellipse center x
    /// @param ellipse center y
    /// @param ellipse semi-major axis
    /// @param ellipse semi-minor axis
    /// @param ellipse rotation angle [rad]
    /// @param[out] minx of aabb
    /// @param[out] miny of aabb
    /// @param[out] maxx of aabb
    /// @param[out] maxx of aabb
    /// @note The numerical accuracy can change for different input values and thus, no absolute error bounds can be guaranteed
    //-------------------------------------------------------------------------
    template <class ValueType, ValueType(cos_func)(const TRadian<ValueType>&), ValueType(sin_func)(const TRadian<ValueType>&)>
    void calcAABBFromEllipse
    (
        const ValueType&        cx,
        const ValueType&        cy,
        const ValueType&        a,
        const ValueType&        b,
        const TRadian<ValueType>&  theta_rad,
        ValueType&     minx,
        ValueType&     miny,
        ValueType&     maxx,
        ValueType&     maxy
    );

#ifdef VFC_ENABLE_QM_MATH
    // Non qualified functions for ASIL moved to separate namespace
    namespace only_qm {
        //-----------------------------------------------------------------------------
        /// calcEllipseFromGeneralConic for 64 bit calculation
        /// @dspecref{502}
        /// @dsphinx{Conics Util - calcEllipseFromGeneralConic() QM Math, FUNC_SW_VFC_CONICS_UTILS_CALC_ELLIPSE_FROM_GENERAL_CONIC_QM, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @tparam ValueType The type of the data that a conic section holds
        /// @param coeffA conic section coefficient A
        /// @param coeffB conic section coefficient B
        /// @param coeffC conic section coefficient C
        /// @param coeffD conic section coefficient D
        /// @param coeffE conic section coefficient E
        /// @param coeffF conic section coefficient F
        /// @param[out] ellipse center x
        /// @param[out] ellipse center y
        /// @param[out] ellipse semi-major axis
        /// @param[out] ellipse semi-minor axis
        /// @param[out] ellipse rotation angle [rad]
        /// @note The numerical accuracy can change for different input values and thus, no absolute error bounds can be guaranteed
        //-----------------------------------------------------------------------------
        template <class ValueType>
        bool calcEllipseFromGeneralConic
        (
            const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC, const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF,
            ValueType& xc,
            ValueType& yc,
            ValueType& a,
            ValueType& b,
            TRadian<ValueType>& theta
        );

        //-----------------------------------------------------------------------------
        /// calcGeneralConicFromEllipse for 64 bit calculation
        /// @dspecref{503}
        /// @dsphinx{Conics Util - calcGeneralConicFromEllipse() QM Math, FUNC_SW_VFC_CONICS_UTILS_CALC_GENERAL_CONIC_FROM_ELLIPSE_QM, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @tparam ValueType The type of the data that a conic section holds
        /// @param ellipse center x
        /// @param ellipse center y
        /// @param ellipse semi-major axis
        /// @param ellipse semi-minor axis
        /// @param ellipse rotation angle [rad]
        /// @param[out] coeffA conic section coefficient A
        /// @param[out] coeffB conic section coefficient B
        /// @param[out] coeffC conic section coefficient C
        /// @param[out] coeffD conic section coefficient D
        /// @param[out] coeffE conic section coefficient E
        /// @param[out] coeffF conic section coefficient F
        /// @note The numerical accuracy can change for different input values and thus, no absolute error bounds can be guaranteed
        //-----------------------------------------------------------------------------
        template <class ValueType>
        void calcGeneralConicFromEllipse
        (
            const ValueType& xc,
            const ValueType& yc,
            const ValueType& a,
            const ValueType& b,
            const TRadian<ValueType>& theta,
            ValueType& coeffA, ValueType& coeffB, ValueType& coeffC, ValueType& coeffD, ValueType& coeffE, ValueType& coeffF
        );

        //-----------------------------------------------------------------------------
        /// calcAABBFromGeneralConicEllipse for 64 bit calculation
        /// @dspecref{878}
        /// @dsphinx{Conics Util - calcAABBFromGeneralConicEllipse() QM Math, FUNC_SW_VFC_CONICS_UTILS_CALC_AABB_FROM_GENERAL_CONIC_ELLIPSE_QM, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @tparam ValueType The type of the data that a conic section holds
        /// @param coeffA conic section coefficient A
        /// @param coeffB conic section coefficient B
        /// @param coeffC conic section coefficient C
        /// @param coeffD conic section coefficient D
        /// @param coeffE conic section coefficient E
        /// @param coeffF conic section coefficient F
        /// @param[out] minx of aabb
        /// @param[out] miny of aabb
        /// @param[out] maxx of aabb
        /// @param[out] maxx of aabb
        /// @note The numerical accuracy can change for different input values and thus, no absolute error bounds can be guaranteed
        //-----------------------------------------------------------------------------
        template <class ValueType>
        bool calcAABBFromGeneralConicEllipse
        (
            const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC, const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF,
            ValueType&     minx,
            ValueType&     miny,
            ValueType&     maxx,
            ValueType&     maxy
        );

        //-----------------------------------------------------------------------------
        /// calcAABBFromEllipse for 64 bit calculation
        /// @dspecref{879}
        /// @dsphinx{Conics Util - calcAABBFromEllipse() QM Math, FUNC_SW_VFC_CONICS_UTILS_CALC_AABB_FROM_ELLIPSE_QM, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @tparam ValueType The type of the data that a conic section holds
        /// @param ellipse center x
        /// @param ellipse center y
        /// @param ellipse semi-major axis
        /// @param ellipse semi-minor axis
        /// @param ellipse rotation angle [rad]
        /// @param[out] minx of aabb
        /// @param[out] miny of aabb
        /// @param[out] maxx of aabb
        /// @param[out] maxx of aabb
        /// @note The numerical accuracy can change for different input values and thus, no absolute error bounds can be guaranteed
        //-----------------------------------------------------------------------------
        template <class ValueType>
        void calcAABBFromEllipse
        (
            const ValueType&        cx,
            const ValueType&        cy,
            const ValueType&        a,
            const ValueType&        b,
            const TRadian<ValueType>&  theta_rad,
            ValueType&                 minx,
            ValueType&                 miny,
            ValueType&                 maxx,
            ValueType&                 maxy
        );
    }
#endif
}    // namespace vfc closed

#include "vfc/geo/vfc_conics_util.inl"

#endif //VFC_CONICS_UTIL_HPP_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_conics_util.hpp  $
Revision 1.8 2007/07/23 09:39:22MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
- doxygen grouping (mantis1744)
- added documentation
Revision 1.7 2006/11/16 14:41:20CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.6 2005/11/10 17:51:58CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed docu
Revision 1.5 2005/11/07 16:35:43CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed projectname to vfc/geo
Revision 1.4 2005/11/03 09:52:51CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-added documentation
Revision 1.3 2005/11/02 15:13:17CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-fixed documentation and interface
Revision 1.2 2005/11/02 14:59:40CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-fixed interface inconsistency
********************************************************************/
