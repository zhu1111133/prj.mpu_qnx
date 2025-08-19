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

#include <ara/core/core_error_domain.h>
#include <ara/core/future_error_domain.h>
#include <ara/core/result.h>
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

enum class future_status : std::uint8_t
{
    kReady = 1,  ///< the shared state is ready
    kTimeout,    ///< the shared state did not become ready before the specified timeout has passed
};

template <typename _T, typename E = ErrorCode> class Future
{
    using R = Result<_T, E>;

public:
    Future()
    {
        m_hasException = false;
        m_isValid      = false;
        m_creationTime = std::chrono::system_clock::now();
    }
    void set_value(_T value)
    {
        m_output = R(value);
        setValid(true);
    }
    void set_error(E error)
    {
        m_output = R(error);
        setValid(true);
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

    template <typename Rep, typename Period> future_status wait_for(std::chrono::duration<Rep, Period> const&) const
    {
        // immediate timeout!!!
        if (m_isValid)
        {
            return m_future_status;
        }
        else
        {
            return future_status::kTimeout;
        }
    }
    void wait()
    {
        R::FromValue();
    }
    _T get()
    {
        /// @TODO: add exception handling
        return m_output.Value();
    }
    R GetResult() noexcept
    {
        return m_output;
    }
    void setResultToTimeOut()
    {
        m_future_status = future_status::kTimeout;
    }
    void setResultToError()
    {
        m_output = R::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0));
    }

protected:
    R                                                  m_output{_T()};
    bool                                               m_hasException{};
    bool                                               m_isValid{};
    std::chrono::time_point<std::chrono::system_clock> m_creationTime{};
    future_status                                      m_future_status{future_status::kReady};
};

template <typename E> class Future<void, E>
{
    using R = Result<void, E>;

public:
    Future()
    {
        m_hasException = false;
        m_isValid      = false;
        m_creationTime = std::chrono::system_clock::now();
    }
    void set_value()
    {
        R::FromValue();
        setValid(true);
    }
    void set_error(E error)
    {
        m_output = R(error);
        setValid(true);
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
    void wait()
    {
        R::FromValue();
    }

    template <typename Rep, typename Period> future_status wait_for(std::chrono::duration<Rep, Period> const&) const
    {
        // immediate timeout!!!
        if (m_isValid)
        {
            return future_status::kReady;
        }
        else
        {
            return future_status::kTimeout;
        }
    }

    Future<void, E> get()
    {
        /// @TODO: add exception handling
        return m_output;
    }
    R GetResult() noexcept
    {
        return R::FromValue();
    }

protected:
    R                                                  m_output{};
    bool                                               m_hasException{};
    bool                                               m_isValid{};
    std::chrono::time_point<std::chrono::system_clock> m_creationTime{};
};

}  // namespace core
}  // namespace ara

#endif  // FUTURE_HPP_INCLUDED
