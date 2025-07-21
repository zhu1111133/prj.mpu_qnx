//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/observer_subject.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_UTL__OBSERVER_SUBJECT_H_
#define UCM_AAP_LIBRARY_UCM_LIB_UTL__OBSERVER_SUBJECT_H_

#include <set>
#include <mutex>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/mock/sequence.h"
#include "ucm/lib/fun/fifo.h"
#include "ucm/lib/utl/observer_client.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <typename T, std::size_t S = 8>
class ObserverSubject final : virtual protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
#endif

    using Mutex = std::mutex;

public:
    using value_type       = T;
    using observer_subject = ObserverSubject<T, S>;

    class Deleter final
    {
    public:
        Deleter(observer_subject& subject, bool doupdate = true) noexcept
            : doupdate_{doupdate}, subject_{subject}
        {}

        Deleter(Deleter&)       = default;
        Deleter(Deleter&&)      = default;
        Deleter(const Deleter&) = default;

        Deleter& operator=(Deleter&)       = default;
        Deleter& operator=(Deleter&&)      = default;
        Deleter& operator=(const Deleter&) = default;

        ~Deleter() = default;

        void operator()(T*) noexcept {}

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
    register_client(std::unique_ptr<ObserverClient<T>>&&) noexcept
    {
        return pop<std::pair<bool, std::size_t>>();
    }

    void unregister_client(std::size_t) noexcept { pop<void>(); }

    unique_ptr make_unique() noexcept
    {
        return unique_ptr(pop<T*>(), Deleter{*this});
    }

    void update(value_type&&, bool doupdate = true) noexcept
    {
        if (doupdate) {
            notify();
        }
        pop<void>();
    }

    void update(const value_type&, bool doupdate = true) noexcept
    {
        if (doupdate) {
            notify();
        }
        pop<void>();
    }

    value_type value() const noexcept { return pop<value_type>(); }

private:
    value_type value_;
    mutable Mutex mutex_{};
    std::array<std::unique_ptr<ObserverClient<T>>, S> clients_{};

    void notify() noexcept { pop<void>(); }
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif /* UCM_AAP_LIBRARY_UCM_LIB_UTL__OBSERVER_SUBJECT_H_ */
