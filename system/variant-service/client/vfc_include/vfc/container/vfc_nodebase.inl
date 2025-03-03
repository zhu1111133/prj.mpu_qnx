//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorised copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc/container
//          Synopsis: Node classes for linked lists
//  Target system(s):
//       Compiler(s): c++ std conformal
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: hrp2lr
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_list.inl $
///     $Revision: 1.1 $
///     $Author: Hrenka Peter (CC-DA/ESI5) (HRP2LR) $
///     $Date: 2017/05/11 09:27:13MEZ $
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

#ifndef VFC_NODEBASE_INL_INCLUDED
#define VFC_NODEBASE_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"              //VFC_REQUIRE, VFC_ENSURE

///////////////////////////////////////////////////////////////////////////////////////////////
// TNodeBase implementation
///////////////////////////////////////////////////////////////////////////////////////////////

template<bool UsePointer>
inline
vfc::TNodeBase<UsePointer>::TNodeBase() : // PRQA S 2628 # Technical debt L2 id=00c187210e0a65aa4fb6-e1d23c4d9962a275
    Base_t()
{
}

template<bool UsePointer>
inline void
vfc::TNodeBase<UsePointer>::init(const CBaseInfo& f_baseInfo_r)
{
    Base_t::m_next_idx = f_baseInfo_r.getLinkTo(this);
    Base_t::m_prev_idx = f_baseInfo_r.getLinkTo(this);
}

template<bool UsePointer>
inline
typename vfc::TNodeBase<UsePointer>*
vfc::TNodeBase<UsePointer>::next(const CBaseInfo& f_baseInfo_r) const
{
    return static_cast<TNodeBase*>(f_baseInfo_r.getAddressOf(Base_t::m_next_idx)); // PRQA S 3103 # Technical debt L2 id=00c10a757468fbe94993-755271f44814f6ff
}

template<bool UsePointer>
inline void
vfc::TNodeBase<UsePointer>::setNext(const CBaseInfo& f_baseInfo_r,
    vfc::TNodeBase<UsePointer>* f_next)
{
    Base_t::m_next_idx = f_baseInfo_r.getLinkTo(f_next);
}

template<bool UsePointer>
inline
typename vfc::TNodeBase<UsePointer>*
vfc::TNodeBase<UsePointer>::prev(const CBaseInfo& f_baseInfo_r)  const
{
    return static_cast<TNodeBase*>(f_baseInfo_r.getAddressOf(Base_t::m_prev_idx)); // PRQA S 3103 # Technical debt L2 id=00c1a9c5d1700d274831-3b7b192bb317deb4
}

template<bool UsePointer>
inline void
vfc::TNodeBase<UsePointer>::setPrev(const CBaseInfo& f_baseInfo_r,
    vfc::TNodeBase<UsePointer>* f_prev)
{
    Base_t::m_prev_idx = f_baseInfo_r.getLinkTo(f_prev);
}


template<bool UsePointer>
inline
vfc::TNodeBase<UsePointer>*
vfc::TNodeBase<UsePointer>::linkNode(const CBaseInfo& f_baseInfo_r,
    TNodeBase<UsePointer>* f_node_p,
    TNodeBase<UsePointer>* f_prev_p,
    TNodeBase<UsePointer>* f_next_p)
{
    VFC_ENSURE2(f_node_p != f_prev_p, "Can not link node to itself as previous");
    VFC_ENSURE2(f_node_p != f_next_p, "Can not link node to itself as next");

    f_node_p->setPrev(f_baseInfo_r, f_prev_p);
    f_node_p->setNext(f_baseInfo_r, f_next_p);
    f_prev_p->setNext(f_baseInfo_r, f_node_p);
    f_next_p->setPrev(f_baseInfo_r, f_node_p);
    return f_node_p;
}


template<bool UsePointer>
inline
vfc::TNodeBase<UsePointer>*
vfc::TNodeBase<UsePointer>::unlinkNode(const CBaseInfo& f_baseInfo_r,
    TNodeBase<UsePointer>* f_prev_p, TNodeBase<UsePointer>* f_next_p)
{
    f_prev_p->setNext(f_baseInfo_r, f_next_p);
    f_next_p->setPrev(f_baseInfo_r, f_prev_p);
    return f_next_p;
}

template<bool UsePointer>
inline void
vfc::TNodeBase<UsePointer>::swapNodeBase(const CBaseInfo& f_baseInfo_r,
    TNodeBase<UsePointer>& f_node1_r, TNodeBase<UsePointer>& f_node2_r)
{
    TNodeBase<UsePointer>* temp_p = f_node1_r.prev(f_baseInfo_r);
    f_node1_r.setPrev(f_baseInfo_r, f_node2_r.prev(f_baseInfo_r));
    f_node2_r.setPrev(f_baseInfo_r, temp_p);
    temp_p = f_node1_r.next(f_baseInfo_r);
    f_node1_r.setNext(f_baseInfo_r, f_node2_r.next(f_baseInfo_r));
    f_node2_r.setNext(f_baseInfo_r, temp_p);
    f_node1_r.next(f_baseInfo_r)->setPrev(f_baseInfo_r, &f_node1_r);
    f_node1_r.prev(f_baseInfo_r)->setNext(f_baseInfo_r, &f_node1_r);
    f_node2_r.next(f_baseInfo_r)->setPrev(f_baseInfo_r, &f_node2_r);
    f_node2_r.prev(f_baseInfo_r)->setNext(f_baseInfo_r, &f_node2_r);
}

template<bool UsePointer>
inline void
vfc::TNodeBase<UsePointer>::relinkNodeBase(const CBaseInfo& f_baseInfo_r,
    TNodeBase<UsePointer>* f_pos_p, TNodeBase<UsePointer>* f_first_p,
    TNodeBase<UsePointer>* f_last_p)
{
    if(f_pos_p == f_first_p) // no relinking needed if f_pos_p == f_first_p
    {
        return;
    }
    TNodeBase<UsePointer>* l_prevToLastNode = f_last_p->prev(f_baseInfo_r);
    f_first_p->prev(f_baseInfo_r)->setNext(f_baseInfo_r, f_last_p);
    f_last_p->setPrev(f_baseInfo_r, f_first_p->prev(f_baseInfo_r));

    //relink in the current list
    f_first_p->setPrev(f_baseInfo_r, f_pos_p->prev(f_baseInfo_r));
    l_prevToLastNode->setNext(f_baseInfo_r, f_pos_p);

    f_pos_p->prev(f_baseInfo_r)->setNext(f_baseInfo_r, f_first_p);
    f_pos_p->setPrev(f_baseInfo_r, l_prevToLastNode);
}

#endif //VFC_NODEBASE_INL_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_nodebase.inl  $
//=============================================================================


