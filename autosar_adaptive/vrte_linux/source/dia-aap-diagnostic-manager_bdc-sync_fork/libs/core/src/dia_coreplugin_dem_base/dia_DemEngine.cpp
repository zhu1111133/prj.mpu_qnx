/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2014-2017 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_DemEngine.h>
#include "dia_DemEventMemoryManager.h"
#include <dia_IDemListener.h>
#include <dia_Functor.h>
#include <dia_InterfaceManager.h>

// 3rd library headers

// C++ standard library
#include <fstream>
#include <cstdlib>
#include <sys/types.h>
#include <sys/wait.h>


namespace dia {

namespace dem {

//-----------------------------------------------------------------------------

DemEngine::DemEngine( std::string const& f_name, DemEngineManager* f_demEngineMgr_p )
   : ukernel::Object(),
     IDem(),
     ObjectWithUID( f_name ),
     m_engineManager_p( f_demEngineMgr_p )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "m_name=%s m_uid=0x%08X", ObjectWithUID::getName(), ObjectWithUID::getUID() );
}

DemEngine::DemEngine( char const* f_name, DemEngineManager* f_demEngineMgr_p )
   : ukernel::Object(),
     IDem(),
     ObjectWithUID( f_name ),
     m_engineManager_p( f_demEngineMgr_p )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "m_name=%s m_uid=0x%08X", ObjectWithUID::getName(), ObjectWithUID::getUID() );
}

//-----------------------------------------------------------------------------

DemEngine::~DemEngine()
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::shutdown() const
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::tearDown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------
//! \todo stopControl shall be removed
//   and finalize() should be called from shutdown
tDiaResult DemEngine::stopControl()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { finalize() };

   if( DIA_SUCCESS != retCode )
   {
      DIA_TR_ERR( "finalize DemEngine failed" );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::executeSystemCommand( std::string const& f_cmdString )
{
   DIA_TR_SCOPE();

   if( f_cmdString.empty() )
   {
      return DIA_E_EMPTY_STRING;
   }

   DIA_TR_INF( "  +--> Executing command '%s'", f_cmdString.c_str() );
   int resultCode = system( f_cmdString.c_str() );

   if( WIFSIGNALED( resultCode ) && ( ( WTERMSIG( resultCode ) == SIGINT ) || ( WTERMSIG( resultCode ) == SIGQUIT ) ) )
   {
      DIA_TR_INF( "  +--> COMMAND EXECUTION FAILED !!!" );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::finalize()
{
   DIA_TR_SCOPE();

   // \todo Check if it is allowed to perform handleFinalize directly here.
   // It is necessary because otherwise the operation cycles are removed until the event will be processed.
   handleFinalize();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void DemEngine::handleFinalize()
{
   DIA_TR_SCOPE();

   IDemListener* pListener = nullptr;

   EventMemoryManager* pMemManager = getInstanceOfEventMemoryManager();

   if( nullptr != pMemManager )
   {
      pMemManager->close();
      DIA_TR_INF( "FINALIZE OF EVENT MEMORY SUCCEEDED ..." );

      if( ( ukernel::queryListener<IDemListener>( &pListener ) == DIA_SUCCESS ) && ( nullptr != pListener ) )
      {
         pListener->vOnClose();
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::postMessage( std::shared_ptr<ukernel::Event> f_msg_sp )
{
   if( nullptr != m_engineManager_p )
   {
      return m_engineManager_p->postEvent( f_msg_sp );
   }
   else
   {
      DIA_TR_ERR( "m_engineManager_p is a nullptr" );

      return DIA_E_ERROR;
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::clearDTC( std::vector<uint16_t> const& f_memIDs, uint32_t const f_groupOfDTC )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor =
      std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<DemEngine, std::vector<uint16_t> const, uint32_t>>( this, &DemEngine::handleClearDTC, f_memIDs, f_groupOfDTC );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_CLEAR_DTC", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleClearDTC( std::vector<uint16_t> const f_memIDs, uint32_t const f_groupOfDTC )
{
   DIA_TR_SCOPE();

   EventMemoryManager* pMemManager { getInstanceOfEventMemoryManager() };

   if( ( nullptr != pMemManager ) && ( !f_memIDs.empty() ) )
   {
      tDiaResult overallErrorCode { DIA_SUCCESS };

      for( auto memID : f_memIDs )
      {
         tDiaResult currentErrorCode { pMemManager->processClearRequest( memID, f_groupOfDTC ) };

         if( DIA_SUCCESS == currentErrorCode )
         {
            // Note that it is important that persistDataByMemoryId, respectively persistDataByUID calls save() function with second parameter
            // (f_ForceMode==true). This is currently the case in PersistenceManager and must not be changed.
            currentErrorCode = pMemManager->persistDataByMemoryId( memID );

            if( DIA_SUCCESS == currentErrorCode )
            {
               DIA_TR_INF( "CLEARING OF EVENT MEMORY for memID %d SUCCEEDED", memID );
            }
            else
            {
               DIA_TR_INF( "CLEARING OF EVENT MEMORY FAILED for memID %d in persistDataByMemoryId with errorCode 0x%x", memID, currentErrorCode );
            }
         }
         else
         {
            DIA_TR_INF( "CLEARING OF EVENT MEMORY FAILED for memID %d in processClearRequest with errorCode 0x%x", memID, currentErrorCode );
         }

         if( DIA_SUCCESS != currentErrorCode )
         {
            if( DIA_SUCCESS == overallErrorCode )
            {
               // If this is the first memID for which storing fails, we set the received error
               overallErrorCode = currentErrorCode;
            }
            else if( overallErrorCode != currentErrorCode )
            {
               // If we already had a memID for which storing failed before, but this memID had a different error than the current error,
               // we set the overall error to the most general value DIA_FAILED, because we cannot provide useful information to outside then.
               overallErrorCode = DIA_FAILED;
            }
         }
      }

      IDemListener* pListener { nullptr };

      if( ( ukernel::queryListener<IDemListener>( &pListener ) == DIA_SUCCESS ) && ( nullptr != pListener ) )
      {
         if( DIA_SUCCESS == overallErrorCode )
         {
            pListener->vOnClearResult();
         }
         else
         {
            pListener->vOnClearError( overallErrorCode );
         }
      }
      else
      {
         DIA_TR_WRN( "queryListener failed! Result cannot be communicated to outside." );
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::controlDTCSetting( uint8_t f_controlType, std::vector<uint32_t> /*vecOptionRecords*/ )
{
   DIA_TR_SCOPE();

   //vi81hi: The handling of OptionRecords is not available, should be extended in case specific DTC have to enabled or disabled
   std::shared_ptr<ukernel::Functor> pFunctor = std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, uint8_t>>(
      this, &DemEngine::handleControlDTCSetting, f_controlType
      );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_CONTROL_DTC", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleControlDTCSetting( uint8_t f_controlType )
{
   DIA_TR_SCOPE();

   IDemListener* pListener { nullptr };

   EventMemoryManager* pMemManager = getInstanceOfEventMemoryManager();

   if( nullptr != pMemManager )
   {
      if( pMemManager->processControlDTCSettingRequest( f_controlType ) == DIA_SUCCESS )
      {
         DIA_TR_INF( "CONTROL DTC SETTING SUCCEEDED ..." );

         if( ( ukernel::queryListener<IDemListener>( &pListener ) == DIA_SUCCESS ) && ( nullptr != pListener ) )
         {
            pListener->vOnControlDTCSettingResult( f_controlType );
         }
      }
      else
      {
         DIA_TR_INF( "CONTROL DTC SETTING FAILED ..." );
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::getStatusByDTC( uint16_t const f_memID, uint32_t const f_dtc )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor =
      std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<DemEngine, uint16_t, uint32_t>>( this, &DemEngine::handleGetStatusByDTC, f_memID, f_dtc );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_GET_STATUS_BY_DTC", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleGetStatusByDTC( uint16_t const f_memID, uint32_t const f_dtc )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "handleGetStatusByDTC: Requested DTC = 0x%04x", f_dtc );

   uint8_t             resultStatus { 0 };
   IDemListener*       pListener { nullptr };
   EventMemoryManager* pMemManager { getInstanceOfEventMemoryManager() };

   if( nullptr != pMemManager )
   {
      if( DIA_SUCCESS == pMemManager->processGetStatusByDTC( f_memID, f_dtc, resultStatus ) )
      {
         DIA_TR_INF( "Get STatus by DTC succeeded Status:0x%02x ", resultStatus );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
         {
            DIA_TR_INF( "Inform listener about Status" );
            (void) pListener->vOnGetStatusByDTCResult( f_memID, f_dtc, resultStatus );
         }
         else
         {
            DIA_TR_INF( "No listener available." );
         }
      }
      else
      {
         DIA_TR_INF( "Reading Status by DTC failed" );
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::getStatusByITC( uint16_t const f_memID, uint32_t const f_itc )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor =
      std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<DemEngine, uint16_t, uint32_t>>( this, &DemEngine::handleGetStatusByITC, f_memID, f_itc );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_GET_STATUS_BY_ITC", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleGetStatusByITC( uint16_t const f_memID, uint32_t const f_itc )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "handleGetStatusByITC: Requested ITC = 0x%04x", f_itc );

   uint8_t             resultStatus { 0U };
   IDemListener*       pListener { nullptr };
   EventMemoryManager* pMemManager { getInstanceOfEventMemoryManager() };

   if( nullptr != pMemManager )
   {
      if( DIA_SUCCESS == pMemManager->processGetStatusByITC( f_memID, f_itc, resultStatus ) )
      {
         DIA_TR_INF( "Get Status by ITC succeeded Status:0x%02x ", resultStatus );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
         {
            DIA_TR_INF( "Inform listener about Status" );
            (void) pListener->vOnGetStatusByITCResult( f_itc, resultStatus );
         }
         else
         {
            DIA_TR_INF( "No listener available." );
         }
      }
      else
      {
         DIA_TR_INF( "Reading Status by ITC failed  ..." );
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::getSupportedDTC( uint16_t const f_memId )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor = std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, uint16_t>>(
      this, &DemEngine::handleReadSupportedDTC, f_memId
      );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_READ_SUPPORTED_DTC", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleReadSupportedDTC( uint16_t const f_memId )
{
   DIA_TR_SCOPE();

   IDemListener* pListener = nullptr;
   tDiaResult    retCodeReadSupportedDTCRequest { DIA_FAILED };

   EventMemoryManager* pMemManager = getInstanceOfEventMemoryManager();

   if( nullptr != pMemManager )
   {
      std::list<ReadResult> resultList;
      retCodeReadSupportedDTCRequest = pMemManager->processReadSupportedDTCRequest( f_memId, resultList );

      if( DIA_SUCCESS == retCodeReadSupportedDTCRequest )
      {
         DIA_TR_INF( "READING SUPPORTED DTCS SUCCEEDED ..." );

         if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
         {
            uint8_t const DTCStatusAvailabilityMask = pMemManager->getDTCStatusAvailabilityMask( f_memId );

            DIA_TR_INF( "Inform listener with DTCStatusAvailabilityMask = 0x%02x", DTCStatusAvailabilityMask );
            pListener->vOnReadSupportedDTCResult( DTCStatusAvailabilityMask, resultList );
         }
         else
         {
            DIA_TR_INF( "No listener available." );
         }
      }
      else
      {
         DIA_TR_INF( "READING SUPPORTED DTCS FAILED ..." );

         if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
         {
            pListener->vOnError( retCodeReadSupportedDTCRequest );
         }
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::getDTCbyStatusMask( uint16_t const f_memID, uint8_t const f_statusMask )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<DemEngine, uint16_t, uint8_t>>(
      this, &DemEngine::handleReadDTCbyStatusMask, f_memID, f_statusMask
      );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_READ_DTC", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleReadDTCbyStatusMask( uint16_t const f_memID, uint8_t const f_statusMask )
{
   DIA_TR_SCOPE();

   IDemListener* pListener = nullptr;
   tDiaResult    retCodeReadRequest { DIA_FAILED };

   EventMemoryManager* pMemManager = getInstanceOfEventMemoryManager();

   if( nullptr != pMemManager )
   {
      std::list<ReadResult> resultList;
      retCodeReadRequest = pMemManager->processReadRequest( f_memID, f_statusMask, resultList );

      if( DIA_SUCCESS == retCodeReadRequest )
      {
         DIA_TR_INF( "READING DTCS BY STATUS MASK SUCCEEDED ..." );

         if( ( ukernel::queryListener<IDemListener>( &pListener ) == DIA_SUCCESS ) && ( nullptr != pListener ) )
         {
            uint8_t const DTCStatusAvailabilityMask = pMemManager->getDTCStatusAvailabilityMask( f_memID );

            DIA_TR_INF( "Inform listener with DTCStatusAvailabilityMask = 0x%02x", DTCStatusAvailabilityMask );
            pListener->vOnReadDTCbyStatusMaskResult( f_memID, DTCStatusAvailabilityMask, resultList );
         }
         else
         {
            DIA_TR_INF( "No listener available." );
         }
      }
      else
      {
         DIA_TR_INF( "READING DTCS BY STATUS MASK FAILED ..." );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
         {
            pListener->vOnError( retCodeReadRequest );
         }
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::getNumberOfDTCByStatusMask( uint16_t const f_memID, uint8_t const f_statusMask )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<DemEngine, uint16_t, uint8_t>>(
      this, &DemEngine::handleGetNumberOfDTCByStatusMask, f_memID, f_statusMask
      );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_READ_NO_OF_DTC_BY_STATUS_MASK", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleGetNumberOfDTCByStatusMask( uint16_t const f_memID, uint8_t const f_statusMask )
{
   DIA_TR_SCOPE();

   IDemListener* pListener = nullptr;
   tDiaResult    retCodeGetNumOfDTC { DIA_FAILED };

   EventMemoryManager* pMemManager = getInstanceOfEventMemoryManager();

   if( nullptr != pMemManager )
   {
      uint32_t numberOfDTC { 0U };
      retCodeGetNumOfDTC = pMemManager->processGetNumberOfDTCByStatusMask( f_memID, f_statusMask, numberOfDTC );

      if( DIA_SUCCESS == retCodeGetNumOfDTC )
      {
         DIA_TR_INF( "Get number of DTC by status mask succeeded..." );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
         {
            uint8_t const DTCStatusAvailabilityMask = pMemManager->getDTCStatusAvailabilityMask( f_memID );

            DIA_TR_INF( "Inform listener with DTCStatusAvailabilityMask = 0x%02x", DTCStatusAvailabilityMask );
            pListener->vOnGetNumberOfDTCByStatusMaskResult( DTCStatusAvailabilityMask, numberOfDTC );
         }
         else
         {
            DIA_TR_INF( "No listener available." );
         }
      }
      else
      {
         DIA_TR_INF( "Get number of DTC by status mask failed, inform listener" );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
         {
            pListener->vOnError( retCodeGetNumOfDTC );
         }
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::getSnapShotDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor = std::make_shared<ukernel::FunctorThreeArgsNoReturnValue<DemEngine, uint16_t, uint32_t, uint8_t>>(
      this, &DemEngine::handleGetSnapShotDataByDTCNumber, f_memID, f_dtcMaskRecord, f_dtcSnapshotRecordNumber
      );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_GET_SNAPSHOT_BY_DTC_RECORD_NO", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleGetSnapShotDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber )
{
   DIA_TR_SCOPE();
   IDemListener*       pListener   = nullptr;
   EventMemoryManager* pMemManager = getInstanceOfEventMemoryManager();
   tDiaResult          retCodeGetSnapshotRecord { DIA_FAILED };
   tDiaResult          retCodeGetStatusByDTC { DIA_FAILED };

   if( nullptr != pMemManager )
   {
      std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataVector;
      uint8_t                                          status { 0x00U };
      retCodeGetSnapshotRecord = pMemManager->processGetSnapShotDataByDTCNumber( f_memID, f_dtcMaskRecord, f_dtcSnapshotRecordNumber, snapShotDataVector );

      if( DIA_SUCCESS == retCodeGetSnapshotRecord )
      {
         DIA_TR_INF( "Get Snapshot Data by DTC succeeded" );
         // TODO: Improve code to get the status value for DTC that is needed by the UDS response
         retCodeGetStatusByDTC = pMemManager->processGetStatusByDTC( f_memID, f_dtcMaskRecord, status );

         if( DIA_SUCCESS == retCodeGetStatusByDTC )
         {
            DIA_TR_INF( "Get Status by DTC succeeded Status: 0x%02x ", status );

            if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
            {
               DIA_TR_INF( "Inform listener" );
               pListener->vOnGetSnapShotDataByDTCNumberResult( f_memID, f_dtcMaskRecord, status, snapShotDataVector );
            }
            else
            {
               DIA_TR_INF( "No listener available." );
            }
         }
         else
         {
            DIA_TR_INF( "Get Status by DTC failed, inform  listener" );

            if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
            {
               pListener->vOnError( retCodeGetStatusByDTC );
            }
         }
      }
      else
      {
         DIA_TR_INF( "Get Snapshot Data by DTC failed ,inform  listener" );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
         {
            pListener->vOnError( retCodeGetSnapshotRecord );
         }
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::getExtendedDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcExtDataRecordNumber )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor = std::make_shared<ukernel::FunctorThreeArgsNoReturnValue<DemEngine, uint16_t, uint32_t, uint8_t>>(
      this, &DemEngine::handleGetExtendedDataByDTCNumber, f_memID, f_dtcMaskRecord, f_dtcExtDataRecordNumber
      );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_GET_EXT_DATA_BY_DTC_RECORD_NO", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleGetExtendedDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcExtDataRecordNumber )
{
   DIA_TR_SCOPE();

   IDemListener*       pListener { nullptr };
   EventMemoryManager* pMemManager { getInstanceOfEventMemoryManager() };
   tDiaResult          retCodeGetExtRecord { DIA_FAILED };
   tDiaResult          retCodeGetStatusByDTC { DIA_FAILED };

   if( nullptr != pMemManager )
   {
      std::vector<std::shared_ptr<ExtendedDataRecord>> extDataVector;
      uint8_t                                          status { 0x00U };

      //! \note vi81hi: currently this is disabled for production code
      // TODO: Remove feature toggle in future for testing
      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
      {
         retCodeGetExtRecord = pMemManager->processGetExtDataByDTCNumber( f_memID, f_dtcMaskRecord, f_dtcExtDataRecordNumber, extDataVector );
      } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA

      if( DIA_SUCCESS == retCodeGetExtRecord )
      {
         DIA_TR_INF( "Get Extended Data by DTC succeeded" );
         // TODO: Improve code to get the status value for DTC that is needed by the UDS response
         retCodeGetStatusByDTC = pMemManager->processGetStatusByDTC( f_memID, f_dtcMaskRecord, status );

         if( DIA_SUCCESS == retCodeGetStatusByDTC )
         {
            DIA_TR_INF( "Get Status by DTC succeeded Status: 0x%02x ", status );

            if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
            {
               DIA_TR_INF( "Inform listener" );
               pListener->vOnGetExtDataByDTCNumberResult( f_dtcMaskRecord, status, extDataVector );
            }
            else
            {
               DIA_TR_INF( "No listener available." );
            }
         }
         else
         {
            DIA_TR_INF( "Get Status by DTC failed, inform  listener" );

            if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
            {
               pListener->vOnError( retCodeGetStatusByDTC );
            }
         }
      }
      else
      {
         DIA_TR_INF( "Get Extended Data by DTC failed ,inform  listener" );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
         {
            pListener->vOnError( retCodeGetExtRecord );
         }
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::getSnapShotIdentification( uint16_t const f_memID )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor = std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, uint16_t>>(
      this, &DemEngine::handleGetSnapShotIdentification, f_memID );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_GET_SNAPSHOT_IDENTIFICATION", pFunctor ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleGetSnapShotIdentification( uint16_t const f_memID )
{
   DIA_TR_SCOPE();

   EventMemoryManager* pMemManager = getInstanceOfEventMemoryManager();

   if( nullptr != pMemManager )
   {
      std::list<IErrorLogSnapshotIdResult> snapShotDataList; // This list is filled by function processSnapShotIdentification
      tDiaResult const                     retCodeGetSnapshotRecord = pMemManager->processSnapShotIdentification( f_memID, snapShotDataList );

      IDemListener* pListener = nullptr;

      if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &pListener ) ) && ( nullptr != pListener ) )
      {
         if( DIA_SUCCESS == retCodeGetSnapshotRecord )
         {
            DIA_TR_INF( "inform listener that snapshot identification succeeded" );
            // The listener will send the snapshot identification data in the positive response message
            pListener->vOnGetSnapShotIdentificationResult( snapShotDataList );
         }
         else
         {
            DIA_TR_INF( "inform listener that snapshot identification failed" );
            pListener->vOnError( retCodeGetSnapshotRecord );
         }
      }
      else
      {
         DIA_TR_INF( "No listener available." );
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::getFDCByDTC( uint32_t f_dtc )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor = std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, uint32_t /*uint32_t DTC*/>>(
      this, &DemEngine::handleGetFDCByDTC, f_dtc                                        /*dtc*/
      );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_GET_FDC_BY_DTC", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleGetFDCByDTC( uint32_t const f_dtc )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "handleGetFDCByDTC: DTC = 0x%04x", f_dtc );

   int8_t              FDC { 0 };
   IDemListener*       pListener { nullptr };
   EventMemoryManager* pMemManager { getInstanceOfEventMemoryManager() };

   if( nullptr != pMemManager )
   {
      if( ( ukernel::queryListener<IDemListener>( &pListener ) == DIA_SUCCESS ) && ( nullptr != pListener ) )
      {
         tDiaResult result = pMemManager->processGetFDCByDTC( f_dtc, FDC );

         if( result == DIA_SUCCESS )
         {
            DIA_TR_INF( "FDC: %d", FDC );
            pListener->vOnGetFDCByDTCResult( f_dtc, FDC );
         }
         else
         {
            DIA_TR_ERR( "get FDC by DTC failed" );
         }
      }
      else
      {
         DIA_TR_INF( "No listener available." );
      }
   }
   else
   {
      DIA_TR_ERR( "handleGetFDCByDTC failed ..." );
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::getFDCByITC( uint32_t f_itc )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor = std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, uint32_t /*uint32_t ITC*/>>(
      this, &DemEngine::handleGetFDCByITC, f_itc                                        /*itc*/
      );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_GET_FDC_BY_ITC", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

void DemEngine::handleGetFDCByITC( uint32_t const f_itc )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "handleGetFDCByDTC: ITC = 0x%04x", f_itc );

   int8_t              FDC { 0 };
   IDemListener*       pListener { nullptr };
   EventMemoryManager* pMemManager { getInstanceOfEventMemoryManager() };

   if( nullptr != pMemManager )
   {
      if( ( ukernel::queryListener<IDemListener>( &pListener ) == DIA_SUCCESS ) && ( nullptr != pListener ) )
      {
         tDiaResult result = pMemManager->processGetFDCByITC( f_itc, FDC );

         if( result == DIA_SUCCESS )
         {
            DIA_TR_INF( "FDC: %d", FDC );
            pListener->vOnGetFDCByITCResult( f_itc, FDC );
         }
         else
         {
            DIA_TR_ERR( "get FDC by ITC failed" );
         }
      }
      else
      {
         DIA_TR_INF( "No listener available." );
      }
   }
   else
   {
      DIA_TR_ERR( "handleGetFDCByITC failed ..." );
   }
}

//-----------------------------------------------------------------------------

tDiaResult DemEngine::reportTestResult( std::shared_ptr<dem::TestReport> f_report_sp )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> pFunctor = std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, std::shared_ptr<dem::TestReport>>>( this, &DemEngine::handleReportTestResult, f_report_sp );

   return postMessage( std::make_shared<ukernel::Event>( "EV_DEM_REPORT_TEST_RESULT", pFunctor /*,0*/ ) );
}

//-----------------------------------------------------------------------------

// TODO: mrd6hi should we add a return code?
void DemEngine::handleReportTestResult( std::shared_ptr<dem::TestReport> f_report_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == f_report_sp )
   {
      return;
   }

   DIA_TR_INF( "##### RECEIVED TEST REPORT: ITC = 0x%04x, RESULT = %d", f_report_sp->getITC(), f_report_sp->getStatus() ); //itc,testResult);

   IDemListener* pListener { nullptr };

   EventMemoryManager* pMemManager { getInstanceOfEventMemoryManager() };

   if( nullptr != pMemManager )
   {
      if( ( ukernel::queryListener<IDemListener>( &pListener ) == DIA_SUCCESS ) && ( nullptr != pListener ) )
      {
         pListener->vOnEventReportProcessed( pMemManager->processTestReport( f_report_sp ) );
      }
   }
}

//-----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
