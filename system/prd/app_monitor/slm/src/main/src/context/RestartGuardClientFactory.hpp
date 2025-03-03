#ifndef SRC_MAIN_SRC_CONTEXT_RESTART_GUARD_CLIENT_FACTORY_HPP
#define SRC_MAIN_SRC_CONTEXT_RESTART_GUARD_CLIENT_FACTORY_HPP
#include <stdint.h>
#include <string>

namespace prd
{

enum class RestartGuardState : int8_t
{
    OK = 0,
    FAIL,
    NOT_SUPPORTED
};

class IRestartGuardClient
{
public:
    virtual ~IRestartGuardClient() noexcept = default;
    /// @brief register self to ham for restart
    /// @return OK on success, an error code on failure.
    virtual RestartGuardState Register(const std::string& config_file) = 0;
    virtual void Unregister() = 0;
};

class RestartGuardClientFactory
{
public:
    RestartGuardClientFactory() = default;
    ~RestartGuardClientFactory() = default;
    static IRestartGuardClient* Create();
};

}  // namespace prd

#endif  // SRC_MAIN_SRC_CONTEXT_RESTART_GUARD_CLIENT_FACTORY_HPP

