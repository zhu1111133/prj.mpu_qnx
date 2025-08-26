//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/app/core_module.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_APP_CORE_MODULE_H_
#define UCM_AAP_LIBRARY_LIB_APP_CORE_MODULE_H_

#include <array>
#include <memory>

#include "ucm/lib/app/module.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/upd/transactions_manager.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace app {

class CoreModule final : public Module
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_app_core_module, CTor);
    FRIEND_TEST(Test_ucm_lib_app_core_module, startoff_module_derived);
    FRIEND_TEST(Test_ucm_lib_app_core_module, shutdown_module_derived);
    FRIEND_TEST(Test_ucm_lib_app_core_module, setup_module_derived);
    FRIEND_TEST(Test_ucm_lib_app_core_module, exm_notify_running);
#endif

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static size_t service_maxnum{32U};

public:
    explicit CoreModule() noexcept;

    CoreModule(CoreModule&&) noexcept   = delete;
    CoreModule& operator=(CoreModule&&) = delete;

    CoreModule(const CoreModule&)            = delete;
    CoreModule& operator=(const CoreModule&) = delete;

    ~CoreModule();

    // *************************************************************************
    // Accessors Can be called in any phase
    // *************************************************************************

    CoreContext& context() noexcept;
    upd::TransactionsManager& transactions_manager() noexcept;

protected:
    bool setup_config_derived() noexcept override;
    bool parse_config_derived() noexcept override;
    bool setup_module_derived() noexcept override;
    bool startoff_module_derived() noexcept override;
    bool shutdown_module_derived() noexcept override;

private:
    // The instances below are available always
    CoreContext& context_;
    upd::TransactionsManager& tmanager_;
    std::array<Service*, service_maxnum> services_{};
};

inline CoreContext& CoreModule::context() noexcept
{
    return context_;
}

inline upd::TransactionsManager& CoreModule::transactions_manager() noexcept
{
    return tmanager_;
}

}  // namespace app
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_APP_CORE_MODULE_H_
