#include "NoGuardClient.hpp"

namespace prd
{

IRestartGuardClient* RestartGuardClientFactory::Create()
{
    return new NoGuardClient();
}

RestartGuardState NoGuardClient::Register(const std::string& config_file)
{
    static_cast<void>(config_file);

    return RestartGuardState::NOT_SUPPORTED;
}

void NoGuardClient::Unregister()
{

}

}  // namespace prd

