#ifndef TEST_CONTROLLER_IMPL_HPP
#define TEST_CONTROLLER_IMPL_HPP

// #define STDOUT_MAX_LOG_LEVEL 6

#include "TestControllerDefines.hpp"
#include "ara/com/types.h"
#include "com/testing/testcontroller_proxy.h"

#include "gtest/gtest.h"

using namespace std::chrono_literals;

class TestControllerProxyImpl : public com::testing::proxy::TestControllerProxy
{
    using BaseClass = com::testing::proxy::TestControllerProxy;

public:
    using BaseClass::BaseClass;

    /**
     * @brief Call an action without return value and get the future of the method call.
     *
     * Calls the action on the test controller Skeleton and returns the future of the method call.
     *
     * @tparam TContainer The type of the variant for the message container.
     * @tparam TRequestMsg The type of the message.
     * @param msg The message of type TRequestMsg.
     */
    template<typename TContainer, typename TRequestMsg>
    ara::core::Future<com::testing::OutputcallCommand> callActionAndGetFuture(const TRequestMsg& msg)
    {
        TContainer msgContainer;
        msgContainer.emplace(std::move(msg));
        ara::core::Array<uint8_t, 64>* requestMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(&msgContainer);
        return (this->callCommand(*requestMsg));
    }

    /**
     * @brief Call an action without return value.
     *
     * Calls the action on the test controller Skeleton and waits up to *timeout* seconds for a reply.
     * The function returns either if the future of the method call is ready or if a timeout occurred.
     * If a timeout occurred, the function triggers a test failure.
     *
     * @tparam TContainer The type of the variant for the message container.
     * @tparam TRequestMsg The type of the message.
     * @param msg The message of type TRequestMsg.
     * @param timeout The timeout in seconds.
     */
    template<typename TContainer, typename TRequestMsg>
    void callAction(const TRequestMsg& msg, std::chrono::seconds timeout = 100s)
    {
        auto response = callActionAndGetFuture<TContainer>(msg);
        response.wait_for(timeout);
        ASSERT_TRUE(response.is_ready()) << "Timeout ocurred when receiving the reply for callAction";
    }

    /**
     * @brief Call an action with return value.
     *
     * Calls the action on the test controller Skeleton and waits up to *timeout* seconds for a reply.
     * The function returns either if the future of the method call is ready or if a timeout occurred.
     * If a timeout occurred, the function triggers a test failure.
     *
     * @tparam TContainer The type of the variant for the message container.
     * @tparam TRequestMsg The type of the message.
     * @param msg The message of type TRequestMsg.
     * @param timeout The timeout in seconds.
     * @return The value stored in the response.
     */
    template<typename TContainer, typename TRequestMsg>
    TContainer callActionWithReturn(const TRequestMsg& msg, std::chrono::seconds timeout = 100s)
    {
        auto result = callActionWithResult<TContainer, TRequestMsg>(msg, timeout);
        if (!result.HasValue())
        {
            std::abort();
        }

        return std::move(result.Value());
    }

    /**
     * @brief Call an action with result value and return it.
     *
     * Calls the action on the test controller Skeleton and waits up to *timeout* seconds for a reply.
     * The function returns either if the future of the method call is ready or if a timeout occurred.
     *
     * @tparam TContainer The type of the variant for the message container.
     * @tparam TRequestMsg The type of the message.
     * @param msg The message of type TRequestMsg.
     * @param timeout The timeout in seconds.
     * @return A result holding either the value stored in the response or the
     *         error code.
     */
    template<typename TContainer, typename TRequestMsg>
    ara::core::Result<TContainer, ara::core::ErrorCode> callActionWithResult(const TRequestMsg& msg,
                                                                             std::chrono::seconds timeout = 100s)
    {
        TContainer msgContainer;
        msgContainer.emplace(std::move(msg));
        ara::core::Array<uint8_t, 64>* requestMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(&msgContainer);
        auto future                               = this->callCommand(*requestMsg);
        ara::core::future_status status           = future.wait_for(timeout);

        if (status != ara::core::future_status::kReady)
        {
            std::cerr << "Timeout ocurred when receiving the reply for callActionWithReturn." << std::endl;
            return ara::core::Result<TContainer, ara::core::ErrorCode>{
                ara::core::ErrorCode{ara::com::ComErrc::kServiceNotAvailable}};
        }

        auto result = future.GetResult();
        if (!result.HasValue())
        {
            std::cerr << "Received a future with an error instead of a value." << std::endl;
            std::cerr << "Error: " << result.Error() << std::endl;
            return ara::core::Result<TContainer, ara::core::ErrorCode>{result.Error()};
        }

        ara::core::Array<uint8_t, 64> responseMsg = result.Value().response;
        TContainer responseContainer              = *reinterpret_cast<TContainer*>(&responseMsg);
        return responseContainer;
    }
};

#endif // TEST_CONTROLLER_IMPL_HPP
