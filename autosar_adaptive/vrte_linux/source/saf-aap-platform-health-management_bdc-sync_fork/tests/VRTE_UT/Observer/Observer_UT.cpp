//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      Observer_UT.cpp
/// @brief     This unit test case is to verify the Observer/Observable class
///            implementation.
//=============================================================================

#include "bosch/vrte/saf/common/Observer.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace tests
{
namespace unittests
{
namespace observer_ut
{

using namespace bosch::vrte::saf;

/// @brief Unit Test of classes Observer,Observable
///
/// @page ObserverUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Observer_UT
///     :id: TS_CLASS_COMMON-OBSERVER
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_COMMON
///
///     **Test Scope**
///
///         Verify the behaviour of the Observer and Observable interface.
///
///     .. doxygenpage:: ObserverUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
namespace
{
class Observer_UT : public ::testing::Test
{
public:
    Observer_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~Observer_UT()
    {
    }
};
class TestObservable : public common::Observable<TestObservable>
{
public:
    void notify()
    {
        pushResultToObservers();
    }
    TestObservable()
    {
    }
    TestObservable(const TestObservable& f_rhs_r) : testData(f_rhs_r.testData)
    {
    }

    void setTestData(int16_t f_inputData)
    {
        testData = f_inputData;
    }

    bool operator==(const TestObservable& f_rhs_r) const noexcept
    {
        return testData == f_rhs_r.testData;
    }

private:
    int16_t testData = 1;
};
class TestObserver : public common::Observer<TestObservable>
{
public:
    MOCK_METHOD(void, updateData, (const TestObservable&), (override , noexcept (true) ));
};
}  // namespace

TEST_F(Observer_UT, verifySingleObserverNotification)
{
    TestObservable testObservable;
    TestObserver testObserver;
    testObservable.attachObserver(testObserver);
    EXPECT_CALL(testObserver, updateData(testObservable)).Times(1);
    testObservable.notify();
}

TEST_F(Observer_UT, verifyMultipleObserverNotification)
{
    TestObservable testObservable;
    TestObserver testObserver1;
    TestObserver testObserver2;

    testObservable.attachObserver(testObserver1);
    testObservable.attachObserver(testObserver2);

    EXPECT_CALL(testObserver1, updateData(testObservable)).Times(1);
    EXPECT_CALL(testObserver2, updateData(testObservable)).Times(1);
    testObservable.notify();
}

TEST_F(Observer_UT, verifyZeroNotificationWithoutObservers)
{
    TestObservable testObservable;
    TestObserver testObserver;
    EXPECT_CALL(testObserver, updateData(testObservable)).Times(0);
    testObservable.notify();
}

TEST_F(Observer_UT, verifySeveralNotificationsWithSeveralObservers)
{
    TestObservable testObservable1;
    TestObserver testObserver1;
    testObservable1.attachObserver(testObserver1);
    TestObservable testObservable2;
    TestObserver testObserver2;
    testObservable2.attachObserver(testObserver2);

    testObservable1.setTestData(101);
    testObservable2.setTestData(301);

    EXPECT_CALL(testObserver1, updateData(testObservable1)).Times(1);
    testObservable1.notify();

    EXPECT_CALL(testObserver2, updateData(testObservable2)).Times(1);
    testObservable2.notify();
}

}  // namespace observer_ut
}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
