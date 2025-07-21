//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/utl/observer_subject.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM_UCM_LIB_UTL__OBSERVER_SUBJECT_H_
#define UCMS_PLATFORM_UCM_LIB_UTL__OBSERVER_SUBJECT_H_

#include <mutex>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/fifo.h"
#include "ucm/lib/utl/observer_client.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <typename T, std::size_t S = 8>
class ObserverSubject final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_utl__ObserverSubject, CTor);
    FRIEND_TEST(TestUT__ucm_lib_utl__ObserverSubject, Add);
    FRIEND_TEST(TestUT__ucm_lib_utl__ObserverSubject, Del);
    FRIEND_TEST(TestUT__ucm_lib_utl__ObserverSubject, Set);
    FRIEND_TEST(TestUT__ucm_lib_utl__ObserverSubject, SetOnce);
#endif

    using Mutex = std::mutex;

public:
    using value_type       = T;
    using observer_subject = ObserverSubject<T, S>;

    class Deleter final
    {
#if defined(UCMS_GTEST_SOURCES)
        FRIEND_TEST(Test_ucm_lib_utl__ObserverSubject, DeleterOp);
#endif
    public:
        Deleter(observer_subject& subject, bool doupdate = true) noexcept
            : doupdate_{doupdate}, subject_{subject}
        {}
        // RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
        Deleter(Deleter&)       = default;
        Deleter(Deleter&&)      = default;
        Deleter(const Deleter&) = default;

        Deleter& operator=(Deleter&)       = default;
        Deleter& operator=(Deleter&&)      = default;
        Deleter& operator=(const Deleter&) = default;

        ~Deleter() = default;

        void operator()(T* ptr) noexcept
        {
            if (ptr != nullptr) {
                auto& subject{subject_.get()};
                if (doupdate_) {
                    subject.notify();
                }
                subject.mutex_.unlock();
            }
        }

    private:
        bool doupdate_;
        std::reference_wrapper<observer_subject> subject_;
    };

    using unique_ptr = std::unique_ptr<T, Deleter>;

    explicit ObserverSubject() noexcept(std::is_default_constructible<T>::value)
        : value_{}
    {}

    explicit ObserverSubject(T&& value) noexcept(
        std::is_nothrow_move_constructible<T>::value)
        : value_{std::move(value)}
    {}

    explicit ObserverSubject(const T& value) noexcept(
        std::is_nothrow_copy_constructible<T>::value)
        : value_{value}
    {}

    template <class... Args>
    explicit ObserverSubject(Args&&... args) noexcept(
        std::is_nothrow_constructible<T, Args&&...>::value)
        : value_{std::forward<Args>(args)...}
    {}

    ObserverSubject(ObserverSubject&&)      = delete;
    ObserverSubject(const ObserverSubject&) = delete;

    ObserverSubject& operator=(ObserverSubject&&)      = delete;
    ObserverSubject& operator=(const ObserverSubject&) = delete;

    ~ObserverSubject() = default;

    std::pair<bool, std::size_t>
    register_client(std::unique_ptr<ObserverClient<T>>&& client) noexcept
    {
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<Mutex> lock{mutex_};
        for (std::size_t i{0U}; i < S; ++i) {
            if (not clients_[i]) {
                clients_[i] = std::move(client);
                return std::make_pair(true, i);
            }
        }
        return std::make_pair(false, std::numeric_limits<std::size_t>::max());
    }

    void unregister_client(std::size_t idx) noexcept
    {
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<Mutex> lock{mutex_};
        if (idx < S) {
            clients_[idx].reset();
        }
    }

    unique_ptr make_unique() noexcept
    {
        mutex_.lock();
        return unique_ptr(&value_, Deleter{*this});
    }

    void update(value_type&& newvalue, bool doupdate = true) noexcept
    {
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<Mutex> lock{mutex_};
        value_ = std::move(newvalue);
        if (doupdate) {
            notify();
        }
    }

    void update(const value_type& newvalue, bool doupdate = true) noexcept
    {
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<Mutex> lock{mutex_};
        value_ = newvalue;
        if (doupdate) {
            notify();
        }
    }

    value_type value() const noexcept
    {
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<Mutex> lock{mutex_};
        return value_;
    }

private:
    value_type value_;
    mutable Mutex mutex_{};
    std::array<std::unique_ptr<ObserverClient<T>>, S> clients_{};

    void notify() noexcept
    {
        for (std::size_t i{0U}; i < S; ++i) {
            if (clients_[i]) {
                bool flag{clients_[i]->update(value_)};
                if (not flag) {
                    clients_[i].reset();
                }
            }
        }
    }
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif /* UCMS_PLATFORM_UCM_LIB_UTL__OBSERVER_SUBJECT_H_ */
