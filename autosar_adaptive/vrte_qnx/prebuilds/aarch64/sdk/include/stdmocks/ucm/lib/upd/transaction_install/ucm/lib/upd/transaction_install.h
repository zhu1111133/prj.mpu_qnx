//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/transaction_install.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_INSTALL_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_INSTALL_H_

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
class TransactionInstall final : virtual protected ucm::mock::Sequence,
                                 public TransactionSwC
{
public:
    explicit TransactionInstall(UpdateContext& ucontext, TransInfo&&)
        : TransactionSwC(ucontext)
    {
        pop<void>();
    }

    TransactionInstall(TransactionInstall&&)      = delete;
    TransactionInstall(const TransactionInstall&) = delete;

    TransactionInstall& operator=(TransactionInstall&&)      = delete;
    TransactionInstall& operator=(const TransactionInstall&) = delete;

    ~TransactionInstall() = default;

    err::Error install() { return pop<err::Error>(); };
    err::Error update() { return pop<err::Error>(); };
    err::Error remove() { return pop<err::Error>(); };

    err::Error cancel(bool) noexcept { return pop<err::Error>(); }
};
#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
class TransactionInstall_Mock
{
public:
    MOCK_METHOD(err::Error, cancel, (), (noexcept));
    MOCK_METHOD(err::Error, install, (), (noexcept));
    MOCK_METHOD(err::Error, update, (), (noexcept));
    MOCK_METHOD(err::Error, remove, (), (noexcept));

    TransactionInstall_Mock()
    {
        using ::testing::Return;
        ON_CALL(*this, cancel()).WillByDefault(Return(err::no_ara_error()));
        ON_CALL(*this, install()).WillByDefault(Return(err::no_ara_error()));
        ON_CALL(*this, update()).WillByDefault(Return(err::no_ara_error()));
        ON_CALL(*this, remove()).WillByDefault(Return(err::no_ara_error()));
    }
};
#pragma GCC diagnostic pop

using TransactionInstall_NiceMock =
    ::testing::NiceMock<TransactionInstall_Mock>;
using TransactionInstall_MockPtr = std::unique_ptr<TransactionInstall_NiceMock>;

extern TransactionInstall_MockPtr TransactionInstall_mock;

class TransactionInstall final
{
public:
    static TransactionInstall_MockPtr make_mock()
    {
        return std::make_unique<TransactionInstall_NiceMock>();
    }

    static TransactionInstall_Mock& mock() { return *TransactionInstall_mock; }

public:
    explicit TransactionInstall(UpdateContext&, TransInfo&&) noexcept {}

    TransactionInstall(TransactionInstall&&)      = delete;
    TransactionInstall(const TransactionInstall&) = delete;

    TransactionInstall& operator=(TransactionInstall&&)      = delete;
    TransactionInstall& operator=(const TransactionInstall&) = delete;

    ~TransactionInstall() = default;

    err::Error install() { return mock().install(); };
    err::Error update() { return mock().update(); };
    err::Error remove() { return mock().remove(); };

    err::Error cancel(bool) noexcept { return mock().cancel(); }
};
#endif
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_INSTALL_H_
