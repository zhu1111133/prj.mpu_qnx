/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODSERVERSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODSERVERSERIALIZED_HPP

#include "config/Service.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"
#include "mocks/ara/com/Mock_ISkeletonMethod.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/utils/Command.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"
#include "serializer/ISerializer.hpp"

namespace com
{
namespace binding
{
class MethodQueue;
}

namespace binding_pipc
{
/** \brief Stub class for MethodServerSerialized. */
template<typename TOutput, typename... TArgs>
class MethodServerSerialized : public testing::NiceMock<ara::com::testing::Mock_ISkeletonMethod<TOutput, TArgs...>>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using Command      = pipc::utils::Command<void*, void(void*)>;
    using RequestTuple = std::tuple<TArgs...>;
    using Method       = typename ara::com::ISkeletonMethod<TOutput, TArgs...>::Method;
    using MethodQueue  = binding::MethodQueue;

    /** @brief Constructor for IPC deployment. */
    MethodServerSerialized(const config::ipc::DeploymentContext&,
                           const config::ipc::Method&,
                           MethodQueue&,
                           UniquePtr<serializer::ArgumentDeserializerCarrier<sizeof...(TArgs), TArgs...>>&&,
                           UniquePtr<e2e::IE2EChecker>&&,
                           UniquePtr<serializer::ISerializer<TOutput>>,
                           UniquePtr<e2e::IE2EProtector>&&)
    {
    }

    /** @brief Constructor for Some/Ip deployment. */
    MethodServerSerialized(const config::someip::DeploymentContext&,
                           const config::someip::Method&,
                           MethodQueue&,
                           UniquePtr<serializer::ArgumentDeserializerCarrier<sizeof...(TArgs), TArgs...>>&&,
                           UniquePtr<e2e::IE2EChecker>&&,
                           UniquePtr<serializer::ISerializer<TOutput>>,
                           UniquePtr<e2e::IE2EProtector>&&)
    {
    }

    /** @brief Constructor for IPC deployment. */
    MethodServerSerialized(const config::ipc::DeploymentContext&,
                           const config::ipc::Method&,
                           MethodQueue&,
                           UniquePtr<e2e::IE2EChecker>&&,
                           UniquePtr<serializer::ISerializer<TOutput>>,
                           UniquePtr<e2e::IE2EProtector>&&)
    {
    }

    /** @brief Constructor for Some/Ip deployment. */
    MethodServerSerialized(const config::someip::DeploymentContext&,
                           const config::someip::Method&,
                           MethodQueue&,
                           UniquePtr<e2e::IE2EChecker>&&,
                           UniquePtr<serializer::ISerializer<TOutput>>,
                           UniquePtr<e2e::IE2EProtector>&&)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERSERIALIZED_HPP
