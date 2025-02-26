//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      runmask_check_app.cpp
/// @brief     Test application to check if runmask was set correctly
/// @author    baetz
//=============================================================================

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "ara/exec/execution_client.h"
#include "log/Debug.hpp"
#include "utils/Thread.hpp"
#include "AraExecMacros.hpp"

#include <sys/neutrino.h>
#include <sys/syspage.h>

#include <malloc.h>
#include <stdio.h>
#include <libgen.h>
#include <spawn.h>
#include "FileSync.hpp"

namespace exm {

namespace testing {


int gargc = 0;  ///< Global variable to forward argument count to the tests.
char** gargv;   ///< Global variable to forward arguments to the tests.

/// @brief Test fixture to test runmask settings
///
/// This set of integration tests verifies that the CPU mask settings in ExMConfig
/// is correctly forwarded when Processes are launched.
/// Also, it ensures that all threads within that Process are bound to a dedicated
/// CPU.
class RunmaskSettingTest: public ::testing::Test, public utils::IThread
{
public:
    RunmaskSettingTest() : keepRunning(true)
    {

    }

    bool keepRunning;

    void routine()
    {
        checkCoreMask();
    }

    void checkCoreMask() {

        unsigned int rmask = 0;
        int result = ThreadCtl(_NTO_TCTL_RUNMASK_GET_AND_SET, &rmask);
        ASSERT_NE(result, -1);

        unsigned int isSet = 0;
        unsigned int isSupposedToBeSet = 0;
        DEBUG_INFO_F("Real coremask: %d", rmask);
        for(unsigned int i=0; i < numberOfCPUs; i++) {
            isSet =  RMSK_ISSET( i, &rmask );
            isSupposedToBeSet =  RMSK_ISSET( i, &expectedMask );
            ASSERT_EQ(isSet, isSupposedToBeSet);
        }

        //From http://www.qnx.com/developers/docs/7.0.0/index.html#com.qnx.doc.neutrino.lib_ref/topic/t/threadctl.html#threadctl___NTO_TCTL_RUNMASK_GET_AND_SET
        //-> It is necessary to set the runmask again.
        result = ThreadCtl(_NTO_TCTL_RUNMASK_GET_AND_SET, &rmask);
        ASSERT_NE(result, -1);

        if (busy) {
            while (keepRunning) {
                usleep(1000);
            }
        }

    }
protected:
    void SetUp() override {
        ASSERT_GE(2, gargc);
        DEBUG_INFO_F("Expected coremask: %s", gargv[1]);

        int result = sscanf(gargv[1], "%d", &expectedMask);
        ASSERT_EQ(result, 1);
        numberOfCPUs = _syspage_ptr->num_cpu;

        //Set process to block. This is for debugging purposes.
        if (gargc >= 3) {
            if (0 == strcmp(gargv[2], "--block")) {
                busy = true;
            }
        }
    }

    void TearDown() override {

    }
    unsigned int numberOfCPUs = 0;
    unsigned int expectedMask = 0;
    bool busy = false;

    static constexpr uint16_t NR_OF_THREADS = 16;
};

/// \test Check if the runmask of threads is the same as that of the main thread, i.e. all threads of the process are bound to a certain CPU set.
TEST_F(RunmaskSettingTest, CheckInThreadsNotBusy)
{
    utils::Thread threads[NR_OF_THREADS];
    StdReturnType result = StdReturnType::GENERAL_ERROR;

    for (auto& thread : threads)
    {
        result = thread.create(*this, "CoreMaskThread");
        ASSERT_EQ(result, StdReturnType::OK);
    }

    for (auto& thread : threads)
    {
        result = thread.join();
        ASSERT_EQ(result, StdReturnType::OK);
    }
}

/// \test Check if the runmask of the processes main thread is the expected one. The expectation is taken from the second startup argument of the process.
TEST_F(RunmaskSettingTest, BasicCheck) {
    checkCoreMask();
}

}  // namespace testing

}  // namespace exm

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    TEST_START(basename(argv[0]));
    exm::testing::gargc = argc;
    exm::testing::gargv = argv;

    DEBUG_INFO_F( "[%s, pid=%d]\n", argv[0], getpid());

    TEST_REPORT_STATE_OK(kRunning);

    int result = RUN_ALL_TESTS();
    if (result != 0) {
        TEST_FAILED("One or more test cases failed.");
    } else {
        if(FileSync::LockIfPossible("runmask_check_app_lock"))
        {
            TEST_PASSED();
        }
    }
    #if(EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    return result;
}
