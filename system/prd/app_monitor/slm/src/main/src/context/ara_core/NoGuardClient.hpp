#ifndef SRC_MAIN_SRC_CONTEXT_ARA_CORE_NO_GUARD_CLIENT_HPP
#define SRC_MAIN_SRC_CONTEXT_ARA_CORE_NO_GUARD_CLIENT_HPP

#include <string>

#include "RestartGuardClientFactory.hpp"

namespace prd
{

class NoGuardClient : public IRestartGuardClient
{
public:
    NoGuardClient() = default;
    ~NoGuardClient() noexcept override = default;

    RestartGuardState Register(const std::string& config_file) override;
    void Unregister() override;  
};

}  // namespace prd

#endif /* SRC_MAIN_SRC_CONTEXT_ARA_CORE_NO_GUARD_CLIENT_HPP */

