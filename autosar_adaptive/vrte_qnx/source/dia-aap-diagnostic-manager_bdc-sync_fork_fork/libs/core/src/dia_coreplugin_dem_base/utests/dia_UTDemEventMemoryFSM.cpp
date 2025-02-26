/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
#include <dia_DemEventMemoryFSM.cpp>
#else
#include <dia_DemEventMemoryFSM.h>
#endif

#include <dia_core.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// C++ standard headers
#include <limits.h>


using namespace ::testing;

namespace dia {

namespace dem {

constexpr uint16_t DIA_FSM_ACTION_UPDATE_STATUS { 0x00U };
constexpr uint16_t DIA_FSM_ACTION_PERSIST_EVENT_MEMORY { 0x01U };
constexpr uint16_t DIA_FSM_ACTION_SNAPSHOT_DATA_START_COLLECTING { 0x02U };
constexpr uint16_t DIA_FSM_ACTION_SNAPSHOT_DATA_STOP_COLLECTING { 0x03U };
constexpr uint16_t DIA_FSM_ACTION_SNAPSHOT_DATA_TIMEOUT_COLLECTING { 0x04U };

constexpr uint16_t DIA_FSM_ACTION_EXTENDED_DATA_START_COLLECTING { 0x05U };
constexpr uint16_t DIA_FSM_ACTION_EXTENDED_DATA_STOP_COLLECTING { 0x06U };
constexpr uint16_t DIA_FSM_ACTION_EXTENDED_DATA_TIMEOUT_COLLECTING { 0x07U };

constexpr uint16_t DIA_FSM_GUARD_IS_COLLECTING_SNAPSHOT_DATA { 0x09U };
constexpr uint16_t DIA_FSM_GUARD_IS_COLLECTING_EXTENDED_DATA { 0x10U };

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
/// Subclass of the abstract dia_DemEventMemoryFSM::FsmState class.
class FsmDemEventMemoryStateDerived
   : public dia_DemEventMemoryFSM::FsmState
{
};

class FsmDemEventMemoryBehaviourMock
   : public dia_DemEventMemoryFSM::FsmBehaviour
{
public:
   MOCK_METHOD( void, vFsmExtendedDataStartCollecting, ( void* ) );
   MOCK_METHOD( void, vFsmExtendedDataStopCollecting, ( void* ) );
   MOCK_METHOD( void, vFsmExtendedDataTimeoutCollecting, ( void* ) );
   MOCK_METHOD( void, vFsmPersistEventMemory, ( void* ) );
   MOCK_METHOD( void, vFsmSnapshotDataStartCollecting, ( void* ) );
   MOCK_METHOD( void, vFsmSnapshotDataStopCollecting, ( void* ) );
   MOCK_METHOD( void, vFsmSnapshotDataTimeoutCollecting, ( void* ) );
   MOCK_METHOD( void, vFsmUpdateStatus, ( void* ) );
   MOCK_METHOD( bool, bFsmExtendedDataIsCollecting, ( void* ) );
   MOCK_METHOD( bool, bFsmSnapshotDataIsCollecting, ( void* ) );
};
#endif


class UTDemEventMemoryFSM
   : public ::testing::Test,
     public dia_DemEventMemoryFSM::FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual bool bFsmSnapshotDataIsCollecting( void* )
   {
      DIA_TR_SCOPE();
      m_callbackSequence[m_top++] = DIA_FSM_GUARD_IS_COLLECTING_SNAPSHOT_DATA;
      DIA_TR_INF( "m_isProcessSnapshotDataCollecting == %u", m_isProcessSnapshotDataCollecting );

      return m_isProcessSnapshotDataCollecting;
   }

   virtual bool bFsmExtendedDataIsCollecting( void* )
   {
      DIA_TR_SCOPE();
      m_callbackSequence[m_top++] = DIA_FSM_GUARD_IS_COLLECTING_EXTENDED_DATA;
      DIA_TR_INF( "m_isProcessExtendedDataCollecting == %u", m_isProcessExtendedDataCollecting );

      return m_isProcessExtendedDataCollecting;
   }

   virtual void vFsmUpdateStatus( void* )
   {
      DIA_TR_SCOPE();
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_UPDATE_STATUS;
   }

   virtual void vFsmSnapshotDataStartCollecting( void* )
   {
      DIA_TR_SCOPE();
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_SNAPSHOT_DATA_START_COLLECTING;
   }

   virtual void vFsmSnapshotDataStopCollecting( void* )
   {
      DIA_TR_SCOPE();
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_SNAPSHOT_DATA_STOP_COLLECTING;
   }

   virtual void vFsmSnapshotDataTimeoutCollecting( void* )
   {
      DIA_TR_SCOPE();
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_SNAPSHOT_DATA_TIMEOUT_COLLECTING;
   }

   virtual void vFsmExtendedDataStartCollecting( void* )
   {
      DIA_TR_SCOPE();
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_EXTENDED_DATA_START_COLLECTING;
   }

   virtual void vFsmExtendedDataStopCollecting( void* )
   {
      DIA_TR_SCOPE();
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_EXTENDED_DATA_STOP_COLLECTING;
   }

   virtual void vFsmExtendedDataTimeoutCollecting( void* )
   {
      DIA_TR_SCOPE();
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_EXTENDED_DATA_TIMEOUT_COLLECTING;
   }

   virtual void vFsmPersistEventMemory( void* )
   {
      DIA_TR_SCOPE();
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_PERSIST_EVENT_MEMORY;
   }

   void setCallbacks();

protected:
   std::unique_ptr<dia_DemEventMemoryFSM::Fsm> m_fsm_up { nullptr };
   uint16_t                                    m_top;
   uint16_t                                    m_callbackSequence[100];
   bool                                        m_isProcessSnapshotDataCollecting { false };
   bool                                        m_isProcessExtendedDataCollecting { false };
};

// ------------------------------------------------------------------------------------------------

void UTDemEventMemoryFSM::SetUp()
{
   // create the state machine object
   m_top = 0U;

   m_isProcessSnapshotDataCollecting = false;
   m_isProcessExtendedDataCollecting = false;

   // create the state machine object
   m_fsm_up = dia_DemEventMemoryFSM::Fsm::createFSM( this );

   if( nullptr == m_fsm_up )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }
}

void UTDemEventMemoryFSM::setCallbacks()
{
   // install trace callbacks
   m_fsm_up->setOnProcessEventCallback(
      []( const std::string& f_evName, const std::string& f_stateName )
         {
            DIA_TR_LAMBDA_INF( "UTDemEventMemoryFSM: process event \"%s\" in state \"%s\"", f_evName.c_str(), f_stateName.c_str() );
         }
      );
   m_fsm_up->setOnDeferEventCallback(
      []( const std::string& f_evName, const std::string& f_stateName )
         {
            DIA_TR_LAMBDA_INF( "UTDemEventMemoryFSM: defer event \"%s\" in state \"%s\"", f_evName.c_str(), f_stateName.c_str() );
         }
      );
   m_fsm_up->setOnTriggerEventCallback(
      []( const std::string& f_evName, const std::string& f_stateName )
         {
            DIA_TR_LAMBDA_INF( "UTDemEventMemoryFSM: trigger event \"%s\" in state \"%s\"", f_evName.c_str(), f_stateName.c_str() );
         }
      );
}

// ------------------------------------------------------------------------------------------------

void UTDemEventMemoryFSM::TearDown()
{
   // destroy the state machine object
   m_fsm_up.reset();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, InitialState )
{
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, DISABLED_InitialState_TriggerInvalidEvent )
{
   setCallbacks();
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evCount, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, InitialState_TriggerSeveralPartlyEffectlessEvents )
{
   setCallbacks();
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evPersistEventMemory, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, evExtendedDataTimeout )
{
   setCallbacks();
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataTimeout, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataTimeout, nullptr );
   EXPECT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataTimeout, nullptr );
   EXPECT_EQ( 3U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, evExtendedDataCollected )
{
   setCallbacks();
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   EXPECT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   EXPECT_EQ( 3U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, evSnapshotDataCollected )
{
   setCallbacks();
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   EXPECT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   EXPECT_EQ( 6U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, evSnapshotDataTimeout )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataTimeout, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataTimeout, nullptr );
   EXPECT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataTimeout, nullptr );
   EXPECT_EQ( 7U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataTimeout, nullptr );

   EXPECT_EQ( DIA_FSM_ACTION_UPDATE_STATUS, m_callbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_SNAPSHOT_DATA, m_callbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_START_COLLECTING, m_callbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_EXTENDED_DATA, m_callbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_TIMEOUT_COLLECTING, m_callbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_STOP_COLLECTING, m_callbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_EXTENDED_DATA_START_COLLECTING, m_callbackSequence[6] );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, evIdle )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   // EXPECT_EQ( 4U, m_top );

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   EXPECT_STREQ( "CollectExtendedData", m_fsm_up->getStateName() );
   EXPECT_EQ( 10U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 10U, m_top );

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 18U, m_top );


   EXPECT_EQ( DIA_FSM_ACTION_UPDATE_STATUS, m_callbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_UPDATE_STATUS, m_callbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_SNAPSHOT_DATA, m_callbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_START_COLLECTING, m_callbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_UPDATE_STATUS, m_callbackSequence[4] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_SNAPSHOT_DATA, m_callbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_START_COLLECTING, m_callbackSequence[6] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_EXTENDED_DATA, m_callbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_STOP_COLLECTING, m_callbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_EXTENDED_DATA_START_COLLECTING, m_callbackSequence[9] );

   EXPECT_EQ( DIA_FSM_ACTION_UPDATE_STATUS, m_callbackSequence[10] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_SNAPSHOT_DATA, m_callbackSequence[11] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_START_COLLECTING, m_callbackSequence[12] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_EXTENDED_DATA, m_callbackSequence[13] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_STOP_COLLECTING, m_callbackSequence[14] );
   EXPECT_EQ( DIA_FSM_ACTION_EXTENDED_DATA_START_COLLECTING, m_callbackSequence[15] );
   EXPECT_EQ( DIA_FSM_ACTION_EXTENDED_DATA_STOP_COLLECTING, m_callbackSequence[16] );
   EXPECT_EQ( DIA_FSM_ACTION_PERSIST_EVENT_MEMORY, m_callbackSequence[17] );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, CollectSnapshotData_deferredState_ProcessExtendedDataCollectingFalse )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );
   // deferred state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   m_isProcessExtendedDataCollecting = false;
   // valid state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   EXPECT_EQ( 7U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, CollectSnapshotData_deferredState_evIdle )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );
   // deferred state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   // valid state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, CollectSnapshotData_deferredState_evSnapshotDataTimeout_ProcessExtendedDataCollectingFalse )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );
   // deferred state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   m_isProcessExtendedDataCollecting = false;
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataTimeout, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   EXPECT_EQ( 8U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, CollectSnapshotData_deferredState_evSnapshotDataTimeout_ProcessExtendedDataCollectingTrue )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );
   // deferred state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   m_isProcessExtendedDataCollecting = true;
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataTimeout, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   EXPECT_EQ( 10U, m_top );
}


// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, CollectSnapshotData_NodeferredState_evSnapshotDataTimeout_ProcessExtendedDataCollectingFalse )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );

   //
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );
   // deferred state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   m_isProcessExtendedDataCollecting = false;
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataTimeout, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   EXPECT_EQ( 8U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, evUpdateDone )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   //
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   EXPECT_STREQ( "CollectExtendedData", m_fsm_up->getStateName() );
   EXPECT_EQ( 7U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
   EXPECT_STREQ( "CollectExtendedData", m_fsm_up->getStateName() );
   EXPECT_EQ( 7U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   EXPECT_EQ( 9U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 9U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, CollectExtendedData_DeferredState_evIdle )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   //
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   EXPECT_STREQ( "CollectExtendedData", m_fsm_up->getStateName() );
   EXPECT_EQ( 7U, m_top );
   // deferred state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   // valid state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 7U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, CollectExtendedData_DeferredState_evExtendedDataTimeout )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   //
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   EXPECT_STREQ( "CollectExtendedData", m_fsm_up->getStateName() );
   EXPECT_EQ( 7U, m_top );
   // deferred state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   // valid state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataTimeout, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   EXPECT_EQ( 10U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, CollectExtendedData_NoDeferredState_evExtendedDataTimeout )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   //
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 4U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   EXPECT_STREQ( "CollectExtendedData", m_fsm_up->getStateName() );
   EXPECT_EQ( 7U, m_top );
   // valid state
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataTimeout, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   EXPECT_EQ( 10U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, evProcessTestReportWithoutData )
{
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   ASSERT_EQ( 4U, m_top );

   EXPECT_EQ( DIA_FSM_ACTION_UPDATE_STATUS, m_callbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_SNAPSHOT_DATA, m_callbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_EXTENDED_DATA, m_callbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_PERSIST_EVENT_MEMORY, m_callbackSequence[3] );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, evProcessTestReport )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   //
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 0U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 3U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   EXPECT_EQ( 3U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   EXPECT_STREQ( "CollectExtendedData", m_fsm_up->getStateName() );
   EXPECT_EQ( 6U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "CollectExtendedData", m_fsm_up->getStateName() );
   EXPECT_EQ( 6U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   EXPECT_EQ( 8U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   EXPECT_EQ( 8U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, Idle_evProcessTestReportWithDefer )
{
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   ASSERT_EQ( 4U, m_top );

   EXPECT_EQ( DIA_FSM_ACTION_UPDATE_STATUS, m_callbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_SNAPSHOT_DATA, m_callbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_EXTENDED_DATA, m_callbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_PERSIST_EVENT_MEMORY, m_callbackSequence[3] );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, Idle_evSnapshotDataCollect )
{
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollect, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   ASSERT_EQ( 0U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, Idle_evExtendedDataCollect )
{
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollect, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   ASSERT_EQ( 0U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, Idle_evPersistEventMemory )
{
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evPersistEventMemory, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_PERSIST_EVENT_MEMORY, m_callbackSequence[0] );
}

// ------------------------------------------------------------------------------------------------

/// Process Test report
///   - trigger order
///     - evSnapshotDataCollected
///     - evExtendedDataCollected
/// Persisting should be the last step
TEST_F( UTDemEventMemoryFSM, Idle_UpdateState_evSnapshotDataCollect_guardsTrue_collectedTriggerOrder1 )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   ASSERT_EQ( 3U, m_top );

   EXPECT_EQ( DIA_FSM_ACTION_UPDATE_STATUS, m_callbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_SNAPSHOT_DATA, m_callbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_START_COLLECTING, m_callbackSequence[2] );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );
   EXPECT_STREQ( "CollectExtendedData", m_fsm_up->getStateName() );
   ASSERT_EQ( 6U, m_top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_EXTENDED_DATA, m_callbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_STOP_COLLECTING, m_callbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_EXTENDED_DATA_START_COLLECTING, m_callbackSequence[5] );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   ASSERT_EQ( 8U, m_top );

   EXPECT_EQ( DIA_FSM_ACTION_EXTENDED_DATA_STOP_COLLECTING, m_callbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_PERSIST_EVENT_MEMORY, m_callbackSequence[7] );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, Idle_UpdateState_evExtendedDataCollect_afterDeferredEvent )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );

   // deferred event
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );

   // accepted event
   m_isProcessExtendedDataCollecting = true;
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollect, nullptr );
   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   ASSERT_EQ( 5U, m_top );

   // deferred event
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );

   // accepted event
   m_isProcessExtendedDataCollecting = true;
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 6U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, Idle_UpdateState_evIdle_afterDeferredEvent )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );

   // deferred event
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );

   // accepted event
   m_isProcessExtendedDataCollecting = true;
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, Idle_UpdateState_evUpdateDone_afterDeferredEvent )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );

   // deferred event
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );

   // accepted event
   m_isProcessExtendedDataCollecting = true;
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUpdateDone, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_up->getStateName() );
   EXPECT_EQ( 1U, m_top );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, CreateFSM_withNullptrArgument )
{
   EXPECT_EQ( nullptr, dia_DemEventMemoryFSM::Fsm::createFSM( nullptr, nullptr ) );
}

/// Process Test report
///   - trigger order
///     - evExtendedDataCollected
///     - evSnapshotDataCollected
/// Persisting should be the last step
TEST_F( UTDemEventMemoryFSM, Idle_UpdateState_evSnapshotDataCollect_guardsTrue_collectedTriggerOrder2 )
{
   m_isProcessSnapshotDataCollecting = true;
   m_isProcessExtendedDataCollecting = true;

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evProcessTestReport, nullptr );
   EXPECT_STREQ( "UpdateState", m_fsm_up->getStateName() );
   ASSERT_EQ( 1U, m_top );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evStartProcessData, nullptr );
   EXPECT_STREQ( "CollectSnapshotData", m_fsm_up->getStateName() );
   ASSERT_EQ( 3U, m_top );

   EXPECT_EQ( DIA_FSM_ACTION_UPDATE_STATUS, m_callbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_SNAPSHOT_DATA, m_callbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_START_COLLECTING, m_callbackSequence[2] );

   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evExtendedDataCollected, nullptr );
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evSnapshotDataCollected, nullptr );

   EXPECT_STREQ( "PersistEventMemory", m_fsm_up->getStateName() );
   ASSERT_EQ( 8U, m_top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_COLLECTING_EXTENDED_DATA, m_callbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SNAPSHOT_DATA_STOP_COLLECTING, m_callbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_EXTENDED_DATA_START_COLLECTING, m_callbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_EXTENDED_DATA_STOP_COLLECTING, m_callbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_PERSIST_EVENT_MEMORY, m_callbackSequence[7] );
}

//-----------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, createFSM_nullptrParameters )
{
   EXPECT_FALSE( dia_DemEventMemoryFSM::Fsm::createFSM( nullptr, nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemoryFSM, acceptEvent_unknownEvent )
{
   m_fsm_up->acceptEvent( dia_DemEventMemoryFSM::FsmEvent::evUnknown, nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventMemoryFSM, resetFsm )
{
   m_fsm_up->reset();
}

// ------------------------------------------------------------------------------------------------

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
// Test several functions of fsmBody
TEST_F( UTDemEventMemoryFSM, fsmBody_severalFunctions )
{
   FsmDemEventMemoryBehaviourMock behaviour;

   dia_DemEventMemoryFSM::FsmBody body( &behaviour );

   EXPECT_EQ( nullptr, body.getStateName() );
   body.reset(); // for coverage call

   dia_DemEventMemoryFSM::FsmEvent event { dia_DemEventMemoryFSM::FsmEvent::evUnknown };
   void**                          arg { nullptr };

   EXPECT_FALSE( body.getEvent( event, arg ) );
   EXPECT_FALSE( body.getDeferredEvent( event, arg ) );

   EXPECT_TRUE( body.addEvent( event, arg ) );
   EXPECT_TRUE( body.addDeferredEvent( event, arg ) );

   dia_DemEventMemoryFSM::CollectExtendedDataState fsmState;

   body.setState( &fsmState );

   // No event available yet
   body.processEvents();

   // Add an unknown event to process
   ASSERT_TRUE( body.addEvent( dia_DemEventMemoryFSM::FsmEvent::evUnknown, nullptr ) );
   body.processEvents();

   ASSERT_TRUE( body.addEvent( dia_DemEventMemoryFSM::FsmEvent::evUnknown, nullptr ) );
   // for coverage in processEvents set nullptr state
   body.setState( nullptr );
   body.processEvents();
}

// ------------------------------------------------------------------------------------------------

// Test some events on dia_DemEventMemoryFSM::FsmState
TEST_F( UTDemEventMemoryFSM, callEvents_fsmState )
{
   FsmDemEventMemoryBehaviourMock behaviour;

   dia_DemEventMemoryFSM::FsmBody body( &behaviour );

   FsmDemEventMemoryStateDerived fsmState;

   ASSERT_STREQ( fsmState.getStateName(), "" );
   ASSERT_EQ( fsmState.getParent(), nullptr );
   ASSERT_NO_THROW( fsmState.exit( body, behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.reset() );
}
#endif

} // namespace dem

} // namespace dia
