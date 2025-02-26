//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      AppContainer_UT.cpp
/// @brief     UTILS Test Cases for AppContainer
/// @copyright Robert Bosch GmbH  2019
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
///
///      **Test Scope**
///
///          This test is focusing on AppContainer class.
///
///      **Test Design**
///
///          Google test for AppContainer class.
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
    virtual bool isMatching(const AppInstId) override { return true; }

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
