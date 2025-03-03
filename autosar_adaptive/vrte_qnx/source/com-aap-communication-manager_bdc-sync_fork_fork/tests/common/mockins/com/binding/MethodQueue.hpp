#ifndef COM_BINDING_METHODQUEUE_HPP
#define COM_BINDING_METHODQUEUE_HPP

#include "ara/com/e2e/types.h"
#include "com/Types.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Placeholder.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace binding
{
template<size_t NMethods>
class MethodQueue
{
public:
    using E2EErrorHandler
        = std::function<void(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter)>;
    using Command = pipc::utils::Command<void(pipc::utils::Placeholder&)>;
    using Mode    = ara::com::MethodCallProcessingMode;

    MethodQueue(Mode)
    {
    }

    MOCK_METHOD0(start, void());
    MOCK_METHOD0(stop, void());
    MOCK_METHOD1(addMethodInvocation, void(Command));
    MOCK_METHOD0(ProcessNextMethodCall, Future<bool>());
    MOCK_METHOD1(setE2EErrorHandler, void(E2EErrorHandler f_handler));
    MOCK_METHOD3(invokeE2EErrorHandler,
                 void(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter));
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_METHODQUEUE_HPP
