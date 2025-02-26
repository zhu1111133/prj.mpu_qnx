#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/ExecutionClientExt.hpp"

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"
#include "ucm_trigger.hpp"

#include <stdio.h>
#include <libgen.h>

namespace exm {
namespace testing {

TEST(processA, CheckUpdateForParameters)
{
    bosch::vrte::exm::ExecutionClientExt clientExt;

    uid_t uid = getuid();
    ASSERT_EQ(uid, 1000);

    gid_t gid = getgid();
    ASSERT_EQ(gid, 1000);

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

    return 0;
}


