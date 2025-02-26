#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/ExecutionClientExt.hpp"

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "exm_config/src/TestConfig.hpp"
#include "AraExecMacros.hpp"

#include <stdio.h>
#include <libgen.h>

namespace exm {
namespace testing {

TEST(process_test_app_A, run)
{
    bosch::vrte::exm::ExecutionClientExt clientExt;

}

} //namespace testing
} // namespace exm

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_REPORT_STATE_OK(kRunning);

    TEST_START(basename(argv[0]));

    int result = RUN_ALL_TESTS();
    if (result != 0)
    {
        TEST_FAILED("One or more test cases failed.");
    }
    else
    {
        TEST_PASSED();
    }
     #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif
    return result;
}


