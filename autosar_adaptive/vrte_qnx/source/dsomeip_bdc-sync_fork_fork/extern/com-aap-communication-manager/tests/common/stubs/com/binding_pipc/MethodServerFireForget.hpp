/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODSERVERFIREANDFORGET_HPP
#define COM_BINDING_PIPC_METHODSERVERFIREANDFORGET_HPP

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
/** \brief Stub class for MethodServerFireForgetSerialized. */
template<typename TMethodQueue, typename... TArgs>
class MethodServerFireForget : public testing::NiceMock<ara::com::testing::Mock_ISkeletonMethodFireForget<TArgs...>>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using Command      = pipc::utils::Command<void(utils::Placeholder&)>;
    using RequestTuple = std::tuple<TArgs...>;

    template<typename... TArgs2>
    MethodServerFireForget(TArgs2&&...)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERFIREANDFORGET_HPP
