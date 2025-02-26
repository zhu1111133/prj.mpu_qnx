/*!
 * \file
 *
 * \brief      Event Record base class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2005-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// C++ standard library headers
#include <bitset>
#include <list>

// 3rd library headers

// project headers
#include <dia_DemEventRecord.h>
#include <dia_DemEventMemory.h>
#include <dia_DemEventMemoryConfiguration.h>
#include <dia_DemSnapshotDataRecord.h>
#include <dia_DemSnapshotDataCollectionStrategy.h>
#include <dia_DemExtendedDataRecord.h>
#include <dia_DemExtendedDataCollectionStrategy.h>
#include <dia_DemFeatureToggle.h>
#include <dia_DemEventMemoryManager.h>
#include <dia_IDemEventMemoryListener.h>
#include <dia_InterfaceManager.h>

#include <dia_ApplicationStateManager.h>


namespace dia {

namespace dem {

EventRecord::EventRecord( std::shared_ptr<EventMemory> const&              f_spEventMem,
                          std::shared_ptr<EventRecordConfiguration> const& f_spEventRecordConfig )
   : IPersistentObject(),
     IActions(),
     std::enable_shared_from_this<EventRecord>(),
     m_spEventMem{ f_spEventMem },
     mpEventRecordConfiguration{ f_spEventRecordConfig },
     m_onFirstOccurrenceStorage{ getImmediateNvDataStorageOnFirstOccurrence() }
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

EventRecord::EventRecord( std::shared_ptr<EventMemory> const& f_spEventMem, ITC const f_ITC, DTC const f_DTC )
   : IPersistentObject(),
     IActions(),
     std::enable_shared_from_this<EventRecord>(),
     m_spEventMem{ f_spEventMem },
     // create EventRecordConfiguration (members will be initialized with DEFAULT values beside ITC and DTC)
     mpEventRecordConfiguration{ std::make_shared<EventRecordConfiguration>( f_ITC, f_DTC ) }
{
   DIA_TR_SCOPE();

   // and assign it to the internal configuration
   m_onFirstOccurrenceStorage = getImmediateNvDataStorageOnFirstOccurrence();
}

//-----------------------------------------------------------------------------

EventRecord::~EventRecord()
{
}

//-----------------------------------------------------------------------------

DTC EventRecord::getDTC() const
{
   DIA_TR_SCOPE();

   DTC dtcValue { DEFAULT_DTC_VALUE };

   if( nullptr != mpEventRecordConfiguration )
   {
      dtcValue = mpEventRecordConfiguration->getDTC();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return dtcValue;
}

//-----------------------------------------------------------------------------

ITC EventRecord::getITC() const
{
   DIA_TR_SCOPE();

   DTC itcValue { DEFAULT_ITC_VALUE };

   if( nullptr != mpEventRecordConfiguration )
   {
      itcValue = mpEventRecordConfiguration->getITC();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return itcValue;
}

//-----------------------------------------------------------------------------

//bool
//EventRecord::isAlreadyPassed ( void ) const
//{
//   DIA_TR_SCOPE();
//
//   if ( (!isActive()) && isPassedSinceCurrentPowerUp() && isPassedSinceDTCCleared() && (!isNotCompleteThisPowerCycle()) && (!isNotCompleteSinceCleared()) )
//   {
//      DIA_TR_INF("ALREADY PASSED!");
//      return true;
//   }
//
//   return false;
//}

//bool
//EventRecord::isAlreadyFailed ( void ) const
//{
//   DIA_TR_SCOPE();
//
//   if ( isActive() && isFailedInCurrentPowerCycle() && isFailedSinceDTCCleared() && (!(isNotCompleteThisPowerCycle())) && (!(isNotCompleteSinceCleared())) )
//   {
//      DIA_TR_INF("ALREADY FAILED!");
//      return true;
//   }
//
//   return false;
//}

//-----------------------------------------------------------------------------

bool EventRecord::isEnabledDTC() const
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "isEnabledDTC: %u", mStatus.getDTCControlEnabled() );

   return mStatus.getDTCControlEnabled();
}

//-----------------------------------------------------------------------------

uint8_t EventRecord::getMaskedStatus() const
{
   DIA_TR_SCOPE();
   uint8_t dtcStatusAvailabilityMask { 0U };
   uint8_t maskedStatus { 0U };

   if( nullptr != m_spEventMem )
   {
      auto const& pConfig = m_spEventMem->getConfiguration();

      if( nullptr != pConfig )
      {
         dtcStatusAvailabilityMask = pConfig->getStatusAvailabilityMask();
      }
      maskedStatus = mStatus.getStatus() & dtcStatusAvailabilityMask;
      DIA_TR_INF( " maskedStatus: 0x%02x dtcStatusAvailabilityMask: 0x%02x ", maskedStatus, dtcStatusAvailabilityMask );
   }
   else
   {
      DIA_TR_WRN( "m_spEventMem == nullptr " );
   }

   return maskedStatus;
}

//-----------------------------------------------------------------------------

void EventRecord::setToDirty()
{
   DIA_TR_SCOPE();

   if( nullptr != m_spEventMem )
   {
      m_spEventMem->setEventMemoryToDirty();
   }
   else
   {
      DIA_TR_WRN( "m_spEventMem == nullptr " );
   }
}

//-----------------------------------------------------------------------------

void EventRecord::processDTCStatusChange( uint8_t const f_oldStatus )
{
   DIA_TR_SCOPE();

   uint8_t const currentStatus { mStatus.getStatus() };

   DIA_TR_INF( "OldDTCStatus: 0x%x (%u) CurrentStatus: 0x%x (%u)", f_oldStatus, f_oldStatus, currentStatus, currentStatus );

   // If there is a change in the status bits, set record to dirty (and save record not called yet -- will be handled via save-strategy later)
   if( f_oldStatus != currentStatus )
   {
      setToDirty();

      // collect snapshot data record data
      if( nullptr != m_spEventMem )
      {
         m_spEventMem->saveChangedEventRecords( shared_from_this() );

         if( ( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA ) || ( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA ) )
         {
            // Get which bits switched between status change
            uint8_t const                  statusBitChanged { static_cast<uint8_t>( currentStatus ^ f_oldStatus ) };
            uint8_t const                  statusBitChangedFrom0To1 { static_cast<uint8_t>( statusBitChanged & currentStatus ) };
            std::list<eTriggerDataCapture> triggerList {};

            // check which bit changed between this and the last state from 0 to 1 and trigger SnapshotData collection
            if( ( statusBitChangedFrom0To1 & ( UDSStatus::testFailed ) ) == UDSStatus::testFailed )
            {
               DIA_TR_INF( "testFailed Bit is active for SnapshotData Recording" );
               triggerList.push_back( eTriggerDataCapture::ON_FAILED );
            }

            if( ( statusBitChangedFrom0To1 & ( UDSStatus::testFailedThisOperatingCycle ) ) == UDSStatus::testFailedThisOperatingCycle )
            {
               DIA_TR_INF( "testFailedThisOperatingCycle Bit is active for SnapshotData Recording" );
               triggerList.push_back( eTriggerDataCapture::ON_FAILED_THIS_OPERATION_CYCLE );
            }

            if( ( statusBitChangedFrom0To1 & ( UDSStatus::pendingDTC ) ) == UDSStatus::pendingDTC )
            {
               DIA_TR_INF( "pendingDTC Bit is active for SnapshotData Recording" );
               triggerList.push_back( eTriggerDataCapture::ON_PENDING );
            }

            if( ( statusBitChangedFrom0To1 & ( UDSStatus::confirmedDTC ) ) == UDSStatus::confirmedDTC )
            {
               DIA_TR_INF( "confirmedDTC Bit is active for SnapshotData Recording" );
               triggerList.push_back( eTriggerDataCapture::ON_CONFIRMED );
            }

            if( !triggerList.empty() )
            {
               NONCOVERED_BRANCH( UT cannot cover false state because this depends on build time flag )

               if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
               {
                  collectSnapshotData( triggerList );
               }

               NONCOVERED_BRANCH( UT cannot cover false state because this depends on build time flag )

               if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
               {
                  collectExtendedData( triggerList );
               }

               NONCOVERED_BRANCH( UT cannot cover false state because this depends on build time flag )

               if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE )
               {
                  persistEventMemory();
               }
            }
         } // (( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA ) || ( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA ))
      }
      else
      {
         DIA_TR_WRN( "m_spEventMem == nullptr " );
      }
   }
}

//-----------------------------------------------------------------------------

void EventRecord::persistEventMemory()
{
   DIA_TR_SCOPE();

   if( !m_onFirstOccurrenceStorage )
   {
      DIA_TR_INF( "no need to persist, firstOccurenceStorage is false" );

      return;
   }

   auto stateManager_p = dia::ukernel::getInstanceOfApplicationStateManager();

   if( nullptr == stateManager_p )
   {
      DIA_TR_WRN( "ApplicationStateManager is nullptr!" );

      return;
   }

   std::shared_ptr<dia::ukernel::ApplicationState> appState_p { nullptr };
   std::string                                     runningState { std::string { "Running" } };
   auto                                            uid = dia::ukernel::getHashCodeFromString( runningState );

   auto retCode = stateManager_p->queryApplicationState( uid, appState_p );

   if( ( DIA_SUCCESS != retCode ) || ( nullptr == appState_p ) )
   {
      DIA_TR_INF( "Not allowed to persist yet, application state is not running." );

      return;
   }

   if( nullptr != m_spEventMem )
   {
      m_spEventMem->setPersistToDirty();
   }
   else
   {
      DIA_TR_WRN( "m_spEventMem is nullptr" );
   }

   m_onFirstOccurrenceStorage = false;
}

//-----------------------------------------------------------------------------

void EventRecord::processRecordActions( std::function<void()> f_recordFunc )
{
   DIA_TR_SCOPE();
   uint8_t const oldStatus { mStatus.getStatus() }; // get the status of the record

   f_recordFunc();                                  // call the action on the record
   processDTCStatusChange( oldStatus );             // Check if the DTC status has changed
}

//-----------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:     vdl_tclReportRecord::bEventStep
//
// DESCRIPTION:  forward the EventStep to the PlugIns
//
// PARAMETER:    vdl_teDiaglogEventStep enEventStep: Kind of EventStep
//               vdl_tclReportRecord* pReportRecord: pointer to Data
//
// RETURNVALUE:  none
//
///////////////////////////////////////////////////////////////////////////////////
//bool vdl_tclReportRecord::bEventStep(vdl_teDiaglogEventStep enEventStep, vdl_tclReportRecord* pReportRecord) const
//{
//   bool bReturn = false;
//   if(vdDiagLog_tclApp::m_poInstance != NULL)
//   {
//      bReturn = vdDiagLog_tclApp::m_poInstance->m_oMemoryMaster.bEventStep(enEventStep,pReportRecord);
//   }
//   return bReturn;
//}


///////////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:bool vdl_tclCycleCountersBase:bLoad
//
// DESCRIPTION:   override of tclDiagLogObject method - load class data from
//                a byte stream
//
// PARAMETER:  iPos - iterator to byte stream for serialisation
//
// RETURNVALUE: bool true=succesfull / false=failed
//
///////////////////////////////////////////////////////////////////////////////////
//

//bool vdl_tclReportRecord::bLoad(tStreamCIterator& iPos)
//{
//   // if report memory is saving itself, add class data to collection
//   uint8_t u8Value;
//   u8Value = static_cast<uint8_t>(*iPos++);
//   uint16_t Itc = static_cast<uint16_t>(u8Value << 8);
//   u8Value = static_cast<uint8_t>(*iPos++);
//   Itc = static_cast<uint16_t>(Itc | u8Value);
//
//   u8Value = static_cast<uint8_t>(*iPos++);
//   uint32_t Dtc = static_cast<uint32_t>(u8Value << 24);
//   u8Value = static_cast<uint8_t>(*iPos++);
//   Dtc |= static_cast<uint32_t>(u8Value << 16);
//   u8Value = static_cast<uint8_t>(*iPos++);
//   Dtc |= static_cast<uint32_t>(u8Value << 8);
//   u8Value = static_cast<uint8_t>(*iPos++);
//   Dtc |= static_cast<uint32_t>(u8Value);
//
//   if(Itc != u16ITC())
//   {
//      if(u16ITC() != 0xFFFF)
//      {
//         // do not load the Data, matching is wrong
//         ETG_TRACE_ERR_THR(( "!!! vdl_tclReportRecord::bLoad => ITC wrong %x<>%x ",Itc,u16ITC()));
//         ETG_TRACE_ERRMEM(("DIAGLOG => [vdl_tclReportRecord::bLoad] Index wrong %x<>%x",Itc,u16ITC()));
//         iPos+=6;
//
//         // we can stop here, Data invalid
//         return false;
//      }// if(u16ITC() != 0xFFFF)
//      else
//      {
//         // this is a dynamilcal DTC, so load it
//         m_u16ITC = Itc;
//         m_u32DTC = Dtc;
//      }
//   }// if(Itc != u16ITC())
//
//   u8Value = static_cast<uint8_t>(*iPos++);
//   uint32_t u32Status = (static_cast<uint32_t>(u8Value) << 24);
//   u8Value = static_cast<uint8_t>(*iPos++);
//   u32Status |= (static_cast<uint32_t>(u8Value) << 16);
//   u8Value = static_cast<uint8_t>(*iPos++);
//   u32Status |= (static_cast<uint32_t>(u8Value) << 8);
//   u8Value = static_cast<uint8_t>(*iPos++);
//   u32Status |= static_cast<uint32_t>(u8Value);
//   m_uRecordStatus.u32Status = u32Status;
//
//   m_AgingCounter = static_cast<uint8_t>(*iPos++);
//   m_u8FailOccurrenceCounter = static_cast<uint8_t>(*iPos++);
//
//   // get now freezeFrameData
//   for_each(this->extendedData.begin(), this->extendedData.end(), VDD::load(&iPos));
//
//   return true;
//}

///////////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:tVoid vdl_tclCycleCountersBase::vSave
//
// DESCRIPTION:   override of tclDiagLogObject method - save class data to
//                a byte stream
//
// PARAMETER:  roData - byte stream for serialisation
//
// RETURNVALUE: void
//
///////////////////////////////////////////////////////////////////////////////////
//
//tVoid vdl_tclReportRecord::vSave(tStream& roData) const
//{
//   // if report memory is saving itself, add class data to collection
//   roData.push_back(static_cast<tS8>((u16ITC() >> 8) & 0xff));
//   roData.push_back(static_cast<tS8>(u16ITC()  & 0xff));
//
//   roData.push_back(static_cast<tS8>((u32DTC() >> 24) & 0xff));
//   roData.push_back(static_cast<tS8>((u32DTC() >> 16) & 0xff));
//   roData.push_back(static_cast<tS8>((u32DTC() >> 8) & 0xff));
//   roData.push_back(static_cast<tS8>(u32DTC() & 0xff));
//
//   roData.push_back(static_cast<tS8>((m_uRecordStatus.u32Status >> 24) & 0xff));
//   roData.push_back(static_cast<tS8>((m_uRecordStatus.u32Status >> 16) & 0xff));
//   roData.push_back(static_cast<tS8>((m_uRecordStatus.u32Status >> 8) & 0xff));
//   roData.push_back(static_cast<tS8>(m_uRecordStatus.u32Status & 0xff));
//
//   roData.push_back(static_cast<tS8>(m_AgingCounter));
//   roData.push_back(static_cast<tS8>(m_u8FailOccurrenceCounter));
//
//   // store now freezeFrameData
//   for_each(this->extendedData.begin(), this->extendedData.end(), VDD::save(&roData));
//}

///////////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:tVoid vdl_tclReportRecord::vClear(bool )
//
// DESCRIPTION: reset Data
//
// PARAMETER:  bool
//
// RETURNVALUE: void
//
///////////////////////////////////////////////////////////////////////////////////
//

//-----------------------------------------------------------------------------

//! Reset event record status and SnapshotDataRecords.
//! - the memory of m_SnapshotDataRecords will be freed
//! - the SnapshotDataRecordNumberIndex will be set to 0
//!
void EventRecord::clear()
{
   DIA_TR_SCOPE();

   // clear mStatus
   processRecordActions( std::bind( &UDSStatus::clear, &mStatus ) );

   // remove all elements from vector
   m_SnapshotDataRecordsMap.clear();

   // set index back to 0
   m_SnapshotDataRecordNumberIndex = 0U;

   // remove all elements from vector
   m_ExtendedDataRecordsMap.clear();

   // set index back to 0
   m_ExtendedDataRecordNumberIndex = 0U;

   // reset counter see ISO 12.2 ClearDiagnosticInformation (1416) service
   m_TripCounter = 0U;

   // reset occurrence counter
   m_occurrenceCounter = 0U;

   m_AgingCounter = getAgingCounterThreshold();

   m_onFirstOccurrenceStorage = getImmediateNvDataStorageOnFirstOccurrence();
}

//-----------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////////
//
// FUNCTION: vdl_tclReportRecord::processSystemEvent()
//
// DESCRIPTION: call for Power Event change
//
// PARAMETER:  systemEvent : Power Event
//
// RETURNVALUE: none
//
///////////////////////////////////////////////////////////////////////////////////
//
//tVoid vdl_tclReportRecord::processSystemEvent(vdl_teDiaglogSystemEvent systemEvent)

// //! \TODO: dmdm use switch case in Memory Manager
// //!
// tDiaResult
// EventRecord::processSystemEvent (DiaglogSystemState f_state)
// {
//     DIA_TR_SCOPE();
//     DIA_TR_INF ("--- Processing System Event Code == %d", f_state);
//
//     tDiaResult retCode = DIA_FAILED;
//
// //	ETG_TRACE_USR3_THR(( "--> vdl_tclReportRecord::processSystemEvent"));
//
//
//     switch (f_state)
//     {
//         case DiaglogSystemState::DIAGLOG_EVENT_IGNITION_CYCLE_START:
//         {
// //         ETG_TRACE_USR4_THR(( "--- vdl_tclReportRecord::processSystemEvent => DIAGLOG_EVENT_IGNITION_CYCLE_START"));
//             DIA_TR_INF ( "--- EventRecord::processSystemEvent => DIAGLOG_EVENT_IGNITION_CYCLE_START");
//             setIgnitionCycleStart ();
// //         vIgnitionCycleStart();
//             retCode = DIA_E_NOT_IMPLEMENTED;
//             break;
//         }
//         case DiaglogSystemState::DIAGLOG_EVENT_IGNITION_CYCLE_END:
//         {
// //         ETG_TRACE_USR4_THR(( "--- vdl_tclReportRecord::processSystemEvent => DIAGLOG_EVENT_IGNITION_CYCLE_END"));
//             DIA_TR_INF ( "--- EventRecord::processSystemEvent => DIAGLOG_EVENT_IGNITION_CYCLE_END");
// //         vIgnitionCycleEnd();
//             retCode = DIA_E_NOT_IMPLEMENTED;
//             break;
//         }
//         case DiaglogSystemState::DIAGLOG_EVENT_OPERATION_CYCLE_START:
//         {
// //         ETG_TRACE_USR4_THR(( "--- vdl_tclReportRecord::processSystemEvent => DIAGLOG_EVENT_OPERATION_CYCLE_START"));
//             DIA_TR_INF ( "--- EventRecord::processSystemEvent => DIAGLOG_EVENT_OPERATION_CYCLE_START");
// //         vOperatingCycleStart();
//             retCode = DIA_E_NOT_IMPLEMENTED;
//             break;
//         }
//         case DiaglogSystemState::DIAGLOG_EVENT_OPERATION_CYCLE_END:
//         {
// //         ETG_TRACE_USR4_THR(( "--- vdl_tclReportRecord::processSystemEvent => DIAGLOG_EVENT_OPERATION_CYCLE_END"));
//             DIA_TR_INF ( "--- EventRecord::processSystemEvent => DIAGLOG_EVENT_OPERATION_CYCLE_END");
// //         vOperatingCycleEnd();
//             retCode = DIA_E_NOT_IMPLEMENTED;
//             break;
//         }
//         case DiaglogSystemState::DIAGLOG_EVENT_ACC_CYCLE_START:
//         {
// //         ETG_TRACE_USR4_THR(( "--- vdl_tclReportRecord::processSystemEvent => DIAGLOG_EVENT_ACC_CYCLE_START:"));
//             DIA_TR_INF ( "--- EventRecord::processSystemEvent => DIAGLOG_EVENT_ACC_CYCLE_START");
// //         // unused
//             retCode = DIA_E_NOT_IMPLEMENTED;
//             break;
//         }
//         case DiaglogSystemState::DIAGLOG_EVENT_ACC_CYCLE_END:
//         {
// //         ETG_TRACE_USR4_THR(( "--- vdl_tclReportRecord::processSystemEvent => DIAGLOG_EVENT_ACC_CYCLE_END"));
//             DIA_TR_INF ( "--- EventRecord::processSystemEvent => DIAGLOG_EVENT_ACC_CYCLE_END");
// //         // unused
//             retCode = DIA_E_NOT_IMPLEMENTED;
//             break;
//         }
//         case DiaglogSystemState::DIAGLOG_EVENT_CRANK_CYCLE_START:
//         {
// //         ETG_TRACE_USR4_THR(( "--- vdl_tclReportRecord::processSystemEvent => DIAGLOG_EVENT_CRANK_CYCLE_START"));
//             DIA_TR_INF ( "--- EventRecord::processSystemEvent => DIAGLOG_EVENT_CRANK_CYCLE_START");
// //         // unused
//             retCode = DIA_E_NOT_IMPLEMENTED;
//             break;
//         }
//         case DiaglogSystemState::DIAGLOG_EVENT_CRANK_CYCLE_END:
//         {
// //         ETG_TRACE_USR4_THR(( "--- vdl_tclReportRecord::processSystemEvent => DIAGLOG_EVENT_CRANK_CYCLE_END"));
//             DIA_TR_INF ( "--- EventRecord::processSystemEvent => DIAGLOG_EVENT_CRANK_CYCLE_END");
// //         // unused
//             retCode = DIA_E_NOT_IMPLEMENTED;
//             break;
//         }
//         default:
//         {
//             // handle unsupported states
//             std::string errMsg = "!!! vdl_tclReportRecord::processSystemEvent => DiaglogSystemState: " + std::to_string((int)f_state) + " not supported";
// //             DIA_TR_WRN(( "!!! vdl_tclReportRecord::processSystemEvent => DiaglogSystemState: %s not supported", std::to_string((int)f_state).c_str() ));
//             DIA_TR_WRN (( errMsg.c_str() ));
//             break;
//         }
//     }// switch (f_state)
//
//     return (retCode);
// }


///////////////////////////////////////////////////////////////////////////////////
//
// FUNCTION: tVoid vdl_tclReportRecord::vOperatingCycleStart()
//
// DESCRIPTION:   on OperationCycle start
//
// PARAMETER:  void
//
// RETURNVALUE: void
//
///////////////////////////////////////////////////////////////////////////////////
//
//tVoid vdl_tclReportRecord::vOperatingCycleStart()

//-----------------------------------------------------------------------------

//! Called if the start of an operation cycle occurs.
//!
tDiaResult EventRecord::operationCycleStart()
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "--- Setting bits operationCycleStart()" );

   processRecordActions( std::bind( &UDSStatus::operationCycleStart, &mStatus ) );

   // get debouncing strategy for the given record
   std::shared_ptr<DebounceStrategy> const myDebounce { getDebounceStrategy() };

   if( nullptr != myDebounce )
   {
      DIA_TR_INF( "Calling reset() for the given DebounceStrategy" );
      myDebounce->reset();
   }
   else
   {
      DIA_TR_ERR( "DebounceStrategy is a nullptr." );
   }

//   ETG_TRACE_USR3_THR(( "--> vdl_tclReportRecord::vOperatingCycleStart"));
//   m_uRecordStatus.sStatus.m_bIsPassedSinceCurrentPowerUp      = false;
//   m_uRecordStatus.sStatus.m_bIsFailedInCurrentPowerCycle      = false;
//   m_uRecordStatus.sStatus.m_bIsNotPassedSinceCurrentPowerUp   = true;
//   m_uRecordStatus.sStatus.m_bIsNotCompleteThisOperationCycle  = true;
//   m_uRecordStatus.sStatus.m_bIsPassedInCurrentIgnCycle        = false;
//   m_uRecordStatus.sStatus.m_bIsFailedInCurrentIgnCycle        = false;
//
//
//   uint8_t u8Conf = u8GetVariant();
//   uint8_t u8SystemConf = vdl_tclGlobalSystemVariables::u8GetSystemConf();
//
//   // delete if variant configuration is invalid
//   if((u8Conf & u8SystemConf) == 0)
//   {
//      ETG_TRACE_COMP_THR(( "--- vdl_tclReportRecord::vOperatingCycleStart => ITC:%04x DTC:%06x DISABLED reason:wrong Configuration(%d<>%d)",u16ITC(),u32DTC(),u8Conf,u8SystemConf));
//      m_bDisabledByVariant = true;
//      vClear(true);
//   }
//
//   // delete if clear on each startup is defined
//   if(bIsClearOnStartup())
//   {
//      ETG_TRACE_USR1_THR(( "--- vdl_tclReportRecord::vOperatingCycleStart => ITC:%04x DTC:%06x Clear On First Startup ",u16ITC(),u32DTC()));
//      vClear(true);
//   }

//     DIA_TR_INF("--- Setting memory to dirty");
//   vSetModified();

   // \TODO: dirty will be called from MemManager ... but what happend if this method is called from any other pointer. How to ensure memory is set to dirty always
   // \TODO: Caller function should set memory to dirty or we have to introduce a return value to handle this
   //     m_spEventMem->dirty();

//   ETG_TRACE_USR3_THR(( "<-- vdl_tclReportRecord::vOperatingCycleStart"));

   // TODO should we use reset of Debounce Strategy as return value? and/or bit changes for opstart

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

//! Called if the end of an operation cycle occurs.
//!
tDiaResult EventRecord::operationCycleEnd( UID f_uid )
{
   DIA_TR_SCOPE();

   mStatus.print_status_bits( "Before operationCycleEnd" );

   // check if we need to reset trip counter
   if( ( false == isConfirmed() ) && ( false == isFailedInCurrentOpCycle() ) && ( false == mStatus.hasNotCompletedThisOperatingCycle() ) )
   {
      DIA_TR_INF( "Trip counter will be reset because success test report within this operation cycle." );

      m_TripCounter = 0U;
   }

   // handle the trip counter depending on the algorithm
   // in case of DEM_TRIP_COUNTER_ON_EACH_FAILED
   // we will increase at the occurrence of the event in qualifiedFail()
   switch( getTripCounterAlgorithm() )
   {
      case TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE:
      {
         DIA_TR_INF( "DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE" );
         DIA_TR_INF( "isFailedInCurrentOpCycle() = %d", isFailedInCurrentOpCycle() );

         if( ( false == isConfirmed() ) && isFailedInCurrentOpCycle() )
         {
            ++m_TripCounter;
            DIA_TR_INF( "new Trip Counter == %u", m_TripCounter );
         }

         break;
      }

      default:
      {
         // maybe handled by qualified Failed
         break;
      }
   } // switch( ... )

   handleAgingCounter( f_uid );

   DIA_TR_INF( "--- Setting bits operationCycleEnd()" );
   processRecordActions( std::bind( &UDSStatus::operationCycleEnd, &mStatus, f_uid ) );

   mStatus.print_status_bits( "After operationCycleEnd" );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void EventRecord::handleAgingCounter( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_uid: %u   AgingCycle: %u (%s)  AgingAllowed: %u     hasNotCompletedThisOperatingCycle: %u",
               f_uid,
               ukernel::getHashCodeFromString( getAgingCycle() ),
               getAgingCycle(),
               getAgingAllowed(),
               mStatus.hasNotCompletedThisOperatingCycle() );

   if( ( f_uid == ukernel::getHashCodeFromString( getAgingCycle() ) ) &&
       getAgingAllowed() &&
       ( !mStatus.hasNotCompletedThisOperatingCycle() || !getAgingRequiresTestedCycle() ) )
   {
      // check if we need to reset aging counter
      DIA_TR_INF( "m_AgingCounter: %u   isFailedInCurrentOpCycle: %u",
                  m_AgingCounter,
                  isFailedInCurrentOpCycle() );

      if( isAgingAllowed() )
      {
         if( 0U < m_AgingCounter )
         {
            --m_AgingCounter;
            DIA_TR_INF( "m_AgingCounter is reduced to value %u", m_AgingCounter );
         }
         else
         {
            DIA_TR_INF( "m_AgingCounter remains at value %u. No reduction below 0 allowed", m_AgingCounter );
         }

         if( 0U == m_AgingCounter )
         {
            DIA_TR_INF( "Counter reached value 0" );
            // Future extension: call aging strategy instead of directly calling clearAgingValues. Currently this would be overengineered
            // getAgingStrategy()->todo;
            clearAgingValues();
         }
      }
      else
      {
         // Aging counter will be reset because failed test report within this operation cycle.
         m_AgingCounter = getAgingCounterThreshold();
         DIA_TR_INF( "m_AgingCounter is reset to value %u", m_AgingCounter );
      }
   }
}

//-----------------------------------------------------------------------------

bool EventRecord::isAgingAllowed() const
{
   // future extension: depending on memoryEntryStorageTrigger, the AgingCounter is changed only if confirmed and/or pending bit are set
   return( mStatus.hasFailedSinceLastClear() && ( !isFailedInCurrentOpCycle() ) && ( !mStatus.hasNotCompletedThisOperatingCycle() || !getAgingRequiresTestedCycle() ) );
//   return( isConfirmed() && ( !isFailedInCurrentOpCycle() ) && ( !mStatus.hasNotCompletedThisOperatingCycle() ) );
}

//-----------------------------------------------------------------------------

void EventRecord::clearAging( bool f_val )
{
   (void) f_val;
}

//-----------------------------------------------------------------------------

void EventRecord::clearAgingValues()
{
   DIA_TR_SCOPE();

   // clear mStatus
   mStatus.clearAging( eDiagnosticStatusBitHandlingTestFailedSinceLastClear::AGING_AND_DISPLACEMENT == getStatusBitHandlingTestFailedSinceLastClear() );

   // remove all elements from vector
   m_SnapshotDataRecordsMap.clear();

   // set index back to 0
   m_SnapshotDataRecordNumberIndex = 0U;

   // remove all elements from vector
   m_ExtendedDataRecordsMap.clear();

   // set index back to 0
   m_ExtendedDataRecordNumberIndex = 0U;

   m_AgingCounter = getAgingCounterThreshold();

   m_TripCounter = 0U;

   // reset occurrence counter
   m_occurrenceCounter = 0U;
}

//-----------------------------------------------------------------------------

bool EventRecord::prepass()
{
   // get debouncing strategy for the given record
   std::shared_ptr<DebounceStrategy> const myDebounce { getDebounceStrategy() };

   bool retValue { false };

   if( nullptr != myDebounce )
   {
      DIA_TR_INF( "Calling prepass( ) for given DebounceStrategy" );
      retValue = myDebounce->prepass();

      // check if we have a qualified fail
      if( retValue )
      {
         qualifiedPass();
      }
   }
   else
   {
      DIA_TR_ERR( "DebounceStrategy is a nullptr." );
   }

   return retValue;
}

//-----------------------------------------------------------------------------

// Called when a test pass has been reported.
// - Use DebounceStrategy for qualified pass
// -> use EventRecord::qualifiedPass( )
void EventRecord::pass()
{
   DIA_TR_SCOPE();

   // get debouncing strategy for the given record
   std::shared_ptr<DebounceStrategy> const myDebounce { getDebounceStrategy() };

   if( nullptr != myDebounce )
   {
      DIA_TR_INF( "Calling pass( ) for given DebounceStrategy" );
      bool const retValue { myDebounce->pass() };

      // check if we have a qualified pass
      if( retValue )
      {
         qualifiedPass();
      }
   }
   else
   {
      DIA_TR_ERR( "DebounceStrategy is a nullptr." );
   }
}

//-----------------------------------------------------------------------------

void EventRecord::qualifiedPass()
{
   DIA_TR_SCOPE();
   mStatus.print_status_bits( "Before qualifiedPass" );

   DIA_TR_INF( "--- Setting bits pass()" );
   processRecordActions( std::bind( &UDSStatus::pass, &mStatus ) );
   mStatus.print_status_bits( "After qualifiedPass" );
}

//-----------------------------------------------------------------------------

bool EventRecord::prefail()
{
   DIA_TR_SCOPE();

   // get debouncing strategy for the given record
   std::shared_ptr<DebounceStrategy> const myDebounce { getDebounceStrategy() };

   bool retValue { false };

   if( nullptr != myDebounce )
   {
      DIA_TR_INF( "Calling prefail() for given DebounceStrategy" );
      retValue = myDebounce->prefail();

      // check if we have a qualified fail
      if( retValue )
      {
         DIA_TR_INF( "Calling qualifiedFail()" );
         qualifiedFail();
      }
   }
   else
   {
      DIA_TR_ERR( "DebounceStrategy is a nullptr." );
   }

   return retValue;
}

//-----------------------------------------------------------------------------

// Called when a test fail has been reported.
// - Use DebounceStrategy for qualified fail
// -> use EventRecord::qualifiedFail( )
void EventRecord::fail()
{
   DIA_TR_SCOPE();
   // get debouncing strategy for the given record
   std::shared_ptr<DebounceStrategy> const myDebounce { getDebounceStrategy() };

   if( nullptr != myDebounce )
   {
      DIA_TR_INF( "Calling fail() for given DebounceStrategy" );
      bool const retValue { myDebounce->fail() };

      // check if we have a qualified fail
      if( retValue )
      {
         qualifiedFail();
      }
   }
   else
   {
      DIA_TR_ERR( "DebounceStrategy is a nullptr." );
   }
}

//-----------------------------------------------------------------------------

void EventRecord::qualifiedFail()
{
   DIA_TR_SCOPE();
   mStatus.print_status_bits( "Before qualifiedFail" );

   bool const isTransitionFromPassToFail { !mStatus.isFailed() };

   // TODO: we should call fail even if "UDSStatus::testFailed" bit is set already, if not "UDSStatus::testFailedThisOperatingCycle" is not set
   // correctly.
   //- send failed TestReport --> restart Operation Cycle --> send failed TestReport --> UDSStatus::testFailedThisOperatingCycle is not set correctly
   // if ( !mStatus.isFailed () || !mStatus.hasFailedThisOperatingCycle() )
   processRecordActions( std::bind( &UDSStatus::fail, &mStatus ) );

   // the threshold value is obtained for every diagnostic event
   uint8_t const tripCounterThreshold { getTripCounterThreshold() };

   // handle the trip counter depending on the algorithm
   // in case of DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE
   // we will increase at the END of the operation cycle
   switch( getTripCounterAlgorithm() )
   {
      case TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED:
      {
         DIA_TR_INF( "TripCounterThreshold : %u ", tripCounterThreshold );

         if( !isConfirmed() && ( m_TripCounter < tripCounterThreshold ) )
         {
            ++m_TripCounter;
            DIA_TR_INF( "new Trip Counter == %u", m_TripCounter );
         }
         DIA_TR_INF( "DEM_TRIP_COUNTER_ON_EACH_FAILED = %u", m_TripCounter );

         break;
      }

      default:
      {
         // maybe handled by qualified Failed
         break;
      }
   } // switch( ... )

   if( tripCounterThreshold <= m_TripCounter )
   {
      DIA_TR_INF( "Trip counter == %u threshold reached == %u --> confirm", m_TripCounter, tripCounterThreshold );

      confirm();
      m_TripCounter = 0U; // Reset counter
   }

   // occurrence counter shall only be incremented when testFailed bit transitions from 0 to 1
   if( isTransitionFromPassToFail )
   {
      // check whether occurrence counter has to be initialized or incremented
      handleOccurrenceCounter();
   }

   mStatus.print_status_bits( "After qualifiedFail" );
}

//-----------------------------------------------------------------------------

//! Method to set Confirm bit of the DTC
void EventRecord::confirm()
{
   DIA_TR_SCOPE();
   processRecordActions( std::bind( &UDSStatus::confirm, &mStatus ) );
}

//-----------------------------------------------------------------------------

void EventRecord::resettestfail()
{
   DIA_TR_SCOPE();
   processRecordActions( std::bind( &UDSStatus::resettestfail, &mStatus ) );
}

//-----------------------------------------------------------------------------

//! Method to get the TripCounterAlgorithm
TripCounterAlgorithm EventRecord::getTripCounterAlgorithm() const
{
   DIA_TR_SCOPE();

   TripCounterAlgorithm l_TripCounterAlgo { DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE };

   if( nullptr != mpEventRecordConfiguration )
   {
      l_TripCounterAlgo = mpEventRecordConfiguration->getTripCounterAlgorithm();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return l_TripCounterAlgo;
}

//-----------------------------------------------------------------------------

//! Method to get the current fault detection counter value
int8_t EventRecord::getCurrentFaultDetectionCounter() const
{
   DIA_TR_SCOPE();

   IDemEventMemoryListener* listener_p { nullptr };

   int8_t fdcValue { 0 };

   if( ( DIA_SUCCESS == dia::ukernel::queryListener<IDemEventMemoryListener>( &listener_p ) ) && ( nullptr != listener_p ) )
   {
      // get the fault detection counter value from the library
      listener_p->onGetFaultDetectionCounter( this, fdcValue );
   }
   else
   {
      DIA_TR_WRN( "IDemEventMemoryListener not available" );
   }

   return fdcValue;
}

//-----------------------------------------------------------------------------

int8_t EventRecord::getFaultDetectionCounter() const
{
   DIA_TR_SCOPE();

   if( nullptr != mpEventRecordConfiguration )
   {
      return mpEventRecordConfiguration->getDebounceStrategy()->getFaultDetectionCounter();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr. So we will return a 0." );
   }

   return 0;
}

//-----------------------------------------------------------------------------

//! Method to get the FailCycleCounterThreshold
uint8_t EventRecord::getTripCounterThreshold() const
{
   DIA_TR_SCOPE();

   uint8_t thresholdValue { DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE };

   if( nullptr != mpEventRecordConfiguration )
   {
      thresholdValue = mpEventRecordConfiguration->getTripCounterThreshold();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return thresholdValue;
}

//-----------------------------------------------------------------------------

OccurrenceCounterProcessing EventRecord::getOccurrenceCounterProcessing() const
{
   DIA_TR_SCOPE();

   OccurrenceCounterProcessing occCtrIncrementStrategy { DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE };

   if( nullptr != mpEventRecordConfiguration )
   {
      occCtrIncrementStrategy = mpEventRecordConfiguration->getOccurrenceCounterProcessing();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default strategy." );
   }

   return occCtrIncrementStrategy;
}

//-----------------------------------------------------------------------------

void EventRecord::handleOccurrenceCounter()
{
   DIA_TR_SCOPE();

   if( 0U == m_occurrenceCounter )
   {
      DIA_TR_INF( "First fail reported, initializing occurrence counter to 1U." );

      // initialize occurrence counter to 1U when fail is reported for the first time since first startup / last clear
      constexpr uint8_t OCCURRENCE_COUNTER_INITIAL_VALUE { 1U };
      m_occurrenceCounter = OCCURRENCE_COUNTER_INITIAL_VALUE;

      return;
   }

   switch( getOccurrenceCounterProcessing() )
   {
      case OccurrenceCounterProcessing::CONFIRMED_DTC_BIT:
      {
         if( isConfirmed() && ( std::numeric_limits<uint8_t>::max() > m_occurrenceCounter ) )
         {
            ++m_occurrenceCounter;

            DIA_TR_INF( "Occurrence counter was increased for a confirmed DTC, new value == %u", m_occurrenceCounter );
         }
         break;
      }

      case OccurrenceCounterProcessing::TEST_FAILED_BIT:
      {
         if( std::numeric_limits<uint8_t>::max() > m_occurrenceCounter )
         {
            ++m_occurrenceCounter;

            DIA_TR_INF( "Occurrence counter was increased, new value == %u", m_occurrenceCounter );
         }
         break;
      }

      default:
      {
         DIA_TR_WRN( "Unknown occurrence counter increment strategy!" );
         break;
      }
   }
}

//-----------------------------------------------------------------------------

uint8_t EventRecord::getAgingCounter() const
{
   return m_AgingCounter;
}

//-----------------------------------------------------------------------------

uint8_t EventRecord::getAgingCounterThreshold() const
{
   DIA_TR_SCOPE();

   uint8_t thresholdValue { DEFAULT_AGING_THRESHOLD_VALUE };

   if( nullptr != mpEventRecordConfiguration )
   {
      thresholdValue = mpEventRecordConfiguration->getAgingThreshold();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return thresholdValue;
}

//-----------------------------------------------------------------------------

std::shared_ptr<AgingStrategy> const EventRecord::getAgingStrategy() const
{
   DIA_TR_SCOPE();

   std::shared_ptr<AgingStrategy> agingStrategy { nullptr };

   if( nullptr != mpEventRecordConfiguration )
   {
      agingStrategy = mpEventRecordConfiguration->getAgingStrategy();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return agingStrategy;
}

//-----------------------------------------------------------------------------

bool EventRecord::getAgingAllowed() const
{
   DIA_TR_SCOPE();

   bool agingAllowed { DEFAULT_AGING_ALLOWED_VALUE };

   if( nullptr != mpEventRecordConfiguration )
   {
      agingAllowed = mpEventRecordConfiguration->getAgingAllowed();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return agingAllowed;
}

//-----------------------------------------------------------------------------

bool EventRecord::getAgingRequiresTestedCycle() const
{
   DIA_TR_SCOPE();

   bool agingRequiresTestedCycle { DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE };

   if( nullptr != mpEventRecordConfiguration )
   {
      agingRequiresTestedCycle = mpEventRecordConfiguration->getAgingRequiresTestedCycle();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return agingRequiresTestedCycle;
}

//-----------------------------------------------------------------------------

std::string EventRecord::getAgingCycle() const
{
   DIA_TR_SCOPE();

   std::string agingCycle { DEFAULT_AGING_CYCLE_VALUE };

   if( nullptr != mpEventRecordConfiguration )
   {
      agingCycle = mpEventRecordConfiguration->getAgingCycle();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return agingCycle;
}

//-----------------------------------------------------------------------------

eDiagnosticStatusBitHandlingTestFailedSinceLastClear EventRecord::getStatusBitHandlingTestFailedSinceLastClear() const
{
   DIA_TR_SCOPE();

   eDiagnosticStatusBitHandlingTestFailedSinceLastClear status { DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR };

   if( nullptr != mpEventRecordConfiguration )
   {
      status = mpEventRecordConfiguration->getStatusBitHandlingTestFailedSinceLastClear();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return status;
}

//-----------------------------------------------------------------------------

std::shared_ptr<DebounceStrategy> const EventRecord::getDebounceStrategy() const
{
   DIA_TR_SCOPE();

   if( nullptr != mpEventRecordConfiguration )
   {
      return mpEventRecordConfiguration->getDebounceStrategy();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr. We will use default DebounceStrategy." );

      return std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );
   }
}

//-----------------------------------------------------------------------------

bool EventRecord::getImmediateNvDataStorageOnFirstOccurrence() const
{
   DIA_TR_SCOPE();

   if( nullptr != mpEventRecordConfiguration )
   {
      return mpEventRecordConfiguration->getImmediateNvDataStorageOnFirstOccurrence();
   }
   else
   {
      DIA_TR_INF( "mpEventRecordConfiguration is a nullptr. We will use  DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE." );

      return DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE;
   }
}

//-----------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:tVoid vdl_tclReportRecord::vFail
//
// DESCRIPTION:   called when a test fail has been reported
//
// PARAMETER:  void
//
// RETURNVALUE: void
//
///////////////////////////////////////////////////////////////////////////////////
//
//tVoid vdl_tclReportRecord::vFailQualified()
//{
//   ETG_TRACE_USR3_THR(( "--> vdl_tclReportRecord::vFailQualified"));
//
//   //Get the Current Bit before vFailQualified
//   const bool isActiveBeforeFailed  = (m_uRecordStatus.sStatus.m_bIsActive)?true:false;
//
//   // needed for case DIAGLOG_OCCURRENCE_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE
//   const bool isFailedInCurrentPowerCycle = (m_uRecordStatus.sStatus.m_bIsFailedInCurrentPowerCycle)?true:false;
//
//   m_uRecordStatus.sStatus.m_bIsActive                         = true;
//   m_uRecordStatus.sStatus.m_bIsHistory                        = true;
//   m_uRecordStatus.sStatus.m_bIsFailedInCurrentPowerCycle      = true;
//   m_uRecordStatus.sStatus.m_bIsNotCompleteThisOperationCycle  = false;
//   m_uRecordStatus.sStatus.m_bIsNotCompleteSinceLastClear      = false;
//   m_uRecordStatus.sStatus.m_bIsFailedSinceDTCCleared          = true;
//
//   // only handle _OCCURRENCE_COUNTER if not still failed
//   if(isActiveBeforeFailed == false)
//   {
//      // increment fail detection counter
//      switch(OCCURRENCE_COUNTER_ALGORITHM)
//      {
//         case DIAGLOG_OCCURRENCE_COUNTER_ON_EACH_CONFIRMED_FAILED:
//         {
//            if(m_u8FailOccurrenceCounter < 254)
//            {
//               ++m_u8FailOccurrenceCounter;
//            }
//            break;
//         }
//         case DIAGLOG_OCCURRENCE_COUNTER_ON_EACH_CONFIRMED_FAILED_ONCE_A_OPERATION_CYCLE:
//         {
//            if(isFailedInCurrentPowerCycle == false)
//            {
//               if(m_u8FailOccurrenceCounter < 254)
//               {
//                  ++m_u8FailOccurrenceCounter;
//               }
//            }
//            break;
//         }
//         default:
//         {
//            // maybe handled by none qualified Failed
//            break;
//         }
//      }// switch(OCCURRENCE_COUNTER_ALGORITHM)
//   }// if(isActiveBeforeFailed == false)
//   vSetModified();
//
//#ifdef DIAGLOG_STORE_TO_EMTRACE
//   if (m_uRecordStatus.sStatus.m_bIsActive == true)
//   {
//      //Check whether the Current Bit changed - if yes update the EMTrace
//      if (isActiveBeforeFailed == false)
//      {
//         uint8_t MemoryId = 0;
//         if(m_pMemoryObject != NULL)
//         {
//            MemoryId = m_pMemoryObject->u8GetMemoryId();
//         }
//
//         vdDiagLog_tclStoreToEmTrace::vStoreToEmTrace(MemoryId, DIAGLOG_REPORT_FAILED, u32DTC(),u16ITC());
//      }
//   }
//#endif // #ifdef DIAGLOG_STORE_TO_EMTRACE
//
//   ETG_TRACE_USR3_THR(( "<-- vdl_tclReportRecord::vFailQualified"));
//}
///////////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:tVoid vdl_tclReportRecord::bIsDTCReadByCalibrationEnabled
//
// DESCRIPTION:   is dtc allowed calibration?
//
// PARAMETER:  void
//
// RETURNVALUE: bool true if allowed
//
///////////////////////////////////////////////////////////////////////////////////
//
//bool vdl_tclReportRecord::bIsDTCReadByCalibrationEnabled() const
//{
//   bool bReturn = true;
//
//   if(vdl_tclGlobalSystemVariables::bGetIgnoreCalibrationSetting() == true)
//   {
//      ETG_TRACE_USR1_THR(( "--- vdl_tclReportRecord::bIsDTCReadByCalibrationEnabled => ITC:%04x IGNORE SETTING by bGetIgnoreCalibrationSetting",u16ITC()));
//      // ignore following settings
//      bReturn = true;
//   }// if(vdl_tclGlobalSystemVariables::bGetIgnoreCalibrationSetting())
//   else if (m_uRecordStatus.sStatus.m_bIsDTCReadByCalibrationEnabled == false)
//   {
//      ETG_TRACE_USR1_THR(( "--- vdl_tclReportRecord::bIsDTCReadByCalibrationEnabled => ITC:%04x BLOCKED by m_bIsDTCReadByCalibrationEnabled",u16ITC()));
//      bReturn = false;
//   }
//
//   return bReturn;
//}
// FUNCTION:tVoid vdl_tclReportRecord::getExtendedData
//
// DESCRIPTION:
//
// PARAMETER:  uint8_t aRecNo
//
// RETURNVALUE: ExtendedData
//
///////////////////////////////////////////////////////////////////////////////////
//
//ExtendedData const* vdl_tclReportRecord::getExtendedData(uint8_t aRecNo) const
//{
//   // this is  a workaround for Ageing and Occurrence Counter which are not able to collect via the ExtendedData implementation
//   std::map<uint8_t, ExtendedData*>::const_iterator it = this->extendedData.find(DIAGLOG_XD_AGE_COUNTER);
//   if(it.operator!=(this->extendedData.end()))
//   {
//      it->second->collect();
//   }
//   it = this->extendedData.find(DIAGLOG_XD_OCC_COUNTER);
//   if(it.operator!=(this->extendedData.end()))
//   {
//      it->second->collect();
//   }
//
//
//   // now get the requested Data
//   it = this->extendedData.find(aRecNo);
//   if(it.operator==(this->extendedData.end()))
//   {
//      ETG_TRACE_USR1_THR(( "--- vdl_tclReportRecord::getExtendedData => DTC:%04x ExtDataId:%02x Not Found",u32DTC(),aRecNo));
//      return NULL;
//   }
//   ETG_TRACE_USR1_THR(( "--- vdl_tclReportRecord::getExtendedData => DTC:%04x, ITC: %04x, ExtDataId:%02x",u32DTC(),u16ITC(),aRecNo));
//   return it->second;
//}


///////////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:tVoid vdl_tclReportRecord::addExtendedData
//
// DESCRIPTION: create the Extended Data object
//
// PARAMETER:  none
//
// RETURNVALUE: none
//
///////////////////////////////////////////////////////////////////////////////////
//
//lint -e593  :Custodial pointer 'pAll' (line 1010) possibly not freed or returned

//void vdl_tclReportRecord::addExtendedData()
//{
//   ETG_TRACE_USR3_THR(( "--> vdl_tclReportRecord::addExtendedData"));
//   if(DIAGLOG_MAX_EXTENDED_RECORDS_SUPPORTED == 0) //lint !e774 !e506
//   {
//      // no Extended Data defined for all DTC
//      ETG_TRACE_USR2_THR(( "--- vdl_tclReportRecord::addExtendedData => NO ext Data defined for all DTC"));
//      return;
//   }
//
//   uint8_t recNo = this->m_pReportRecordConstData->m_DtcDefinitionTable[m_Index].m_extendedDataRecords[0];
//   if(recNo == DIAGLOG_XD_NO)
//   {
//      // no Extended Data defined for this DTC
//      ETG_TRACE_USR2_THR(( "--- vdl_tclReportRecord::addExtendedData => NO ext Data defined for this DTC"));
//      return;
//   }// if(recNo == DIAGLOG_XD_NO)
//
//   AllRecords* pAll = new AllRecords();
//   if(NULL == pAll)
//   {
//      ETG_TRACE_ERRMEM(( "!!! vdl_tclReportRecord::addExtendedData => NULL == pAll"));
//      NORMAL_M_ASSERT_ALWAYS();
//      return;
//   }
//
//
//   for(int i = 0; i < DIAGLOG_MAX_EXTENDED_RECORDS_SUPPORTED; ++i)
//   {
//      recNo = this->m_pReportRecordConstData->m_DtcDefinitionTable[m_Index].m_extendedDataRecords[i];
//      ETG_TRACE_USR1_THR(( "--- vdl_tclReportRecord::addExtendedData => recNo=%d",recNo));
//
//      if(recNo == DIAGLOG_XD_NO)
//      {
//         // ignore
//         continue;
//      }
//
//      if(recNo != DIAGLOG_XD_ALL_RECORDS)
//      {
//         ExtendedData* pNew = 0;
//         pNew = generateExtendedData(recNo,this);
//         if(pNew != NULL)
//         {
//            extendedData[recNo] = pNew;
//            pAll->add(pNew);
//         }
//      }
//      else
//      {
//         extendedData[DIAGLOG_XD_ALL_RECORDS] = pAll;
//      }
//   }// for(int i = 0; i < DIAGLOG_MAX_EXTENDED_RECORDS_SUPPORTED; ++i)
//
//   ETG_TRACE_USR3_THR(( "<-- vdl_tclReportRecord::addExtendedData"));
//}
//lint +e593

///////////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:tVoid vdl_tclReportRecord::collectExtendedData
//
// DESCRIPTION: Collect the Data to fill all the Exended Data Objects
//
// PARAMETER:  none
//
// RETURNVALUE: none
//
///////////////////////////////////////////////////////////////////////////////////
//
//void vdl_tclReportRecord::collectExtendedData()
//{
//   ETG_TRACE_USR3_THR(( "--> vdl_tclReportRecord::collectExtendedData"));
//   std::for_each(extendedData.begin(), extendedData.end(), VDD::collect());
//   ETG_TRACE_USR3_THR(( "<-- vdl_tclReportRecord::collectExtendedData"));
//}

//ExtendedData const* vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC(tReportArray ITCList, uint8_t recordNumber)
//{
//   ETG_TRACE_USR3_THR(( "--> vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC"));
//   ExtendedData const* pResult = NULL;
//   vdl_tclReportRecord* ChosenITC = ITCList.at(0);
//   tReportArrayCIt itITCList;
//   switch(recordNumber)
//   {
//	   case DIAGLOG_XD_AGE_COUNTER:
//		   {
//			   ETG_TRACE_USR3_THR(( "<-- vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC -- DIAGLOG_XD_AGE_COUNTER"));
//             std::vector<uint8_t> oldAgeingCount(1,0);
//			   std::vector<uint8_t> AgeingCounter;
//			      for(itITCList = ITCList.begin(); itITCList != ITCList.end(); ++itITCList)
//				  {
//					 AgeingCounter = (*itITCList)->getExtendedData(recordNumber)->getData();
//					 if(AgeingCounter.at(0) > oldAgeingCount[0])
//	                 {
//	                      ETG_TRACE_USR3_THR(( "<-- vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC -- ITC with higher ageing count found"));
//					      oldAgeingCount[0] = AgeingCounter.at(0);
//					      ChosenITC = *itITCList;
//	                 }
//			      }
//				  if(ChosenITC != NULL)
//				  {
//					  pResult = ChosenITC->getExtendedData(recordNumber);
//				  }
//				  else
//				  {
//                     ETG_TRACE_ERRMEM(( "!!! vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC => NULL == chosenITCRecord"));
//                     NORMAL_M_ASSERT_ALWAYS();
//				  }
//			   break;
//           }
//	   case DIAGLOG_XD_MILEAGE:
//		   {
//			   ETG_TRACE_USR3_THR(( "<-- vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC -- DIAGLOG_XD_MILEAGE"));
//			   std::vector<uint8_t> Mileage(3,0);
//			   uint32_t oldMileageVal = 0;
//			      for(itITCList = ITCList.begin(); itITCList != ITCList.end(); ++itITCList)
//			      {
//	                 Mileage = (*itITCList)->getExtendedData(recordNumber)->getData();
//				     uint32_t tempVal = ((Mileage.at(2)<< 16) & 0x00FF0000) | ((Mileage.at(1) << 8) & 0x0000FF00) | (Mileage.at(0) & 0x000000FF);
//	                 if(tempVal > oldMileageVal)
//	                 {
//	                    ETG_TRACE_USR3_THR(( "<-- vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC -- ITC with higher Mileage value found"));
//					    oldMileageVal = tempVal;
//						ChosenITC = *itITCList;
//	                 }
//			      }
//				  if(ChosenITC != NULL)
//				  {
//					  pResult = ChosenITC->getExtendedData(recordNumber);
//				  }
//				  else
//				  {
//                     ETG_TRACE_ERRMEM(( "!!! vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC => NULL == chosenITCRecord"));
//                     NORMAL_M_ASSERT_ALWAYS();
//				  }
//			   break;
//           }
//	   case DIAGLOG_XD_ALL_RECORDS:
//		  {
//			ETG_TRACE_USR3_THR(( "<-- vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC -- DIAGLOG_XD_ALL_RECORDS"));
//			std::vector<uint8_t> AgeingCounter;
//          std::vector<uint8_t> oldAgeingCount(1,0);
//				for(itITCList = ITCList.begin(); itITCList != ITCList.end(); ++itITCList)
//				  {
//					 AgeingCounter = (*itITCList)->getExtendedData(DIAGLOG_XD_AGE_COUNTER)->getData();
//					 if(AgeingCounter.at(0) > oldAgeingCount[0])
//	                 {
//					     oldAgeingCount[0] = AgeingCounter.at(0);
//					     ChosenITC = *itITCList;
//	                 }
//			      }
//				  if(ChosenITC != NULL)
//				  {
//					  pResult = ChosenITC->getExtendedData(recordNumber);
//				  }
//				  else
//				  {
//                     ETG_TRACE_ERRMEM(( "!!! vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC => NULL == chosenITCRecord"));
//                     NORMAL_M_ASSERT_ALWAYS();
//				  }
//			break;
//		  }
//	   case DIAGLOG_XD_OCC_COUNTER:
//	   default:
//		   {
//		      ETG_TRACE_USR3_THR(( "<-- vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC invalid record No. %d", recordNumber));
//		      break;
//		   }
//   }
//   ETG_TRACE_USR3_THR(( "<-- vdl_tclReportRecord::extendedDataRecordListBasedOnMultiITC"));
//   return pResult;
//}

//-----------------------------------------------------------------------------

std::vector<uint8_t>::iterator EventRecord::load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
{
   DIA_TR_SCOPE();

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   {
      f_it = mStatus.load( f_source, f_it );

      f_it = persistence::IPersistentObject::deserialise( m_TripCounter, f_source, f_it );
      f_it = persistence::IPersistentObject::deserialise( m_AgingCounter, f_source, f_it );
      f_it = persistence::IPersistentObject::deserialise( m_occurrenceCounter, f_source, f_it );
      f_it = persistence::IPersistentObject::deserialise( m_SnapshotDataRecordNumberIndex, f_source, f_it );

      auto              currentIndex = std::distance<std::vector<uint8_t>::const_iterator>( f_source.begin(), f_it );
      std::size_t const sizeOfSource { f_source.size() };
      std::size_t const minimumBytesToRead { 8U }; // for size_t

      bool readPossible = ( ( currentIndex + minimumBytesToRead ) <= sizeOfSource );

      if( readPossible )
      {
         size_t sizeData { 0U };
         f_it = persistence::IPersistentObject::deserialise( sizeData, f_source, f_it );

         for( size_t iSnapshotDataRecords { 0U }; iSnapshotDataRecords < sizeData; ++iSnapshotDataRecords )
         {
            std::shared_ptr<SnapshotDataRecord> tmpSnapDataRecord_sp { std::make_shared<SnapshotDataRecord>( 0U ) };

            f_it = tmpSnapDataRecord_sp->load( f_source, f_it );
            // store data such that the order in the map corresponds to the snapshotRecordNumber
            m_SnapshotDataRecordsMap[tmpSnapDataRecord_sp->getSnapshotRecordNumber()] = tmpSnapDataRecord_sp;
         }

         f_it = persistence::IPersistentObject::deserialise( m_ExtendedDataRecordNumberIndex, f_source, f_it );

         currentIndex = std::distance<std::vector<uint8_t>::const_iterator>( f_source.begin(), f_it );

         readPossible = ( ( currentIndex + minimumBytesToRead ) <= sizeOfSource );

         if( readPossible )
         {
            size_t sizeData { 0U };
            f_it = persistence::IPersistentObject::deserialise( sizeData, f_source, f_it );

            for( size_t iExtendedDataRecords { 0U }; iExtendedDataRecords < sizeData; ++iExtendedDataRecords )
            {
               std::shared_ptr<ExtendedDataRecord> tmpExtDataRecord_sp { std::make_shared<ExtendedDataRecord>( 0U ) };

               f_it = tmpExtDataRecord_sp->load( f_source, f_it );
               // store data such that the order in the map corresponds to the extendedRecordNumber
               m_ExtendedDataRecordsMap[tmpExtDataRecord_sp->getExtendedRecordNumber()] = tmpExtDataRecord_sp;
            }
         }
         else
         {
            DIA_TR_ERR( "ERROR in reading persistent ExtendedData!" );
            f_it = f_source.end();
         }
      }
      else
      {
         DIA_TR_ERR( "ERROR in reading persistent SnapshotData!" );
         f_it = f_source.end();
      }
   }

   return f_it;
}

//-----------------------------------------------------------------------------

//! Save current status bits to database
//!
//! \param[in/out] f_Db -- in this database the new values will be added
//!
void EventRecord::save( std::vector<uint8_t>& f_db )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   {
      mStatus.save( f_db );
      DIA_TR_INF( "saving Status" );
      mStatus.print_status_bits( "On Save" );
      // write TripCounter into log
      persistence::IPersistentObject::serialise( f_db, m_TripCounter );

      persistence::IPersistentObject::serialise( f_db, m_AgingCounter );

      persistence::IPersistentObject::serialise( f_db, m_occurrenceCounter );

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
      {
         persistence::IPersistentObject::serialise( f_db, m_SnapshotDataRecordNumberIndex );
         DIA_TR_INF( "saving SnapshotDataRecordNumberIndex: %u", m_SnapshotDataRecordNumberIndex );

         persistence::IPersistentObject::serialise( f_db, m_SnapshotDataRecordsMap.size() );
         DIA_TR_INF( "saving SnapshotDataRecords.size: %u", m_SnapshotDataRecordsMap.size() );

         for( auto curRecord : m_SnapshotDataRecordsMap )
         {
            if( nullptr != curRecord.second )
            {
               curRecord.second->save( f_db );
            }
         }
      }
      else
      {
         persistence::IPersistentObject::serialise( f_db, static_cast<uint8_t>( 0U ) );
         DIA_TR_INF( "saving zero as SnapshotDataRecordNumberIndex (SnapshotData disabled)." );

         persistence::IPersistentObject::serialise( f_db, static_cast<size_t>( 0U ) );
         DIA_TR_INF( "saving zero as SnapshotDataRecords.size (SnapshotData disabled)." );
      }

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
      {
         persistence::IPersistentObject::serialise( f_db, m_ExtendedDataRecordNumberIndex );
         DIA_TR_INF( "saving ExtendedDataRecordNumberIndex: %u", m_ExtendedDataRecordNumberIndex );

         persistence::IPersistentObject::serialise( f_db, m_ExtendedDataRecordsMap.size() );
         DIA_TR_INF( "saving ExtendedDataRecords.size: %u", m_ExtendedDataRecordsMap.size() );

         for( auto curRecord : m_ExtendedDataRecordsMap )
         {
            if( nullptr != curRecord.second )
            {
               curRecord.second->save( f_db );
            }
         }
      }
      else
      {
         persistence::IPersistentObject::serialise( f_db, static_cast<uint8_t>( 0U ) );
         DIA_TR_INF( "saving zero as ExtendedDataRecordNumberIndex (ExtendedData disabled)." );

         persistence::IPersistentObject::serialise( f_db, static_cast<size_t>( 0U ) );
         DIA_TR_INF( "saving zero as ExtendedDataRecords.size (ExtendedData disabled)." );
      }
   }
}

//-----------------------------------------------------------------------------

//! evaluate the snapshot record number is configured or not
//!
//! \param[in] f_RecNo -- Record number you will get true if configured.
bool EventRecord::isSupportedSnapshotDataRecordNumber( uint8_t const f_RecNo ) const
{
   DIA_TR_SCOPE();
   bool retVal { false };

   if( eTypeOfSnapshotDataRecordNumeration::CONFIGURED == mpEventRecordConfiguration->getSnapshotDataTypeOfRecordNumeration() )
   {
      // CONFIGURED numeration.
      auto snapshotDataCfg = mpEventRecordConfiguration->getSnapshotDataConfigured();

      if( !snapshotDataCfg.empty() )
      {
         for( size_t recordCfgIdx { 0U }; recordCfgIdx < snapshotDataCfg.size(); ++recordCfgIdx )
         {
            auto recordCfg = snapshotDataCfg[recordCfgIdx];

            DIA_TR_INF( "idx = %u : f_RecNo = %x : RecordNumber = %x", recordCfgIdx, f_RecNo, recordCfg->m_RecordNumber );

            if( recordCfg->m_RecordNumber == f_RecNo )
            {
               retVal = true;
               break;
            }
         }
      }
      else
      {
         DIA_TR_ERR( "failed to get SnapshotDataConfiguration." );
      }
   }
   else
   {
      // CALCULATED numeration.
      DIA_TR_INF( "EventRecord max Number of SnapshotData %u ", this->getSnapshotDataMaxNumberOfRecords() );

      // calculated Freeze frame records will be numbered consecutive starting by 1 in their chronological order.
      if( ( 0U < f_RecNo ) && ( f_RecNo <= this->getSnapshotDataMaxNumberOfRecords() ) )
      {
         retVal = true;
      }
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<SnapshotDataRecord> EventRecord::getSnapshotDataRecord( uint8_t const f_RecNo )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Searching for SnapshotData with RecordNumber %u.", f_RecNo );

   std::shared_ptr<SnapshotDataRecord> pRecord { nullptr };

   auto iterator = m_SnapshotDataRecordsMap.find( f_RecNo );

   if( iterator != m_SnapshotDataRecordsMap.end() )
   {
      DIA_TR_INF( "SnapshotData found." );
      pRecord = iterator->second;
   }
   else
   {
      DIA_TR_WRN( "SnapshotData not found." );
   }

   return pRecord;
}

// ------------------------------------------------------------------------------------------------

std::vector<std::shared_ptr<SnapshotDataRecord>> const EventRecord::getSnapshotDataRecords() const
{
   DIA_TR_SCOPE();
   std::vector<std::shared_ptr<SnapshotDataRecord>> outSnapshotDataRecords;

   DIA_TR_INF( "Number of snapshot data records == %u", m_SnapshotDataRecordsMap.size() );
   outSnapshotDataRecords.reserve( m_SnapshotDataRecordsMap.size() );

   for( auto i : m_SnapshotDataRecordsMap )      //inserting map values into vector
   {
      DIA_DBG_TR_INF( "Adding Snapshot RECORD with number >>%u<< to vector.", i.first );
      outSnapshotDataRecords.push_back( i.second );
   }

   return outSnapshotDataRecords;
}

//-----------------------------------------------------------------------------

//! evaluate the extended record number is configured or not
//!
//! \param[in] f_RecNo -- Record number you will get true if configured.
bool EventRecord::isSupportedExtendedDataRecordNumber( uint8_t const f_RecNo ) const
{
   DIA_TR_SCOPE();
   bool retVal { false };

   if( nullptr != mpEventRecordConfiguration )
   {
      auto extendedDataCfg = mpEventRecordConfiguration->getExtendedDataConfig();

      if( !extendedDataCfg.empty() )
      {
         for( size_t recordCfgIdx { 0U }; recordCfgIdx < extendedDataCfg.size(); ++recordCfgIdx )
         {
            auto recordCfg = extendedDataCfg[recordCfgIdx];

            DIA_TR_INF( "idx = %u : f_RecNo = %x : RecordNumber = %x", recordCfgIdx, f_RecNo, recordCfg->m_RecordNumber );

            if( ( nullptr != recordCfg ) && ( recordCfg->m_RecordNumber == f_RecNo ) )
            {
               retVal = true;
               break;
            }
         }
      }
      else
      {
         DIA_TR_ERR( "failed to get ExtendedDataConfiguration." );
      }
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr" );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

void EventRecord::fillInternalDataElements( std::shared_ptr<ExtendedDataRecord> f_extendedDataRecord_sp ) const
{
   DIA_TR_SCOPE();

   if( nullptr == f_extendedDataRecord_sp )
   {
      DIA_TR_WRN( "f_extendedDataRecord_sp is a nullptr." );

      return;
   }

   if( f_extendedDataRecord_sp->m_ExtendedDataRepo.empty() )
   {
      DIA_TR_WRN( "m_ExtendedDataRepo is empty." );

      return;
   }

   if( nullptr == f_extendedDataRecord_sp->m_ExtendedDataRepo[0U] )
   {
      DIA_TR_WRN( "m_ExtendedDataRepo[0U] is a nullptr." );

      return;
   }

   if( nullptr == mpEventRecordConfiguration )
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr." );

      return;
   }

   // retrieve extended data configuration
   auto extendedDataCfg = mpEventRecordConfiguration->getExtendedDataConfig();

   if( extendedDataCfg.empty() )
   {
      DIA_TR_ERR( "failed to get ExtendedDataConfiguration." );

      return;
   }

   uint8_t recordNumber { f_extendedDataRecord_sp->getExtendedRecordNumber() };
   auto&   data_r { f_extendedDataRecord_sp->m_ExtendedDataRepo[0U]->m_Data };

   // iterate through the list of extended data configurations.
   for( size_t recordConfigIndex { 0U }; recordConfigIndex < extendedDataCfg.size(); ++recordConfigIndex )
   {
      // configuration for one specific extended data record
      auto recordConfig_p = extendedDataCfg[recordConfigIndex];

      // the configured of the extended data record configuration matches the current extended data record
      if( ( nullptr != recordConfig_p ) && ( recordNumber == recordConfig_p->m_RecordNumber ) )
      {
         DIA_TR_INF( "Checking internal data element for RecordNumber = %x", recordNumber );

         // iterate through the list of DiagnosticParameter configurations
         for( auto recordElement : recordConfig_p->m_RecordElement)
         {
            uint32_t const byteOffset { recordElement.m_BitOffset / 8U };

            if( eDataElementType::DEM_AGINGCTR_DOWNCNT == recordElement.m_DataElementType )
            {
               if( byteOffset >= data_r.size() )
               {
                  DIA_TR_INF( "m_ExtendedDataRepo[0U]->m_Data size is not big enough. Size within m_ExtendedDataRepo == %u but needed size is == %u. Size extended.", data_r.size(), byteOffset + 1U );
                  data_r.resize( byteOffset + 1U ); // because DEM_AGINGCTR_DOWNCNT is of type uint8_t
               }

               if( getAgingAllowed() )
               {
                  data_r[byteOffset] = getAgingCounter();
               }
               else
               {
                  if( 0U == getAgingCounterThreshold() )
                  {
                     data_r[byteOffset] = 255U;
                  }
                  else
                  {
                     data_r[byteOffset] = getAgingCounterThreshold();
                  }
               }
            }
            else if( eDataElementType::DEM_AGINGCTR_UPCNT == recordElement.m_DataElementType )
            {
               if( byteOffset >= data_r.size() )
               {
                  DIA_TR_INF( "m_ExtendedDataRepo[0U]->m_Data size is not big enough. Size within m_ExtendedDataRepo == %u but needed size is == %u. Size extended.", data_r.size(), byteOffset + 1U );
                  data_r.resize( byteOffset + 1U ); // because DEM_AGINGCTR_UPCNT is of type uint8_t
               }

               if( getAgingAllowed() )
               {
                  data_r[byteOffset] = static_cast<uint8_t>( getAgingCounterThreshold() - getAgingCounter() );
               }
               else
               {
                  data_r[byteOffset] = 0U;
                  DIA_TR_INF( "Aging is not allowed, aging counter is set to 0" );
               }
            }
            else if( eDataElementType::DEM_OCCCTR == recordElement.m_DataElementType )
            {
               if( byteOffset >= data_r.size() )
               {
                  DIA_TR_INF( "m_ExtendedDataRepo[0U]->m_Data size is not big enough. Size within m_ExtendedDataRepo == %u but needed size is == %u. Size extended.", data_r.size(), byteOffset + 1U );
                  data_r.resize( byteOffset + 1U ); // because DEM_OCCCTR is of type uint8_t
               }
               data_r[byteOffset] = getOccurrenceCounter();
            }
            else if( eDataElementType::DEM_CURRENT_FDC == recordElement.m_DataElementType )
            {
               if( byteOffset >= data_r.size() )
               {
                  DIA_TR_INF( "m_ExtendedDataRepo[0U]->m_Data size is not big enough. Size within m_ExtendedDataRepo == %u but needed size is == %u. Size extended.", data_r.size(), byteOffset + 1U );
                  data_r.resize( byteOffset + 1U );
               }
               data_r[byteOffset] = static_cast<uint8_t>( getCurrentFaultDetectionCounter() );
            }
            else if( eDataElementType::External == recordElement.m_DataElementType )
            {
               // external data element type
               continue;
            }
            else
            {
               // unknown data element type
               DIA_TR_WRN( "unknown data element type." );
            }
         }
      }
   }
}

//-----------------------------------------------------------------------------

std::shared_ptr<ExtendedDataRecord> EventRecord::getExtendedDataRecord( uint8_t const f_RecNo )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Searching for Extended with RecordNumber %u.", f_RecNo );

   std::shared_ptr<ExtendedDataRecord> pRecord { nullptr };

   // we have to iterate through the container of Extended data records as the record number is configurable
   // and cannot be used as index
   auto iterator = m_ExtendedDataRecordsMap.find( f_RecNo );

   if( iterator != m_ExtendedDataRecordsMap.end() )
   {
      DIA_TR_INF( "ExtendedData found." );
      pRecord = iterator->second;

      // fill internal data elements if available
      fillInternalDataElements( pRecord );
   }
   else
   {
      DIA_TR_WRN( "ExtendedData not found." );
   }

   return pRecord;
}

// ------------------------------------------------------------------------------------------------

std::vector<std::shared_ptr<ExtendedDataRecord>> const EventRecord::getExtendedDataRecords() const
{
   std::vector<std::shared_ptr<ExtendedDataRecord>> outExtendedDataRecords;

   outExtendedDataRecords.reserve( m_ExtendedDataRecordsMap.size() );

   for( auto i : m_ExtendedDataRecordsMap )      //inserting map values into vector
   {
      DIA_DBG_TR_INF( "Adding Extended RECORD with number >>%u<< to vector.", i.first );
      // fill internal data elements if available
      this->fillInternalDataElements( i.second );
      outExtendedDataRecords.push_back( i.second );
   }

   return outExtendedDataRecords;
}

//-----------------------------------------------------------------------------

std::shared_ptr<SnapshotDataCollectionStrategy> const EventRecord::getSnapshotDataCollectionStrategy() const
{
   DIA_TR_SCOPE();

   std::shared_ptr<SnapshotDataCollectionStrategy> retValue { nullptr };

   if( nullptr != mpEventRecordConfiguration )
   {
      retValue = mpEventRecordConfiguration->getSnapshotDataCollectionStrategy();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return retValue;
}

//-----------------------------------------------------------------------------

tDiaResult EventRecord::setSnapshotDataCollectionStrategy( std::shared_ptr<SnapshotDataCollectionStrategy> f_Strategy )
{
   DIA_TR_SCOPE();

   tDiaResult retVal { DIA_FAILED };

   if( nullptr != mpEventRecordConfiguration )
   {
      retVal = mpEventRecordConfiguration->setSnapshotDataCollectionStrategy( f_Strategy );
   }
   else
   {
      DIA_TR_INF( "mpEventRecordConfiguration is a nullptr." );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult EventRecord::setExtendedDataCollectionStrategy( std::shared_ptr<ExtendedDataCollectionStrategy> f_Strategy )
{
   DIA_TR_SCOPE();

   tDiaResult retVal { DIA_FAILED };

   if( nullptr != mpEventRecordConfiguration )
   {
      retVal = mpEventRecordConfiguration->setExtendedDataCollectionStrategy( f_Strategy );
   }
   else
   {
      DIA_TR_INF( "mpEventRecordConfiguration is a nullptr." );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

uint16_t EventRecord::getSnapshotDataMaxNumberOfRecords() const
{
   DIA_TR_SCOPE();
   uint16_t retValue { DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE };

   if( nullptr != mpEventRecordConfiguration )
   {
      retValue = mpEventRecordConfiguration->getSnapshotDataMaxNumberOfRecords();
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }

   return retValue;
}

//-----------------------------------------------------------------------------

void EventRecord::setSnapshotDataMaxNumberOfRecords( uint8_t const f_MaxNumber )
{
   DIA_TR_SCOPE();

   if( nullptr != mpEventRecordConfiguration )
   {
      mpEventRecordConfiguration->setSnapshotDataMaxNumberOfRecords( f_MaxNumber );
   }
   else
   {
      DIA_TR_WRN( "mpEventRecordConfiguration is a nullptr, we will use default value." );
   }
}

//-----------------------------------------------------------------------------

//
// Trigger the collection of snapshot data. The type of trigger and the type of snapshot data record
// numeration has an influence whether the associated snapshot is captured or not. If type of numeration
// is CALCULATED the trigger must be TEST_FAILED (might need to be configurable depending on customer
// needs, e.g. collect on CONFIRMED instead on TEST_FAILED). If type of numeration is CONFIGURED the
// trigger for collecting the record can be configured as well.
//

void EventRecord::collectSnapshotData( eTriggerDataCapture const f_Trigger )
{
   DIA_TR_SCOPE();
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( f_Trigger );

   return collectSnapshotData( triggerList );
}

void EventRecord::collectSnapshotData( std::list<eTriggerDataCapture> const& f_TriggerList )
{
   DIA_TR_SCOPE();

   if( ( nullptr == m_spEventMem ) || ( nullptr == m_spEventMem->getConfiguration() ) )
   {
      DIA_TR_INF( "m_spEventMem is not available." );

      return;
   }

   std::list<std::shared_ptr<SnapshotDataRecord>> lspRecords;

   // check which type of numeration we shall use
   if( ( nullptr != mpEventRecordConfiguration ) &&
       ( eTypeOfSnapshotDataRecordNumeration::CONFIGURED == mpEventRecordConfiguration->getSnapshotDataTypeOfRecordNumeration() )
        )
   {
      DIA_DBG_TR_INF( "CONFIGURED snapshot data record numeration" );
      lspRecords = makeSnapshotDataRecordsConfigured( f_TriggerList );
   }
   else
   {
      DIA_DBG_TR_INF( "CALCULATED snapshot data record numeration" );
      lspRecords = makeSnapshotDataRecordsCalculated( f_TriggerList );
   }

   if( !lspRecords.empty() )
   {
      if( nullptr != mpEventRecordConfiguration )
      {
         auto strategy = mpEventRecordConfiguration->getSnapshotDataCollectionStrategy();

         if( nullptr != strategy )
         {
            m_spEventMem->setCollectingSnapshotData( true );
            DIA_TR_INF( "Set flag for Snapshot Data to collecting in m_spEventMem progress." );
            tDiaResult retCode = strategy->collectSnapshotData( *this, lspRecords );

            if( DIA_SUCCESS != retCode )
            {
               DIA_TR_INF( "collectSnapshotData from Strategy failed with ErrorCode %u.", retCode );
            }
         }
         else
         {
            DIA_TR_INF( "No Strategy for SnapshotData available." );
         }
      }
      else
      {
         DIA_TR_INF( "mpEventRecordConfiguration is a nullptr." );
      }
   }
}

//-----------------------------------------------------------------------------

std::list<std::shared_ptr<SnapshotDataRecord>> EventRecord::makeSnapshotDataRecordsConfigured( eTriggerDataCapture f_Trigger )
{
   DIA_TR_SCOPE();
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( f_Trigger );

   return makeSnapshotDataRecordsConfigured( triggerList );
}

//-----------------------------------------------------------------------------

std::list<std::shared_ptr<SnapshotDataRecord>> EventRecord::makeSnapshotDataRecordsConfigured( std::list<eTriggerDataCapture> const& f_TriggerList )
{
   DIA_TR_SCOPE();

   // in CONFIGURED case it might be possible that we have two records with same trigger but different update behaviors
   // assumption/limitation: only one record need to be filled. Ensured by diagnostic tooling
   std::list<std::shared_ptr<SnapshotDataRecord>> pRecords;

   if( nullptr == mpEventRecordConfiguration )
   {
      DIA_TR_INF( "mpEventRecordConfiguration is a nullptr." );

      return pRecords;
   }

   // CONFIGURED numeration. retrieve record number and configuration
   auto snapshotDataCfg = mpEventRecordConfiguration->getSnapshotDataConfigured();

   if( !snapshotDataCfg.empty() )
   {
      for( auto trigger : f_TriggerList )
      {
         // iterate through the list of snapshot data configurations. there might be more than one configuration for the
         // same trigger (e.g. same trigger, but different update behaviour)
         for( size_t recordConfigIndex = 0U; recordConfigIndex < snapshotDataCfg.size(); ++recordConfigIndex )
         {
            // configuration for one specific snapshot data record
            auto recordConfig = snapshotDataCfg[recordConfigIndex];

            if( trigger == recordConfig->m_TriggerDataCapture )
            {
               // the configured trigger of the snapshot data record configuration matches the reported trigger
               uint8_t recordNumber { recordConfig->m_RecordNumber };
               bool    recordFound { false };

               // now check if a snapshot data record for the associated record number was already captured
               auto iterator = m_SnapshotDataRecordsMap.find( static_cast<uint8_t>( recordNumber ) );

               if( iterator != m_SnapshotDataRecordsMap.end() )
               {
                  recordFound = true;
               }

               // pointer to the snapshot data record to be filled
               std::shared_ptr<SnapshotDataRecord> pRecord { nullptr };

               if( !recordFound )
               {
                  DIA_TR_INF( "Create new snapshot data record (recno = 0x%02x)", recordNumber );

                  // we have not yet stored a record for this configuration item so create a new one
                  pRecord = std::make_shared<SnapshotDataRecord>( recordNumber );

                  m_SnapshotDataRecordsMap[recordNumber] = pRecord;

                  // create a freeze frame element for every configured DID
                  for( auto freezeFrameID : mpEventRecordConfiguration->getSnapshotDataFreezeFrameIDs() )
                  {
                     DIA_TR_INF( "  + Add new snapshot data element (DID = 0x%04x)", freezeFrameID );
                     pRecord->m_SnapshotDataRepo.push_back( std::make_unique<SnapshotData>( freezeFrameID ) );
                  }
               }
               else
               {
                  DIA_TR_INF( "snapshot data record found (recno = 0x%02x)", recordNumber );
                  // we have already stored a record for this trigger so check if we need to update the existing one

                  if( true == recordConfig->m_IsUpdateEnabled )
                  {
                     DIA_TR_INF( "clean existing data" );

                     // find the associated record and clear existing data
                     pRecord = m_SnapshotDataRecordsMap[recordNumber];

                     if( nullptr != pRecord )
                     {
                        pRecord->reset();
                     }
                  }
                  else
                  {
                     DIA_TR_INF( "no update allowed" );
                  }
               }

               if( nullptr != pRecord )
               {
                  pRecords.push_back( pRecord );
               }
            }
         }
      }
   }
   else
   {
      DIA_TR_INF( "No configuration for event 0x%08x available. Unable to record snapshot data", getITC() );
   }

   return pRecords;
}

//-----------------------------------------------------------------------------

std::list<std::shared_ptr<SnapshotDataRecord>> EventRecord::makeSnapshotDataRecordsCalculated( eTriggerDataCapture f_Trigger )
{
   DIA_TR_SCOPE();
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( f_Trigger );

   return makeSnapshotDataRecordsCalculated( triggerList );
}

//-----------------------------------------------------------------------------

std::list<std::shared_ptr<SnapshotDataRecord>> EventRecord::makeSnapshotDataRecordsCalculated( std::list<eTriggerDataCapture> const& f_TriggerList )
{
   DIA_TR_SCOPE();

   std::list<std::shared_ptr<SnapshotDataRecord>> pRecords;

   if( nullptr == mpEventRecordConfiguration )
   {
      DIA_TR_INF( "mpEventRecordConfiguration is a nullptr." );

      return pRecords;
   }

   bool isFailedTriggerDetected { false };

   for( auto trigger : f_TriggerList )
   {
      if( eTriggerDataCapture::ON_FAILED == trigger )
      {
         isFailedTriggerDetected = true;
         break;
      }
   }

   if( isFailedTriggerDetected )
   {
      std::shared_ptr<SnapshotDataRecord> pRecord { nullptr };

      DIA_TR_INF( "EventRecord max Number of SnapshotData %u ", this->getSnapshotDataMaxNumberOfRecords() );

      if( m_SnapshotDataRecordNumberIndex < this->getSnapshotDataMaxNumberOfRecords() )
      {
         // maximum number of snapshot data records not yet reached
         // create snapshot data record for the given configuration
         uint8_t const recno { ++m_SnapshotDataRecordNumberIndex };

         pRecord                         = std::make_shared<SnapshotDataRecord>( recno );
         m_SnapshotDataRecordsMap[recno] = pRecord;

         // walk through all connected DIDs for this SnapshotData
         for( auto const freezeFrameID : mpEventRecordConfiguration->getSnapshotDataFreezeFrameIDs() )
         {
            DIA_TR_INF( "  + Add new snapshot data element (DID = 0x%04x)", freezeFrameID );
            pRecord->m_SnapshotDataRepo.push_back( std::make_unique<SnapshotData>( freezeFrameID ) );
         }
      }
      else
      {
         if( m_SnapshotDataRecordNumberIndex > 1U )
         {
            DIA_TR_INF( "Reset SnapshotData at RecordNumber %u", m_SnapshotDataRecordNumberIndex );
            pRecord = m_SnapshotDataRecordsMap[static_cast<uint8_t>( m_SnapshotDataRecordNumberIndex )];
            pRecord->reset();
         }
      }

      if( nullptr != pRecord )
      {
         pRecords.push_back( pRecord );
      }
   }
   else
   {
      DIA_TR_INF( "Collection of snapshot data for event 0x%08x omitted (CALCULATED). Wrong Trigger!", getITC() );
   }

   return pRecords;
}

//-----------------------------------------------------------------------------

//
// Trigger the collection of extended data (trigger can be configured).
//

void EventRecord::collectExtendedData( eTriggerDataCapture const f_Trigger )
{
   DIA_TR_SCOPE();
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( f_Trigger );

   return collectExtendedData( triggerList );
}

void EventRecord::collectExtendedData( std::list<eTriggerDataCapture> const& f_TriggerList )
{
   DIA_TR_SCOPE();

   if( ( nullptr == m_spEventMem ) || ( nullptr == m_spEventMem->getConfiguration() ) )
   {
      DIA_TR_INF( "m_spEventMem is not available." );

      return;
   }

   std::list<std::shared_ptr<ExtendedDataRecord>> pRecords;

   pRecords = makeExtendedDataRecords( f_TriggerList );

   if( !pRecords.empty() )
   {
      if( nullptr != mpEventRecordConfiguration )
      {
         auto strategy = mpEventRecordConfiguration->getExtendedDataCollectionStrategy();

         if( nullptr != strategy )
         {
            m_spEventMem->setCollectingExtendedData( true );
            tDiaResult retCode = strategy->collectExtendedData( *this, pRecords );

            if( DIA_SUCCESS != retCode )
            {
               DIA_TR_INF( "collectExtendedData from Strategy failed with ErrorCode %u.", retCode );
            }
         }
         else
         {
            DIA_TR_INF( "No Strategy for ExtendedData available." );
         }
      }
      else
      {
         DIA_TR_INF( "mpEventRecordConfiguration is a nullptr." );
      }
   }
}

std::list<std::shared_ptr<ExtendedDataRecord>> EventRecord::makeExtendedDataRecords( eTriggerDataCapture f_Trigger )
{
   DIA_TR_SCOPE();
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( f_Trigger );

   return makeExtendedDataRecords( triggerList );
}

//-----------------------------------------------------------------------------

std::list<std::shared_ptr<ExtendedDataRecord>> EventRecord::makeExtendedDataRecords( std::list<eTriggerDataCapture> const& f_TriggerList )
{
   DIA_TR_SCOPE();

   std::list<std::shared_ptr<ExtendedDataRecord>> pRecords;

   if( nullptr == mpEventRecordConfiguration )
   {
      DIA_TR_INF( "mpEventRecordConfiguration is a nullptr." );

      return pRecords;
   }

   // retrieve record number and configuration
   auto extendedDataCfg = mpEventRecordConfiguration->getExtendedDataConfig();

   if( !extendedDataCfg.empty() )
   {
      for( auto trigger : f_TriggerList )
      {
         // iterate through the list of extended data configurations.
         for( size_t recordConfigIndex = 0U; recordConfigIndex < extendedDataCfg.size(); ++recordConfigIndex )
         {
            // configuration for one specific extended data record
            auto recordConfig = extendedDataCfg[recordConfigIndex];

            if( ( nullptr != recordConfig ) && ( trigger == recordConfig->m_TriggerDataCapture ) )
            {
               // the configured trigger of the extended data record configuration matches the reported trigger
               uint8_t recordNumber { recordConfig->m_RecordNumber };
               bool    recordFound { false };

               // now check if an extended data record for the associated record number was already captured
               auto iterator = m_ExtendedDataRecordsMap.find( static_cast<uint8_t>( recordNumber ) );

               if( iterator != m_ExtendedDataRecordsMap.end() )
               {
                  recordFound = true;
               }

               // pointer to the extended data record to be filled
               std::shared_ptr<ExtendedDataRecord> pRecord { nullptr };

               if( !recordFound )
               {
                  DIA_TR_INF( "Create new extended data record (recno = 0x%02x)", recordNumber );

                  // we have not yet stored a record for this record number so create a new one
                  pRecord = std::make_shared<ExtendedDataRecord>( recordNumber );

                  m_ExtendedDataRecordsMap[recordNumber] = pRecord;

                  DIA_TR_INF( "Add new ExtendedData element" );

                  pRecord->m_ExtendedDataRepo.push_back( std::make_unique<ExtendedData>() );
               }
               else
               {
                  DIA_TR_INF( "Extended data record found (recno = 0x%02x)", recordNumber );
                  // we have already stored a record for this trigger so check if we need to update the existing one

                  if( recordConfig->m_IsUpdateEnabled )
                  {
                     DIA_TR_INF( "clean existing data" );

                     // find the associated record and clear existing data
                     pRecord = m_ExtendedDataRecordsMap[recordNumber];

                     if( nullptr != pRecord )
                     {
                        pRecord->reset();
                     }
                  }
                  else
                  {
                     DIA_TR_INF( "no update allowed" );
                  }
               }

               if( nullptr != pRecord )
               {
                  pRecords.push_back( pRecord );
               }
            }
         }
      }
   }
   else
   {
      DIA_TR_INF( "No configuration for event 0x%08x available. Unable to record extended data", getITC() );
   }

   return pRecords;
}

//-----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
