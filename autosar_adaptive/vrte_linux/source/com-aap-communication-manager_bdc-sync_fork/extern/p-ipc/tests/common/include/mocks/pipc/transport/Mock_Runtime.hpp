/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_TRANSPORT_TESTING_MOCK_RUNTIME_HPP
#define PIPC_TRANSPORT_TESTING_MOCK_RUNTIME_HPP

#include "Mock_MsgDispatcher.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace transport
{
namespace mock
{
class Mock_Runtime
{
public:
    static Mock_MsgDispatcher& GetDispatcher()
    {
        static Mock_MsgDispatcher instance;
        return instance;
    }
};

} // namespace mock
} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_TESTING_MOCK_RUNTIME_HPP
