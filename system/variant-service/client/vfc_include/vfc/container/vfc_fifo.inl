//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2007 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorised copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc
//          Synopsis:
//  Target system(s):
//       Compiler(s): c++ std conformal
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: vmr1kor
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_fifo.inl $
///     $Revision: 1.7 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2016/01/28 14:52:13MEZ $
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

#ifndef VFC_FIFO_INL_INCLUDED
#define VFC_FIFO_INL_INCLUDED

#include "vfc/core/vfc_types.hpp"   // used for int32_t
#include "vfc/core/vfc_assert.hpp"  // used for VFC_ASSERT()
#include "vfc/core/vfc_algorithm.hpp"  // used for contiguous_copy_n()

template<class ValueType, vfc::int32_t CapacityValue>
inline
vfc::TFifo<ValueType, CapacityValue>::TFifo() :
    m_data(),
    m_write_pos(0),
    m_read_pos(0)
{
}

template<class ValueType, vfc::int32_t CapacityValue>
inline
auto vfc::TFifo<ValueType, CapacityValue>::getCurrentAndNextWritePosition() const 
-> vfc::TPair<vfc::uint32_t,vfc::uint32_t>
{
    vfc::uint32_t l_write_pos = m_write_pos.load(vfc::MemoryOrderRelaxed);
    vfc::uint32_t l_next_write_pos = l_write_pos + 1U;
    if (static_cast<uint32_t>(InternalFifoSize) == l_next_write_pos) // wraparound
    {
        l_next_write_pos = 0U;
    }

    // buffer overflow detection
    if (l_next_write_pos == m_read_pos.load(vfc::MemoryOrderAcquire))
    {
        // in this case set both to the same value
        l_write_pos = l_next_write_pos;
    }
    return vfc::TPair<vfc::uint32_t,vfc::uint32_t>(l_write_pos, l_next_write_pos);
}

template<class ValueType, vfc::int32_t CapacityValue>
inline
bool vfc::TFifo<ValueType, CapacityValue>::push(const value_type& f_param_r)
{
    const vfc::TPair<vfc::uint32_t,vfc::uint32_t> positionPair = getCurrentAndNextWritePosition();
    const uint32_t l_write_pos = positionPair.first();
    const uint32_t l_next_write_pos = positionPair.second();
    if (l_write_pos==l_next_write_pos)
    {
        return false;
    }
    else
    {
        // assign the user data
        using idx_type = typename TCArray<value_type, InternalFifoSize>::size_type;
        m_data[static_cast<idx_type>(l_write_pos)] = f_param_r;

        //Assign m_write_p to next writable location
        m_write_pos.store(l_next_write_pos, vfc::MemoryOrderRelease);

        return true;
    }
}

template<class ValueType, vfc::int32_t CapacityValue>
inline
bool vfc::TFifo<ValueType, CapacityValue>::push(value_type&& f_param_r)
{
    const vfc::TPair<vfc::uint32_t,vfc::uint32_t> positionPair = getCurrentAndNextWritePosition();
    const uint32_t l_write_pos = positionPair.first();
    const uint32_t l_next_write_pos = positionPair.second();
    if (l_write_pos==l_next_write_pos)
    {
        return false;
    }
    else
    {
        // assign the user data
        using idx_type = typename TCArray<value_type, InternalFifoSize>::size_type;
        m_data[static_cast<idx_type>(l_write_pos)] = vfc::move(f_param_r);

        //Assign m_write_p to next writable location
        m_write_pos.store(l_next_write_pos, vfc::MemoryOrderRelease);

        return true;
    }
}

template<class ValueType, vfc::int32_t CapacityValue>
inline
bool vfc::TFifo<ValueType, CapacityValue>::empty() const
{
    return m_read_pos.load(vfc::MemoryOrderAcquire) == m_write_pos.load(vfc::MemoryOrderAcquire);
}

template<class ValueType, vfc::int32_t CapacityValue>
inline
bool vfc::TFifo<ValueType, CapacityValue>::pop(value_type& f_param_r)
{
    const uint32_t l_read_pos = m_read_pos.load(vfc::MemoryOrderRelaxed);
    const uint32_t l_write_pos = m_write_pos.load(vfc::MemoryOrderAcquire);

    // buffer empty detection
    if (l_read_pos == l_write_pos)
    {
        return false;
    }
    else
    {
        uint32_t l_next_read_pos = l_read_pos + 1U;
        if (static_cast<uint32_t>(InternalFifoSize) == l_next_read_pos) // wraparound
        {
            l_next_read_pos = 0U;
        }

        // assign the user data
        using idx_type = typename TCArray<value_type, InternalFifoSize>::size_type;
        using is_copy_constructible_type = typename vfc::bool_constant_t<vfc::TIsCopyConstructible<value_type>::value>::type;
        assignByCopyOrMove(f_param_r, m_data[static_cast<idx_type>(l_read_pos)], is_copy_constructible_type{});

        //Assign m_read_p to next readable location
        m_read_pos.store(l_next_read_pos, vfc::MemoryOrderRelease);

        return true;
    }
}

#endif //VFC_FIFO_INL_INCLUDED


