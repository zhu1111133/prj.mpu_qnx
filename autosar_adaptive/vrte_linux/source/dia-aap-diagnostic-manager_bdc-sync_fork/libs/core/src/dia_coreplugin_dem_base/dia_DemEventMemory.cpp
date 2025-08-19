/*!
 * \file
 *
 * \brief      Event Memory Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_DemFeatureToggle.h"
#include "dia_DemPersistenceManager.h"
#include "dia_DemStatus.h"
#include "dia_DemEventMemory.h"
#include "dia_DemEventMemoryConfiguration.h"
#include "dia_DemEventRecord.h"
#include "dia_DemEventRecordConfiguration.h"
#include "dia_IDemEventMemoryListener.h"
#include "dia_IDemEventStatusListener.h"
#include <dia_InterfaceManager.h>
#include <dia_IDem.h>

#include <memory>

namespace dia {

namespace dem {

constexpr uint8_t DIA_DTC_SNAPSHOT_ALL_RECORDS { 0XFFU }; // Length for request based on Status Mask
constexpr uint8_t DIA_DTC_EXT_DATA_ALL_RECORDS { 0XFFU }; // to report all extended data records
//-----------------------------------------------------------------------------


// constructor
EventMemory::EventMemory( std::unique_ptr<EventMemoryConfiguration> f_pConfig )
   : ukernel::Object(),
     ObjectWithUID( ( nullptr != f_pConfig ) ? f_pConfig->getName() : "" ),
     dem::IPersistentObject(),
     std::enable_shared_from_this<EventMemory>(),
     m_pConfig{ std::move( f_pConfig ) },
     m_ID( ( nullptr != m_pConfig ) ? m_pConfig->getUdsMemoryID() : DEFAULT_EV_MEMORY_UDS_MEMORY_ID_VALUE )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "EventMemoryID = %u", m_ID );
}

//-----------------------------------------------------------------------------

// destructor
EventMemory::~EventMemory()
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemory::processGetFDCByDTC( DTC const f_DTC, int8_t& f_FDC )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_ITC_IGNORED };

   for( auto recIter = m_EventRecords.begin(); recIter != m_EventRecords.end(); ++recIter )
   {
      auto pEventRecord = ( *recIter );

      if( pEventRecord != nullptr )
      {
         DIA_TR_INF( "DTC = 0x%08x, Received DTC = 0x%08x", pEventRecord->getDTC(), f_DTC );

         // compare m_EventRecords DTC with DTC obtained
         if( pEventRecord->getDTC() == f_DTC )
         {
            f_FDC = pEventRecord->getFaultDetectionCounter();
            DIA_TR_INF( "DTC = 0x%08x, FaultDetetctionCounter = %d", f_DTC, f_FDC );
            retCode = DIA_SUCCESS;
            break;
         }
      }
      else
      {
         DIA_TR_ERR( "pEventRecord is null" );
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------
tDiaResult EventMemory::processGetFDCByITC( DTC const f_ITC, int8_t& f_FDC )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_ITC_IGNORED };

   for( auto recIter = m_EventRecords.begin(); recIter != m_EventRecords.end(); ++recIter )
   {
      auto pEventRecord = ( *recIter );

      if( pEventRecord != nullptr )
      {
         DIA_TR_INF( "ITC = 0x%08x, Received ITC = 0x%08x", pEventRecord->getITC(), f_ITC );

         // compare m_EventRecords ITC with ITC obtained
         if( pEventRecord->getITC() == f_ITC )
         {
            f_FDC = pEventRecord->getFaultDetectionCounter();
            DIA_TR_INF( "ITC = 0x%08x, FaultDetetctionCounter = %d", f_ITC, f_FDC );
            retCode = DIA_SUCCESS;
            break;
         }
      }
      else
      {
         DIA_TR_ERR( "pEventRecord is null" );
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //
tDiaResult EventMemory::processGetSnapShotIdList( std::list<IErrorLogSnapshotIdResult>& f_SnapShotIdList )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   for( auto recIter = m_EventRecords.begin(); recIter != m_EventRecords.end(); ++recIter )
   {
      auto pEventRecord = ( *recIter );

      if( nullptr != pEventRecord )
      {
         // get trouble code and all corresponding record numbers
         IErrorLogSnapshotIdResult identificationValue;
         identificationValue.dtc = pEventRecord->getDTC();

         for( size_t index { 0U }; index < pEventRecord->getSnapshotDataRecords().size(); ++index )
         {
            if( nullptr != pEventRecord->getSnapshotDataRecords()[index] )
            {
               identificationValue.recNo = pEventRecord->getSnapshotDataRecords()[index]->getSnapshotRecordNumber();
               DIA_TR_INF( "DTC = 0x%08x, recNumber = %u ", identificationValue.dtc, identificationValue.recNo );

               f_SnapShotIdList.push_back( identificationValue );
            }
            else
            {
               retCode = DIA_FAILED;
               DIA_TR_ERR( "getSnapshotDataRecords[%u] returns nullptr", index );
               break;
            }
         }
      }
      else
      {
         retCode = DIA_FAILED;
         DIA_TR_ERR( "pEventRecord is null" );
      }
   }

   DIA_TR_INF( "fills snapshotIdList with %u entries", f_SnapShotIdList.size() );

   if( !f_SnapShotIdList.empty() )
   {
      // even if one of the entries was a nullptr, we return DIA_SUCCESS if something sensible has been filled into the vector
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

tDiaResult EventMemory::processGetNumberOfDTCByStatusMask( uint8_t const f_StatusMask, uint32_t& f_NumberOfDTC )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   uint32_t countOfDTC { 0U };

   for( auto recIter = m_EventRecords.begin(); recIter != m_EventRecords.end(); ++recIter )
   {
      auto pEventRecord = ( *recIter );

      if( nullptr != pEventRecord )
      {
         // get trouble code and the status
         DTC const     dtc    = pEventRecord->getDTC();
         uint8_t const status = pEventRecord->getMaskedStatus();

         DIA_TR_INF( "DTC = 0x%08x, DTCStatus = %u ", dtc, status );

         // compare DTC status and the requested statusMask
         if( 0U != ( status & f_StatusMask ) )
         {
            ++countOfDTC;
         }

         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_ERR( "pEventRecord is null" );
      }
   }

   f_NumberOfDTC = countOfDTC;
   DIA_TR_INF( " StatusMask: %u NoOfDTCByStatusMask: %u", f_StatusMask, f_NumberOfDTC );

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //
tDiaResult EventMemory::processTestReport( std::shared_ptr<const TestReport> const& f_Report )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_ITC_IGNORED };

   if( nullptr == f_Report )
   {
      DIA_TR_WRN( "report == nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   DIA_TR_INF( "Number of Records: %d", m_EventRecords.size() );

   for( auto recIter = m_EventRecords.begin(); recIter != m_EventRecords.end(); ++recIter )
   {
      auto pEventRecord = ( *recIter );

      // process this test result
      if( pEventRecord != nullptr )
      {
         DIA_TR_INF( "MemoryReport ITC = 0x%08x, Received ITC = 0x%08x", pEventRecord->getITC(), f_Report->getITC() );

         // compare m_EventRecords ITC with tested report ITC
         if( pEventRecord->getITC() == f_Report->getITC() )
         {
            retCode = manageEventReport( pEventRecord, f_Report );
            break;
         }
      }
   }

   // *** For testing purposes activate the following line and comment out the next one.
   // *** as a result everytime after generating a new TestReport it will be stored in
   // *** persistent memory.
   // \TODO: save method needs to be checked. Currently it seems that nothing is done,
   // if force-mode is false. Then the question is why save is called at all without force.
   //PersistenceManager::getInstance()->save( shared_from_this(), m_pConfig, true );
   if( nullptr != m_pConfig )
   {
      PersistenceManager::getInstance()->save( shared_from_this(), m_pConfig->getFileName() );
   }

   return retCode;
}

//-----------------------------------------------------------------------------
//! \TODO: We are not checking if something as changed --- therefore, fct name is misleading.
void EventMemory::saveChangedEventRecords( std::shared_ptr<EventRecord> const& f_pEventRecord )
{
   DIA_TR_SCOPE();

   if( nullptr != f_pEventRecord )
   {
      std::lock_guard<std::mutex> lock( m_Mutex );

      m_ChangedRecords.push_back( f_pEventRecord );
      setEventMemoryToDirty();
   }
   else
   {
      DIA_TR_WRN( "nullptr == f_pEventRecord " );
   }
}

//-----------------------------------------------------------------------------

void EventMemory::checkAndNotifyStatusChange()
{
   DIA_TR_SCOPE();

   if( isDirty() )
   {
      IDemEventStatusListener* pListener { nullptr };

      if( ( DIA_SUCCESS == ukernel::queryListener<IDemEventStatusListener>( &pListener ) ) && ( nullptr != pListener ) )
      {
         std::lock_guard<std::mutex> lock( m_Mutex );

         pListener->onSendChangedEventRecords( m_ID, m_ChangedRecords );
         resetChangedRecords();
         resetEventMemoryToNonDirty();
      }
      else
      {
         DIA_TR_WRN( "IDemEventStatusListener not found " );
      }
   }
   else
   {
      DIA_TR_INF( "No Update to listeners as there is no change in Status" );
   }
}

//-----------------------------------------------------------------------------

// For all EventRecords of this EventMemory we will set the value of the ControlSetting of the DTC. Additionally we inform all listeners.
//  When ControlDTCSetting is set to Off, then the DTC updates are ignored
//
tDiaResult EventMemory::setControlDTC( const uint8_t f_ControlType )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "m_EventRecords size ... %u", m_EventRecords.size() );

   for( const auto iter_record : m_EventRecords )
   {
      if( nullptr != iter_record )
      {
         // Set DTC setting for each record
         iter_record->setControlDTC( f_ControlType );
      }
   }

   // after setting control DTC for each EventRecord of this Event Memory we have to inform the listener
   // get listener for DEM Monitor
   IDemEventMemoryListener* pListener { nullptr };
   const tDiaResult         retCodeListener { dia::ukernel::queryListener<IDemEventMemoryListener>( &pListener ) };

   if( ( DIA_SUCCESS != retCodeListener ) || ( nullptr == pListener ) )
   {
      DIA_TR_INF( "No Listener available" );
   }
   else
   {
      // inform listener that we have cleared this EventMemory completely
      pListener->onSetControlDTC( f_ControlType, m_ControlType );
   }

   m_ControlType = f_ControlType; // Store the control type

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

// Process clear request
tDiaResult EventMemory::clear( const uint32_t f_dtcMask ) //, std::vector<ITC>& itcVev )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   switch( f_dtcMask )
   {
      case DEM_CLEAR_ALL_DTC:
      {
         // clear all Event Report Records of this Event Memory
         // clearAll () --> will inform listener
         retCode = clearAll();
         break;
      }

      default:
      {
         if( FeatureToggle::FEATURE_DEM_EVENT_MEMORY_DISABLE_CLEAR_DTC_BY_MASK )
         {
            // DM shall support clearalldtcs currently. In the future, groupofdtcs(acc. to ISO) and single dtc clear
            // shall be supported
            retCode = DIA_E_OUT_OF_RANGE;
         }
         else
         {
            // in the current version we don't need clearedReportsVev in this local scope,
            // but this information will be used in the future. Therefore, we keep the vector of cleared EventRecords at this place.
            std::vector<std::shared_ptr<const EventRecord>> clearedReportsVev;

            // clear all Event Report Records of this Event Memory matching f_dtcMask and put them into clearedReportsVev
            // clearByMask () --> will inform listener
            retCode = clearByMask( f_dtcMask, clearedReportsVev );
            DIA_TR_INF( "Cleared Records:  %u ", clearedReportsVev.size() );
         }
         break;
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

// Will clear all DTC Records of this EventMemory and inform all Listener
tDiaResult EventMemory::clearAll( void )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "m_EventRecords size ... %zu", m_EventRecords.size() );

   for( const auto iter_record : m_EventRecords )
   {
      if( nullptr != iter_record )
      {
         // clear record
         iter_record->clear();
         DIA_TR_INF( "clearing => DTC = 0x%06x, ITC = 0x%04x, Status = 0x%02x", iter_record->getDTC(), iter_record->getITC(),
                     iter_record->getMaskedStatus() );
      }
   }

   // after clearing the complete Memory we have to inform the listener
   // get listener for DEM Monitor
   IDemEventMemoryListener* pListener       = nullptr;
   const tDiaResult         retCodeListener = dia::ukernel::queryListener<IDemEventMemoryListener>( &pListener );

   if( ( DIA_SUCCESS != retCodeListener ) || ( nullptr == pListener ) )
   {
      DIA_TR_INF( "No Listener available" );
   }
   else
   {
      // inform listener that we have cleared this EventMemory completely
      pListener->onEventMemoryClear( this->getMemoryID() );
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

// Clear requested report record using the status mask
tDiaResult EventMemory::clearByMask( uint32_t const f_dtcMask, std::vector<std::shared_ptr<const EventRecord>>& f_clearedRecordsVev )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "u32DtcMask: %u", f_dtcMask );

   // make push_back faster
   // TODO: what is the average number of cleared test reports?
   const std::size_t t_avgNumCleared = 50U;

   f_clearedRecordsVev.reserve( std::min( t_avgNumCleared, m_EventRecords.size() ) );

   for( const auto iter_record : m_EventRecords )
   {
      if( iter_record != nullptr )
      {
         // get trouble code depending on mode
         const DTC dtc = iter_record->getDTC();

         if( ( dtc & f_dtcMask ) == dtc )
         {
            const ITC itc = iter_record->getITC();
            DIA_TR_INF( "dtc is cleared %d", dtc );
            // clear record
            iter_record->clear();

            // add record to return vector
            f_clearedRecordsVev.push_back( iter_record );
            DIA_TR_INF( "clearByMask => DTC = 0x%06x, ITC = 0x%04x, Status = 0x%02x", dtc, itc, iter_record->getMaskedStatus() );
         }
      }
   }

   // after clearing the Records matching DTC Mask of this Memory we have to inform the listener
   // get listener for DEM Monitor
   IDemEventMemoryListener* pListener       = nullptr;
   const tDiaResult         retCodeListener = dia::ukernel::queryListener<IDemEventMemoryListener>( &pListener );

   if( ( DIA_SUCCESS != retCodeListener ) || ( nullptr == pListener ) )
   {
      DIA_TR_INF( "No Listener available" );
   }
   else
   {
      // inform listener that we have cleared this EventMemory completely
      pListener->onEventMemoryClear( this->getMemoryID(), f_clearedRecordsVev );
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------


// TODO currently all EventRecords are handled if an Operation Cycle Starts ... this should be clarified and fixed.
tDiaResult EventMemory::processOperationCycleStart()
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_SUCCESS;

   if( 0U != m_EventRecords.size() )
   {
      // for each report
      for( auto iter_record : m_EventRecords )
      {
         if( nullptr != iter_record )
         {
            DIA_TR_INF( "Processing operationCycleStart for EventRecord with  DTC = %u  ITC = %u", iter_record->getDTC(), iter_record->getITC() );
            const tDiaResult retCodeRun = iter_record->operationCycleStart();

            if( DIA_SUCCESS != retCodeRun )
            {
               retCode = retCodeRun;
            }
         }
         else
         {
            DIA_TR_WRN( "iter_record is a nullptr" );
         }
      }
   }
   else
   {
      DIA_TR_WRN( "No Event Record stored." );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

// TODO currently all EventRecords are handled if an Operation Cycle Ends ... this should be clarified and fixed.
tDiaResult EventMemory::processOperationCycleEnd( UID f_uid )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_SUCCESS;

   if( 0U != m_EventRecords.size() )
   {
      // for each report
      for( auto iter_record : m_EventRecords )
      {
         if( nullptr != iter_record )
         {
            DIA_TR_INF( "Processing operationCycleEnd for EventRecord with  DTC = %u  ITC = %u", iter_record->getDTC(), iter_record->getITC() );
            const tDiaResult retCodeRun = iter_record->operationCycleEnd( f_uid );

            if( DIA_SUCCESS != retCodeRun )
            {
               retCode = retCodeRun;
            }
         }
         else
         {
            DIA_TR_WRN( "iter_record is a nullptr" );
         }
      }
   }
   else
   {
      DIA_TR_WRN( "No Event Record stored." );
   }

   return retCode;
}

//-----------------------------------------------------------------------------


tDiaResult EventMemory::manageEventReport( std::shared_ptr<EventRecord> f_spRecord, std::shared_ptr<const TestReport> const& f_pReport )
{
   DIA_TR_SCOPE();

   if( nullptr == f_spRecord )
   {
      return DIA_FAILED;
   }

   switch( f_pReport->getStatus() )
   {
      case TestReportStatus::PASSED:
      {
         DIA_TR_INF( "TestReportStatus::PASSED" );

         // enabled via Calibration?
         if( f_spRecord->isEnabledDTC() )
         {
            setPassed( f_spRecord ); // vPass(pReportRecord);
         }
         else
         {
            // do nothing DTC is inactive
            DIA_TR_INF( ": [%d] Report received ITC:%04x DTC:%06x PASSED, but DTC NOT ACTIVE", m_ID, f_pReport->getITC(), f_pReport->getDTC() );
         }
      }
      break;

      case TestReportStatus::PREPASSED:
      {
         DIA_TR_INF( "TestReportStatus::PREPASSED" );

         // enabled via Calibration?
         if( f_spRecord->isEnabledDTC() )
         {
            setPrepassed( f_spRecord );
         }
         else
         {
            // do nothing DTC is inactive
            DIA_TR_INF( ": [%d] Report received ITC:%04x DTC:%06x PREPASSED, but DTC NOT ACTIVE", m_ID, f_pReport->getITC(), f_pReport->getDTC() );
         }
      }
      break;

      case TestReportStatus::FAILED:
      {
         DIA_TR_INF( "TestReportStatus::FAILED" );

         if( f_spRecord->isEnabledDTC() )
         {
            // this is a DTC change from Pass to failed
            setFailed( f_spRecord ); // vFail(pReportRecord);
         }
         else
         {
            // do nothing, DTC is inactive
            DIA_TR_INF( ": [%d] Report received ITC:%04x DTC:%06x FAILED, but DTC NOT ACTIVE", m_ID, f_pReport->getITC(), f_pReport->getDTC() );
         }
      }
      break;

      case TestReportStatus::PREFAILED:
      {
         DIA_TR_INF( "TestReportStatus::PREFAILED" );

         // enabled via Calibration?
         if( f_spRecord->isEnabledDTC() )
         {
            setPrefailed( f_spRecord );
         }
         else
         {
            // do nothing DTC is inactive
            DIA_TR_INF( ": [%d] Report received ITC:%04x DTC:%06x PREFAILED, but DTC NOT ACTIVE", m_ID, f_pReport->getITC(), f_pReport->getDTC() );
         }
      }
      break; // case PREFAILED:

      case TestReportStatus::RESETTESTFAIL:
      {
         DIA_TR_INF( "TestReportStatus::RESETTESTFAIL" );

         if( f_spRecord->isEnabledDTC() )
         {
            resetTestFailed( f_spRecord );
         }
         else
         {
            // do nothing, DTC is inactive
            DIA_TR_INF( ": [%d] Report received ITC:%04x DTC:%06x RESETTESTFAIL, but DTC NOT ACTIVE", m_ID, f_pReport->getITC(), f_pReport->getDTC() );
         }
      }
      break;

      default:
         DIA_TR_INF( "TestReportStatus::default" );
         break;
   }

   checkAndNotifyStatusChange();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult EventMemory::setup( bool f_RestoreData )
{
   DIA_TR_SCOPE();

   if( nullptr == m_pConfig )
   {
      DIA_TR_WRN( "m_pConfig is a nullptr." );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult returnCode { addEventRecords() };

   if( DIA_SUCCESS == returnCode )
   {
      DIA_TR_INF( "Records to Event Memory added." );

      if( f_RestoreData )
      {
         auto persistManager = getInstanceOfPersistenceManager();

         if( nullptr != persistManager )
         {
            returnCode = persistManager->load( shared_from_this(), m_pConfig->getFileName() );
         }
         else
         {
            DIA_TR_WRN( "getInstanceOfPersistenceManager() failed." );
            returnCode = DIA_FAILED;
         }

         if( DIA_SUCCESS == returnCode )
         {
            DIA_TR_INF( "Information for Event Memory restored." );
         }
         else if( DIA_E_FILE_DOES_NOT_EXIST == returnCode )
         {
            DIA_TR_INF( "File for Event Memory restoring does not exist." );
            // on first startup we dont have the file available -> no file is a possible and safe situation
            returnCode = DIA_SUCCESS;
         }
         else if( DIA_E_NOT_AVAILABLE == returnCode )
         {
            DIA_TR_WRN( "No Persistency Module available." );
            returnCode = DIA_SUCCESS;
         }
         else
         {
            DIA_TR_INF( "Loading of information for Event Memory failed." );
         }
      }
   }
   else
   {
      DIA_TR_WRN( "Adding records to memory failed." );
   }

   return returnCode;
}

//-----------------------------------------------------------------------------

tDiaResult EventMemory::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult EventMemory::addEventRecords()
{
   DIA_TR_SCOPE();

   for( auto iter = m_pConfig->getEventRecordConfiguration()->begin(); iter != m_pConfig->getEventRecordConfiguration()->end(); ++iter )
   {
      std::shared_ptr<EventRecord> pRecord = std::make_shared<EventRecord>( shared_from_this(), *iter );
      DIA_TR_INF( "Record ITC                               %u (0x%X)", ( *iter )->getITC(), ( *iter )->getITC() );
      DIA_TR_INF( "Record DTC                               %u (0x%X)", ( *iter )->getDTC(), ( *iter )->getDTC() );
      DIA_TR_INF( "Record TripCounterThreshold              %hhu", ( *iter )->getTripCounterThreshold() );
      DIA_TR_INF( "Record getSnapshotDataMaxNumberOfRecords %u", ( *iter )->getSnapshotDataMaxNumberOfRecords() );

      this->m_EventRecords.push_back( pRecord );
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult EventMemory::emptyRecordsVector()
{
   DIA_TR_SCOPE();

   this->m_EventRecords.clear();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------


tDiaResult EventMemory::readByStatusMask( const uint8_t f_StatusMask, std::list<ReadResult>& f_ResultList )
{
   DIA_TR_SCOPE();

   for( auto recIter = m_EventRecords.begin(); recIter != m_EventRecords.end(); ++recIter )
   {
      auto pEventRecord = ( *recIter );

      if( nullptr != pEventRecord )
      {
         bool      bAddToList = false;
         const DTC dtc        = pEventRecord->getDTC();
         const ITC itc        = pEventRecord->getITC();

         if( 0xFFFFFFU == dtc )
         {
            continue;
         }

         // compare DTC status and the requested statusMask
         if( 0U == ( pEventRecord->getMaskedStatus() & f_StatusMask ) )
         {
            continue;
         }

         // the DTC is valid to get
         bAddToList = true;

         // same DTC could be part of two different ITC's
         for( auto iter2 = f_ResultList.begin(); iter2 != f_ResultList.end(); ++iter2 )
         {
            // search for DTC in current LIST
            if( dtc == iter2->mDTC )
            {
               // found this DTC in the LIST, now check the status Bit-Field
               UDSStatus uStatus;
               uStatus.setStatus( iter2->mStatus ); //convertExternalStatus(iter2->mStatus);

               // first active wins
               if( pEventRecord->isActive() && ( uStatus.isFailed() == false ) )
               {
                  // this one is still in list, but is not active, so overwrite
                  DIA_TR_INF( "DTC:$%06x, ITC:$%04x (overwrite by active)", dtc, itc );
                  iter2->mITC    = itc;
                  iter2->mStatus = uStatus.getStatus(); //this->convertInternalStatus(uStatus.u32Status);
                  bAddToList     = false;               // no need to add a new List item
               }
               // then history
               else if( ( pEventRecord->isActive() == false ) && pEventRecord->isConfirmed() && ( uStatus.hasConfirmedDTC() == false ) )
               {
                  // this one is still in list, but is not active, so overwrite
                  DIA_TR_INF( "DTC:$%06x, ITC:$%04x (overwrite by history)", dtc, itc /*, u32DTCStatus, u32StatusMask,u32DTCMask)*/ );
                  iter2->mITC    = itc;
                  iter2->mStatus = uStatus.getStatus(); //this->convertInternalStatus(uStatus.u32Status);
                  bAddToList     = false;               // no need to add a new List item
               }
               else
               {
                  // this one is still in list, and both have same state, so do nothing
                  DIA_TR_INF( "DTC:$%06x, ITC:$%04x (found same)", dtc, itc /*u32DTC, u16ITC, u32DTCStatus, u32StatusMask,u32DTCMask)*/ );
                  bAddToList = false; // no need to add a new List item
               }
            }
         }

         if( bAddToList )
         {
            // use this DTC/ITC
            DIA_TR_INF( "Adding Entry: DTC = 0x%06x, ITC = 0x%04x, Status = 0x%02x", dtc, itc, pEventRecord->getMaskedStatus() /*onvertInternalStatus(uStatus.u32Status*/ );
            ReadResult oReadReport;
            oReadReport.mDTC    = dtc;
            oReadReport.mITC    = itc;
            oReadReport.mStatus = pEventRecord->getMaskedStatus();//convertInternalStatus(pEventRecord->getStatus());
            // add dtc to result
            f_ResultList.push_back( oReadReport );
         }
      }
      else
      {
         DIA_TR_ERR( "pEventRecord is a nullptr" );
      }
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult EventMemory::readSupportedDTC( std::list<ReadResult>& f_resultList )
{
   DIA_TR_SCOPE();

   for( auto recIter = m_EventRecords.begin(); recIter != m_EventRecords.end(); ++recIter )
   {
      auto pEventRecord = ( *recIter );

      if( nullptr != pEventRecord )
      {
         bool      bAddToList = false;
         const DTC dtc        = pEventRecord->getDTC();
         const ITC itc        = pEventRecord->getITC();

         if( 0xFFFFFFU == dtc )
         {
            continue;
         }

         // the DTC is valid to get
         bAddToList = true;

         // same DTC could be part of two different ITC's
         for( auto iter2 = f_resultList.begin(); iter2 != f_resultList.end(); ++iter2 )
         {
            // search for DTC in current LIST
            if( dtc == iter2->mDTC )
            {
               // found this DTC in the LIST, now check the status Bit-Field
               UDSStatus uStatus;
               uStatus.setStatus( iter2->mStatus ); //convertExternalStatus(iter2->mStatus);

               // first active wins
               if( pEventRecord->isActive() && ( uStatus.isFailed() == false ) )
               {
                  // this one is still in list, but is not active, so overwrite
                  DIA_TR_INF( "DTC:%06x, ITC:%04x (overwrite by active)", dtc, itc );
                  iter2->mITC    = itc;
                  iter2->mStatus = uStatus.getStatus(); //this->convertInternalStatus(uStatus.u32Status);
                  bAddToList     = false;               // no need to add a new List item
               }
               // then history
               else if( ( pEventRecord->isActive() == false ) && pEventRecord->isConfirmed() && ( uStatus.hasConfirmedDTC() == false ) )
               {
                  // this one is still in list, but is not active, so overwrite
                  DIA_TR_INF( "DTC:%06x, ITC:%04x (overwrite by history)", dtc, itc /*, u32DTCStatus, u32StatusMask,u32DTCMask)*/ );
                  iter2->mITC    = itc;
                  iter2->mStatus = uStatus.getStatus(); //this->convertInternalStatus(uStatus.u32Status);
                  bAddToList     = false;               // no need to add a new List item
               }
               else
               {
                  // this one is still in list, and both have same state, so do nothing
                  DIA_TR_INF( "DTC:%06x, ITC:%04x (found same)", dtc, itc /*u32DTC, u16ITC, u32DTCStatus, u32StatusMask,u32DTCMask)*/ );
                  bAddToList = false; // no need to add a new List item
               }
            }
         }

         if( bAddToList )
         {
            // use this DTC/ITC
            DIA_TR_INF( "Adding Entry: DTC = 0x%06x, ITC = 0x%04x, Status = 0x%02x", dtc, itc, pEventRecord->getStatus().getStatus() );
            ReadResult oReadReport;
            oReadReport.mDTC    = dtc;
            oReadReport.mITC    = itc;
            oReadReport.mStatus = pEventRecord->getStatus().getStatus();
            // add dtc to result
            f_resultList.push_back( oReadReport );
         }
      }
      else
      {
         DIA_TR_ERR( "pEventRecord is a nullptr" );
      }
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void EventMemory::setPassed( std::shared_ptr<EventRecord> const& f_spRecord )
{
   DIA_TR_SCOPE();

   if( f_spRecord )
   {
      // bool isActiveBefore = pRecord->isActive();
      f_spRecord->pass();  // vPass// forward info to ReportRecord
   }
}

//-----------------------------------------------------------------------------

void EventMemory::setPrepassed( std::shared_ptr<EventRecord> const& f_spRecord )
{
   DIA_TR_SCOPE();

   if( f_spRecord )
   {
      f_spRecord->prepass();
   }
}

//-----------------------------------------------------------------------------

void EventMemory::setFailed( const std::shared_ptr<EventRecord>& f_spRecord )
{
   DIA_TR_SCOPE();

   if( f_spRecord )
   {
      f_spRecord->fail();   //vFail();  // forward info to ReportRecord
   }
}

//-----------------------------------------------------------------------------

void EventMemory::setPrefailed( std::shared_ptr<EventRecord> const& f_spRecord )
{
   DIA_TR_SCOPE();

   if( f_spRecord )
   {
      f_spRecord->prefail();
   }
}

//-----------------------------------------------------------------------------

void EventMemory::resetTestFailed( const std::shared_ptr<EventRecord>& f_spRecord )
{
   DIA_TR_SCOPE();

   if( f_spRecord )
   {
      f_spRecord->resettestfail();
   }
}

//-----------------------------------------------------------------------------

tDiaResult EventMemory::getSnapshotData( DTC const f_DTC, uint8_t const f_RecordNumber, std::vector<std::shared_ptr<SnapshotDataRecord>>& f_OutSnapshotDataRecordVector ) const
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_ITC_IGNORED };

   DIA_TR_INF( "m_EventRecords size...%d", m_EventRecords.size() );

   // iterate over all EventRecord
   for( auto const& l_recIter : m_EventRecords )
   {
      if( nullptr != l_recIter )
      {
         // get trouble code depending on mode
         DTC const l_DTC { l_recIter->getDTC() };

         //TODO: all the records from all the ITCs related to the DTC have to be collected. This should be done in the future
         //Currently any one of the ITC related Snapshot data is returned below
         if( l_DTC == f_DTC )
         {
            DIA_TR_INF( "EventRecord found. Requesting SnapshotData with record number %u. 0XFF means return all records", f_RecordNumber );

            if( DIA_DTC_SNAPSHOT_ALL_RECORDS == f_RecordNumber )  //if 0xFFU return all the records
            {
               f_OutSnapshotDataRecordVector = l_recIter->getSnapshotDataRecords();
               retCode                       = DIA_SUCCESS;
            }
            else // return specific record related to DTC
            {
               if( l_recIter->isSupportedSnapshotDataRecordNumber( f_RecordNumber ) )
               {
                  retCode = DIA_SUCCESS;
                  std::shared_ptr<SnapshotDataRecord> pSnapshotDataRecord = l_recIter->getSnapshotDataRecord( f_RecordNumber );

                  if( nullptr != pSnapshotDataRecord )
                  {
                     f_OutSnapshotDataRecordVector.push_back( pSnapshotDataRecord );
                  }
               }
               else
               {
                  retCode = DIA_E_NOT_FOUND;
               }
            }
            break;
         }
      }
      else
      {
         DIA_TR_ERR( "pEventRecord is null" );
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

// \TODO needs to be implemented correctly
tDiaResult EventMemory::getExtendedData( DTC const f_DTC, uint8_t const f_RecordNumber, std::vector<std::shared_ptr<ExtendedDataRecord>>& f_OutExtDataRecordVector ) const
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_ITC_IGNORED };

   DIA_TR_INF( "m_EventRecords size ... %u", m_EventRecords.size() );

   // iterate over all EventRecord
   for( auto const& l_recIter : m_EventRecords )
   {
      if( nullptr != l_recIter )
      {
         // get trouble code depending on mode
         DTC const l_DTC { l_recIter->getDTC() };

         //TODO: all the records from all the ITCs related to the DTC have to be collected. This should be done in the future
         //Currently any one of the ITC related Extdata is returned below
         if( l_DTC == f_DTC )
         {
            DIA_TR_INF( "EventRecord found. Requesting ExtData with record number %u. 0x%x means return all records", f_RecordNumber, DIA_DTC_EXT_DATA_ALL_RECORDS );

            if( DIA_DTC_EXT_DATA_ALL_RECORDS == f_RecordNumber ) // for 0xFFU return all the records
            {
               DIA_TR_INF( "Returning ALL records." );
               f_OutExtDataRecordVector = l_recIter->getExtendedDataRecords();
               retCode                  = DIA_SUCCESS;
            }
            else // return specific record related to DTC
            {
               if( l_recIter->isSupportedExtendedDataRecordNumber( f_RecordNumber ) )
               {
                  retCode = DIA_SUCCESS;
                  std::shared_ptr<ExtendedDataRecord> pExtDataRecord = l_recIter->getExtendedDataRecord( f_RecordNumber );

                  if( nullptr != pExtDataRecord )
                  {
                     f_OutExtDataRecordVector.push_back( pExtDataRecord );
                  }
               }
               else
               {
                  DIA_TR_WRN( "Record number is not supported." );
                  retCode = DIA_E_NOT_FOUND;
               }
            }
            break;
         }
      }
      else
      {
         DIA_TR_ERR( "pEventRecord is null" );
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult EventMemory::getStatusByDTC( DTC const f_RequestedDTC, uint8_t& f_OutMaskedStatus )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_ITC_IGNORED };

   DIA_TR_INF( "m_EventRecords size...%d", m_EventRecords.size() );

   // iterate over all EventRecord
   for( auto recIter = m_EventRecords.begin(); recIter != m_EventRecords.end(); ++recIter )
   {
      auto const pEventRecord = ( *recIter );

      if( nullptr != pEventRecord )
      {
         // get trouble code depending on mode
         const DTC dtc = pEventRecord->getDTC();
         const ITC itc = pEventRecord->getITC();

         if( dtc == f_RequestedDTC )
         {
            f_OutMaskedStatus = pEventRecord->getMaskedStatus();
            DIA_TR_INF( "getStatusByDTC => DTC = 0x%08x, ITC = 0x%08x, Status = 0x%02x MaskedStatus = 0x%02x", dtc, itc, pEventRecord->getStatus().getStatus(), f_OutMaskedStatus );
            retCode = DIA_SUCCESS;
            break;
         }
      }
      else
      {
         DIA_TR_ERR( "pEventRecord is null" );
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult EventMemory::getStatusByITC( ITC const f_RequestedITC, uint8_t& f_OutMaskedStatus )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_ITC_IGNORED };

   DIA_TR_INF( "m_EventRecords size...%d", m_EventRecords.size() );

   // iterate over all EventRecord
   for( auto recIter = m_EventRecords.begin(); recIter != m_EventRecords.end(); ++recIter )
   {
      auto const pEventRecord = ( *recIter );

      if( nullptr != pEventRecord )
      {
         // get trouble code depending on mode
         const DTC dtc = pEventRecord->getDTC();
         const ITC itc = pEventRecord->getITC();

         if( itc == f_RequestedITC )
         {
            f_OutMaskedStatus = pEventRecord->getMaskedStatus();
            DIA_TR_INF( "getStatusByITC => DTC = 0x%06x, ITC = 0x%04x, Status = 0x%02x", dtc, itc, f_OutMaskedStatus );
            retCode = DIA_SUCCESS;
            break;
         }
      }
      else
      {
         DIA_TR_ERR( "pEventRecord is null" );
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

std::vector<uint8_t>::iterator EventMemory::load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
{
   DIA_TR_SCOPE();

   for( auto pRec : m_EventRecords )
   {
      if( nullptr != pRec )
      {
         f_it = pRec->load( f_source, f_it );
      }
      else
      {
         DIA_TR_WRN( "nullptr in m_EventRecords." );
      }
   }

   return f_it;
}

//-----------------------------------------------------------------------------

void EventMemory::save( std::vector<uint8_t>& f_db )
{
   DIA_TR_SCOPE();

   for( auto pRec : m_EventRecords )
   {
      pRec->save( f_db );
   }
}

} // namespace dem

} // namespace dia
