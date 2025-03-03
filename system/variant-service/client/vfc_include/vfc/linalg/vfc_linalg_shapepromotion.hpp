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
///     $Source: vfc_linalg_shapepromotion.hpp $
///     $Revision: 1.3 $
///     $Author: vmr1kor $
///     $Date: 2008/08/12 12:23:13MESZ $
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

#ifndef VFC_LINALG_SHAPEPROMOTION_HPP_INCLUDED
#define VFC_LINALG_SHAPEPROMOTION_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_static_assert.hpp"

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //=====================================================================
        // TStaticRectangle
        //---------------------------------------------------------------------
        /// Generic shape class used by Static matrixs/vectors & 1D/2D Expressions
        /// @tparam RowValue      Number of rows
        /// @tparam ColValue      Number of columns
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        template <vfc::int32_t RowValue, vfc::int32_t ColValue>
        struct TStaticRectangle
        {
            enum {
                NbRows = RowValue,
            };
            enum {
                NbColumns = ColValue,
            };
        };

        //=====================================================================
        // CDynamicRectangle
        //---------------------------------------------------------------------
        /// Generic shape class used by dynamic matrices/vectors & 1D/2D Expressions
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        struct CDynamicRectangle
        {
            enum {
                NbRows = 0,
            };

            enum {
                NbColumns = 0,
            };
        };

        //=====================================================================
        // TBinaryShapePromotion
        //---------------------------------------------------------------------
        /// Class used by operators that require both the operands to have same Dimensions
        /// @tparam Shape1Type     Shape type (unused)
        /// @tparam Shape2Type     Shape type (unused)
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        template <class Shape1Type, class Shape2Type>
        struct TBinaryShapePromotion
        {
            using type = CDynamicRectangle;
        };

        //=====================================================================
        // TBinaryShapePromotion
        //---------------------------------------------------------------------
        /// Specialization for static matrixs/vectors & 1D/2D Expressions
        /// used by operators that require both the operands to have same Dimensions
        /// @tparam Row1Value      Number of rows
        /// @tparam Col1Value      Number of columns
        /// @tparam Row2Value      Number of rows
        /// @tparam Col2Value      Number of columns
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        template <vfc::int32_t Row1Value, vfc::int32_t Col1Value,
            vfc::int32_t Row2Value, vfc::int32_t Col2Value>
        struct TBinaryShapePromotion<TStaticRectangle<Row1Value, Col1Value>,
            TStaticRectangle<Row2Value, Col2Value> >
        {
            VFC_STATIC_ASSERT((Row1Value == Row2Value) && (Col1Value == Col2Value));
            using type = TStaticRectangle<Row1Value, Col1Value>;
        };

        //=====================================================================
        // TTransposeMatrixShapePromotion
        //---------------------------------------------------------------------
        /// Used by transpose functions
        /// interchanges row number and column numbers of a matrix
        /// @tparam ShapeType     Shape type (unused)
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        template<class ShapeType>
        struct TTransposeMatrixShapePromotion
        {
            using shape_type = vfc::linalg::CDynamicRectangle;
        };

        //=====================================================================
        // TTransposeMatrixShapePromotion
        //---------------------------------------------------------------------
        /// Static specialization used for transpose functions
        /// interchanges row number and column numbers of a matrix
        /// @tparam RowValue      Number of rows
        /// @tparam ColValue      Number of columns
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        template<vfc::int32_t RowValue, vfc::int32_t ColValue>
        struct TTransposeMatrixShapePromotion<vfc::linalg::TStaticRectangle<RowValue, ColValue> >
        {
            using shape_type = vfc::linalg::TStaticRectangle<ColValue, RowValue>;
        };

        //=====================================================================
        // TMulShapePromotion
        //---------------------------------------------------------------------
        /// Used while multiplying 2D Expressions
        /// @tparam Shape1Type     Shape type (unused)
        /// @tparam Shape2Type     Shape type (unused)
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        template <class Shape1Type, class Shape2Type>
        struct TMulShapePromotion
        {
            using type = CDynamicRectangle;
        };

        //=====================================================================
        // TMulShapePromotion
        //---------------------------------------------------------------------
        /// Used while multiplying 2D Expressions
        /// For static operands
        /// @tparam Row1Value      Number of rows
        /// @tparam Col1Value      Number of columns
        /// @tparam Row2Value      Number of rows
        /// @tparam Col2Value      Number of columns
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        template <vfc::int32_t Row1Value, vfc::int32_t Col1Value, vfc::int32_t Row2Value, vfc::int32_t Col2Value>
        struct TMulShapePromotion<TStaticRectangle<Row1Value, Col1Value>,
            TStaticRectangle<Row2Value, Col2Value> >
        {
            VFC_STATIC_ASSERT(Col1Value == Row2Value);
            using type = TStaticRectangle<Row1Value, Col2Value>;
        };

        //=====================================================================
        // TVectorDyadProductShapePromotion
        //---------------------------------------------------------------------
        /// Used by dyad function
        /// Sets the resultant Matrix dimension based on input vectors
        /// @tparam Shape1Type     Shape type (unused)
        /// @tparam Shape2Type     Shape type (unused)
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        template <class Shape1Type, class Shape2Type>
        struct TVectorDyadProductShapePromotion
        {
            using type = CDynamicRectangle;
        };

        //=====================================================================
        // TVectorDyadProductShapePromotion
        //---------------------------------------------------------------------
        /// Used by dyad function (Template Specialization)
        /// Sets the resultant Matrix dimension based on input vectors
        /// @tparam Row1Value      No of rows
        /// @tparam Row2Value      No of rows
        /// @author  dkn2kor
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        template <vfc::int32_t Row1Value, vfc::int32_t Row2Value>
        struct TVectorDyadProductShapePromotion<TStaticRectangle<Row1Value, 1>,
            TStaticRectangle<Row2Value, 1> >
        {

            using type = TStaticRectangle<Row1Value, Row2Value>;
        };

        //=====================================================================
        // TExp2D1DMulShapePromotion
        //---------------------------------------------------------------------
        /// Shape promotion while performing 2D * 1D
        /// @tparam Shape1Type     Shape type (unused)
        /// @tparam Shape2Type     Shape type (unused)
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        template <class Shape1Type, class Shape2Type>
        struct TExp2D1DMulShapePromotion
        {
            using type = CDynamicRectangle;
        };

        //=====================================================================
        // TExp2D1DMulShapePromotion
        //---------------------------------------------------------------------
        /// TExp2D1DMulShapePromotion class specialization
        /// @tparam Row1Value      Number of rows
        /// @tparam Col1Value      Number of columns
        /// @tparam Row2Value      Number of rows
        /// @author  jat2hi
        /// @ingroup vfc_group_linalg
        /// $Source: vfc_linalg_shapepromotion.hpp $
        //=====================================================================
        template <vfc::int32_t Row1Value, vfc::int32_t Col1Value,
            vfc::int32_t Row2Value>
        struct TExp2D1DMulShapePromotion<TStaticRectangle<Row1Value, Col1Value>,
            TStaticRectangle<Row2Value, 1> >
        {
            VFC_STATIC_ASSERT((Col1Value == Row2Value) );
            using type = TStaticRectangle<Row1Value, 1>;
        };

    }   // namespace linalg closed

}   // namespace vfc closed


#endif //VFC_LINALG_SHAPEPROMOTION_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_shapepromotion.hpp  $
//  Revision 1.3 2008/08/12 12:23:13MESZ vmr1kor
//  - missing function template ( TVectorDyadProductShapePromotion) added . (mantis :- 2275)
//  Revision 1.2 2008/07/31 14:08:45IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.1 2007/05/09 13:51:25IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
