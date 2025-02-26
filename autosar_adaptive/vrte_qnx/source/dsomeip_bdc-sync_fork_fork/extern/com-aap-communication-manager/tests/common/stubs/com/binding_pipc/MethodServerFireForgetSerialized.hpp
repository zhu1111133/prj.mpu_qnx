/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODSERVERFIREFORGETSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODSERVERFIREFORGETSERIALIZED_HPP

#include "config/Service.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"
#include "mocks/ara/com/Mock_ISkeletonMethod.hpp"
#include "pipc/session/ProviderId.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"
#include "serializer/ISerializer.hpp"

namespace com
{
namespace binding
{
template<size_t NMethods>
class MethodQueue;
}

namespace binding_pipc
{
/** \brief Stub class for MethodServerFireForgetSerialized. */
template<typename TMethodQueue, typename... TArgs>
class MethodServerFireForgetSerialized
    : public testing::NiceMock<ara::com::testing::Mock_ISkeletonMethodFireForget<TArgs...>>
{
public:
    template<typename... Args>
    MethodServerFireForgetSerialized(const Args&...)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERFIREFORGETSERIALIZED_HPP
