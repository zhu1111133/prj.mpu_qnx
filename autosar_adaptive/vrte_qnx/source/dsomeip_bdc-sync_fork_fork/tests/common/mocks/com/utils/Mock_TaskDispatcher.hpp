/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef COM_UTILS_MOCK_TASKDISPATCHER_HPP
#define COM_UTILS_MOCK_TASKDISPATCHER_HPP

#include "gmock/gmock.h"

namespace com
{
namespace utils
{
namespace mock
{
class Mock_TaskDispatcher
{
public:
    Mock_TaskDispatcher()
    {
    }
    MOCK_METHOD0(start, void());
    MOCK_METHOD0(stop, void());
    MOCK_METHOD0(notify, void());
    // MOCK_METHOD1(setReceiveHandler, void(std::function<void()>)); //
    void setReceiveHandler(std::function<void()> handler)
    {
        (void)handler;
    }
    MOCK_METHOD0(loop, void());
};
} // namespace mock
} // namespace utils
} // namespace com

#endif
