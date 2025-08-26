//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "CMonitorMock.h"

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>
#include <ara/diag/monitor.h>


using ::testing::Test;
using ::testing::Matcher;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;

using namespace bosch::vrte::dia::rb_diag_eventmanagement;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CMonitor_UT
///    :id: CMonitor_UT
///    :status: accepted
///    :tags: test_equi_class, test_boundary, test_interface
///
///   Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///   =================================================================================================
///
///      * CMonitor::CMonitor(std::function<void ( IRbDiagMonitorSkeletonCallback::EInitMonitorReason )> f_init_monitor)
///         * Input: f_init_monitor[std::function<void ( IRbDiagMonitorSkeletonCallback::EInitMonitorReason )>]
///            * Configured: initMonitorInternal_not_null
///            * NotConfigured: initMonitorInternal_null
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * CMonitor::initMonitorInternal( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason )
///         * Input: m_initMonitor[std::function<void ( IRbDiagMonitorSkeletonCallback::EInitMonitorReason )>]
///            * Configured: initMonitorInternal_not_null
///            * NotConfigured: initMonitorInternal_null
///         * Input: f_reason[IRbDiagMonitorSkeletonCallback::EInitMonitorReason]
///            * [0..3]
///               * 0: initMonitorInternal_kClear
///               * 3: initMonitorInternal_kDisabled
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ERbDiagErrc CMonitor::freezeDebouncing()
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * virtual ERbDiagErrc CMonitor::implfreezeDebouncing()
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * ERbDiagErrc CMonitor::reportFdcThresholdReached()
///
///         * Input: m_isDisabled [bool]
///            * false: validateUnsupportedFunctions
///            * true: validateUnsupportedFunctions_disabledMonitor
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * virtual ERbDiagErrc CMonitor::implReportFdcThresholdReached()
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * ERbDiagErrc CMonitor::reportPreFailed()
///
///         * Input: m_isDisabled [bool]
///            * false: validateUnsupportedFunctions
///            * true: validateUnsupportedFunctions_disabledMonitor
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * virtual ERbDiagErrc CMonitor::implReportPreFailed()
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * ERbDiagErrc CMonitor::reportPrePassed()
///
///         * Input: m_isDisabled [bool]
///            * false: validateUnsupportedFunctions
///            * true: validateUnsupportedFunctions_disabledMonitor
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * virtual ERbDiagErrc CMonitor::implReportPrePassed()
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * ERbDiagErrc CMonitor::reportFailed()
///
///         * Input: m_isDisabled [bool]
///            * false: reportFailed
///            * true: reportFailed_disabledMonitor
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * virtual ERbDiagErrc CMonitor::implReportFailed()
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * ERbDiagErrc CMonitor::reportPassed()
///
///         * Input: m_isDisabled [bool]
///            * false: reportPassed
///            * true: reportPassed_disabledMonitor
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * virtual ERbDiagErrc CMonitor::implReportPassed()
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * ERbDiagErrc CMonitor::resetTestFailed()
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * virtual ERbDiagErrc CMonitor::implResetTestFailed()
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * ERbDiagErrc CMonitor::resetDebouncing()
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * virtual ERbDiagErrc CMonitor::implResetDebouncing()
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///@endverbatim


void CMonitorMock::callInitMonitorInternal_kRestart()
{
   bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason { bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart };

   this->initMonitorInternal( f_reason );
}

void CMonitorMock::callInitMonitorInternal_kClear()
{
   bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason { bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear };

   this->initMonitorInternal( f_reason );
}

void CMonitorMock::callInitMonitorInternal_kDisabled()
{
   bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason { bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled };

   this->initMonitorInternal( f_reason );
}

void CMonitorMock::callInitMonitorInternal_kReenabled()
{
   bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason { bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kReenabled };

   this->initMonitorInternal( f_reason );
}

class CMonitor_UT
   : public Test
{
public:
   virtual ~CMonitor_UT()
   {
   }

   MOCK_METHOD1( myInitMonitoringForEvent, void (bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason input0) );

   std::shared_ptr<CMonitorMock> m_Obj_CMonitor_ptr;

protected:
   virtual void SetUp()
   {
      auto func_pointer1 = std::bind( &CMonitor_UT::myInitMonitoringForEvent, this, std::placeholders::_1 );

      m_Obj_CMonitor_ptr = std::make_shared<CMonitorMock>( func_pointer1 );
   }

   virtual void TearDown()
   {
   }
};

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::validateUnsupportedFunctions
///     :id: TS_UT_CMonitor_UT_validateUnsupportedFunctions
///     :status: accepted
///     :tags: test_equi_class
///
///     Call all the APIs from CMonitor class and validate that it is returning kInvalidArgument for all the ones which are unsupported.
///
///     Test Steps
///     ----------
///
///     1. Validate that APIs return ERbDiagErrc::kInvalidArgument
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitor_UT, validateUnsupportedFunctions )
{
   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kInvalidArgument, m_Obj_CMonitor_ptr->freezeDebouncing() );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kInvalidArgument, m_Obj_CMonitor_ptr->reportFdcThresholdReached() );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kInvalidArgument, m_Obj_CMonitor_ptr->reportPreFailed() );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kInvalidArgument, m_Obj_CMonitor_ptr->reportPrePassed() );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kInvalidArgument, m_Obj_CMonitor_ptr->resetDebouncing() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::validateUnsupportedFunctions_disabledMonitor
///     :id: TS_UT_CMonitor_UT_validateUnsupportedFunctions_disabledMonitor
///     :status: accepted
///     :tags: test_equi_class
///
///     Call all the APIs from CMonitor class with disabled monitor and validate that it is returning kReportIgnored for the unsupported methods reportPreFailed, reportPrePassed and reportFdcThresholdReached.
///
///     Test Steps
///     ----------
///
///     1. Validate that APIs reportPreFailed, reportPrePassed and reportFdcThresholdReached return ERbDiagErrc::kReportIgnored with disabled monitor.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitor_UT, validateUnsupportedFunctions_disabledMonitor )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled ) ).Times( 1U );
   m_Obj_CMonitor_ptr->callInitMonitorInternal_kDisabled();

   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored, m_Obj_CMonitor_ptr->reportPreFailed() );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored, m_Obj_CMonitor_ptr->reportPrePassed() );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored, m_Obj_CMonitor_ptr->reportFdcThresholdReached() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::initMonitorInternal_not_null
///     :id: initMonitorInternal_not_null
///     :status: accepted
///     :tags: test_equi_class
///
///     Call the function initMonitorInternal in the case when class CMonitor member m_initMonitor is not null.
///
///     Test Steps
///     ----------
///
///     1. call initMonitorInternal() function
///
///         **Expected Result:**
///         pass
/// @endverbatim
TEST_F( CMonitor_UT, initMonitorInternal_not_null )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart ) ).Times( 1U );
   m_Obj_CMonitor_ptr->callInitMonitorInternal_kRestart();
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::initMonitorInternal_boundary_kClear
///     :id: initMonitorInternal_boundary_kClear
///     :status: accepted
///     :tags: test_equi_class
///
///     Call the function initMonitorInternal in the case when class CMonitor member m_initMonitor is kClear.
///
///     Test Steps
///     ----------
///
///     1. call initMonitorInternal() function
///
///         **Expected Result:**
///         pass
/// @endverbatim
TEST_F( CMonitor_UT, initMonitorInternal_kClear )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear ) ).Times( 1U );
   m_Obj_CMonitor_ptr->callInitMonitorInternal_kClear();
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::initMonitorInternal_boundary_kDisabled
///     :id: initMonitorInternal_boundary_kDisabled
///     :status: accepted
///     :tags: test_equi_class
///
///     Call the function initMonitorInternal in the case when class CMonitor member m_initMonitor is kDisabled.
///
///     Test Steps
///     ----------
///
///     1. call initMonitorInternal() function
///
///         **Expected Result:**
///         pass
/// @endverbatim
TEST_F( CMonitor_UT, initMonitorInternal_kDisabled )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled ) ).Times( 1U );
   m_Obj_CMonitor_ptr->callInitMonitorInternal_kDisabled();
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::initMonitorInternal_boundary_kReenabled
///     :id: initMonitorInternal_boundary_kReenabled
///     :status: accepted
///     :tags: test_equi_class
///
///     Call the function initMonitorInternal in the case when class CMonitor member m_initMonitor is kReenabled.
///
///     Test Steps
///     ----------
///
///     1. call initMonitorInternal() function
///
///         **Expected Result:**
///         pass
/// @endverbatim
TEST_F( CMonitor_UT, initMonitorInternal_kReenabled )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kReenabled ) ).Times( 1U );
   m_Obj_CMonitor_ptr->callInitMonitorInternal_kReenabled();
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::initMonitorInternal_null
///     :id: initMonitorInternal_null
///     :status: accepted
///     :tags: test_equi_class
///
///     Call the function initMonitorInternal in the case when class CMonitor member m_initMonitor is null.
///
///     Test Steps
///     ----------
///
///     1. call initMonitorInternal() function
///
///         **Expected Result:**
///         There shall not be any exception due to null pointer.
/// @endverbatim
TEST_F( CMonitor_UT, initMonitorInternal_null )
{
   auto m_Obj_CMonitor_ptr_null = std::make_shared<CMonitorMock>( nullptr );

   m_Obj_CMonitor_ptr_null->callInitMonitorInternal_kClear();
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::reportFailed
///     :id: TS_UT_CMonitor_UT_reportFailed
///     :status: accepted
///     :tags: test_equi_class
///
///     Call all the API reportFailed from CMonitor class and validate that it is returning kNoError.
///
///     Test Steps
///     ----------
///
///     1. Validate that APIs return ERbDiagErrc::kInvalidArgument
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitor_UT, reportFailed )
{
   EXPECT_CALL( *m_Obj_CMonitor_ptr, implReportFailed() ).Times( 1U );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_Obj_CMonitor_ptr->reportFailed() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::reportFailed_disabledMonitor
///     :id: TS_UT_CMonitor_UT_reportFailed_disabledMonitor
///     :status: accepted
///     :tags: test_equi_class
///
///     Call all the API reportFailed from CMonitor class with disabled monitor and validate that it is returning kReportIgnored.
///
///     Test Steps
///     ----------
///
///     1. Validate that API reportFailed return ERbDiagErrc::kReportIgnored with disabled monitor.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitor_UT, reportFailed_disabledMonitor )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled ) ).Times( 1U );
   m_Obj_CMonitor_ptr->callInitMonitorInternal_kDisabled();

   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored, m_Obj_CMonitor_ptr->reportFailed() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::reportPassed
///     :id: TS_UT_CMonitor_UT_reportPassed
///     :status: accepted
///     :tags: test_equi_class
///
///     Call all the API reportPassed from CMonitor class and validate that it is returning kNoError.
///
///     Test Steps
///     ----------
///
///     1. Validate that APIs return ERbDiagErrc::kInvalidArgument
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitor_UT, reportPassed )
{
   EXPECT_CALL( *m_Obj_CMonitor_ptr, implReportPassed() ).Times( 1U );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_Obj_CMonitor_ptr->reportPassed() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::reportPassed_disabledMonitor
///     :id: TS_UT_CMonitor_UT_reportPassed_disabledMonitor
///     :status: accepted
///     :tags: test_equi_class
///
///     Call all the API reportPassed from CMonitor class with disabled monitor and validate that it is returning kReportIgnored.
///
///     Test Steps
///     ----------
///
///     1. Validate that API reportPassed return ERbDiagErrc::kReportIgnored with disabled monitor.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitor_UT, reportPassed_disabledMonitor )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled ) ).Times( 1U );
   m_Obj_CMonitor_ptr->callInitMonitorInternal_kDisabled();

   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored, m_Obj_CMonitor_ptr->reportPassed() );
}

TEST_F( CMonitor_UT, resetTestFailed )
{
   EXPECT_CALL( *m_Obj_CMonitor_ptr, implResetTestFailed() ).Times( 1U );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_Obj_CMonitor_ptr->resetTestFailed() );
}
