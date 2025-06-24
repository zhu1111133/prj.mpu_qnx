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

/// @file         ucm/lib/app/module.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_APP__MODULE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_APP__MODULE_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/app/module_task.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace app {

class Module
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_app_module, setup_config);
    FRIEND_TEST(Test_ucm_lib_app_module, parse_config);
    FRIEND_TEST(Test_ucm_lib_app_module, setup_module);
    FRIEND_TEST(Test_ucm_lib_app_module, startoff_module);
    FRIEND_TEST(Test_ucm_lib_app_module, shutdown_module);
    FRIEND_TEST(Test_ucm_lib_app_module, inline_functions);
#endif

    enum class State : unsigned
    {
        kIdle,
        kSetupConfig,
        kParseConfig,
        kSetupModule,
        kStartoffModule,
        kShutdownModule,
    };

    static const char* cstr(State state) noexcept;

protected:
    // RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
    struct Info
    {
        fun::string name;
        fun::string version;
        fun::string buildid;
        fun::string githash;
    };

    explicit Module(Info&& data);

public:
    Module(Module&&)      = delete;
    Module(Module const&) = delete;

    Module& operator=(Module&&)      = delete;
    Module& operator=(Module const&) = delete;

    virtual ~Module() = default;

    const fun::string& name() const noexcept;
    const fun::string& version() const noexcept;
    const fun::string& buildid() const noexcept;
    const fun::string& githash() const noexcept;
    const fun::string& logname() const noexcept;

    /// @brief The method is called before the configuration is parsed.
    /// All setup/registration that do not require configuration happens here
    bool setup_config() noexcept;

    /// @brief The method is called to parse the configuration.
    /// Only the configuration parsing and related variables initializations
    /// happens here.
    bool parse_config() noexcept;

    /// @brief The method is called after the configuration is created/parsed.
    /// All setup/registrations that depend on the configuration happens here
    bool setup_module() noexcept;

    /// @brief The method is called to "start" the module.
    /// The routines executed/threads started should not depend on modules
    /// that are initialized after the current module.
    bool startoff_module() noexcept;

    /// @brief The method is called to shutdown the module and its threads
    bool shutdown_module() noexcept;

protected:
    State state_{State::kIdle};
    fun::vector<std::unique_ptr<ModuleTask>> startoff_module_tasks_{};
    fun::vector<std::unique_ptr<ModuleTask>> shutdown_module_tasks_{};

    const State& state() const noexcept;

    virtual bool setup_config_derived() noexcept    = 0;
    virtual bool parse_config_derived() noexcept    = 0;
    virtual bool setup_module_derived() noexcept    = 0;
    virtual bool startoff_module_derived() noexcept = 0;
    virtual bool shutdown_module_derived() noexcept = 0;

private:
    Info info_;
    fun::string logname_;

    bool startoff_module_exec() noexcept;
    bool shutdown_module_exec() noexcept;
};

inline const fun::string& Module::name() const noexcept
{
    return info_.name;
}

inline const fun::string& Module::version() const noexcept
{
    return info_.version;
}

inline const fun::string& Module::buildid() const noexcept
{
    return info_.buildid;
}

inline const fun::string& Module::githash() const noexcept
{
    return info_.githash;
}

inline const fun::string& Module::logname() const noexcept
{
    return logname_;
}

inline const Module::State& Module::state() const noexcept
{
    return state_;
}

}  // namespace app
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_APP__MODULE_H_
