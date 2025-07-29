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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

// ------------------------------------------------------------------------------------------------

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

// ------------------------------------------------------------------------------------------------

DemEngine::~DemEngine()
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::shutdown() const
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::tearDown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------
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
////*******This part of code has been commented out as a part of solving [DIA] SCA CERT ENV33-C *********//

// tDiaResult DemEngine::executeSystemCommand( std::string const& f_cmdString )
// {
//    DIA_TR_SCOPE();
//    if( f_cmdString.empty() )
//    {
//       return DIA_E_EMPTY_STRING;
//    }
//    DIA_TR_INF( "  +--> Executing command '%s'", f_cmdString.c_str() );
//    int resultCode = system( f_cmdString.c_str() );
//    if( WIFSIGNALED( resultCode ) && ( ( WTERMSIG( resultCode ) == SIGINT ) || ( WTERMSIG( resultCode ) == SIGQUIT ) ) )
//    {
//       DIA_TR_INF( "  +--> COMMAND EXECUTION FAILED !!!" );
//       return DIA_FAILED;
//    }
//    return DIA_SUCCESS;
// }
//-----------------------------------------------------------------------------

tDiaResult DemEngine::finalize()
{
   DIA_TR_SCOPE();

   // \todo Check if it is allowed to perform handleFinalize directly here.
   // It is necessary because otherwise the operation cycles are removed until the event will be processed.
   handleFinalize();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleFinalize()
{
   DIA_TR_SCOPE();

   IDemListener* listener_p { nullptr };

   EventMemoryManager* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr != memManager_p )
   {
      tDiaResult retCode { memManager_p->close() };
      DIA_TR_INF( "FINALIZE OF EVENT MEMORY COMPLETED WITH ERROR CODE (%u) ...", retCode );

      if( ( DIA_SUCCESS == retCode ) && ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
      {
         listener_p->vOnClose();
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postEvent( std::vector<std::shared_ptr<ukernel::Event>> f_eventRepo )
{
   if( nullptr != m_engineManager_p )
   {
      return m_engineManager_p->postEvent( f_eventRepo );
   }
   else
   {
      DIA_TR_ERR( "m_engineManager_p is a nullptr" );

      return DIA_E_ERROR;
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postEvent( std::shared_ptr<ukernel::Event> f_msg_sp )
{
   if( ( nullptr != m_engineManager_p ) && ( nullptr != f_msg_sp ) )
   {
      return m_engineManager_p->postEvent( f_msg_sp );
   }
   else
   {
      DIA_TR_ERR( "m_engineManager_p is a nullptr" );

      return DIA_E_ERROR;
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::clearDTC( std::vector<uint16_t> const& f_memIds, uint32_t const f_groupOfDtc )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> clearFunctor_sp {
      std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<DemEngine, std::vector<uint16_t> const, uint32_t>>( this, &DemEngine::handleClearDTC, f_memIds, f_groupOfDtc ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_CLEAR_DTC", clearFunctor_sp /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleClearDTC( std::vector<uint16_t> const f_memIds, uint32_t const f_groupOfDtc )
{
   DIA_TR_SCOPE();

   EventMemoryManager* memManager_p { getInstanceOfEventMemoryManager() };

   if( ( nullptr != memManager_p ) && ( !f_memIds.empty() ) )
   {
      tDiaResult overallErrorCode { DIA_SUCCESS };

      for( auto const& memId : f_memIds )
      {
         tDiaResult currentErrorCode { memManager_p->processClearRequest( memId, f_groupOfDtc ) };

         if( DIA_SUCCESS == currentErrorCode )
         {
            // Note that it is important that persistDataByMemoryId, respectively persistDataByUID calls save() function with second parameter
            // (f_ForceMode==true). This is currently the case in PersistenceManager and must not be changed.
            currentErrorCode = memManager_p->persistDataByMemoryId( memId );

            if( DIA_SUCCESS == currentErrorCode )
            {
               DIA_TR_INF( "CLEARING OF EVENT MEMORY for memId %d SUCCEEDED", memId );
            }
            else
            {
               DIA_TR_INF( "CLEARING OF EVENT MEMORY FAILED for memId %d in persistDataByMemoryId with errorCode 0x%x", memId, currentErrorCode );
            }
         }
         else
         {
            DIA_TR_INF( "CLEARING OF EVENT MEMORY FAILED for memId %d in processClearRequest with errorCode 0x%x", memId, currentErrorCode );
         }

         if( DIA_SUCCESS != currentErrorCode )
         {
            if( DIA_SUCCESS == overallErrorCode )
            {
               // If this is the first memId for which storing fails, we set the received error
               overallErrorCode = currentErrorCode;
            }
            else if( overallErrorCode != currentErrorCode )
            {
               // If we already had a memId for which storing failed before, but this memId had a different error than the current error,
               // we set the overall error to the most general value DIA_FAILED, because we cannot provide useful information to outside then.
               overallErrorCode = DIA_FAILED;
            }
         }
      }

      IDemListener* listener_p { nullptr };

      if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
      {
         if( DIA_SUCCESS == overallErrorCode )
         {
            listener_p->vOnClearResult();
         }
         else
         {
            listener_p->vOnClearError( overallErrorCode );
         }
      }
      else
      {
         DIA_TR_WRN( "queryListener failed! Result cannot be communicated to outside." );
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postControlDtcSetting( uint8_t f_controlType, std::vector<uint32_t> /*vecOptionRecords*/ )
{
   DIA_TR_SCOPE();

   //vi81hi: The handling of OptionRecords is not available, should be extended in case specific DTC have to enabled or disabled
   std::shared_ptr<ukernel::Functor> functor_p { std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, uint8_t>>(
                                                    this, &DemEngine::handleControlDTCSetting, f_controlType
                                                    ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_CONTROL_DTC", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleControlDTCSetting( uint8_t f_controlType )
{
   DIA_TR_SCOPE();

   IDemListener* listener_p { nullptr };

   EventMemoryManager* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr != memManager_p )
   {
      if( DIA_SUCCESS == memManager_p->processControlDTCSettingRequest( f_controlType ) )
      {
         DIA_TR_INF( "CONTROL DTC SETTING SUCCEEDED ..." );

         if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            listener_p->vOnControlDTCSettingResult( f_controlType );
         }
      }
      else
      {
         DIA_TR_INF( "CONTROL DTC SETTING FAILED ..." );
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postGetStatusByDtc( uint16_t const f_memId, uint32_t const f_dtc )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p {
      std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<DemEngine, uint16_t, uint32_t>>( this, &DemEngine::handleGetStatusByDTC, f_memId, f_dtc ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_GET_STATUS_BY_DTC", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleGetStatusByDTC( uint16_t const f_memId, uint32_t const f_dtc )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "handleGetStatusByDTC: Requested DTC = 0x%04x", f_dtc );

   uint8_t             resultStatus { 0U };
   IDemListener*       listener_p { nullptr };
   EventMemoryManager* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr != memManager_p )
   {
      if( DIA_SUCCESS == memManager_p->processGetStatusByDTC( f_memId, f_dtc, resultStatus ) )
      {
         DIA_TR_INF( "Get STatus by DTC succeeded Status:0x%02x ", resultStatus );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            DIA_TR_INF( "Inform listener about Status" );
            (void) listener_p->vOnGetStatusByDTCResult( f_memId, f_dtc, resultStatus );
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

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postGetStatusByItc( uint16_t const f_memId, uint32_t const f_itc )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p {
      std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<DemEngine, uint16_t, uint32_t>>( this, &DemEngine::handleGetStatusByITC, f_memId, f_itc ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_GET_STATUS_BY_ITC", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleGetStatusByITC( uint16_t const f_memId, uint32_t const f_itc )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "handleGetStatusByITC: Requested ITC = 0x%04x", f_itc );

   uint8_t             resultStatus { 0U };
   IDemListener*       listener_p { nullptr };
   EventMemoryManager* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr != memManager_p )
   {
      if( DIA_SUCCESS == memManager_p->processGetStatusByITC( f_memId, f_itc, resultStatus ) )
      {
         DIA_TR_INF( "Get Status by ITC succeeded Status:0x%02x ", resultStatus );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            DIA_TR_INF( "Inform listener about Status" );
            (void) listener_p->vOnGetStatusByITCResult( f_itc, resultStatus );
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

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postReadSupportedDtc( uint16_t const f_memId )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p { std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, uint16_t>>(
                                                    this, &DemEngine::handleReadSupportedDTC, f_memId ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_READ_SUPPORTED_DTC", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleReadSupportedDTC( uint16_t const f_memId )
{
   DIA_TR_SCOPE();

   IDemListener* listener_p { nullptr };
   tDiaResult    retCodeReadSupportedDTCRequest { DIA_FAILED };

   EventMemoryManager* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr != memManager_p )
   {
      std::list<ReadResult> resultList;
      retCodeReadSupportedDTCRequest = memManager_p->processReadSupportedDTCRequest( f_memId, resultList );

      if( DIA_SUCCESS == retCodeReadSupportedDTCRequest )
      {
         DIA_TR_INF( "READING SUPPORTED DTCS SUCCEEDED ..." );

         if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            uint8_t const DTCStatusAvailabilityMask { memManager_p->getDTCStatusAvailabilityMask( f_memId ) };

            DIA_TR_INF( "Inform listener with DTCStatusAvailabilityMask = 0x%02x", DTCStatusAvailabilityMask );
            listener_p->vOnReadSupportedDTCResult( DTCStatusAvailabilityMask, resultList );
         }
         else
         {
            DIA_TR_INF( "No listener available." );
         }
      }
      else
      {
         DIA_TR_INF( "READING SUPPORTED DTCS FAILED ..." );

         if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            listener_p->vOnError( retCodeReadSupportedDTCRequest );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postReadDTCFaultDetectionCounter( uint16_t const f_memId )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p { std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, uint16_t>>(
                                                    this, &DemEngine::handleReadDTCFaultDetectionCounter, f_memId ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_READ_DTC_FAULT_DETECTION_COUNTER", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleReadDTCFaultDetectionCounter( uint16_t const f_memId )
{
   DIA_TR_SCOPE();

   EventMemoryManager* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr == memManager_p )
   {
      DIA_TR_ERR( "memManager_p is nullptr" );

      return;
   }

   IDemListener* listener_p { nullptr };

   if( ( DIA_SUCCESS != ukernel::queryListener<IDemListener>( &listener_p ) ) || ( nullptr == listener_p ) )
   {
      DIA_TR_INF( "No Dem listener available." );

      return;
   }

   std::list<ReadResult> resultList {};
   tDiaResult            retCode { memManager_p->processReadDTCFaultDetectionCounter( f_memId, resultList ) };

   DIA_TR_INF( "Read DTC Fault Detection Counter completed, retCode: %d", retCode );

   if( DIA_SUCCESS == retCode )
   {
      listener_p->vOnReadDTCFaultDetectionCounterResult( resultList );
   }
   else
   {
      listener_p->vOnError( retCode );
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postReadDtcByStatusMask( uint16_t const f_memId, uint8_t const f_statusMask )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p { std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<DemEngine, uint16_t, uint8_t>>(
                                                    this, &DemEngine::handleReadDTCbyStatusMask, f_memId, f_statusMask ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_READ_DTC", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleReadDTCbyStatusMask( uint16_t const f_memId, uint8_t const f_statusMask )
{
   DIA_TR_SCOPE();

   IDemListener* listener_p { nullptr };
   tDiaResult    retCodeReadRequest { DIA_FAILED };

   EventMemoryManager const* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr != memManager_p )
   {
      std::list<ReadResult> resultList;
      retCodeReadRequest = memManager_p->processReadRequest( f_memId, f_statusMask, resultList );

      if( DIA_SUCCESS == retCodeReadRequest )
      {
         DIA_TR_INF( "READING DTCS BY STATUS MASK SUCCEEDED ..." );

         if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            uint8_t const DTCStatusAvailabilityMask { memManager_p->getDTCStatusAvailabilityMask( f_memId ) };

            DIA_TR_INF( "Inform listener with DTCStatusAvailabilityMask = 0x%02x", DTCStatusAvailabilityMask );
            listener_p->vOnReadDTCbyStatusMaskResult( f_memId, DTCStatusAvailabilityMask, resultList );
         }
         else
         {
            DIA_TR_INF( "No listener available." );
         }
      }
      else
      {
         DIA_TR_INF( "READING DTCS BY STATUS MASK FAILED ..." );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            listener_p->vOnError( retCodeReadRequest );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postReadNoOfDtcByStatusMask( uint16_t const f_memId, uint8_t const f_statusMask )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p { std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<DemEngine, uint16_t, uint8_t>>(
                                                    this, &DemEngine::handleGetNumberOfDTCByStatusMask, f_memId, f_statusMask ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_READ_NO_OF_DTC_BY_STATUS_MASK", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleGetNumberOfDTCByStatusMask( uint16_t const f_memId, uint8_t const f_statusMask )
{
   DIA_TR_SCOPE();

   IDemListener* listener_p { nullptr };
   tDiaResult    retCodeGetNumOfDTC { DIA_FAILED };

   EventMemoryManager* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr != memManager_p )
   {
      uint32_t numberOfDTC { 0U };
      retCodeGetNumOfDTC = memManager_p->processGetNumberOfDTCByStatusMask( f_memId, f_statusMask, numberOfDTC );

      if( DIA_SUCCESS == retCodeGetNumOfDTC )
      {
         DIA_TR_INF( "Get number of DTC by status mask succeeded..." );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            uint8_t const DTCStatusAvailabilityMask { memManager_p->getDTCStatusAvailabilityMask( f_memId ) };

            DIA_TR_INF( "Inform listener with DTCStatusAvailabilityMask = 0x%02x", DTCStatusAvailabilityMask );
            listener_p->vOnGetNumberOfDTCByStatusMaskResult( DTCStatusAvailabilityMask, numberOfDTC );
         }
         else
         {
            DIA_TR_INF( "No listener available." );
         }
      }
      else
      {
         DIA_TR_INF( "Get number of DTC by status mask failed, inform listener" );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            listener_p->vOnError( retCodeGetNumOfDTC );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postGetSnapShotDataByDtcNumber( uint16_t const f_memId, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p { std::make_shared<ukernel::FunctorThreeArgsNoReturnValue<DemEngine, uint16_t, uint32_t, uint8_t>>(
                                                    this, &DemEngine::handleGetSnapShotDataByDTCNumber, f_memId, f_dtcMaskRecord, f_dtcSnapshotRecordNumber ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_GET_SNAPSHOT_BY_DTC_RECORD_NO", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleGetSnapShotDataByDTCNumber( uint16_t const f_memId, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber )
{
   DIA_TR_SCOPE();
   IDemListener*             listener_p { nullptr };
   EventMemoryManager const* memManager_p { getInstanceOfEventMemoryManager() };
   tDiaResult                retCodeGetSnapshotRecord { DIA_FAILED };
   tDiaResult                retCodeGetStatusByDTC { DIA_FAILED };

   if( nullptr != memManager_p )
   {
      std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataVector;
      uint8_t                                          status { 0x00U };
      retCodeGetSnapshotRecord = memManager_p->processGetSnapShotDataByDTCNumber( f_memId, f_dtcMaskRecord, f_dtcSnapshotRecordNumber, snapShotDataVector );

      if( DIA_SUCCESS == retCodeGetSnapshotRecord )
      {
         DIA_TR_INF( "Get Snapshot Data by DTC succeeded" );
         // TODO: Improve code to get the status value for DTC that is needed by the UDS response
         retCodeGetStatusByDTC = memManager_p->processGetStatusByDTC( f_memId, f_dtcMaskRecord, status );

         if( DIA_SUCCESS == retCodeGetStatusByDTC )
         {
            DIA_TR_INF( "Get Status by DTC succeeded Status: 0x%02x ", status );

            if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
            {
               DIA_TR_INF( "Inform listener" );
               listener_p->vOnGetSnapShotDataByDTCNumberResult( f_memId, f_dtcMaskRecord, status, snapShotDataVector );
            }
            else
            {
               DIA_TR_INF( "No listener available." );
            }
         }
         else
         {
            DIA_TR_INF( "Get Status by DTC failed, inform  listener" );

            if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
            {
               listener_p->vOnError( retCodeGetStatusByDTC );
            }
         }
      }
      else
      {
         DIA_TR_INF( "Get Snapshot Data by DTC failed ,inform  listener" );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            listener_p->vOnError( retCodeGetSnapshotRecord );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postGetExtendedDataByDtcNumber( uint16_t const f_memId, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcExtDataRecordNumber )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p { std::make_shared<ukernel::FunctorThreeArgsNoReturnValue<DemEngine, uint16_t, uint32_t, uint8_t>>(
                                                    this, &DemEngine::handleGetExtendedDataByDTCNumber, f_memId, f_dtcMaskRecord, f_dtcExtDataRecordNumber ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_GET_EXT_DATA_BY_DTC_RECORD_NO", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleGetExtendedDataByDTCNumber( uint16_t const f_memId, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcExtDataRecordNumber )
{
   DIA_TR_SCOPE();

   IDemListener*             listener_p { nullptr };
   EventMemoryManager const* memManager_p { getInstanceOfEventMemoryManager() };
   tDiaResult                retCodeGetExtRecord { DIA_FAILED };
   tDiaResult                retCodeGetStatusByDTC { DIA_FAILED };

   if( nullptr != memManager_p )
   {
      std::vector<std::shared_ptr<ExtendedDataRecord>> extDataVector;
      uint8_t                                          status { 0x00U };

      //! \note vi81hi: currently this is disabled for production code
      // TODO: Remove feature toggle in future for testing
      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
      {
         retCodeGetExtRecord = memManager_p->processGetExtDataByDTCNumber( f_memId, f_dtcMaskRecord, f_dtcExtDataRecordNumber, extDataVector );
      } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA

      if( DIA_SUCCESS == retCodeGetExtRecord )
      {
         DIA_TR_INF( "Get Extended Data by DTC succeeded" );
         // TODO: Improve code to get the status value for DTC that is needed by the UDS response
         retCodeGetStatusByDTC = memManager_p->processGetStatusByDTC( f_memId, f_dtcMaskRecord, status );

         if( DIA_SUCCESS == retCodeGetStatusByDTC )
         {
            DIA_TR_INF( "Get Status by DTC succeeded Status: 0x%02x ", status );

            if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
            {
               DIA_TR_INF( "Inform listener" );
               listener_p->vOnGetExtDataByDTCNumberResult( f_dtcMaskRecord, status, extDataVector );
            }
            else
            {
               DIA_TR_INF( "No listener available." );
            }
         }
         else
         {
            DIA_TR_INF( "Get Status by DTC failed, inform  listener" );

            if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
            {
               listener_p->vOnError( retCodeGetStatusByDTC );
            }
         }
      }
      else
      {
         DIA_TR_INF( "Get Extended Data by DTC failed ,inform  listener" );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            listener_p->vOnError( retCodeGetExtRecord );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postGetSnapShotIdentification( uint16_t const f_memId )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p { std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, uint16_t>>(
                                                    this, &DemEngine::handleGetSnapShotIdentification, f_memId ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_GET_SNAPSHOT_IDENTIFICATION", functor_p ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleGetSnapShotIdentification( uint16_t const f_memId )
{
   DIA_TR_SCOPE();

   EventMemoryManager const* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr != memManager_p )
   {
      std::list<IErrorLogSnapshotIdResult> snapShotDataList; // This list is filled by function processSnapShotIdentification
      tDiaResult const                     retCodeGetSnapshotRecord { memManager_p->processSnapShotIdentification( f_memId, snapShotDataList ) };

      IDemListener* listener_p { nullptr };

      if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
      {
         if( DIA_SUCCESS == retCodeGetSnapshotRecord )
         {
            DIA_TR_INF( "inform listener that snapshot identification succeeded" );
            // The listener will send the snapshot identification data in the positive response message
            listener_p->vOnGetSnapShotIdentificationResult( snapShotDataList );
         }
         else
         {
            DIA_TR_INF( "inform listener that snapshot identification failed" );
            listener_p->vOnError( retCodeGetSnapshotRecord );
         }
      }
      else
      {
         DIA_TR_INF( "No listener available." );
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postGetFdcByDtc( uint32_t f_dtc )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p { std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, uint32_t /*uint32_t DTC*/>>(
                                                    this, &DemEngine::handleGetFDCByDTC, f_dtc ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_GET_FDC_BY_DTC", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleGetFDCByDTC( uint32_t const f_dtc )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "handleGetFDCByDTC: DTC = 0x%04x", f_dtc );

   int8_t                    fdc { 0 };
   IDemListener*             listener_p { nullptr };
   EventMemoryManager const* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr != memManager_p )
   {
      if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
      {
         tDiaResult result = memManager_p->processGetFDCByDTC( f_dtc, fdc );

         if( result == DIA_SUCCESS )
         {
            DIA_TR_INF( "FDC: %d", fdc );
            listener_p->vOnGetFDCByDTCResult( f_dtc, fdc );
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

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::postGetFdcByItc( uint32_t f_itc )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p { std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, uint32_t /*uint32_t ITC*/>>(
                                                    this, &DemEngine::handleGetFDCByITC, f_itc ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_GET_FDC_BY_ITC", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::handleGetFDCByITC( uint32_t const f_itc )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "handleGetFDCByDTC: ITC = 0x%04x", f_itc );

   int8_t                    fdc { 0 };
   IDemListener*             listener_p { nullptr };
   EventMemoryManager const* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr != memManager_p )
   {
      if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
      {
         tDiaResult result { memManager_p->processGetFDCByITC( f_itc, fdc ) };

         if( DIA_SUCCESS == result )
         {
            DIA_TR_INF( "FDC: %d", fdc );
            listener_p->vOnGetFDCByITCResult( f_itc, fdc );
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

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::reportTestResult( std::shared_ptr<dem::TestReport> f_report_sp )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p { std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, std::shared_ptr<dem::TestReport>>>( this, &DemEngine::handleReportTestResult, f_report_sp ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_REPORT_TEST_RESULT", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

// TODO: mrd6hi should we add a return code?
void DemEngine::handleReportTestResult( std::shared_ptr<dem::TestReport> f_report_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == f_report_sp )
   {
      return;
   }

   DIA_TR_INF( "##### RECEIVED TEST REPORT: ITC = 0x%04x, RESULT = %d", f_report_sp->getITC(), f_report_sp->getStatus() ); //itc,testResult);

   IDemListener* listener_p { nullptr };

   EventMemoryManager* memManager_p { getInstanceOfEventMemoryManager() };

   if( nullptr != memManager_p )
   {
      if( ( DIA_SUCCESS == ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
      {
         listener_p->vOnEventReportProcessed( memManager_p->processTestReport( f_report_sp ) );
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngine::schedulePersistEventMemory( std::vector<uint16_t> const f_memIds )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Functor> functor_p {
      std::make_shared<ukernel::FunctorOneArgNoReturnValue<DemEngine, std::vector<uint16_t> const>>( this, &DemEngine::processPersistEventMemory, f_memIds ) };

   return postEvent( std::make_shared<ukernel::Event>( "EV_DEM_PERSIST_EVENT_MEMORY", functor_p /*,0*/ ) );
}

// ------------------------------------------------------------------------------------------------

void DemEngine::processPersistEventMemory( std::vector<uint16_t> const f_memIds )
{
   EventMemoryManager* memManager_p { getInstanceOfEventMemoryManager() };

   if( ( nullptr != memManager_p ) && ( !f_memIds.empty() ) )
   {
      for( auto const& memId : f_memIds )
      {
         // Note that it is important that persistDataByMemoryId, respectively persistDataByUID calls save() function with second parameter
         // (f_ForceMode==true). This is currently the case in PersistenceManager and must not be changed.
         tDiaResult currentErrorCode { memManager_p->persistDataByMemoryId( memId ) };

         if( DIA_SUCCESS == currentErrorCode )
         {
            DIA_TR_INF( "CLEARING OF EVENT MEMORY for memId %d SUCCEEDED", memId );
         }
         else
         {
            DIA_TR_INF( "CLEARING OF EVENT MEMORY FAILED for memId %d in persistDataByMemoryId with errorCode 0x%x", memId, currentErrorCode );
         }
      }
   }
}

} // namespace dem

} // namespace dia
