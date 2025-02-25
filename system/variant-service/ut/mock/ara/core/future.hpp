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
/// @file      tests/VRTE_UT/mocks/ara/core/future.hpp
/// @brief     Mock implementation of ara::core::future
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FUTURE_HPP_INCLUDED
#define FUTURE_HPP_INCLUDED

#include <chrono>
#include <future>

namespace ara
{
namespace core
{
/// @brief: Stub implementation of ara::core::Future type
// Note: This type is not implemented using gmocks because usage of Future
// type involved usage of copy and move operations of objects which is not
// allowed by the gmock objects

enum class future_status : uint8_t
{
    kReady = 1,
    kTimeout,
};

template <class _T> class Future
{
public:
    Future()
    {
        m_hasException = false;
        m_isValid      = false;
    }
    void set_value(_T value)
    {
        m_output = value;
    }
    void set_exception()
    {
        m_hasException = true;
    }
    bool valid()
    {
        return m_isValid;
    }
    void setValid(bool status)
    {
        m_isValid = status;
    }
    _T get()
    {
        /// @TODO: add exception handling
        return m_output;
    }

    template <typename Rep, typename Period>
    ara::core::future_status wait_for(std::chrono::duration<Rep, Period> const& /*timeout*/) const
    {
        
        if (m_hasException)
        {
            return future_status::kTimeout;
        }
        else
        {
            return future_status::kReady;
        }
    }

protected:
    _T   m_output;
    bool m_hasException;
    bool m_isValid;
};

}  // namespace core
}  // namespace ara

#endif  // FUTURE_HPP_INCLUDED
