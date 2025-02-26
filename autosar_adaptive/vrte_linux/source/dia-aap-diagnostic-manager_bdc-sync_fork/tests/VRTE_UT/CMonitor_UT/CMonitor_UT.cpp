/**
 * \file       CMonitor_UT.cpp
 *
 * \brief      Contains unit tests for class bosch::vrte::dia::rb_diag_eventmanagement::CMonitor
 *
 * \details   Component Testing for bosch::vrte::dia::rb_diag_eventmanagement::CMonitor Functionality
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h>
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

class CMonitorMock
   : public bosch::vrte::dia::rb_diag_eventmanagement::CMonitor
{
public:
   CMonitorMock( std::function<void (bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason)> f_init_monitor )
      : CMonitor( f_init_monitor )
   {
   }

   ~CMonitorMock()
   {
   };
   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc reportFailed() override;
   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc reportPassed() override;
   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc resetTestFailed() override;
   void callInitMonitorInternal();
};

bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc CMonitorMock::reportFailed()
{
   return bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError;
}

bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc CMonitorMock::reportPassed()
{
   return bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError;
}

bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc CMonitorMock::resetTestFailed()
{
   return bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError;
}

void CMonitorMock::callInitMonitorInternal()
{
   bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason = bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart;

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
/// .. test_spec:: CMonitor_UT::initMonitorInternal_not_null
///     :id: initMonitorInternal_not_null
///     :status: accepted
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
   EXPECT_CALL( *this, myInitMonitoringForEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart ) ).Times( 1 );
   m_Obj_CMonitor_ptr->callInitMonitorInternal();
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitor_UT::initMonitorInternal_null
///     :id: initMonitorInternal_null
///     :status: accepted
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

   m_Obj_CMonitor_ptr_null->callInitMonitorInternal();
}
