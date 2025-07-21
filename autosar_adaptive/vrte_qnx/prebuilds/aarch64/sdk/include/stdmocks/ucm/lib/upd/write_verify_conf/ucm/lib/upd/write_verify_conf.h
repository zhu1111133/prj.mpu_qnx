//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/write_verify_conf/ucm/lib/upd/write_verify_conf.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_CONF_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_CONF_H_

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
class WriteVerifyConf : virtual protected ucm::mock::Sequence
{
public:
    static bool config() noexcept { return pop<bool>(); }

    explicit WriteVerifyConf() noexcept = default;

    WriteVerifyConf(WriteVerifyConf&&)      = default;
    WriteVerifyConf(const WriteVerifyConf&) = default;

    WriteVerifyConf& operator=(WriteVerifyConf&&)      = default;
    WriteVerifyConf& operator=(const WriteVerifyConf&) = default;

    virtual ~WriteVerifyConf() = default;

    static bool on_app_install() noexcept { return pop<bool>(); }

    static bool on_img_install() noexcept { return pop<bool>(); }

    static bool on_app_activate() noexcept { return pop<bool>(); }

    static bool on_img_activate() noexcept { return pop<bool>(); }
};

#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class WriteVerifyConf_Mock
{
public:
    MOCK_METHOD(bool, config, (), (noexcept));
    MOCK_METHOD(bool, on_app_install, (), (noexcept));
    MOCK_METHOD(bool, on_img_install, (), (noexcept));
    MOCK_METHOD(bool, on_app_activate, (), (noexcept));
    MOCK_METHOD(bool, on_img_activate, (), (noexcept));

    WriteVerifyConf_Mock()
    {
        using ::testing::Return;
        using ::testing::ReturnRef;
        ON_CALL(*this, config()).WillByDefault(Return(true));
        ON_CALL(*this, on_app_install()).WillByDefault(Return(true));
        ON_CALL(*this, on_img_install()).WillByDefault(Return(true));
        ON_CALL(*this, on_app_activate()).WillByDefault(Return(true));
        ON_CALL(*this, on_img_activate()).WillByDefault(Return(true));
    }
};
#pragma GCC diagnostic pop

using WriteVerifyConf_NiceMock = ::testing::NiceMock<WriteVerifyConf_Mock>;
using WriteVerifyConf_MockPtr  = std::unique_ptr<WriteVerifyConf_NiceMock>;
extern WriteVerifyConf_MockPtr WriteVerifyConf_mock;

class WriteVerifyConf
{
public:
    static WriteVerifyConf_MockPtr make_mock()
    {
        return std::make_unique<WriteVerifyConf_NiceMock>();
    }

    static WriteVerifyConf_Mock& mock() { return *WriteVerifyConf_mock; }

public:
    static bool on_app_install() noexcept { return mock().on_app_install(); }

    static bool on_img_install() noexcept { return mock().on_img_install(); }

    static bool on_app_activate() noexcept { return mock().on_app_activate(); }

    static bool on_img_activate() noexcept { return mock().on_img_activate(); }
};

#endif

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_CONF_H_
