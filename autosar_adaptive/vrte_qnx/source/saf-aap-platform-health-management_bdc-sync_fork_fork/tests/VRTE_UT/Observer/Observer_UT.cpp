//================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//================================================================================

#include "bosch/vrte/saf/common/Observer.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace tests
{
namespace unittests
{

using namespace bosch::vrte::saf;

// clang-format off
/// @brief Unit Test of classes Observer,Observable
///
/// @page ObserverUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Observer_UT
///     :id: TS_CT_TS_UT_COMMON-OBSERVER
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_COMMON
///     :tags:
///         test_equi_class,
///         test_boundary,
///         no_test_req_based,
///         test_interface,
///         test_fault_inj
///
///     **Test Scope**
///
///         Verify the behaviour of the Observer and Observable interface.
///
///      **Test Design**
///
///          Google test with mocked interfaces for Observer and Observable class.
///
///      **Test Method Rationales**
///
///        +--------------------------+-----------------+-------------------------------------+-------------------------------------------+
///        | Function                 | Test Method     | Type,Partition,Values               | Test case reference                       |
///        +--------------------------+-----------------+-------------------------------------+-------------------------------------------+
///        | pushResultToObservers()  | Equivalence,    | | - Observable                      | `VerifyObservableObserverNotification`_   |
///        |                          | Boundary,       | |   - single                        |                                           |
///        |                          | Interface       | |   - multiple: 3                   |                                           |
///        |                          |                 | | - Observer                        |                                           |
///        |                          |                 | |   - empty                         |                                           |
///        |                          |                 | |   - single                        |                                           |
///        |                          |                 | |   - multiple: 100                 |                                           |
///        |                          |                 | |   - max: 1000 (exemplary)         |                                           |
///        +--------------------------+-----------------+-------------------------------------+-------------------------------------------+
///        | attachObserver(observer) | Equivalence,    | | - Observer                        | | `VerifyObservableObserverNotification`_ |
///        |                          | Boundary,       | |   - empty                         | |                                         |
///        |                          | Interface,      | |   - single                        | |                                         |
///        |                          | Fault Injection | |   - multiple: 100                 | |                                         |
///        |                          |                 | |   - max: 1000 (exemplary)         | |                                         |
///        |                          |                 | |   - Error: Pass through exception | | `VerifyObserverExceptionSpecifier`_     |
///        +--------------------------+-----------------+-------------------------------------+-------------------------------------------+
///
///        .. note::
///
///            - As there are no dedicated requirements for this data structure, requirements based testing method is not applicable.
///
///      **Test cases**
///
///      .. doxygenpage:: ObserverUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class Observer_UT : public ::testing::Test
{
public:
    Observer_UT()
    {
    }
    void SetUp() override
    {
    }
    void TearDown() override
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
    TestObservable(const TestObservable& f_rhs_r) : common::Observable<TestObservable>(), testData(f_rhs_r.testData)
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
    MOCK_METHOD(void, updateData, (const TestObservable&), (override, noexcept(true)));
};

struct ObservableData
{
    uint32_t numOfObservers;
    ara::core::Vector<int16_t> notifyData{};
};
using ObservableDataVector = ara::core::Vector<ObservableData>;

class Observer_UT_parameterized : public ::testing::WithParamInterface<std::tuple<std::string, ObservableDataVector>>,
                                  public Observer_UT
{
};

INSTANTIATE_TEST_SUITE_P(
    ObserverTests, Observer_UT_parameterized,
    testing::Values(
        std::make_tuple(/*testname*/ "SingleObservableNoObserverNoNotification",
                        ObservableDataVector({/*Observable1*/ {/*observers*/ 0, /*notify*/ {}}})),
        std::make_tuple(/*testname*/ "SingleObservableSingleObserverSingleNotification",
                        ObservableDataVector({/*Observable1*/ {/*observers*/ 1, /*notify*/ {10}}})),
        std::make_tuple(/*testname*/ "SingleObservableMultipleObserversMultipleNotifications",
                        ObservableDataVector({/*Observable1*/ {/*observers*/ 100,
                                                               /*notify*/ ara::core::Vector<int16_t>(100, 1)}})),
        std::make_tuple(
            /*testname*/ "MultipleObservablesMaxObserversMaxNotifications",
            ObservableDataVector({/*Observable1*/ {/*observers*/ 3, /*notify*/ ara::core::Vector<int16_t>(1000, 2)},
                                  /*Observable2*/ {/*observers*/ 10, /*notify*/ {10, 20, 30}},
                                  /*Observable3*/ {/*observers*/ 1000, /*notify*/ {10}}}))),
    [](const ::testing::TestParamInfo<Observer_UT_parameterized::ParamType>& info) { return std::get<0>(info.param); });

/// @page ObserverUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyObservableObserverNotification`
///
/// ========= ===================================================== =================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== =================================================
///   Run 1   | Observable1:no observers, no notifications          | No observer is notified.
///   Run 2   | Observable1:single observer, notifications:{10}     | Observer is notified with data.
///   Run 3   | Observable1:100 observers, notifications:{100       | Observers are notified with data.
///           |   elements of 1}                                    |
///   Run 4   | Observable1:3 observers, notifications:{1000        | Observers are notified with data.
///           |   elements of 2}                                    |
///           | Observable2:10 observers, notifications:{10,20,30}  |
///           | Observable3:1000 observers, notifications:{10}      |
/// ========= ===================================================== =================================================
///
/// @endverbatim
/// @}
TEST_P(Observer_UT_parameterized, VerifyObservableObserverNotification)
{
    ObservableDataVector observableDataset{std::get<1>(GetParam())};

    for (auto& observableDataElem : observableDataset)
    {
        TestObservable testObservable;
        ara::core::Vector<TestObserver> testObserver(observableDataElem.numOfObservers);

        for (auto& observer : testObserver)
        {
            testObservable.attachObserver(observer);
        }

        for (auto& data : observableDataElem.notifyData)
        {
            testObservable.setTestData(data);
            for (auto& observer : testObserver)
            {
                EXPECT_CALL(observer, updateData(testObservable)).Times(1);
            }
            testObservable.notify();
        }
    }
}

/// @page ObserverUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyObserverExceptionSpecifier`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      Check noexcept specification for attachObserver(observer)      noexcept value = false
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}
TEST_F(Observer_UT, VerifyObserverExceptionSpecifier)
{
    TestObservable testObservable;
    TestObserver testObserver;
    EXPECT_EQ(noexcept(testObservable.attachObserver(testObserver)), false);
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
