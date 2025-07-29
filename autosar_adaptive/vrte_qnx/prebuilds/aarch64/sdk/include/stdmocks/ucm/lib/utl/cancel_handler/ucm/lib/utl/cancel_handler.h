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

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/utl/cancel_handler/ucm/lib/utl/cancel_handler.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__CANCEL_HANDLER_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__CANCEL_HANDLER_H_

#include <atomic>
#include <utility>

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
class CancelHandler final : virtual protected ucm::mock::Sequence
{

public:
    using CancelPair = std::pair<std::atomic_bool, std::atomic_size_t>;

    explicit CancelHandler(CancelPair&, bool){};

    CancelHandler(CancelHandler const&) = delete;
    CancelHandler(CancelHandler&&)      = delete;

    CancelHandler& operator=(CancelHandler const&) = delete;
    CancelHandler& operator=(CancelHandler&&)      = delete;

    ~CancelHandler(){};

    bool cancel() noexcept { return pop<bool>(); };
    bool reset() noexcept { return pop<bool>(); };
    bool is_canceled() const noexcept { return pop<bool>(); };
};
#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
class CancelHandler_Mock
{
public:
    MOCK_METHOD(bool, cancel, (), (noexcept));
    MOCK_METHOD(bool, reset, (), (noexcept));
    MOCK_METHOD(bool, is_canceled, (), (const, noexcept));

    CancelHandler_Mock()
    {
        using ::testing::Return;
        ON_CALL(*this, cancel()).WillByDefault(Return(false));
        ON_CALL(*this, reset()).WillByDefault(Return(false));
        ON_CALL(*this, is_canceled()).WillByDefault(Return(false));
    }
};
#pragma GCC diagnostic pop

using CancelHandler_NiceMock = ::testing::NiceMock<CancelHandler_Mock>;
using CancelHandler_MockPtr  = std::unique_ptr<CancelHandler_NiceMock>;

extern CancelHandler_MockPtr CancelHandler_mock;

class CancelHandler final
{
public:
    static CancelHandler_MockPtr make_mock()
    {
        return std::make_unique<CancelHandler_NiceMock>();
    }

    static CancelHandler_Mock& mock() { return *CancelHandler_mock; }

public:
    using CancelPair = std::pair<std::atomic_bool, std::atomic_size_t>;

    explicit CancelHandler(CancelPair&, bool){};

    CancelHandler(CancelHandler const&) = delete;
    CancelHandler(CancelHandler&&)      = delete;

    CancelHandler& operator=(CancelHandler const&) = delete;
    CancelHandler& operator=(CancelHandler&&)      = delete;

    ~CancelHandler(){};

    bool cancel() noexcept { return mock().cancel(); };
    bool reset() noexcept { return mock().reset(); };
    bool is_canceled() const noexcept { return mock().is_canceled(); };
};

#endif

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__CANCEL_HANDLER_H_
