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
///     $Source: vfc_container_hash_support.hpp $
///     $Revision: 1.1 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2014/05/09 16:04:13MESZ $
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

#ifndef VFC_CONTAINER_HASH_SUPPORT_HPP_INCLUDED
#define VFC_CONTAINER_HASH_SUPPORT_HPP_INCLUDED

#include "vfc/core/vfc_hash.hpp"

#include "vfc/core/vfc_types.hpp"

#include "vfc/container/vfc_carray.hpp"
#include "vfc/container/vfc_fixedvector.hpp"
#include "vfc/container/vfc_fixedlist.hpp"
#include "vfc/container/vfc_fixedcircularbuffer.hpp"
#include "vfc/container/vfc_fixedmap.hpp"

namespace vfc
{

    //=========================================================================
    // Hash function specializations for vfc types and vfc container classes.
    //=========================================================================

    // vfc types specializations
    //-------------------------------------------------------------------------
    //  for vfc/container

    namespace intern
    {
        //=========================================================================
        // hashValue(TCArray<ValueType, CapacityValue>)
        //-------------------------------------------------------------------------
        /// Calculation of the hash value for TCArray<ValueType, CapacityValue>.
        /// @tparam ValueType       value type of container
        /// @tparam CapacityValue   capacity value type of container
        /// @param f_val            TCArray for which the hash shall be computed
        /// @return                 hash value of type hash_type
        //=========================================================================
        template<class ValueType, vfc::int32_t CapacityValue>
        hash_type hashValue(const vfc::TCArray<ValueType, CapacityValue>& f_val)
        {
            const vfc::intern::TGenericContainerHash<vfc::TCArray<ValueType, CapacityValue> > l_gch;
            return l_gch(f_val);
        }

        //=========================================================================
        // hashValue(TFixedVector<ValueType, CapacityValue>)
        //-------------------------------------------------------------------------
        /// Calculation of the hash value for TFixedVector<ValueType, CapacityValue>.
        /// @tparam ValueType       value type of container
        /// @tparam CapacityValue   capacity value type of container
        /// @param f_val            TFixedVector for which the hash shall be computed
        /// @return                 hash value of type hash_type
        //=========================================================================
        template<class ValueType, vfc::int32_t CapacityValue>
        hash_type hashValue(const vfc::TFixedVector<ValueType, CapacityValue>& f_val)
        {
            const vfc::intern::TGenericContainerHash<vfc::TFixedVector<ValueType, CapacityValue> > l_gch;
            return l_gch(f_val);
        }

        //=========================================================================
        // hashValue(TFixedList<ValueType, SizeValue>)
        //-------------------------------------------------------------------------
        /// Calculation of the hash value for TFixedList<ValueType, SizeValue>.
        /// @tparam ValueType       value type of container
        /// @tparam CapacityValue   capacity value type of container
        /// @param f_val            TFixedList for which the hash shall be computed
        /// @return                 hash value of type hash_type
        //=========================================================================
        template<class ValueType, vfc::int32_t CapacityValue>
        hash_type hashValue(const vfc::TFixedList<ValueType, CapacityValue>& f_val)
        {
            const vfc::intern::TGenericContainerHash<vfc::TFixedList<ValueType, CapacityValue> > l_gch;
            return l_gch(f_val);
        }

        //=========================================================================
        // hashValue(TFixedCircularBuffer<ValueType, CapacityValue>)
        //-------------------------------------------------------------------------
        /// Calculation of the hash value for TFixedCircularBuffer<ValueType, CapacityValue>.
        /// @tparam ValueType       value type of container
        /// @tparam CapacityValue   capacity value type of container
        /// @param f_val            TFixedCircularBuffer for which the hash shall be computed
        /// @return                 hash value of type hash_type
        //=========================================================================
        template<class ValueType, vfc::int32_t CapacityValue>
        hash_type hashValue(const vfc::TFixedCircularBuffer<ValueType, CapacityValue>& f_val)
        {
            const vfc::intern::TGenericContainerHash<vfc::TFixedCircularBuffer<ValueType, CapacityValue> > l_gch;
            return l_gch(f_val);
        }

        //=========================================================================
        // hashValue(TFixedMap<KeyType, ValueType, CapacityValue>)
        //-------------------------------------------------------------------------
        /// Calculation of the hash value for TFixedMap<KeyType, ValueType, CapacityValue>.
        /// @tparam KeyType         Key type of container
        /// @tparam ValueType       mapped value type of container
        /// @tparam CapacityValue   capacity value type of container
        /// @param f_val            TFixedMap for which the hash shall be computed
        /// @return                 hash value of type hash_type
        //=========================================================================
        template<class KeyType, class ValueType, vfc::int32_t CapacityValue>
        hash_type hashValue(const vfc::TFixedMap<KeyType, ValueType, CapacityValue>& f_val)
        {
            const vfc::intern::TGenericContainerHash<vfc::TFixedMap<KeyType, ValueType, CapacityValue> > l_gch;
            return l_gch(f_val);
        }
    }

    //=========================================================================
    // THash<TCArray>
    //-------------------------------------------------------------------------
    /// @dspec{1856}            The SW component "vfc" shall compute and return the hash value 
    ///                         of a given CArray instance.
    /// @dsphinx{THash - Specialization for TCArray, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_C_ARRAY, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType       value type of container
    /// @tparam CapacityValue   capacity value type of container
    /// Specialization of a hash function object.
    //=========================================================================
    template<class ValueType, vfc::int32_t CapacityValue>
    struct THash<vfc::TCArray<ValueType, CapacityValue> >
    {
        using local_hash_type = vfc::TCArray<ValueType, CapacityValue>;

        /// @param f_val   value of local_hash_type (TCArray) to be hashed
        /// @return        hash value of type hash_type
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };

    //=========================================================================
    // THash<TFixedVector>
    //-------------------------------------------------------------------------
    /// @dspec{1857}            The SW component "vfc" shall compute and return the hash value 
    ///                         of a given Fixed vector instance.
    /// @dsphinx{THash - Specialization for TFixedVector, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_FIXED_VECTOR, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType       value type of container
    /// @tparam CapacityValue   capacity value type of container
    /// Specialization of a hash function object.
    //=========================================================================
    template<class ValueType, vfc::int32_t CapacityValue>
    struct THash<vfc::TFixedVector<ValueType, CapacityValue> >
    {
        using local_hash_type = vfc::TFixedVector<ValueType, CapacityValue>;

        /// @param f_val   value of local_hash_type (TFixedVector) to be hashed
        /// @return        hash value of type hash_type
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };


    //=========================================================================
    // THash<TFixedList>
    //-------------------------------------------------------------------------
    /// @dspec{1858}            The SW component "vfc" shall compute and return the hash value 
    ///                         of a given Fixed list instance.
    /// @dsphinx{THash - Specialization for TFixedList, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_FIXED_LIST, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType       value type of container
    /// @tparam CapacityValue   capacity value type of container
    /// Specialization of a hash function object.
    //=========================================================================
    template<class ValueType, vfc::int32_t CapacityValue>
    struct THash<vfc::TFixedList<ValueType, CapacityValue> >
    {
        using local_hash_type = vfc::TFixedList<ValueType, CapacityValue>;

        /// @param f_val   value of local_hash_type (TFixedLIst) to be hashed
        /// @return        hash value of type hash_type
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };

    //=========================================================================
    // THash<TFixedCircularBuffer>
    //-------------------------------------------------------------------------
    /// @dspec{1859}            The SW component "vfc" shall compute and return the hash value 
    ///                         of a given Fixed circular buffer instance.
    /// @dsphinx{THash - Specialization for TFixedCircularBuffer, FUNC_SW_VFC_HASH_SPECIALIZATION_FOR_FIXED_CIRCULAR_BUFFER, closed, REQ_SW_VFC_HASH}
    /// @tparam ValueType       value type of container
    /// @tparam CapacityValue   capacity value type of container
    /// Specialization of a hash function object.
    //=========================================================================
    template<class ValueType, vfc::int32_t CapacityValue>
    struct THash<vfc::TFixedCircularBuffer<ValueType, CapacityValue> >
    {
        using local_hash_type = vfc::TFixedCircularBuffer<ValueType, CapacityValue>;

        /// @param f_val   value of local_hash_type (TFixedCircularBuffer) to be hashed
        /// @return        hash value of type hash_type
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };

    //=========================================================================
    // THash<TFixedMap>
    //-------------------------------------------------------------------------
    /// @dspec{3130}            The SW component "vfc" shall compute and return the hash value
    ///                         of a given Fixed map instance.
    /// @tparam KeyType         key type of container
    /// @tparam ValueType       mapped value type of container
    /// @tparam CapacityValue   capacity value type of container
    /// Specialization of a hash function object.
    //=========================================================================
    template<class KeyType, class ValueType, vfc::int32_t CapacityValue>
    struct THash<vfc::TFixedMap<KeyType, ValueType, CapacityValue> >
    {
        using local_hash_type = vfc::TFixedMap<KeyType, ValueType, CapacityValue>;

        /// @param f_val   value of local_hash_type (TFixedMap) to be hashed
        /// @return        hash value of type hash_type
        vfc::hash_type operator()(const local_hash_type& f_val) const
        {
            return vfc::intern::hashValue(f_val);
        }
    };

}

#endif // VFC_CONTAINER_HASH_SUPPORT_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_container_hash_support.hpp  $
//  Revision 1.1 2014/05/09 16:04:13MESZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs2/appl_sw/versatile/pc_ivs2_vfc/devl/include/vfc/container/container.pj
//=============================================================================
