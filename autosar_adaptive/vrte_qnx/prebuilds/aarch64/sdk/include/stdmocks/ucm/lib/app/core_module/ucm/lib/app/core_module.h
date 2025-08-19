//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/app/core_module.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_APP_CORE_MODULE_H_
#define UCM_AAP_LIBRARY_LIB_APP_CORE_MODULE_H_

#include <memory>

#include "ucm/mock/sequence.h"

#include "ucm/lib/app/module.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/upd/transactions_manager.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace app {

class CoreModule final : public Module, virtual protected ucm::mock::Sequence
{
public:
    explicit CoreModule()
        : Module(Module::Info{"ModuleTest", "0.0.1", "1234", "AABBCCDD"})
        , context_(CoreContext::create())
    {}

    CoreModule(CoreModule&&) noexcept   = delete;
    CoreModule& operator=(CoreModule&&) = delete;

    CoreModule(const CoreModule&)            = delete;
    CoreModule& operator=(const CoreModule&) = delete;

    virtual ~CoreModule() = default;

    // *************************************************************************
    // Accessors Can be called in any phase
    // *************************************************************************

    upd::TransactionsManager& transactions_manager() noexcept;

    void parser_set(std::unique_ptr<cfg::Parser>&&) {}

    CoreContext& context() noexcept;

protected:
    bool setup_config_derived() noexcept override { return true; }
    bool parse_config_derived() noexcept override { return true; }
    bool setup_module_derived() noexcept override { return true; }
    bool startoff_module_derived() noexcept override { return true; }
    bool shutdown_module_derived() noexcept override { return true; }

private:
    // The instances below are available always
    CoreContext& context_;
};

inline CoreContext& CoreModule::context() noexcept
{
    return context_;
}

inline upd::TransactionsManager& CoreModule::transactions_manager() noexcept
{
    return pop<upd::TransactionsManager&>();
}

}  // namespace app
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_APP_CORE_MODULE_H_
