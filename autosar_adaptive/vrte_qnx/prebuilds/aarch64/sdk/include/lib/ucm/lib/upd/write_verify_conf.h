//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/upd/write_verify_conf.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_CONF_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_CONF_H_

#include "ucm/lib/cfg/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

/// @class WriteVerifyConf write_verify_helpers.h ucm/lib/upd/write_verify_helpers.h
/// @ingroup bosch_vrte_ucm_lib_upd
/// @brief Provide configuration variables for write verification
///
class WriteVerifyConf
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__Conf, ctor);
    FRIEND_TEST(Test__ucm_lib_upd__Conf, config1);
    FRIEND_TEST(Test__ucm_lib_upd__Conf, config2);
    FRIEND_TEST(Test__ucm_lib_upd__Conf, config3);
    FRIEND_TEST(Test__ucm_lib_upd__Conf, config4);
#endif

public:
    static bool config() noexcept;

    explicit WriteVerifyConf() noexcept = default;

    WriteVerifyConf(WriteVerifyConf&&)      = default;
    WriteVerifyConf(const WriteVerifyConf&) = default;

    WriteVerifyConf& operator=(WriteVerifyConf&&)      = default;
    WriteVerifyConf& operator=(const WriteVerifyConf&) = default;

    virtual ~WriteVerifyConf() = default;

    /// @brief Check if write verification is enabled for tar extract.
    static bool on_app_install() noexcept;

    /// @brief Check if write verification is enabled for image install.
    static bool on_img_install() noexcept;

    /// @brief Check if write verification is enabled for app activation.
    static bool on_app_activate() noexcept;

    /// @brief Check if write verification is enabled for img activation.
    static bool on_img_activate() noexcept;

private:
    static bool on_app_install_;
    static bool on_img_install_;
    static bool on_app_activate_;
    static bool on_img_activate_;
};

inline bool WriteVerifyConf::on_app_install() noexcept
{
    return on_app_install_;
}

inline bool WriteVerifyConf::on_img_install() noexcept
{
    return on_img_install_;
}

inline bool WriteVerifyConf::on_app_activate() noexcept
{
    return on_app_activate_;
}

inline bool WriteVerifyConf::on_img_activate() noexcept
{
    return on_img_activate_;
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_CONF_H_
