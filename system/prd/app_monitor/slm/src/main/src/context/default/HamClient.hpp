#ifndef SRC_MAIN_SRC_CONTEXT_DEFAULT_RESTART_GUARD_CLIENT_HPP
#define SRC_MAIN_SRC_CONTEXT_DEFAULT_RESTART_GUARD_CLIENT_HPP

#include <string>

#include <ha/ham.h>
#include <sys/netmgr.h>

#include "RestartGuardClientFactory.hpp"

namespace prd
{

class HamClient : public IRestartGuardClient
{
public:
    HamClient() = default;
    ~HamClient() noexcept = default;

    virtual RestartGuardState Register(const std::string& config_file) override;
    virtual void Unregister() override;
private:
    ham_entity_t *ehdl_{nullptr};  
};

}  // namespace prd

#endif /* SRC_MAIN_SRC_CONTEXT_DEFAULT_RESTART_GUARD_CLIENT_HPP */