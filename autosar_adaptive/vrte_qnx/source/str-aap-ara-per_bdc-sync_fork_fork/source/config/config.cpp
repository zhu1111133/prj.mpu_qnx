/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config.h"

#include "_detail/config_internal.h"
#include "utils/common.h"

#include <ara/core/abort.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/optional.h>
#include <ara/core/span.h>
#include <ara/core/string_view.h>
#include <ara/core/result.h>

#include <atomic>

using ara::core::InstanceSpecifier;
using ara::core::Optional;
using ara::core::Result;
using ara::core::Span;
using ara::core::StringView;

// anonymous namespace, gives internal linkage to all symbols
namespace
{
/// @brief Holds all internal configuration state.
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "If modify it, the change in data structure will break the current design.", true);
config::_detail::ConfigInternal s_config {};

/// @brief   Caches the first result of ConfigInternal(...) and stores it in s_config.
/// @details Is thread-safe.
Result<void>
initConfigOnce() noexcept
{
    auto initFn { []() noexcept -> Result<void> {
        Result<void> res;
        s_config = config::_detail::ConfigInternal(res);
        return res;
    } };
    // initialisation of static function locals is thread-safe and guaranteed to only happen once
    // this means we don't need to use std::mutex or std::once_flag to protect init() from being called more than once
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Because static function local used to initialize a variable only once.", true);
    static const Result<void> res { initFn() };
    return res;
}

/// @brief Set when getConfig() or Config() is called for the first time.
/// @note  Used over atomic_bool because it is guaranteed to be lock-free.
// do not use {} init here, some definitions of ATOMIC_FLAG_INIT already have {} in them
// coverity[autosar_cpp14_a8_5_2_violation:FALSE] : do not use {} init here, some definitions of ATOMIC_FLAG_INIT already have {} in them
std::atomic_flag s_configRequested = ATOMIC_FLAG_INIT;

}  // namespace

// definitions for declarations from header file
namespace config
{
Result<Config>
getConfig() noexcept
{
    static_cast<void>(s_configRequested.test_and_set());
    Result<void> res { initConfigOnce() };
    EXCLUDE_COVERAGE_START("Cannot cover conditionals that depend on internal static globals");
    if (res.HasValue())
    {
        return Config();
    }
    else
    {
        return Result<Config>::FromError(res.Error());
    }
    EXCLUDE_COVERAGE_END();
}

Config::Config() noexcept
{
    // safety check
    bool isFirstCall { !s_configRequested.test_and_set() };
    Result<void> res { initConfigOnce() };
    EXCLUDE_COVERAGE_START("Cannot cover conditionals that depend on internal static globals");
    if (isFirstCall || !res.HasValue())
    {
        ara::core::Abort("Illegal call to config::Config() constructor before successful call to config::getConfig()");
    }
    EXCLUDE_COVERAGE_END();
}

StringView
Config::centralStorageUri() const noexcept
{
    return s_config.centralStorageUri();
}

Span<const FileStorage>
Config::fileStorages() const noexcept
{
    return s_config.fsList();
}

Span<const KeyValueStorage>
Config::keyValueStorages() const noexcept
{
    return s_config.kvsList();
}

Optional<FileStorage>
Config::fileStorage(StringView portName) const noexcept
{
    auto it { s_config.fsIndexMap().find(portName) };
    if (it != s_config.fsIndexMap().end())
    {
        return s_config.fsList()[it->second];
    }
    else
    {
        return ara::core::nullopt;
    }
}

Optional<KeyValueStorage>
Config::keyValueStorage(StringView portName) const noexcept
{
    auto it { s_config.kvsIndexMap().find(portName) };
    if (it != s_config.kvsIndexMap().end())
    {
        return s_config.kvsList()[it->second];
    }
    else
    {
        return ara::core::nullopt;
    }
}

Optional<FileStorage>
// coverity[autosar_cpp14_a15_5_2_violation] The design of the program does not raise the std::terminate exception.
// coverity[autosar_cpp14_a15_5_3_violation] The design of the program does not raise the std::terminate exception.
// coverity[exn_spec_violation] No try-catch is required because the design of the program does not raise exceptions.
Config::fileStorage(const InstanceSpecifier& instanceSpecifier) const noexcept
{
    StringView portName { instanceSpecifier.ToString() };
    auto lastSeparatorPos { portName.rfind("/") };
    if (lastSeparatorPos != StringView::npos)
    {
        ++lastSeparatorPos;
        // coverity[autosar_cpp14_a15_4_2_violation] The design of the program does not raise the std::out_of_range exception.
        portName = portName.substr(lastSeparatorPos);
    }
    return fileStorage(portName);
}

Optional<KeyValueStorage>
// coverity[autosar_cpp14_a15_5_2_violation] The design of the program does not raise the std::terminate exception.
// coverity[autosar_cpp14_a15_5_3_violation] The design of the program does not raise the std::terminate exception.
// coverity[exn_spec_violation] No try-catch is required because the design of the program does not raise exceptions.
Config::keyValueStorage(const InstanceSpecifier& instanceSpecifier) const noexcept
{
    StringView portName { instanceSpecifier.ToString() };
    auto lastSeparatorPos { portName.rfind("/") };
    if (lastSeparatorPos != StringView::npos)
    {
        ++lastSeparatorPos;
        // coverity[autosar_cpp14_a15_4_2_violation] The design of the program does not raise the std::out_of_range exception.
        portName = portName.substr(lastSeparatorPos);
    }
    return keyValueStorage(portName);
}

}  // namespace config
