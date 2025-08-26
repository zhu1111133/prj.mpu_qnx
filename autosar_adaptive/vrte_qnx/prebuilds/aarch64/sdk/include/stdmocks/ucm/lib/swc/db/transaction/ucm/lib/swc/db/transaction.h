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

/// @file         ucm/lib/swc/db/transaction.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__TRANSACTION_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__TRANSACTION_H_

#include "ucm/lib/log/ref_logger.h"
#include "ucm/lib/swc/db/backend.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

#ifndef UCMS_GMOCK_TESTING
class Transaction : virtual protected ucm::mock::Sequence
{

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit Transaction(bool wlock,
                         fun::vector<std::unique_ptr<Backend>>&) noexcept
        : wlock_{wlock}
    {}

    Transaction(Transaction&&)      = default;
    Transaction(Transaction const&) = delete;

    Transaction& operator=(Transaction&&)      = default;
    Transaction& operator=(Transaction const&) = delete;

    virtual ~Transaction() = default;

    lib::err::Error abort() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error commit() noexcept { return pop<lib::err::Error>(); }

    UCMSResult<Result>
    do_query(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

    UCMSResult<Result> irecords_select() noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> frecords_select() noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> hrecords_select() noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> srecords_select() noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> irecords_select(fun::string&&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> irecords_select(fun::string&&, Version&&) noexcept(
        std::is_nothrow_move_constructible<Version>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> hrecords_select(fun::string&&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> hrecords_select(fun::string&&, Version&&) noexcept(
        std::is_nothrow_move_constructible<Version>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result>
    hrecords_select(const astate_type&, const aerror_type&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> hrecords_select(const astate_type&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> hrecords_select(tstamp_type, tstamp_type) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    };
    UCMSResult<Result> frecords_select(fun::string&&, Version&&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result>
    frecords_select(fun::string&&, Version&&, FRecord::Type&&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> srecords_select(fun::string&&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> srecords_select(fun::string&&, Version&&) noexcept(
        std::is_nothrow_move_constructible<Version>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

    UCMSResult<unique_type> irecords_count() noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<unique_type>::FromValue(pop<unique_type>());
        }

        return UCMSResult<unique_type>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<unique_type> frecords_count() noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<unique_type>::FromValue(pop<unique_type>());
        }

        return UCMSResult<unique_type>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<unique_type> hrecords_count() noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<unique_type>::FromValue(pop<unique_type>());
        }

        return UCMSResult<unique_type>::FromError(pop<lib::err::Error>());
    }

    UCMSResult<unique_type> srecords_count() noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<unique_type>::FromValue(pop<unique_type>());
        }

        return UCMSResult<unique_type>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<unique_type> irecords_count(const fun::string&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<unique_type>::FromValue(pop<unique_type>());
        }

        return UCMSResult<unique_type>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<unique_type>
    irecords_count(const fun::string&, const Version&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<unique_type>::FromValue(pop<unique_type>());
        }

        return UCMSResult<unique_type>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<unique_type>
    frecords_count(const fun::string&, const Version&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<unique_type>::FromValue(pop<unique_type>());
        }

        return UCMSResult<unique_type>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<unique_type> frecords_count(const fun::string&, const Version&,
                                           const FRecord::Type&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<unique_type>::FromValue(pop<unique_type>());
        }

        return UCMSResult<unique_type>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<unique_type> srecords_count(const fun::string&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<unique_type>::FromValue(pop<unique_type>());
        }

        return UCMSResult<unique_type>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<unique_type>
    srecords_count(const fun::string&, const Version&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<unique_type>::FromValue(pop<unique_type>());
        }

        return UCMSResult<unique_type>::FromError(pop<lib::err::Error>());
    }

    UCMSResult<Result>
    swc_select_last(const fun::string&, const Version&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result>
    swc_select_last(const fun::string&, const astate_type&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

    UCMSResult<Result> swc_select_last(const fun::string&, const astate_type&,
                                       const aerror_type&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

    UCMSResult<Result> swc_replace(FRecord&&) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> swc_replace(FRecord&&, const FRecord::Type&) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result> swc_replace(SRecord&&) noexcept(
        std::is_nothrow_move_constructible<SRecord>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

    UCMSResult<Result> swc_resolve(const IRecord&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

    lib::err::Error
    swc_update(DepUnit&&, astate_type&&, aerror_type&&) noexcept(
        std::is_nothrow_move_constructible<DepUnit>::value &&
        std::is_nothrow_move_constructible<astate_type>::value &&
        std::is_nothrow_move_constructible<aerror_type>::value)
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error swc_create(IRecord&&, FRecord&&, SRecord&&) noexcept(
        std::is_nothrow_move_constructible<IRecord>::value &&
        std::is_nothrow_move_constructible<FRecord>::value &&
        std::is_nothrow_move_constructible<SRecord>::value)
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error swc_create(IRecord&&, FRecord&&) noexcept(
        std::is_nothrow_move_constructible<IRecord>::value &&
        std::is_nothrow_move_constructible<FRecord>::value)
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error swc_create(IRecord&&) noexcept(
        std::is_nothrow_move_constructible<IRecord>::value)
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error swc_create(FRecord&&) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value)
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error swc_create(SRecord&&) noexcept(
        std::is_nothrow_move_constructible<SRecord>::value)
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error swc_create(HRecord&&) noexcept(
        std::is_nothrow_move_constructible<HRecord>::value)
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error swc_remove(FRecord&&) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value)
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error swc_remove(FRecord&&, SRecord&&) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value &&
        std::is_nothrow_move_constructible<SRecord>::value)
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error swc_remove(SRecord&&) noexcept(
        std::is_nothrow_move_constructible<SRecord>::value)
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error swc_remove(IRecord&&) noexcept(
        std::is_nothrow_move_constructible<IRecord>::value)
    {
        return pop<lib::err::Error>();
    }

protected:
    bool wlock_{false};
    fun::vector<std::unique_ptr<Handle>> handles_{};
};
#else
class Transaction
{
public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class Transaction_Mock
    {
    public:
        MOCK_METHOD(lib::err::Error, abort, (), (noexcept));
        MOCK_METHOD(lib::err::Error, commit, (), (noexcept));
        MOCK_METHOD(UCMSResult<Result>, do_query, (), (noexcept));
        MOCK_METHOD(UCMSResult<Result>, irecords_select, (), (noexcept));
        MOCK_METHOD(UCMSResult<Result>, frecords_select, (), (noexcept));
        MOCK_METHOD(UCMSResult<Result>, hrecords_select, (), (noexcept));
        MOCK_METHOD(UCMSResult<Result>, srecords_select, (), (noexcept));
        MOCK_METHOD(UCMSResult<unique_type>, irecords_count, (), (noexcept));
        MOCK_METHOD(UCMSResult<unique_type>, frecords_count, (), (noexcept));
        MOCK_METHOD(UCMSResult<unique_type>, hrecords_count, (), (noexcept));
        MOCK_METHOD(UCMSResult<unique_type>, srecords_count, (), (noexcept));
        MOCK_METHOD(UCMSResult<Result>, swc_select_last, (), (noexcept));
        MOCK_METHOD(UCMSResult<Result>, swc_replace, (), (noexcept));
        MOCK_METHOD(UCMSResult<Result>, swc_resolve, (), (noexcept));
        MOCK_METHOD(lib::err::Error, swc_update, (), (noexcept));
        MOCK_METHOD(lib::err::Error, swc_create, (), (noexcept));
        MOCK_METHOD(lib::err::Error, swc_remove, (), (noexcept));

        Transaction_Mock()
        {
            using ::testing::_;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, abort())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, commit())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, do_query()).WillByDefault([]() {
                return UCMSResult<Result>{Result{}};
            });
            ON_CALL(*this, irecords_select()).WillByDefault([]() {
                return UCMSResult<Result>{Result{}};
            });
            ON_CALL(*this, frecords_select()).WillByDefault([]() {
                return UCMSResult<Result>{Result{}};
            });
            ON_CALL(*this, hrecords_select()).WillByDefault([]() {
                return UCMSResult<Result>{Result{}};
            });
            ON_CALL(*this, srecords_select()).WillByDefault([]() {
                return UCMSResult<Result>{Result{}};
            });
            ON_CALL(*this, irecords_count())
                .WillByDefault(Return(UCMSResult<unique_type>{}));
            ON_CALL(*this, frecords_count())
                .WillByDefault(Return(UCMSResult<unique_type>{}));
            ON_CALL(*this, hrecords_count())
                .WillByDefault(Return(UCMSResult<unique_type>{}));
            ON_CALL(*this, srecords_count())
                .WillByDefault(Return(UCMSResult<unique_type>{}));
            ON_CALL(*this, swc_select_last()).WillByDefault([]() {
                return UCMSResult<Result>{Result{}};
            });
            ON_CALL(*this, swc_replace()).WillByDefault([]() {
                return UCMSResult<Result>{Result{}};
            });
            ON_CALL(*this, swc_resolve()).WillByDefault([]() {
                return UCMSResult<Result>{Result{}};
            });
            ON_CALL(*this, swc_update())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, swc_create())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, swc_remove())
                .WillByDefault(Return(lib::err::no_ucm_error()));
        }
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

public:
    explicit Transaction(bool wlock,
                         fun::vector<std::unique_ptr<Backend>>&) noexcept
        : wlock_{wlock}
    {
        make_mock();
    }

    Transaction(Transaction&&)      = default;
    Transaction(Transaction const&) = delete;

    Transaction& operator=(Transaction&&)      = default;
    Transaction& operator=(Transaction const&) = delete;

    virtual ~Transaction() = default;

    lib::err::Error abort() noexcept { return mock().abort(); }

    lib::err::Error commit() noexcept { return mock().commit(); }

    UCMSResult<Result>
    do_query(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
    {
        return mock().do_query();
    }

    UCMSResult<Result> irecords_select() noexcept
    {
        return mock().irecords_select();
    }
    UCMSResult<Result> frecords_select() noexcept
    {
        return mock().frecords_select();
    }
    UCMSResult<Result> hrecords_select() noexcept
    {
        return mock().hrecords_select();
    }
    UCMSResult<Result> srecords_select() noexcept
    {
        return mock().srecords_select();
    }
    UCMSResult<Result> irecords_select(fun::string&&) noexcept
    {
        return mock().irecords_select();
    }
    UCMSResult<Result> irecords_select(fun::string&&, Version&&) noexcept(
        std::is_nothrow_move_constructible<Version>::value)
    {
        return mock().irecords_select();
    }
    UCMSResult<Result> hrecords_select(fun::string&&) noexcept
    {
        return mock().hrecords_select();
    }
    UCMSResult<Result> hrecords_select(fun::string&&, Version&&) noexcept(
        std::is_nothrow_move_constructible<Version>::value)
    {
        return mock().hrecords_select();
    }
    UCMSResult<Result>
    hrecords_select(const astate_type&, const aerror_type&) noexcept
    {
        return mock().hrecords_select();
    }
    UCMSResult<Result> hrecords_select(const astate_type&) noexcept
    {
        return mock().hrecords_select();
    }
    UCMSResult<Result> hrecords_select(tstamp_type, tstamp_type) noexcept
    {
        return mock().hrecords_select();
    }
    UCMSResult<Result> frecords_select(fun::string&&, Version&&) noexcept
    {
        return mock().frecords_select();
    }
    UCMSResult<Result>
    frecords_select(fun::string&&, Version&&, FRecord::Type&&) noexcept
    {
        return mock().frecords_select();
    }
    UCMSResult<Result> srecords_select(fun::string&&) noexcept
    {
        return mock().srecords_select();
    }
    UCMSResult<Result> srecords_select(fun::string&&, Version&&) noexcept(
        std::is_nothrow_move_constructible<Version>::value)
    {
        return mock().srecords_select();
    }

    UCMSResult<unique_type> irecords_count() noexcept
    {
        return mock().irecords_count();
    }
    UCMSResult<unique_type> frecords_count() noexcept
    {
        return mock().frecords_count();
    }
    UCMSResult<unique_type> hrecords_count() noexcept
    {
        return mock().hrecords_count();
    }

    UCMSResult<unique_type> srecords_count() noexcept
    {
        return mock().srecords_count();
    }
    UCMSResult<unique_type> irecords_count(const fun::string&) noexcept
    {
        return mock().irecords_count();
    }
    UCMSResult<unique_type>
    irecords_count(const fun::string&, const Version&) noexcept
    {
        return mock().irecords_count();
    }
    UCMSResult<unique_type>
    frecords_count(const fun::string&, const Version&) noexcept
    {
        return mock().frecords_count();
    }
    UCMSResult<unique_type> frecords_count(const fun::string&, const Version&,
                                           const FRecord::Type&) noexcept
    {
        return mock().frecords_count();
    }
    UCMSResult<unique_type> srecords_count(const fun::string&) noexcept
    {
        return mock().srecords_count();
    }
    UCMSResult<unique_type>
    srecords_count(const fun::string&, const Version&) noexcept
    {
        return mock().srecords_count();
    }

    UCMSResult<Result>
    swc_select_last(const fun::string&, const Version&) noexcept
    {
        return mock().swc_select_last();
    }
    UCMSResult<Result>
    swc_select_last(const fun::string&, const astate_type&) noexcept
    {
        return mock().swc_select_last();
    }

    UCMSResult<Result> swc_select_last(const fun::string&, const astate_type&,
                                       const aerror_type&) noexcept
    {
        return mock().swc_select_last();
    }

    UCMSResult<Result> swc_replace(FRecord&&) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value)
    {
        return mock().swc_replace();
    }
    UCMSResult<Result> swc_replace(FRecord&&, const FRecord::Type&) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value)
    {
        return mock().swc_replace();
    }
    UCMSResult<Result> swc_replace(SRecord&&) noexcept(
        std::is_nothrow_move_constructible<SRecord>::value)
    {
        return mock().swc_replace();
    }

    UCMSResult<Result> swc_resolve(const IRecord&) noexcept
    {
        return mock().swc_resolve();
    }

    lib::err::Error
    swc_update(DepUnit&&, astate_type&&, aerror_type&&) noexcept(
        std::is_nothrow_move_constructible<DepUnit>::value &&
        std::is_nothrow_move_constructible<astate_type>::value &&
        std::is_nothrow_move_constructible<aerror_type>::value)
    {
        return mock().swc_update();
    }

    lib::err::Error swc_create(IRecord&&, FRecord&&, SRecord&&) noexcept(
        std::is_nothrow_move_constructible<IRecord>::value &&
        std::is_nothrow_move_constructible<FRecord>::value &&
        std::is_nothrow_move_constructible<SRecord>::value)
    {
        return mock().swc_create();
    }

    lib::err::Error swc_create(IRecord&&, FRecord&&) noexcept(
        std::is_nothrow_move_constructible<IRecord>::value &&
        std::is_nothrow_move_constructible<FRecord>::value)
    {
        return mock().swc_create();
    }
    lib::err::Error swc_create(IRecord&&) noexcept(
        std::is_nothrow_move_constructible<IRecord>::value)
    {
        return mock().swc_create();
    }
    lib::err::Error swc_create(FRecord&&) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value)
    {
        return mock().swc_create();
    }
    lib::err::Error swc_create(SRecord&&) noexcept(
        std::is_nothrow_move_constructible<SRecord>::value)
    {
        return mock().swc_create();
    }
    lib::err::Error swc_create(HRecord&&) noexcept(
        std::is_nothrow_move_constructible<HRecord>::value)
    {
        return mock().swc_create();
    }
    lib::err::Error swc_remove(FRecord&&) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value)
    {
        return mock().swc_remove();
    }
    lib::err::Error swc_remove(FRecord&&, SRecord&&) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value &&
        std::is_nothrow_move_constructible<SRecord>::value)
    {
        return mock().swc_remove();
    }
    lib::err::Error swc_remove(SRecord&&) noexcept(
        std::is_nothrow_move_constructible<SRecord>::value)
    {
        return mock().swc_remove();
    }
    lib::err::Error swc_remove(IRecord&&) noexcept(
        std::is_nothrow_move_constructible<IRecord>::value)
    {
        return mock().swc_remove();
    }

protected:
    bool wlock_{false};
    fun::vector<std::unique_ptr<Handle>> handles_{};
};
#endif
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__TRANSACTION_H_
