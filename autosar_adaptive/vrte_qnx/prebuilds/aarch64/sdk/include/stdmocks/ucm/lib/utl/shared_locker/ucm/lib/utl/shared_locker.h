//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This ClockPair is property of Robert Bosch GmbH. Any unauthorized copy, use
// or distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @ClockPair    ucm/lib/utl/shared_locker.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_SHARED_LOCKER_H_
#define UCM_AAP_LIBRARY_LIB_UTL_SHARED_LOCKER_H_

#include <mutex>
#include <memory>
#include <exception>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

#ifndef UCMS_GMOCK_TESTING
class SharedLockerRace
    : public std::exception
    , protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_utl_SharedLocker, CTor);
#endif

public:
    const char* what() const noexcept override { return pop<const char*>(); }

    virtual ~SharedLockerRace() = default;
};

template <class T>
class SharedLocker final : virtual protected ucm::mock::Sequence
{
public:
    SharedLocker(std::shared_ptr<T>& var)
        : variable_(var)
    {
        pop<void>();
    }

    SharedLocker<T>(SharedLocker<T>&&)            = delete;
    SharedLocker<T>& operator=(SharedLocker<T>&&) = delete;

    SharedLocker<T>(const SharedLocker<T>&)            = delete;
    SharedLocker<T>& operator=(const SharedLocker<T>&) = delete;

    ~SharedLocker() { variable_->unlock(); }

    static std::shared_ptr<T> lockit(std::shared_ptr<T>&)
    {
        return pop<std::shared_ptr<T>>();
    }

    static void release(std::shared_ptr<T>& variable) { pop<void>(); }

private:
    std::shared_ptr<T> variable_;
};

#else
class SharedLockerRace : public std::exception
{
public:
    const char* what() const noexcept override { return ""; }

    virtual ~SharedLockerRace() = default;
};

template <class T>
class SharedLocker final
{
public:

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class SharedLocker_Mock
    {
    public:
        MOCK_METHOD(std::shared_ptr<T>, lockit, (), ());

        SharedLocker_Mock()
        {
            using ::testing::ByMove;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, lockit())
                .WillByDefault(Return(std::shared_ptr<T>{}));
        }
    };
#pragma GCC diagnostic pop
    using SharedLocker_NiceMock = ::testing::NiceMock<SharedLocker_Mock>;
    using SharedLocker_MockPtr  = std::unique_ptr<SharedLocker_NiceMock>;
    static SharedLocker_MockPtr SharedLocker_mock;

    static void make_mock()
    {
        if (not SharedLocker_mock) {
            SharedLocker_mock = std::make_unique<SharedLocker_NiceMock>();
        }
    }

    static SharedLocker_Mock& mock() { return *SharedLocker_mock; }

    SharedLocker(std::shared_ptr<T>& var)
        : variable_(var)
    {
        make_mock();
    }

    SharedLocker<T>(SharedLocker<T>&&)            = delete;
    SharedLocker<T>& operator=(SharedLocker<T>&&) = delete;

    SharedLocker<T>(const SharedLocker<T>&)            = delete;
    SharedLocker<T>& operator=(const SharedLocker<T>&) = delete;

    ~SharedLocker() { variable_->unlock(); }

    static std::shared_ptr<T> lockit(std::shared_ptr<T>&)
    {
        return mock().lockit();
    }

    static void release(std::shared_ptr<T>&) {}

private:
    std::shared_ptr<T> variable_;
};

#endif

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_SHARED_LOCKER_H_
