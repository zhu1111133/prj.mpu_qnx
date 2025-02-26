/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef COM_UTILS_MOCK_CALLBACKDISPATCHER_HPP
#define COM_UTILS_MOCK_CALLBACKDISPATCHER_HPP

#include "gmock/gmock.h"

namespace com
{
namespace utils
{
namespace mock
{
class Mock_CallbackDispatcher
{
public:
    Mock_CallbackDispatcher()
    {
    }
    MOCK_METHOD0(start, void());
    MOCK_METHOD0(stop, void());
    MOCK_METHOD0(notify, void());
    // MOCK_METHOD1(setReceiveHandler, void(std::function<void()>)); //
    void registerCallback(std::function<void()> callback)
    {
        registeredCallback = callback;
    }
    MOCK_METHOD0(loop, void());

    std::function<void()> registeredCallback;
};
} // namespace mock
} // namespace utils
} // namespace com

#endif
