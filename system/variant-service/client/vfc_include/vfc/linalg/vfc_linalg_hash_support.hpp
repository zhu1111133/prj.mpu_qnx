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
//       Projectname: vfc
//          Synopsis:
//  Target system(s): cross platform
//       Compiler(s): c++ std
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: Thomas Jaeger
//  Department: CC-DA/EPV2
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_linalg_hash_support.hpp $
///     $Revision: 1.1 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2014/05/09 16:03:56MESZ $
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

#ifndef VFC_LINALG_HASH_SUPPORT_HPP_INCLUDED
#define VFC_LINALG_HASH_SUPPORT_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

#include "vfc/core/vfc_hash.hpp"

#include "vfc/linalg/vfc_linalg_vectorn.hpp"
#include "vfc/linalg/vfc_linalg_vector2.hpp"
#include "vfc/linalg/vfc_linalg_vector3.hpp"
#include "vfc/linalg/vfc_linalg_vector4.hpp"

#include "vfc/linalg/vfc_linalg_matrixmn.hpp"
#include "vfc/linalg/vfc_linalg_matrix22.hpp"
#include "vfc/linalg/vfc_linalg_matrix33.hpp"
#include "vfc/linalg/vfc_linalg_matrix44.hpp"


namespace vfc
{

    //=========================================================================
    // vfc types specializations
    //-------------------------------------------------------------------------
    //  for vfc/linalg
    //=========================================================================
    namespace intern
    {
        template<class ValueType, vfc::int32_t RowValue>
        hash_type hashValue(const vfc::linalg::TVectorN<ValueType, RowValue>& f_val)
        {
            const vfc::intern::TGenericContainerHash<vfc::linalg::TVectorN<ValueType, RowValue> > l_gch;
            return l_gch(f_val);
        }

        template<class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
        hash_type hashValue(const vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>& f_val)
        {
            const vfc::intern::TGenericContainerHash<vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue> > l_gch;
            return l_gch(f_val);
        }

    }

    //=========================================================================
    // THash<TVectorN>
    //-------------------------------------------------------------------------
    /// Specialisation of a hash function object.
    /// @dspec{1609}     The SW component "vfc" shall compute and return the hash value of an given linalg vector instance.
    /// @dsphinx{THash - Specialization for TVectorN, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_VECTORN, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType Data type of a vector
    /// @tparam RowValue Number of rows in a vector
    //=========================================================================
    template<class ValueType, vfc::int32_t RowValue>
    struct THash<vfc::linalg::TVectorN<ValueType, RowValue> >
    {
        using local_hash_type = vfc::linalg::TVectorN<ValueType, RowValue>;

        /// @param f_val Reference of to hashed object
        /// @return calculated hash value
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };

    //=========================================================================
    // THash<TVector2>
    //-------------------------------------------------------------------------
    /// Specialisation of a hash function object.
    /// @dspec{1606}     The SW component "vfc" shall compute and return the hash value of an given vector2 instance.
    /// @dsphinx{THash - Specialization for TVector2, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_VECTOR2, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType Data type of a vector with 2 rows
    //=========================================================================
    template<class ValueType>
    struct THash<vfc::linalg::TVector2<ValueType> >
    {
        using local_hash_type = vfc::linalg::TVector2<ValueType>;

        /// @param f_val Reference of to hashed object
        /// @return calculated hash value
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };
    //=========================================================================
    // THash<TVector3>
    //-------------------------------------------------------------------------
    /// Specialisation of a hash function object.
    /// @dspec{1607}     The SW component "vfc" shall compute and return the hash value of an given vector3 instance.
    /// @dsphinx{THash - Specialization for TVector3, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_VECTOR3, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType Data type of a vector with 3 rows
    //=========================================================================
    template<class ValueType>
    struct THash<vfc::linalg::TVector3<ValueType> >
    {
        using local_hash_type = vfc::linalg::TVector3<ValueType>;

        /// @param f_val Reference of to hashed object
        /// @return calculated hash value
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };
    //=========================================================================
    // THash<TVector4>
    //-------------------------------------------------------------------------
    /// Specialisation of a hash function object.
    /// @dspec{1608}     The SW component "vfc" shall compute and return the hash value of an given vector4 instance.
    /// @dsphinx{THash - Specialization for TVector4, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_VECTOR4, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType Data type of a vector with 4 rows
    //=========================================================================
    template<class ValueType>
    struct THash<vfc::linalg::TVector4<ValueType> >
    {
        using local_hash_type = vfc::linalg::TVector4<ValueType>;

        /// @param f_val Reference of to hashed object
        /// @return calculated hash value
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };


    //=========================================================================
    // THash<TMatrixMN>
    //-------------------------------------------------------------------------
    /// Specialisation of a hash function object.
    /// @dspec{1610}     The SW component "vfc" shall compute and return the hash value of an given matrixmn instance.
    /// @dsphinx{THash - Specialization for TMatrixMN, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_MATRIXMN, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType Data type of a matrix
    /// @tparam RowValue Number of rows in a matrix
    /// @tparam ColValue Number of columns of a matrix
    //=========================================================================
    template<class ValueType, vfc::int32_t RowValue, vfc::int32_t ColValue>
    struct THash<vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue> >
    {
        using local_hash_type = vfc::linalg::TMatrixMN<ValueType, RowValue, ColValue>;

        /// @param f_val Reference of to hashed object
        /// @return calculated hash value
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };
    //=========================================================================
    // THash<TMatrix22>
    //-------------------------------------------------------------------------
    /// Specialisation of a hash function object.
    /// @dspec{1611}     The SW component "vfc" shall compute and return the hash value of an given matrix22 instance.
    /// @dsphinx{THash - Specialization for TMatrix22, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_MATRIX22, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType Data type of a matrix with 2 rows and 2 columns
    //=========================================================================
    template<class ValueType>
    struct THash<vfc::linalg::TMatrix22<ValueType> >
    {
        using local_hash_type = vfc::linalg::TMatrix22<ValueType>;

        /// @param f_val Reference of to hashed object
        /// @return calculated hash value
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };
    //=========================================================================
    // THash<TMatrix33>
    //-------------------------------------------------------------------------
    /// Specialisation of a hash function object.
    /// @dspec{1613}     The SW component "vfc" shall compute and return the hash value of an given matrix33 instance.
    /// @dsphinx{THash - Specialization for TMatrix33, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_MATRIX33, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType Data type of a matrix with 3 rows and 3 columns
    //=========================================================================
    template<class ValueType>
    struct THash<vfc::linalg::TMatrix33<ValueType> >
    {
        using local_hash_type = vfc::linalg::TMatrix33<ValueType>;

        /// @param f_val Reference of to hashed object
        /// @return calculated hash value
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };
    //=========================================================================
    // THash<TMatrix44>
    //-------------------------------------------------------------------------
    /// Specialisation of a hash function object.
    /// @dspec{1612}     The SW component "vfc" shall compute and return the hash value of an given matrix44 instance.
    /// @dsphinx{THash - Specialization for TMatrix44, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_MATRIX44, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType Data type of a matrix with 4 rows and 4 columns
    //=========================================================================
    template<class ValueType>
    struct THash<vfc::linalg::TMatrix44<ValueType> >
    {
        using local_hash_type = vfc::linalg::TMatrix44<ValueType>;

        /// @param f_val Reference of to hashed object
        /// @return calculated hash value
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };

}

#endif // VFC_LINALG_HASH_SUPPORT_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_hash_support.hpp  $
//  Revision 1.1 2014/05/09 16:03:56MESZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs2/appl_sw/versatile/pc_ivs2_vfc/devl/include/vfc/linalg/linalg.pj
//=============================================================================
