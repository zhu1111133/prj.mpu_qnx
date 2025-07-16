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

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/transaction_stream/ucm/lib/upd/transaction_stream.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_STREAM_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_STREAM_H_

#include <mutex>
#include "ucm/lib/fun/string.h"

#include "ucm/lib/types.h"
#include "ucm/lib/log/ref_logger.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/upd/transaction_swc.h"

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
class TransactionStream final : virtual protected ucm::mock::Sequence
{
public:
    explicit TransactionStream(UpdateContext&, TransInfo&&) noexcept {}

    TransactionStream(TransactionStream&&)      = delete;
    TransactionStream(const TransactionStream&) = delete;

    TransactionStream& operator=(TransactionStream&&)      = delete;
    TransactionStream& operator=(const TransactionStream&) = delete;

    ~TransactionStream() = default;

    err::Error start() noexcept { return pop<err::Error>(); };
    err::Error feed(const uint8_t*, size_t) noexcept
    {
        return pop<err::Error>();
    };
    err::Error finish() noexcept { return pop<err::Error>(); };

    static std::unique_ptr<TransactionStream>
    make_transaction_stream(UpdateContext&) noexcept
    {
        return pop<std::unique_ptr<TransactionStream>>();
    }

    err::Error restart() noexcept { return pop<err::Error>(); }
    err::Error resume() noexcept { return pop<err::Error>(); }
    err::Error update_counters(size_t) noexcept { return pop<err::Error>(); }
    err::Error verify() noexcept { return pop<err::Error>(); }
    err::Error cancel(bool) noexcept { return pop<err::Error>(); }
};
#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class TransactionStream;
class TransactionStream_Mock
{
public:
    MOCK_METHOD(err::Error, start, (), (noexcept));
    MOCK_METHOD(err::Error, feed, (), (noexcept));
    MOCK_METHOD(err::Error, finish, (), (noexcept));
    MOCK_METHOD(err::Error, restart, (), (noexcept));
    MOCK_METHOD(err::Error, resume, (), (noexcept));
    MOCK_METHOD(err::Error, cancel, (), (noexcept));
    MOCK_METHOD(err::Error, update_counters, (), (noexcept));
    MOCK_METHOD(err::Error, verify, (), (noexcept));
    MOCK_METHOD(std::unique_ptr<TransactionStream>, make_transaction_stream, (),
                (noexcept));

    TransactionStream_Mock()
    {
        using ::testing::Return;
        using ::testing::ReturnRef;
        ON_CALL(*this, start())
            .WillByDefault(Return(err::Error{err::no_ara_error()}));
        ON_CALL(*this, feed())
            .WillByDefault(Return(err::Error{err::no_ara_error()}));
        ON_CALL(*this, finish())
            .WillByDefault(Return(err::Error{err::no_ara_error()}));
        ON_CALL(*this, restart())
            .WillByDefault(Return(err::Error{err::no_ara_error()}));
        ON_CALL(*this, resume())
            .WillByDefault(Return(err::Error{err::no_ara_error()}));
        ON_CALL(*this, cancel())
            .WillByDefault(Return(err::Error{err::no_ara_error()}));
        ON_CALL(*this, update_counters())
            .WillByDefault(Return(err::Error{err::no_ara_error()}));
        ON_CALL(*this, verify())
            .WillByDefault(Return(err::Error{err::no_ara_error()}));
    }
};
#pragma GCC diagnostic pop

using TransactionStream_NiceMock = ::testing::NiceMock<TransactionStream_Mock>;
using TransactionStream_MockPtr  = std::unique_ptr<TransactionStream_NiceMock>;
extern TransactionStream_MockPtr TransactionStream_mock;

class TransactionStream final
{
public:
    static TransactionStream_MockPtr make_mock()
    {
        return std::make_unique<TransactionStream_NiceMock>();
    }

    static TransactionStream_Mock& mock() { return *TransactionStream_mock; }

public:
    explicit TransactionStream(UpdateContext&, TransInfo&&) noexcept {}

    TransactionStream(TransactionStream&&)      = delete;
    TransactionStream(const TransactionStream&) = delete;

    TransactionStream& operator=(TransactionStream&&)      = delete;
    TransactionStream& operator=(const TransactionStream&) = delete;

    ~TransactionStream() = default;

    err::Error start() noexcept { return mock().start(); };
    err::Error feed(const uint8_t*, size_t) noexcept { return mock().feed(); };
    err::Error finish() noexcept { return mock().finish(); };

    err::Error cancel(bool) noexcept { return mock().cancel(); }

    static std::unique_ptr<TransactionStream>
    make_transaction_stream(UpdateContext&, TransInfo&&) noexcept
    {
        return mock().make_transaction_stream();
    }

    err::Error restart() noexcept { return mock().restart(); }
    err::Error resume() noexcept { return mock().resume(); }
    err::Error update_counters(size_t) noexcept
    {
        return mock().update_counters();
    }
    err::Error verify() noexcept { return mock().verify(); }
};

#endif
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_STREAM_H_
