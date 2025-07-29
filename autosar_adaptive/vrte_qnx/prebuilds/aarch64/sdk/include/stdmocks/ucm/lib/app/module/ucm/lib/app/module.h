//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/app/module.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_APP__MODULE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_APP__MODULE_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include "ucm/lib/fun/string.h"

#include "ucm/mock/sequence.h"
#include "ucm/lib/app/module_task.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace app {

class Module : virtual protected ucm::mock::Sequence
{
protected:
    struct Info
    {
        fun::string name{};
        fun::string version{};
        fun::string buildid{};
        fun::string githash{};
    };

    explicit Module(Info&&) {}

public:
    Module(Module&&)      = delete;
    Module(Module const&) = delete;

    Module& operator=(Module&&)      = delete;
    Module& operator=(Module const&) = delete;

    virtual ~Module() = default;

    const fun::string& name() const noexcept
    {
        return pop<fun::string const&>();
    }
    const fun::string& version() const noexcept
    {
        return pop<fun::string const&>();
    }
    const fun::string& buildid() const noexcept
    {
        return pop<fun::string const&>();
    }
    const fun::string& logname() const noexcept
    {
        return pop<fun::string const&>();
    }

    bool setup_config() noexcept { return pop<bool>(); }
    bool parse_config() noexcept { return pop<bool>(); }
    bool setup_module() noexcept { return pop<bool>(); }
    bool startoff_module() noexcept { return pop<bool>(); }
    bool shutdown_module() noexcept { return pop<bool>(); }

protected:
    fun::vector<std::unique_ptr<ModuleTask>> startoff_module_tasks_{};
    fun::vector<std::unique_ptr<ModuleTask>> shutdown_module_tasks_{};

    virtual bool setup_config_derived() noexcept    = 0;
    virtual bool parse_config_derived() noexcept    = 0;
    virtual bool setup_module_derived() noexcept    = 0;
    virtual bool startoff_module_derived() noexcept = 0;
    virtual bool shutdown_module_derived() noexcept = 0;
};

}  // namespace app
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_APP__MODULE_H_
