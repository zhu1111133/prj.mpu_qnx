/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP

#include "ara/com/types.h"
#include "config/IServiceIntfCfg.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"
#include "mocks/ara/com/Mock_IProxyMethod.hpp"
#include "pipc/session/ProviderId.hpp"
#include "serializer/ArgumentSerializerCarrier.hpp"
#include "serializer/IDeserializer.hpp"

namespace com
{
namespace binding_pipc
{
/** \brief Stub class for MethodClientSerialized. */
template<typename MethodOutput_T, typename... TArgs>
class MethodClientSerialized : public testing::NiceMock<ara::com::testing::Mock_IProxyMethod<MethodOutput_T, TArgs...>>
{
public:
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    /** @brief Constructor for IPC and Some/Ip deployment with non-void inputs. */
    template<typename ContextT, typename ConfigType>
    MethodClientSerialized(const ContextT&,
                           const ConfigType&,
                           UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>>&&,
                           UniquePtr<e2e::IE2EProtector>&&,
                           UniquePtr<serializer::IDeserializer<MethodOutput_T>>&& = nullptr,
                           UniquePtr<e2e::IE2EChecker>&&                          = nullptr)
    {
    }

    /** @brief Constructor for IPC and Some/Ip deployment with void inputs. */
    template<typename ContextT, typename ConfigType>
    MethodClientSerialized(const ContextT&,
                           const ConfigType&,
                           UniquePtr<serializer::IDeserializer<MethodOutput_T>>&& = nullptr,
                           UniquePtr<e2e::IE2EChecker>&&                          = nullptr)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP
