// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/ara/api/proc_trnsf_counters.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_ARA_API__PROC_TRNSF_COUNTERS_H_
#define UCMS_PLATFORM__UCM_ARA_API__PROC_TRNSF_COUNTERS_H_

#include <array>
#include <cstdint>

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/ara/api/aracom_includes.h"
#include "ucm/lib/utl/safe_value.h"
namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace api {

#ifndef UCMS_GMOCK_TESTING

class ProcTrnsfCounters : virtual protected ucm::mock::Sequence
{
public:
    explicit ProcTrnsfCounters(uint32_t) noexcept {}

    ProcTrnsfCounters(ProcTrnsfCounters&&)      = delete;
    ProcTrnsfCounters(const ProcTrnsfCounters&) = delete;

    ProcTrnsfCounters& operator=(ProcTrnsfCounters&&)      = delete;
    ProcTrnsfCounters& operator=(const ProcTrnsfCounters&) = delete;

    ~ProcTrnsfCounters() = default;

    using PTCounter_t = ucm::lib::utl::SafeValue<uint32_t>;
    using CtrResult_t =
        ucm::lib::fun::Result<PTCounter_t::Revert, ucm::lib::err::Error>;

    template <typename T>
    using UCMResult = ucm::lib::fun::Result<T, ucm::lib::err::Error>;

    enum class Action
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
        ~Revert()
        {
            if (value_ != nullptr) {
                switch (action_) {
                    case Action::ADD_NUM_TRANSFERS:
                        value_->del_transfer();
                        break;
                    case Action::ADD_NUM_PROCS:
                        value_->del_processing();
                        break;
                    case Action::DEL_NUM_TRANSFERS:
                        value_->add_transfer();
                        break;
                    case Action::DEL_NUM_PROCS:
                        value_->add_processing();
                        break;
                    default:
                        break;
                }
            }
        }

        // Commit the changes to the counter pair
        void commit(bool commit_condition) noexcept
        {
            if (commit_condition) {
                value_ = nullptr;
            }
            else {
            }
        }

    private:
        ProcTrnsfCounters* value_;
        Action action_;
    };

    UpdateErrCode add_transfer() noexcept { return pop<UpdateErrCode>(); }
    UpdateErrCode del_transfer() noexcept { return pop<UpdateErrCode>(); }
    UpdateErrCode add_processing() noexcept { return pop<UpdateErrCode>(); }
    UpdateErrCode del_processing() noexcept { return pop<UpdateErrCode>(); }

    uint32_t num_transfers() noexcept { return pop<uint32_t>(); }
    uint32_t num_processing() noexcept { return pop<uint32_t>(); }
};

#else

class ProcTrnsfCounters
{
public:
    using PTCounter_t = ucm::lib::utl::SafeValue<uint32_t>;
    using CtrResult_t =
        ucm::lib::fun::Result<PTCounter_t::Revert, ucm::lib::err::Error>;

    template <typename T>
    using UCMResult = ucm::lib::fun::Result<T, ucm::lib::err::Error>;

    enum class Action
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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class ProcTrnsfCounters_Mock
    {
    public:
        MOCK_METHOD(UpdateErrCode, add_transfer, (), (noexcept));
        MOCK_METHOD(UpdateErrCode, del_transfer, (), (noexcept));
        MOCK_METHOD(UpdateErrCode, add_processing, (), (noexcept));
        MOCK_METHOD(UpdateErrCode, del_processing, (), (noexcept));
        MOCK_METHOD(uint32_t, num_transfers, (), (noexcept));
        MOCK_METHOD(uint32_t, num_processing, (), (noexcept));

        ProcTrnsfCounters_Mock()
        {
            using testing::ByMove;
            using testing::Return;
            using testing::ReturnRef;
            ON_CALL(*this, add_transfer)
                .WillByDefault(Return(UpdateErrCode::UPDATE_OK));
            ON_CALL(*this, del_transfer)
                .WillByDefault(Return(UpdateErrCode::UPDATE_OK));
            ON_CALL(*this, add_processing)
                .WillByDefault(Return(UpdateErrCode::UPDATE_OK));
            ON_CALL(*this, del_processing)
                .WillByDefault(Return(UpdateErrCode::UPDATE_OK));
            ON_CALL(*this, num_transfers).WillByDefault(Return(0));
            ON_CALL(*this, num_processing).WillByDefault(Return(0));
        }

        virtual ~ProcTrnsfCounters_Mock() = default;
    };

#pragma GCC diagnostic pop

    using ProcTrnsfCounters_NiceMock =
        ::testing::NiceMock<ProcTrnsfCounters_Mock>;
    using ProcTrnsfCounters_MockPtr =
        std::unique_ptr<ProcTrnsfCounters_NiceMock>;
    static ProcTrnsfCounters_MockPtr ProcTrnsfCounters_mock;

    static void make_mock()
    {
        if (not ProcTrnsfCounters_mock) {
            ProcTrnsfCounters_mock =
                std::make_unique<ProcTrnsfCounters_NiceMock>();
        }
    }

    static ProcTrnsfCounters_Mock& mock() { return *ProcTrnsfCounters_mock; }

    class Revert final
    {
    public:
        // Constructor that takes a pointer to the counter pair
        Revert(ProcTrnsfCounters* value, Action action) noexcept
            : value_{value}
            , action_{action}
        {}

        Revert(Revert&&)                 = default;
        Revert(Revert const&)            = default;
        Revert& operator=(Revert&)       = default;
        Revert& operator=(Revert&&)      = default;
        Revert& operator=(const Revert&) = default;

        // Default destructor
        ~Revert()
        {
            if (value_ != nullptr) {
                switch (action_) {
                    case Action::ADD_NUM_TRANSFERS:
                        value_->del_transfer();
                        break;
                    case Action::ADD_NUM_PROCS:
                        value_->del_processing();
                        break;
                    case Action::DEL_NUM_TRANSFERS:
                        value_->add_transfer();
                        break;
                    case Action::DEL_NUM_PROCS:
                        value_->add_processing();
                        break;
                    default:
                        break;
                }
            }
        }

        // Commit the changes to the counter pair
        void commit(bool commit_condition) noexcept
        {
            if (commit_condition) {
                value_ = nullptr;
            }
        }

    private:
        ProcTrnsfCounters* value_;
        Action action_;
    };

    explicit ProcTrnsfCounters(uint32_t) noexcept { make_mock(); }

    ProcTrnsfCounters(ProcTrnsfCounters&&)      = delete;
    ProcTrnsfCounters(const ProcTrnsfCounters&) = delete;

    ProcTrnsfCounters& operator=(ProcTrnsfCounters&&)      = delete;
    ProcTrnsfCounters& operator=(const ProcTrnsfCounters&) = delete;

    virtual ~ProcTrnsfCounters() = default;

    UpdateErrCode add_transfer() noexcept { return mock().add_transfer(); }

    UpdateErrCode del_transfer() noexcept { return mock().del_transfer(); }

    UpdateErrCode add_processing() noexcept { return mock().add_processing(); }

    UpdateErrCode del_processing() noexcept { return mock().del_processing(); }

    uint32_t num_transfers() noexcept { return mock().num_transfers(); }

    uint32_t num_processing() noexcept { return mock().num_processing(); }
};

#endif

}  // namespace api
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_ARA_API__PROC_TRNSF_COUNTERS_H_
