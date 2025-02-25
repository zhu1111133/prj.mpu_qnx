#include <sstream>
#include <string>

#include "HamClient.hpp"

#include "log/Log.hpp"

namespace prd
{

IRestartGuardClient* RestartGuardClientFactory::Create()
{
    return new HamClient();
}

RestartGuardState HamClient::Register(const std::string& config_file)
{
    ham_entity_t *ehdl{nullptr};
    ham_condition_t *chdl{nullptr};
    ham_action_t *ahdl{nullptr};
   
    std::ostringstream format;
    format << RUN_CONTEXT_PREFIX << "/bin/" << PRD_EXE_NAME
        << " --" << LAUNCH_PARAMETER_CRASHED
        << " --" << LAUNCH_PARAMETER_CONFIG_PATH << " " << config_file;
        
    std::string executable = format.str();
    PRD_Log(Severity::INFO, "Register(): executable:%s", executable.c_str());

    int r = ham_connect(0);
    if (0 != r) {
        PRD_Log(Severity::ERROR, "Register(): ham_connect() - failed");
        return RestartGuardState::FAIL;                
    }
    RestartGuardState rv = RestartGuardState::OK;
    // attach em as a self-attached entity
    ehdl = ham_attach_self("exmd", 0, 0, 0, 0);
    if (ehdl == NULL) {
        if (errno != EEXIST) {    
            PRD_Log(Severity::ERROR, "Register(): ham_attach() - failed");
            rv = RestartGuardState::FAIL;
        } else {
            PRD_Log(Severity::INFO, "Register(): ham_attach() - already registered before");
            rv = RestartGuardState::OK;
        }
        goto ATTACH_FAILED;
    }

    chdl = ham_condition(ehdl, CONDDEATH, "death", HREARMAFTERRESTART);
    if (chdl == NULL) {
        PRD_Log(Severity::ERROR, "Register(): ham_condition() - failed");
        rv = RestartGuardState::FAIL;
        goto CONDITION_FAILED;
    }

    ahdl = ham_action_restart(chdl, "restart", executable.c_str(), HREARMAFTERRESTART);
    if (ahdl == NULL) {
        PRD_Log(Severity::ERROR, "Register(): ham_action_restart() - failed");
        rv = RestartGuardState::FAIL;
        goto ACTION_FAILED;       
    }

    PRD_Log(Severity::INFO, "HAM Register(): successfully");
    ham_disconnect(0);

    ehdl_ = ehdl;
    return RestartGuardState::OK;

ACTION_FAILED:
    ham_condition_remove(chdl, 0);
CONDITION_FAILED:
    ham_detach_self(ehdl, 0);
ATTACH_FAILED:
    ham_disconnect(0);
    return rv;
}

void HamClient::Unregister()
{
    if (ehdl_ == nullptr) {
        PRD_Log(Severity::ERROR, "HAM Unregister(): ehdl_ == nullptr");
        return;
    }

    int r = ham_connect(0);
    if (0 != r) {
        PRD_Log(Severity::ERROR, "HAM Unregister(): ham_connect() - failed");
        return;
    }

    r = ham_detach_self(ehdl_, 0);
    if (0 != r) {
        PRD_Log(Severity::ERROR, "HAM Unregister(): ham_detach_self() - failed, errno:%d", errno);
    }

    PRD_Log(Severity::INFO, "HAM Unregister(): successfully");
    ham_disconnect(0);
}

}  // namespace prd