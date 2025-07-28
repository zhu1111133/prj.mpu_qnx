/// @copyright : 2022 Robert Bosch GmbH. All rights reserve

#ifndef COM_BINDING_PIPC_METHODCLIENTFIREFORGETSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODCLIENTFIREFORGETSERIALIZED_HPP

#include "ara/com/types.h"
#include "config/IServiceIntfCfg.hpp"
#include "e2e/IE2EProtector.hpp"
#include "mocks/ara/com/Mock_IProxyMethod.hpp"
#include "pipc/session/ProviderId.hpp"
#include "serializer/ArgumentSerializerCarrier.hpp"

namespace com
{
namespace binding_pipc
{
/** \brief Stub class for MethodClientFireForgetSerialized. */
template<typename... TArgs>
class MethodClientFireForgetSerialized : public testing::NiceMock<ara::com::testing::Mock_IProxyMethodFireForget<TArgs...>>
{
public:
    template<typename T>
    using UniquePtr      = ara::com::UniquePtr<T>;
    using IE2EProtector  = ::com::e2e::IE2EProtector;
    using PipcProviderId = pipc::session::ProviderId;

    /** @brief Constructor for IPC deployment. */
    MethodClientFireForgetSerialized(const config::DeploymentContextIpc&,
                                     const config::MethodCfgIpc&,
                                     UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>>&&,
                                     UniquePtr<IE2EProtector>&&)
    {
    }

    /** @brief Constructor for Some/Ip deployment. */
    MethodClientFireForgetSerialized(const config::DeploymentContextSomeIp&,
                                     const config::MethodCfgSomeIp&,
                                     UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>>&&,
                                     UniquePtr<IE2EProtector>&&)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENTFIREFORGETSERIALIZED_HPP
