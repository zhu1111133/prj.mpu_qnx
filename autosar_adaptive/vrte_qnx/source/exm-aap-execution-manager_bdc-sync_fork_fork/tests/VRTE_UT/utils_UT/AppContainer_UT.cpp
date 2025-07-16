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

/// @file      AppContainer_UT.cpp
/// @brief     UTILS Test Cases for AppContainer
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Serr
/// @remarks   to be changed by user: no <BR>
///            platform dependent:    no
///

#include "TestMacros.hpp"
#include "function_replacement/Mutex.hpp"
#include "mocks/Mock_AppContainerElement.hpp"
#include "utils/AppContainer.hpp"
#include "gtest/gtest.h"

namespace exm
{
namespace testing
{
/// @brief Fixture for AppContainer unit testing
///
/// @page AppContainer_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: AppContainer_UT
///      :id: TS_UT_AppContainer
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
///      :tags:
///         test_equi_class,
///         test_boundary,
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
///         This test is focusing on AppContainer class.
///
///      **Test Design**
///
///         Google test for AppContainer class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | index               | Valid        | [-1 <= 0 <= UINT32_MAX]          | | -1: `GetElement_BoundaryMIN`_                                 |
///         |                     |              |                                  | | 0: `SucceedsGetElementWhenUsingValidIndex`_                   |
///         |                     |              |                                  | | UINT32_MAX: `GetElement_BoundaryMAX`_                         |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | index               | Valid        | [-1 <= 0 <= UINT32_MAX]          | | -1: `GetElementWoLimit_BoundaryMIN`_                          |
///         |                     |              |                                  | | 0: `SucceedsGetElementWoLimitWhenUsingValidIndex`_            |
///         |                     |              |                                  | | UINT32_MAX: `GetElementWoLimit_BoundaryMAX`_                  |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: AppContainer_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

class MyAppContainerElement : public utils::AppContainerElement
{
    virtual bool isMatching(const AppInstId) override
    {
        return true;
    }

    virtual void setAppId(const AppInstId) override {}
};

/// @class    AppContainer_UT
class AppContainer_UT : public ::testing::Test
{
public:
    utils::AppContainer<MyAppContainerElement, 4u> container;
    MyAppContainerElement* out = nullptr;

    virtual void SetUp() override {}

    virtual void TearDown() override {}
};

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction Works**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, ConstructionsWorks) {}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails GetOrCreate When Locking Fails**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, FailsGetOrCreateWhenLockingFails)
{
    FailLockingIn(1);
    EXPECT_ERR(container.GetOrCreate(AppInstId::FIRST_VALID_ID, &out));
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails GetOrCreate When Unlocking Fails**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, FailsGetOrCreateWhenUnlockingFails)
{
    FailUnlockingIn(1);
    EXPECT_ERR(container.GetOrCreate(AppInstId::FIRST_VALID_ID, &out));
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check successful GetOrCreate**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, GetOrCreate)
{
    EXPECT_OK(container.GetOrCreate(AppInstId::FIRST_VALID_ID, &out));
    EXPECT_NE(out, nullptr);

    MyAppContainerElement* out2 = nullptr;
    EXPECT_OK(container.GetOrCreate(AppInstId::FIRST_VALID_ID, &out2));
    EXPECT_NE(out2, nullptr);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Get When Item Doesn't Exist**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, FailsGetWhenItemDoesntExist)
{
    EXPECT_OK(container.Get(AppInstId::FIRST_VALID_ID, &out));
    EXPECT_EQ(out, nullptr);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Get When Locking Fails**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, FailsGetWhenLockingFails)
{
    FailLockingIn(1);
    EXPECT_ERR(container.Get(AppInstId::FIRST_VALID_ID, &out));
    EXPECT_EQ(out, nullptr);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Get When Unlocking Fails**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, FailsGetWhenUnlockingFails)
{
    FailUnlockingIn(1);
    EXPECT_ERR(container.Get(AppInstId::FIRST_VALID_ID, &out));
    EXPECT_EQ(out, nullptr);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails GetElement When instance out is nullptr**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, FailsGetElementWhenOutIsNullptr)
{
    EXPECT_ERR(container.GetElement(0u, nullptr));
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails GetElement When Using Invalid Index**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, FailsGetElementWhenUsingInvalidIndex)
{
    EXPECT_ERR(container.GetElement(2u, &out));
    EXPECT_EQ(out, nullptr);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Succeeds GetElement When Using Valid Index**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, SucceedsGetElementWhenUsingValidIndex)
{
    EXPECT_OK(container.GetOrCreate(AppInstId::FIRST_VALID_ID, &out));
    EXPECT_NE(out, nullptr);

    out = nullptr;

    EXPECT_OK(container.GetElement(0u, &out));
    EXPECT_NE(out, nullptr);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetElement boundary test with MAX value**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, GetElement_BoundaryMAX)
{
    uint32_t index = UINT32_MAX;
    EXPECT_OK(container.GetOrCreate(static_cast<AppInstId>(index), &out));
    EXPECT_NE(out, nullptr);

    out = nullptr;

    EXPECT_EQ(container.GetElement(index, &out), StdReturnType::INVALID_ARGUMENTS);
    EXPECT_EQ(out, nullptr);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetElement boundary test with MIN value**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, GetElement_BoundaryMIN)
{
    uint32_t index = -1;
    EXPECT_OK(container.GetOrCreate(static_cast<AppInstId>(index), &out));
    EXPECT_NE(out, nullptr);

    out = nullptr;

    EXPECT_EQ(container.GetElement(index, &out), StdReturnType::INVALID_ARGUMENTS);
    EXPECT_EQ(out, nullptr);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails GetElementWoLimit When out Is nullptr**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, FailsGetElementWoLimitWhenOutIsNullptr)
{
    EXPECT_ERR(container.GetElementWoLimit(0u, nullptr));
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails GetElementWoLimit When Using Invalid Index**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, FailsGetElementWoLimitWhenUsingInvalidIndex)
{
    EXPECT_ERR(container.GetElementWoLimit(5u, &out));
    EXPECT_EQ(out, nullptr);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Succeeds GetElementWoLimit When Using Valid Index**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, SucceedsGetElementWoLimitWhenUsingValidIndex)
{
    EXPECT_OK(container.GetElementWoLimit(0u, &out));
    EXPECT_NE(out, nullptr);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetElementWoLimit boundary test with MIN value**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, GetElementWoLimit_BoundaryMAX)
{
    uint32_t index = UINT32_MAX;

    EXPECT_EQ(container.GetElementWoLimit(index, &out), StdReturnType::INVALID_ARGUMENTS);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetElementWoLimit boundary test with MIN value**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, GetElementWoLimit_BoundaryMIN)
{
    uint32_t index = -1;

    EXPECT_EQ(container.GetElementWoLimit(index, &out), StdReturnType::INVALID_ARGUMENTS);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Provide nullptr to GetOrCreate**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, GetOrCreateInvalidPointer)
{
    EXPECT_ERR(container.GetOrCreate(AppInstId::FIRST_VALID_ID, nullptr));
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Provide nullptr to GetOrCreate**
///
/// @endverbatim
/// @}
TEST_F(AppContainer_UT, GetInvalidPointer)
{
    EXPECT_ERR(container.Get(AppInstId::FIRST_VALID_ID, nullptr));
}

} // namespace testing
} // namespace exm
