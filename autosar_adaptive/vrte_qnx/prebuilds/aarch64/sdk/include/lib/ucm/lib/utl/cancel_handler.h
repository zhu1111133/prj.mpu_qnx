//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/cancel_handler.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__CANCEL_HANDLER_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__CANCEL_HANDLER_H_

#include <atomic>
#include <utility>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_lib_utl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class CancelHandler final
{

public:
    using CancelPair = std::pair<std::atomic_bool, std::atomic_size_t>;

    explicit CancelHandler(CancelPair& cp, bool increment);

    CancelHandler(CancelHandler const&) = delete;
    CancelHandler(CancelHandler&&)      = delete;

    CancelHandler& operator=(CancelHandler const&) = delete;
    CancelHandler& operator=(CancelHandler&&)      = delete;

    ~CancelHandler();

    /// @brief Sets the cancel flag.
    /// This function checks if the operation can be cancelled and sets the atomic boolean to true if possible.
    /// @return True if the operation was successfully cancelled, false otherwise.
    bool cancel() noexcept;

    /// @brief Resets the cancel flag.
    /// This function resets the atomic boolean to false, indicating that no cancellation request is currently active.
    /// @return True if the reset was successful, false if the operation could not be reset.
    bool reset() noexcept;

    /// @brief Checks if the cancel flag has been set.
    /// This function checks the state of the atomic boolean to determine if a cancellation request has been made.
    /// @return True if the operation has been cancelled, false otherwise.
    bool is_canceled() const noexcept;

private:
    CancelPair& cp_;
    bool upd_cnt_;
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__CANCEL_HANDLER_H_
