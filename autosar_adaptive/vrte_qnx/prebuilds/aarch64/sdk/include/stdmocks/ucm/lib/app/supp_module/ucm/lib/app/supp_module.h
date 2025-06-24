//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/app/supp_module.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_APP__SUPP_MODULE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_APP__SUPP_MODULE_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include "ucm/lib/fun/string.h"

#include "ucm/mock/sequence.h"

#include "ucm/lib/app/module.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/upd/transactions_manager.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace app {

class SuppModule : public Module, virtual protected ucm::mock::Sequence
{
protected:
    explicit SuppModule(CoreContext& ctx, upd::TransactionsManager& tmanager,
                        const fun::string& name, const fun::string& version,
                        const fun::string& buildid, const fun::string& githash)
        : Module(Module::Info{name, version, buildid, githash})
        , context_{ctx}
        , tmanager_{tmanager}
    {}

    bool on_error(const char*, const OldError&) noexcept { return pop<bool>(); }

    bool on_error(const char*, const lib::err::Error&) noexcept
    { return pop<bool>(); }

    bool on_exception(const char*, const std::exception&) noexcept
    {
        return pop<bool>();
    }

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
