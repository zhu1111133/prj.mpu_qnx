// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/ara/api/proc_trnsf_counters.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_ARA_API__PROC_TRNSF_COUNTERS_H_
#define UCMS_PLATFORM__UCM_ARA_API__PROC_TRNSF_COUNTERS_H_

#include <array>
#include <cstdint>
#include <mutex>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/utl/safe_value.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/log/ref_logger.h"

/// @addtogroup bosch_vrte_ucm_ara_api
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace api {

/// @class ProcTrnsfCounters proc_trnsf_counters.h ucm/ara/api/proc_trnsf_counters.h
/// @ingroup bosch_vrte_ucm_ara_api
/// @brief Creating and managing the API parallel rate limiting counters
///
class ProcTrnsfCounters final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_ara_api__ProcTrnsfCounters, UpdateTransferVmaxOk);
    FRIEND_TEST(Test__ucm_ara_api__ProcTrnsfCounters, UpdateTransferVmaxFail);
    FRIEND_TEST(Test__ucm_ara_api__ProcTrnsfCounters, UpdateProcVmaxOk);
    FRIEND_TEST(Test__ucm_ara_api__ProcTrnsfCounters, UpdateProcVmaxFail);
    FRIEND_TEST(Test__ucm_ara_api__ProcTrnsfCounters,
                UpdateTransferVmaxNoChange);
    FRIEND_TEST(Test__ucm_ara_api__ProcTrnsfCounters, UpdateProcVmaxNoChange);
#endif

public:
    using PTCounter_t   = ucm::lib::utl::SafeValue<unsigned>;
    using PTCtrRevert_t = ucm::lib::utl::SafeValue<unsigned>::Revert;

    template <typename T>
    using UCMResult = ucm::lib::fun::Result<T, ucm::lib::err::Error>;

    enum class Action : unsigned
    {
        ADD_NUM_TRANSFERS,
        ADD_NUM_PROCS,
        DEL_NUM_TRANSFERS,
        DEL_NUM_PROCS
    };

    enum class UpdateErrCode : unsigned
    {
        UPDATE_OK                 = 0U,
        UPDATE_NO_CHANGE          = 1U,
        UPDATE_TRANSFER_VMAX_FAIL = 2U,
        UPDATE_TRANSFER_CVAL_FAIL = 3U,
        UPDATE_PROC_VMAX_FAIL     = 4U,
        UPDATE_PROC_CVAL_FAIL     = 5U,
    };

    // Nested class used to revert the counter to a previous state
    class Revert final
    {
#if defined(UCMS_GTEST_SOURCES)
        FRIEND_TEST(Test__ucm_ara_api__ProcTrnsfCounters, Revert_commit);
#endif

    public:
        // Constructor that takes a pointer to the counter pair
        Revert(ProcTrnsfCounters* value, Action action) noexcept
            : value_{value}
            , action_{action}
        {}

        // Copy and move constructors and assignment operators are defaulted
        //Revert(Revert&)                  = default;

        // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
        Revert(Revert&&)                 = default;
        Revert(Revert const&)            = default;
        Revert& operator=(Revert&)       = default;
        Revert& operator=(Revert&&)      = default;
        Revert& operator=(const Revert&) = default;

        // Default destructor
        ~Revert();

        // Commit the changes to the counter pair
        void commit(bool precondition) noexcept
        {
            if (precondition) {
                value_ = nullptr;
            }
            else {
                log_debug() << "Commit _precondition_ failed. Skipping commit.";
            }
        }

    private:
        ProcTrnsfCounters* value_;
        Action action_;
    };

    explicit ProcTrnsfCounters(uint32_t max_transfers_processing) noexcept
        : max_transfers_processing_{max_transfers_processing}
        , num_transfers_{0, 0, max_transfers_processing}
        , num_processing_{0, 0, max_transfers_processing}
    {}

    ProcTrnsfCounters(ProcTrnsfCounters&&)      = delete;
    ProcTrnsfCounters(const ProcTrnsfCounters&) = delete;

    ProcTrnsfCounters& operator=(ProcTrnsfCounters&&)      = delete;
    ProcTrnsfCounters& operator=(const ProcTrnsfCounters&) = delete;

    ~ProcTrnsfCounters() = default;

    UpdateErrCode add_transfer() noexcept;
    UpdateErrCode del_transfer() noexcept;
    UpdateErrCode add_processing() noexcept;
    UpdateErrCode del_processing() noexcept;

    unsigned num_transfers() noexcept;
    unsigned num_processing() noexcept;

private:
    const uint32_t max_transfers_processing_;
    PTCounter_t num_transfers_;
    PTCounter_t num_processing_;
    std::mutex prc_trnsf_mtx_{};

    UpdateErrCode update_transfer_vmax() noexcept;
    UpdateErrCode update_proc_vmax() noexcept;
};

}  // namespace api
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_ARA_API__PROC_TRNSF_COUNTERS_H_
