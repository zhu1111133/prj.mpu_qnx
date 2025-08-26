//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/core/promise.hpp
/// @brief     Mock implementation of ara::core::promise
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef PROMISE_HPP_INCLUDED
#define PROMISE_HPP_INCLUDED

#include "future.hpp"

namespace ara
{
namespace core
{
/// @brief: Stub implementation of ara::core::Promise type
// Note: This type is not implemented using gmocks because usage of Future
// type involved usage of copy and move operations of objects which is not
// allowed by the gmock objects
template <class _T> class Promise
{
public:
    Promise()
    {
        m_future.setValid(false);
    }
    void set_value(const _T& value)
    {
        m_output = value;
        m_future.set_value(m_output);
    }
    void set_exception()
    {
        m_future.set_exception();
    }
    Future<_T> get_future()
    {
        m_future.setValid(true);
        return m_future;
    }

protected:
    _T         m_output;
    Future<_T> m_future;
};

}  // namespace core
}  // namespace ara

#endif  // PROMISE_HPP_INCLUDED
