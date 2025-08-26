//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/phase.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_H_

#include <mutex>
#include <memory>
#include <utility>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/utl/clock_pair.h"
#include "ucm/lib/utl/object_locker.h"

#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/upd/update_context.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class Phase : public utl::ObjectLocker
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__Phase, CTor);
#endif

public:
    using Device = fun::string;

    virtual ~Phase();

    const fun::string& name() const noexcept;

    const fun::string& logname() const noexcept;

    /// @brief Setup the the execution.
    ///
    virtual ara_error_type setup() noexcept = 0;

    /// @brief Update the the execution.
    ///
    virtual ara_error_type update() noexcept = 0;

    /// @brief Verify the result of the execution.
    ///
    virtual ara_error_type verify() noexcept = 0;

    /// @brief Perform the associated action.
    ///
    virtual ara_error_type perform() noexcept = 0;

    /// @brief Cancel the associated action.
    ///
    virtual ara_error_type cancel() noexcept = 0;

    /// @brief Executed after the worker method fails.
    ///
    virtual ara_error_type after_failure() noexcept = 0;

    /// @brief Executed after the worker method succeeds.
    ///
    virtual ara_error_type after_success() noexcept = 0;

    /// @brief Gets the current reset request flags.
    ///
    std::pair<bool, bool> reset_request() const noexcept;

    /// @brief Sets the reset request flags.
    ///
    void reset_request(std::pair<bool, bool>) noexcept;

private:
    fun::string name_;
    fun::string logname_;
    std::pair<bool, bool> reset_req_{false, false};

protected:
    UpdateContext& ucontext_;
    utl::ClockPair<timestamp_clock> clock_{};

    explicit Phase(fun::string&& name, UpdateContext& ucontext);

    Phase(Phase&&)      = delete;
    Phase(Phase const&) = delete;

    Phase& operator=(Phase&&)      = delete;
    Phase& operator=(Phase const&) = delete;
};

inline const fun::string& Phase::name() const noexcept
{
    return name_;
}

inline const fun::string& Phase::logname() const noexcept
{
    return logname_;
}

inline void Phase::reset_request(std::pair<bool, bool> reset_req) noexcept
{
    reset_req_ = reset_req;
}

inline std::pair<bool, bool> Phase::reset_request() const noexcept
{
    return reset_req_;
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_H_
