/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "bosch/vrte/exm/ExecutionClientExt.hpp"
#include "pipc/sd/Runtime.hpp"
#include "utils/EnVariables.hpp"

#include "gtest/gtest.h"

/**
 * @test Check that pipc::sd::Runtime::GetInstance() works with env variable, and that is the same value used by
 * ExecutionClientExt.
 */
TEST(runtime_CT, TestRuntimeEnVariableSet)
{
    const char* envProcIdentifier = "aaabbb1234";

    bosch::vrte::exm::ExecutionClientExt client;
    ASSERT_EQ(strcmp(client.GetProcessIdentifier(), envProcIdentifier), 0);
    ASSERT_EQ(strcmp(::pipc::sd::Runtime::GetInstance().getProcessId(), envProcIdentifier), 0);
}
