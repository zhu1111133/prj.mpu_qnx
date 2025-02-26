//====================================================================================
//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      PipcChannelSTM_UT.cpp
/// @brief     PIPC Channel Testing
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu

#include "TestMacros.hpp"
#include "utils/IChannelP.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "gtest/gtest.h"
#include <iostream>

namespace exm
{

namespace utils
{

class PipcChannelSTM_Test : public PipcChannelSTM
{
public:
    PipcChannelSTM_Test() : PipcChannelSTM::PipcChannelSTM()
    {
        // left empty
    }
};
} // namespace utils

namespace testing
{
#define protected public
#define private public
/// @brief   Fixture for Pipc Channel STM unit test

/// @page PipcChannelSTM_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PipcChannelSTM_UT
///      :id: TS_UT_PipcChannelSTM
///      :status: accepted
///      :tests: SC_EXM_UTILS
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of PipcChannelSTM class.
///
///      **Test Design**
///
///         Google test for PipcChannelSTM class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: PipcChannelSTM_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    PipcChannelSTM_UT
class PipcChannelSTM_UT : public ::testing::Test
{
public:
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        serverSTM.Init("serverSTM");
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        serverSTM.Close();
    }
    static void* signaler_thread(void* arg)
    {
        PipcChannelSTM_UT* self = static_cast<PipcChannelSTM_UT*>(arg);
        self->serverSTM.WakeUp();
        return nullptr;
    }

    /// @brief Wrapper Thread function which waits till number of expectations are zero.
    static void* waiter_thread(void* arg)
    {
        PipcChannelSTM_UT* self = static_cast<PipcChannelSTM_UT*>(arg);
        self->serverSTM.WaitForNewData();
        return nullptr;
    }
    utils::PipcChannelSTM_Test serverSTM;
    utils::PipcChannelSTM_Test clientSTM;
    PipcMessageSTM pipcMessageSTM;
};

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init failed**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, CallInitFailed)
{
    utils::PipcChannelSTM serverSTM;
    auto retObject = serverSTM.Init("");
    EXPECT_EQ(retObject, StdReturnType::GENERAL_ERROR);
    serverSTM.Close();
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init Successful**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, CallInitSuccessful)
{
    utils::PipcChannelSTM serverSTM;
    auto retObject = serverSTM.Init("server");
    EXPECT_EQ(retObject, StdReturnType::OK);
    serverSTM.Close();
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Connect succesful**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, CallConnectSuccesful)
{
    auto retObjectConnect = clientSTM.Connect("serverSTM");
    EXPECT_EQ(retObjectConnect, StdReturnType::OK);
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Connect failed**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, CallConnectFailed)
{
    auto retObjectConnect = clientSTM.Connect("");
    EXPECT_EQ(retObjectConnect, StdReturnType::GENERAL_ERROR);
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SendMessage Successful**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, CallSendMessageSuccessful)
{
    clientSTM.Connect("serverSTM");
    auto retObject = clientSTM.SendMessage(pipcMessageSTM);

    EXPECT_EQ(retObject, StdReturnType::OK);
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SendMessage failed**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, CallSendMessageFailed)
{
    clientSTM.Connect("serverSTM");
    for (size_t i = 1; i <= exm::utils::PIPCSTM_QUEUE_SIZE; i++)
    {
        clientSTM.SendMessage(pipcMessageSTM);
    }

    auto retObject = clientSTM.SendMessage(pipcMessageSTM);
    EXPECT_EQ(retObject, StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for QueuedMessagesOverflow**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, CallQueuedOverflow)
{
    clientSTM.Connect("serverSTM");
    bool ret = clientSTM.QueuedMessagesOverflow();

    ASSERT_EQ(ret, false);
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AnyMessageChanged failed**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, AnyMessageChangedFailed)
{
    clientSTM.Connect("serverSTM");
    bool ret = serverSTM.AnyMessageChanged();

    ASSERT_EQ(ret, false);
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AnyMessageChanged succesful**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, AnyMessageChangedSuccesful)
{
    clientSTM.Connect("serverSTM");
    clientSTM.SendMessage(pipcMessageSTM);
    bool ret = serverSTM.AnyMessageChanged();

    ASSERT_EQ(ret, true);
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ReadNextMessage successful**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, CallReadNextMessageSuccessful)
{
    clientSTM.Connect("serverSTM");
    clientSTM.SendMessage(pipcMessageSTM);

    PipcMessageSTM nextMessage;
    auto retObjectRead = serverSTM.ReadNextMessage(nextMessage);

    ASSERT_EQ(retObjectRead, StdReturnType::OK);
    EXPECT_EQ(pipcMessageSTM.transactionId, nextMessage.transactionId);
    EXPECT_EQ(pipcMessageSTM.msgType, nextMessage.msgType);
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ReadNextMessage failed**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, CallReadNextMessageFailed)
{
    clientSTM.Connect("serverSTM");

    auto retObject = serverSTM.ReadNextMessage(pipcMessageSTM);
    EXPECT_EQ(retObject, StdReturnType::GENERAL_ERROR);
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WaitForNewData Successful**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, WaitForNewDataSuccessful)
{
    clientSTM.Connect("serverSTM");

    PipcMessageSTM testMessageSTM(0, PipcMessageSTM::MessageType::INVALID);
    clientSTM.SendMessage(testMessageSTM);

    auto retObject = serverSTM.WaitForNewData(10);
    EXPECT_EQ(retObject, StdReturnType::OK);
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WaitForNewData Failed**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, WaitForNewDataFailed)
{
    auto retObject = serverSTM.WaitForNewData(0);
    EXPECT_EQ(retObject, StdReturnType::TIMEOUT);
}

/// @page PipcChannelSTM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WaitForNewData (without argument)**
///
/// @endverbatim
/// @}
TEST_F(PipcChannelSTM_UT, WaitForNewDataAndWakeUpWithoutArgument)
{
    pthread_t thread1;
    pthread_t thread2;

    /*create independent thread which will signal */
    pthread_create(&thread1, nullptr, signaler_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread2, nullptr, waiter_thread, this);

    pthread_join(thread1, nullptr);
    pthread_join(thread2, nullptr);
}

} // namespace testing
} // namespace exm
