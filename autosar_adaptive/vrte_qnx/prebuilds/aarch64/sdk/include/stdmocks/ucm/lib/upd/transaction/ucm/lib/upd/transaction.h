// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/transaction.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_H_

#include <chrono>
#include <functional>

#include "ucm/lib/types.h"
#include "ucm/lib/log/ref_logger.h"
#include "ucm/lib/utl/unique_id.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/utl/upgrade_lock.h"
#include "ucm/lib/utl/object_locker.h"

#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/upd/object_store.h"
#include "ucm/lib/upd/transfer_info.h"
#include "ucm/lib/upd/upload_manager.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/upd/transaction_fsdir.h"
#include "ucm/lib/upd/transaction_state.h"
#include "ucm/lib/upd/transaction_stream.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {
#ifndef UCMS_GMOCK_TESTING
class Transaction final : virtual protected ucm::mock::Sequence
{
public:
    using Error    = lib::err::Error;
    using UCMError = lib::err::UCMCode;
    using ARAError = lib::err::ARACode;
    using State    = TransactionState::Type;
    using Step     = TransactionState::Step;
    using Lock = utl::UpgradeLock;

    constexpr static uint32_t cancel_timeout{90U};

    struct Specs
    {
        id_type key_{0U};
        id_type group_{0U};
        timestamp_type created_on_{};
    };

    struct Args
    {
        Specs specs_{};
        std::unique_ptr<TransactionFsdir> fsdir_{};
        std::unique_ptr<TransactionState> state_{};
    };

    enum class TransactionMode : uint8_t
    {
        kNone,
        kBatch,
        kStream
    };

    enum class ProcessingStage : uint8_t
    {
        kNone,
        kProcessed,
        kInstalled
    };

    explicit Transaction(Args&&) noexcept {}

    Transaction(Transaction&&)      = delete;
    Transaction(Transaction const&) = delete;

    Transaction& operator=(Transaction&&)      = delete;
    Transaction& operator=(Transaction const&) = delete;

    ~Transaction() {};

    const id_type& key() const noexcept;
    const id_type& group() const noexcept;
    const fun::string& fsroot() const noexcept;
    const timestamp_type& created_on() const noexcept;
    const timestamp_type& updated_on() const noexcept;

    Error run_recover() noexcept { return pop<Error>(); }

    uint8_t progress() noexcept { return pop<uint8_t>(); }

    void touch() noexcept {}

    bool need_reset() noexcept { return pop<bool>(); }

    State state() const noexcept { return pop<State>(); };
    Step step() const noexcept { return pop<Step>(); };
    void state(State state) noexcept;

    void state(State, Step) noexcept {};
    void step(Step) noexcept {};

    ara_error_type upload_close() noexcept { return pop<ara_error_type>(); }

    ara_error_type upload_start(const usize_type) noexcept
    {
        return pop<ara_error_type>();
    }

    ara_error_type upload_block(const ara_data_type&, const usize_type) noexcept
    {
        return pop<ara_error_type>();
    }

    ara_error_type
    upload_block(const uint8_t*, const usize_type, const usize_type) noexcept
    {
        return pop<ara_error_type>();
    }

    ara_error_type verify() noexcept { return pop<ara_error_type>(); }

    ara_error_type cancel(bool wait_sync=true) noexcept
    {
        static_cast<void>(wait_sync);
        auto fn{pop<std::function<void()>>()};
        if (fn) {
            fn();
        }
        return pop<ara_error_type>();
    }

    ara_error_type finish() { return pop<ara_error_type>(); }

    err::Error install() noexcept { return pop<err::Error>(); }

    ara_error_type activate() noexcept { return pop<ara_error_type>(); }

    ara_error_type rollback() noexcept { return pop<ara_error_type>(); }

    ara_error_type revert() { return pop<ara_error_type>(); }

    ara_error_type revert_on_stream_failure() noexcept
    {
        return pop<ara_error_type>();
    }

    ara_error_type revert_on_stream_failure(Lock&, const Error&) noexcept
    {
        return pop<ara_error_type>();
    }

    ara_error_type swc_checkdeps() noexcept { return pop<ara_error_type>(); }

    TransferInfo transfer_info() const { return pop<TransferInfo>(); }

    const pkg::mnf::Manifest& manifest() const
    {
        return pop<pkg::mnf::Manifest const&>();
    }

    UpdateContext& ucontext() noexcept { return pop<UpdateContext&>(); }

    void last_error(const lib::swc::aerror_type&) noexcept {}
    const lib::swc::aerror_type& last_error() const noexcept
    {
        return pop<lib::swc::aerror_type&>();
    }

    bool
    create_hrecord(lib::swc::result_type const, lib::swc::aerror_type const)
    {
        return true;
    }

    void autoclean(bool) {}

    TransactionMode transaction_mode() const noexcept
    {
        return pop<TransactionMode>();
    };
    void transaction_mode(TransactionMode) noexcept {};

    bool check_processing_stream() noexcept { return pop<bool>(); };
    bool check_batch_transfer() noexcept { return pop<bool>(); };
};

inline const id_type& Transaction::key() const noexcept
{
    return pop<id_type const&>();
}

inline const id_type& Transaction::group() const noexcept
{
    return pop<id_type const&>();
}

inline const fun::string& Transaction::fsroot() const noexcept
{
    return pop<fun::string const&>();
}

inline const timestamp_type& Transaction::created_on() const noexcept
{
    return pop<timestamp_type const&>();
}

inline const timestamp_type& Transaction::updated_on() const noexcept
{
    return pop<timestamp_type const&>();
}
#else
class Transaction final
{
public:
    using Error    = lib::err::Error;
    using UCMError = lib::err::UCMCode;
    using ARAError = lib::err::ARACode;
    using State    = TransactionState::Type;
    using Step     = TransactionState::Step;

    struct Specs
    {
        id_type key_{0U};
        id_type group_{0U};
        timestamp_type created_on_{};
    };

    struct Args
    {
        Specs specs_{};
        std::unique_ptr<TransactionFsdir> fsdir_{};
        std::unique_ptr<TransactionState> state_{};
    };

    enum class TransactionMode : uint8_t
    {
        kNone,
        kBatch,
        kStream
    };

    enum class ProcessingStage : uint8_t
    {
        kNone,
        kProcessed,
        kInstalled
    };

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class Transaction_Mock
    {
    public:
        MOCK_METHOD(const id_type&, key, (), (const, noexcept));
        MOCK_METHOD(const id_type&, group, (), (const, noexcept));
        MOCK_METHOD(const fun::string&, fsroot, (), (const, noexcept));
        MOCK_METHOD(const timestamp_type&, created_on, (), (const, noexcept));
        MOCK_METHOD(const timestamp_type&, updated_on, (), (const, noexcept));
        MOCK_METHOD(Error, run_recover, (), (noexcept));
        MOCK_METHOD(uint8_t, progress, (), (noexcept));
        MOCK_METHOD(bool, need_reset, (), (noexcept));
        MOCK_METHOD(State, state, (), (const, noexcept));
        MOCK_METHOD(Step, step, (), (const, noexcept));
        MOCK_METHOD(ara_error_type, upload_close, (), (noexcept));
        MOCK_METHOD(ara_error_type, upload_start, (), (noexcept));
        MOCK_METHOD(ara_error_type, upload_block, (), (noexcept));
        MOCK_METHOD(Error, install, (), (noexcept));
        MOCK_METHOD(ara_error_type, cancel, (), (noexcept));
        MOCK_METHOD(ara_error_type, revert_on_stream_failure, (), (noexcept));
        MOCK_METHOD(ara_error_type, verify, (), (noexcept));
        MOCK_METHOD(ara_error_type, finish, (), ());
        MOCK_METHOD(ara_error_type, activate, (), (noexcept));
        MOCK_METHOD(ara_error_type, rollback, (), (noexcept));
        MOCK_METHOD(ara_error_type, revert, (), ());
        MOCK_METHOD(ara_error_type, swc_checkdeps, (), (noexcept));
        MOCK_METHOD(TransferInfo, transfer_info, (), (const));
        MOCK_METHOD(const pkg::mnf::Manifest&, manifest, (), (const));
        MOCK_METHOD(UpdateContext&, ucontext, (), (noexcept));
        MOCK_METHOD(const lib::swc::aerror_type&, last_error, (),
                    (const, noexcept));
        MOCK_METHOD(bool, create_hrecord, ());
        MOCK_METHOD(TransactionMode, transaction_mode, (), (const, noexcept));
        MOCK_METHOD(bool, check_processing_stream, (), (noexcept));
        MOCK_METHOD(bool, check_batch_transfer, (), (noexcept));

        Transaction_Mock()
        {
            using testing::ByMove;
            using testing::Return;
            using testing::ReturnRef;
            ON_CALL(*this, key()).WillByDefault(ReturnRef(id_));
            ON_CALL(*this, group()).WillByDefault(ReturnRef(id_));
            ON_CALL(*this, fsroot()).WillByDefault(ReturnRef(str_));
            ON_CALL(*this, created_on()).WillByDefault(ReturnRef(ts_));
            ON_CALL(*this, updated_on()).WillByDefault(ReturnRef(ts_));
            ON_CALL(*this, run_recover())
                .WillByDefault(Return(lib::err::no_ara_error()));
            ON_CALL(*this, progress()).WillByDefault(Return(0));
            ON_CALL(*this, need_reset()).WillByDefault(Return(false));
            ON_CALL(*this, state()).WillByDefault(Return(State::kIdle));
            ON_CALL(*this, step()).WillByDefault(Return(Step::kNone));
            ON_CALL(*this, upload_close())
                .WillByDefault(Return(ara_error_type::Ok));
            ON_CALL(*this, upload_start())
                .WillByDefault(Return(ara_error_type::Ok));
            ON_CALL(*this, upload_block())
                .WillByDefault(Return(ara_error_type::Ok));
            ON_CALL(*this, install())
                .WillByDefault(Return(lib::err::no_ara_error()));
            ON_CALL(*this, cancel()).WillByDefault(Return(ara_error_type::Ok));
            ON_CALL(*this, verify()).WillByDefault(Return(ara_error_type::Ok));
            ON_CALL(*this, finish()).WillByDefault(Return(ara_error_type::Ok));
            ON_CALL(*this, activate())
                .WillByDefault(Return(ara_error_type::Ok));
            ON_CALL(*this, rollback())
                .WillByDefault(Return(ara_error_type::Ok));
            ON_CALL(*this, revert()).WillByDefault(Return(ara_error_type::Ok));
            ON_CALL(*this, swc_checkdeps())
                .WillByDefault(Return(ara_error_type::Ok));
            ON_CALL(*this, transfer_info())
                .WillByDefault(Return(TransferInfo{TransferInfo::Data{}}));
            ON_CALL(*this, manifest()).WillByDefault(ReturnRef(mnf_));
            ON_CALL(*this, ucontext()).WillByDefault(ReturnRef(uctx_));
            ON_CALL(*this, last_error()).WillByDefault(ReturnRef(aerr_));
            ON_CALL(*this, create_hrecord()).WillByDefault(Return(true));
            ON_CALL(*this, transaction_mode())
                .WillByDefault(Return(TransactionMode::kBatch));
            ON_CALL(*this, check_processing_stream())
                .WillByDefault(Return(false));
            ON_CALL(*this, check_batch_transfer()).WillByDefault(Return(true));
        }

    private:
        id_type id_{};
        fun::string str_{""};
        timestamp_type ts_{};
        pkg::mnf::Manifest mnf_{};
        lib::swc::aerror_type aerr_{};
        UpdateContext uctx_{};
    };

#pragma GCC diagnostic pop

    using Transaction_NiceMock = ::testing::NiceMock<Transaction_Mock>;
    using Transaction_MockPtr  = std::unique_ptr<Transaction_NiceMock>;
    static Transaction_MockPtr Transaction_mock;

    static void make_mock()
    {
        if (not Transaction_mock) {
            Transaction_mock = std::make_unique<Transaction_NiceMock>();
        }
    }

    static Transaction_Mock& mock() { return *Transaction_mock; }

    explicit Transaction(Args&&) noexcept { make_mock(); }

    Transaction(Transaction&&)      = delete;
    Transaction(Transaction const&) = delete;

    Transaction& operator=(Transaction&&)      = delete;
    Transaction& operator=(Transaction const&) = delete;

    ~Transaction() {}

    const id_type& key() const noexcept { return mock().key(); }
    const id_type& group() const noexcept { return mock().group(); }
    const fun::string& fsroot() const noexcept { return mock().fsroot(); }
    const timestamp_type& created_on() const noexcept
    {
        return mock().created_on();
    }
    const timestamp_type& updated_on() const noexcept
    {
        return mock().updated_on();
    }

    Error run_recover() noexcept { return mock().run_recover(); }

    uint8_t progress() noexcept { return mock().progress(); }

    void touch() noexcept {}

    bool need_reset() noexcept { return mock().need_reset(); }

    State state() const noexcept { return mock().state(); }
    Step step() const noexcept { return mock().step(); }

    void state(State) noexcept {}
    void state(State, Step) noexcept {}
    void step(Step) noexcept {};

    ara_error_type upload_close() noexcept { return mock().upload_close(); }
    ara_error_type upload_start(const usize_type) noexcept
    {
        return mock().upload_start();
    }
    ara_error_type upload_block(const ara_data_type&, const usize_type) noexcept
    {
        return mock().upload_block();
    }
    ara_error_type
    upload_block(const uint8_t*, const usize_type, const usize_type) noexcept
    {
        return mock().upload_block();
    }

    err::Error install() noexcept { return mock().install(); }
    ara_error_type cancel(bool wait_sync= true) noexcept
    {
        static_cast<void>(wait_sync);
        return mock().cancel();
    }
    ara_error_type revert_on_stream_failure() noexcept
    {
        return mock().revert_on_stream_failure();
    }
    ara_error_type verify() noexcept { return mock().verify(); }
    ara_error_type finish() { return mock().finish(); }
    ara_error_type activate() noexcept { return mock().activate(); }
    ara_error_type rollback() noexcept { return mock().rollback(); }
    ara_error_type revert() { return mock().revert(); }
    ara_error_type swc_checkdeps() noexcept { return mock().swc_checkdeps(); }

    TransferInfo transfer_info() const { return mock().transfer_info(); }
    const pkg::mnf::Manifest& manifest() const { return mock().manifest(); }
    UpdateContext& ucontext() noexcept { return mock().ucontext(); }

    void last_error(const lib::swc::aerror_type&) noexcept {}
    const lib::swc::aerror_type& last_error() const noexcept
    {
        return mock().last_error();
    }

    bool
    create_hrecord(lib::swc::result_type const, lib::swc::aerror_type const)
    {
        return mock().create_hrecord();
    }

    void autoclean(bool) {}

    TransactionMode transaction_mode() const noexcept
    {
        return mock().transaction_mode();
    }
    void transaction_mode(TransactionMode) noexcept {}

    bool check_processing_stream() noexcept
    {
        return mock().check_processing_stream();
    }
    bool check_batch_transfer() noexcept
    {
        return mock().check_batch_transfer();
    }
};

#endif

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_H_
