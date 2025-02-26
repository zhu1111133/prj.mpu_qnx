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
template<size_t NMethods>
class MethodQueue;
}

namespace binding_pipc
{
/** \brief Stub class for MethodServerSerialized. */
template<typename TMethodQueue, typename TOutput, typename... TArgs>
class MethodServerSerialized : public testing::NiceMock<ara::com::testing::Mock_ISkeletonMethod<TOutput, TArgs...>>
{
public:
    template<typename... Args>
    MethodServerSerialized(const Args&...)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERSERIALIZED_HPP
