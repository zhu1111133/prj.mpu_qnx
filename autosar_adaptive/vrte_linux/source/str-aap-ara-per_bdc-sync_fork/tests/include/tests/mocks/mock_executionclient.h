/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_EXECUTIONCLIENT_H
#define MOCK_EXECUTIONCLIENT_H

#include "utils/execution_client.h"

// this is obtained from the _dep folder
#include "../share/include/mocks/Mock_IExecutionClientExt.hpp"
#include "../share/include/mocks/Mock_IExecutionClient_R1911.hpp"

std::shared_ptr<::exm::testing::Mock_IExecutionClient_R1911> MockExecutionClientPtr = nullptr;
std::shared_ptr<bosch::vrte::exm::Mock_IExecutionClientExt> MockExecutionClientExtPtr = nullptr;

namespace utils
{
// interface
std::shared_ptr<ara::exec::IExecutionClient>
make_ExecutionClient()
{
    if (!MockExecutionClientPtr)
    {
        ::MockExecutionClientPtr = std::make_shared<::exm::testing::Mock_IExecutionClient_R1911>();
    }
    return MockExecutionClientPtr;
}

std::shared_ptr<bosch::vrte::exm::IExecutionClientExt>
make_ExecutionClientExt()
{
    if (!MockExecutionClientExtPtr)
    {
        ::MockExecutionClientExtPtr = std::make_shared<bosch::vrte::exm::Mock_IExecutionClientExt>();
    }
    return MockExecutionClientExtPtr;
}

}  // namespace utils

// give up the reference to the smart pointer so it will be deleted
void
delete_ExecutionClient()
{
    MockExecutionClientPtr = nullptr;
}

void
delete_ExecutionClientExt()
{
    MockExecutionClientExtPtr = nullptr;
}

#endif  // MOCK_EXECUTIONCLIENT_H
