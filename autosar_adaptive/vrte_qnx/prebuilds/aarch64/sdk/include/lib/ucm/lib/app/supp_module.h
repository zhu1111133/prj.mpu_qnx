//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/app/supp_module.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_APP__SUPP_MODULE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_APP__SUPP_MODULE_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/error.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/app/module.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/upd/transactions_manager.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace app {

class SuppModule : public Module
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_app_supp_module, Ctor);
    FRIEND_TEST(Test_ucm_lib_app_supp_module, on_error);
    FRIEND_TEST(Test_ucm_lib_app_supp_module, on_error2);
    FRIEND_TEST(Test_ucm_lib_app_supp_module, on_exception);
#endif

protected:
    explicit SuppModule(CoreContext& ctx, upd::TransactionsManager& tmanager,
                        const fun::string& name, const fun::string& version,
                        const fun::string& buildid, const fun::string& githash);

    bool on_error(const char* log_prefix, const OldError& error) noexcept;

    bool
    on_error(const char* log_prefix, const lib::err::Error& error) noexcept;

    bool on_exception(const char* log_prefix, const std::exception& e) noexcept;

public:
    SuppModule(SuppModule&&)      = delete;
    SuppModule(SuppModule const&) = delete;

    SuppModule& operator=(SuppModule&&)      = delete;
    SuppModule& operator=(SuppModule const&) = delete;

    ~SuppModule() override = default;

protected:
    CoreContext& context_;
    upd::TransactionsManager& tmanager_;
};

}  // namespace app
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_APP__SUPP_MODULE_H_
