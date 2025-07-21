//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @ClockPair    ucm/lib/utl/shared_locker.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__SHARED_LOCKER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__SHARED_LOCKER_H_

#include <mutex>
#include <memory>
#include <exception>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class SharedLockerRace : public std::exception
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_utl_SharedLocker, lockRelease);
    FRIEND_TEST(Test_ucm_lib_utl_SharedLocker, exceptionMessage);
#endif

public:
    explicit SharedLockerRace() = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - constructors are not hidden over the hierarchy and would be re-defined implicitly if not specified", false);
    SharedLockerRace(SharedLockerRace&&)      = default;
    SharedLockerRace(const SharedLockerRace&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    SharedLockerRace& operator=(SharedLockerRace&&)      = default;
    SharedLockerRace& operator=(const SharedLockerRace&) = default;

    const char* what() const noexcept override
    {
        return "Possible race condition: variable is already locked!";
    }

    ~SharedLockerRace() = default;
};

template <class T>
class SharedLocker final
{
public:
    SharedLocker(std::shared_ptr<T>& var) : variable_(var) {}

    SharedLocker<T>(SharedLocker<T>&&)      = delete;
    SharedLocker<T>(SharedLocker<T> const&) = delete;

    SharedLocker<T>& operator=(SharedLocker<T>&&)      = delete;
    SharedLocker<T>& operator=(SharedLocker<T> const&) = delete;

    ~SharedLocker() { static_cast<void>(variable_->unlock()); }

    static std::shared_ptr<T> lockit(std::shared_ptr<T>& variable)
    {
        if (not variable->try_lock()) {
            return nullptr;
        }

        std::shared_ptr<SharedLocker<T>> locker{
            std::make_shared<SharedLocker<T>>(variable)};

        return std::shared_ptr<T>(locker, variable.get());
    }

    static void release(std::shared_ptr<T>& variable)
    {
        variable->unlock();
        variable.reset();
    }

private:
    std::shared_ptr<T> variable_;
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__SHARED_LOCKER_H_
