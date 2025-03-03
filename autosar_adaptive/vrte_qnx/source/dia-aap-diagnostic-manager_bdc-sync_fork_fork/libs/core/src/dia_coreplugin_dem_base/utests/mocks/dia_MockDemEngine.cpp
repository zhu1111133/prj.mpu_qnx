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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers
#include <limits.h>

// 3rd library headers

// project headers
#include <dia_Event.h>
#include <dia_InterfaceManager.h>

#include "dia_MockDemEventMemoryManager.h"
#include "dia_MockDemEngine.h"
#include "dia_DemEngine.h"
#include "dia_IDemListener.h"
#include "dia_DemEventMemoryManager.h"


namespace dia {

namespace dem {

MockDemEngine::MockDemEngine( const std::string f_name, DemEngineManager* f_mgr_p )
   : DemEngine( f_name, f_mgr_p )
{
}

// ------------------------------------------------------------------

void MockDemEngine::mock_handleGetStatusByDTC( uint16_t f_memID, uint32_t f_dtc )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "mock_handleGetStatusByDTC f_memID: %d dtc: 0x%04x ", f_memID, f_dtc );
   uint8_t                    resultStatus { 0 };
   IDemListener*              listener_p { nullptr };
   MockDemEventMemoryManager* memManager_p { MockDemEventMemoryManager::getInstance() };

   if( nullptr != memManager_p )
   {
      if( DIA_SUCCESS == memManager_p->processGetStatusByDTC( f_memID, f_dtc, resultStatus ) )
      {
         if( ( ukernel::queryListener<IDemListener>( &listener_p ) == DIA_SUCCESS ) && ( nullptr != listener_p ) )
         {
            DIA_TR_INF( "Inform listener about Status" );
            (void) listener_p->vOnGetStatusByDTCResult( f_memID, f_dtc, resultStatus );
         }
         else
         {
            DIA_TR_INF( "No listener available." );
         }
      }
      else
      {
         DIA_TR_INF( "Read status of DTC failed" );
      }
   }
   else
   {
      DIA_TR_INF( "nullptr memManager_p" );
   }

   UTreleaseInstanceOfEventMemoryManager();
   memManager_p                                = nullptr;
   MockDemEventMemoryManager::useMockSingleton = false;
}

void MockDemEngine::mock_handleGetStatusByITC( uint16_t f_memID, uint32_t f_itc )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "mock_handleGetStatusByITC f_memID: %d itc: 0x%04x ", f_memID, f_itc );
   uint8_t                    resultStatus { 0 };
   IDemListener*              listener_p { nullptr };
   MockDemEventMemoryManager* memManager_p { MockDemEventMemoryManager::getInstance() };

   if( nullptr != memManager_p )
   {
      if( DIA_SUCCESS == memManager_p->processGetStatusByITC( f_memID, f_itc, resultStatus ) )
      {
         if( ( ukernel::queryListener<IDemListener>( &listener_p ) == DIA_SUCCESS ) && ( nullptr != listener_p ) )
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
         DIA_TR_INF( "Read status of ITC failed" );
      }
   }
   else
   {
      DIA_TR_INF( "nullptr memManager_p" );
   }

   UTreleaseInstanceOfEventMemoryManager();
   memManager_p                                = nullptr;
   MockDemEventMemoryManager::useMockSingleton = false;
}

void MockDemEngine::mock_handleGetNumberOfDTCByStatusMask( uint16_t const f_memID, uint8_t const f_statusMask )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "mock_handleGetNumberOfDTCByStatusMask f_memID: %u status:%u ", f_memID, f_statusMask );
   uint32_t                   numberOfDTC { 0U };
   IDemListener*              listener_p { nullptr };
   MockDemEventMemoryManager* memManager_p { MockDemEventMemoryManager::getInstance() };

   if( nullptr != memManager_p )
   {
      if( DIA_SUCCESS == memManager_p->processGetNumberOfDTCByStatusMask( f_memID, f_statusMask, numberOfDTC ) )
      {
         if( ( ukernel::queryListener<IDemListener>( &listener_p ) == DIA_SUCCESS ) && ( nullptr != listener_p ) )
         {
            DIA_TR_INF( "Inform listener about number of DTCs by Status" );
            (void) listener_p->vOnGetNumberOfDTCByStatusMaskResult( f_statusMask, numberOfDTC );
         }
         else
         {
            DIA_TR_INF( "No listener available." );
         }
      }
      else
      {
         DIA_TR_INF( "Get number of DTCs by statusMask failed" );

         if( DIA_SUCCESS == ( ukernel::queryListener<IDemListener>( &listener_p ) ) && ( nullptr != listener_p ) )
         {
            (void) listener_p->vOnError( DIA_FAILED );
         }
      }
   }
   else
   {
      DIA_TR_INF( "nullptr memManager_p" );
   }

   UTreleaseInstanceOfEventMemoryManager();
   memManager_p                                = nullptr;
   MockDemEventMemoryManager::useMockSingleton = false;
}

void MockDemEngine::call_handleGetNumberOfDTCByStatusMask( uint16_t const f_memID, uint8_t const f_statusMask )
{
   DIA_TR_SCOPE();
   handleGetNumberOfDTCByStatusMask( f_memID, f_statusMask );
}

void MockDemEngine::mock_handleGetSnapShotDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "mock_handleGetSnapShotDataByDTCNumber f_memID: %u dtc: %u recNo: %u ", f_memID, f_dtcMaskRecord, f_dtcSnapshotRecordNumber );
   IDemListener*                                    listener_p { nullptr };
   MockDemEventMemoryManager*                       memManager_p { MockDemEventMemoryManager::getInstance() };
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataVector;
   uint8_t                                          status { 0x00U };

   if( nullptr != memManager_p )
   {
      if( DIA_SUCCESS == memManager_p->processGetSnapShotDataByDTCNumber( f_memID, f_dtcMaskRecord, f_dtcSnapshotRecordNumber, snapShotDataVector ) )
      {
         if( DIA_SUCCESS == memManager_p->processGetStatusByDTC( f_memID, f_dtcMaskRecord, status ) )
         {
            if( ( ukernel::queryListener<IDemListener>( &listener_p ) == DIA_SUCCESS ) && ( nullptr != listener_p ) )
            {
               DIA_TR_INF( "Inform listener about number of DTCs by Status" );
               (void) listener_p->vOnGetSnapShotDataByDTCNumberResult( f_memID, f_dtcMaskRecord, status, snapShotDataVector );
            }
            else
            {
               DIA_TR_INF( "No listener available." );
            }
         }
         else
         {
            DIA_TR_INF( "Get Status by DTC failed ", status );
         }
      }
      else
      {
         DIA_TR_INF( "Get Snapshot Data by DTC failed" );
      }
      UTreleaseInstanceOfEventMemoryManager();
      memManager_p = nullptr;
   }
   else
   {
      DIA_TR_INF( "nullptr memManager_p" );
   }

   MockDemEventMemoryManager::useMockSingleton = false;
}

void MockDemEngine::mock_handleGetExtendedDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_extDataRecordNumber )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "mock_handleGetExtendedDataByDTCNumber f_memID: %u dtc: %u recNo: %u ", f_memID, f_dtcMaskRecord, f_extDataRecordNumber );
   IDemListener*                                    listener_p { nullptr };
   MockDemEventMemoryManager*                       memManager_p { MockDemEventMemoryManager::getInstance() };
   std::vector<std::shared_ptr<ExtendedDataRecord>> extendedDataVector;
   uint8_t                                          status { 0x00U };

   if( nullptr != memManager_p )
   {
      if( DIA_SUCCESS == memManager_p->processGetExtDataByDTCNumber( f_memID, f_dtcMaskRecord, f_extDataRecordNumber, extendedDataVector ) )
      {
         if( DIA_SUCCESS == memManager_p->processGetStatusByDTC( f_memID, f_dtcMaskRecord, status ) )
         {
            if( ( ukernel::queryListener<IDemListener>( &listener_p ) == DIA_SUCCESS ) && ( nullptr != listener_p ) )
            {
               DIA_TR_INF( "Inform listener about number of DTCs by Status" );
               (void) listener_p->vOnGetExtDataByDTCNumberResult( f_dtcMaskRecord, status, extendedDataVector );
            }
            else
            {
               DIA_TR_INF( "No listener available." );
            }
         }
         else
         {
            DIA_TR_INF( "Get Status by DTC failed ", status );
         }
      }
      else
      {
         DIA_TR_INF( "Get Extended Data by DTC failed" );
      }
      UTreleaseInstanceOfEventMemoryManager();
      memManager_p = nullptr;
   }
   else
   {
      DIA_TR_INF( "nullptr memManager_p" );
   }

   MockDemEventMemoryManager::useMockSingleton = false;
}

void MockDemEngine::mock_handleGetFDCByDTC( uint32_t f_dtc )
{
   DIA_TR_SCOPE();
   int8_t              FDC { 0 };
   IDemListener*       listener_p { nullptr };
   EventMemoryManager* memManager_p { nullptr };

   MockDemEventMemoryManager::useMockSingleton = true;
   memManager_p                                = UTgetInstanceOfEventMemoryManager();

   if( nullptr != memManager_p )
   {
      if( ( ukernel::queryListener<IDemListener>( &listener_p ) == DIA_SUCCESS ) && ( nullptr != listener_p ) )
      {
         tDiaResult result = memManager_p->processGetFDCByDTC( f_dtc, FDC );

         if( result == DIA_SUCCESS )
         {
            DIA_TR_INF( "FDC: %d", FDC );
            listener_p->vOnGetFDCByDTCResult( f_dtc, FDC );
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

   UTreleaseInstanceOfEventMemoryManager();
   memManager_p                                = nullptr;
   MockDemEventMemoryManager::useMockSingleton = false;
}

// ------------------------------------------------------------------

void MockDemEngine::mock_handleGetFDCByITC( uint32_t f_itc )
{
   DIA_TR_SCOPE();
   int8_t              FDC { 0 };
   IDemListener*       listener_p { nullptr };
   EventMemoryManager* memManager_p { nullptr };

   MockDemEventMemoryManager::useMockSingleton = true;
   memManager_p                                = UTgetInstanceOfEventMemoryManager();

   if( nullptr != memManager_p )
   {
      if( ( ukernel::queryListener<IDemListener>( &listener_p ) == DIA_SUCCESS ) && ( nullptr != listener_p ) )
      {
         tDiaResult result = memManager_p->processGetFDCByITC( f_itc, FDC );

         if( result == DIA_SUCCESS )
         {
            DIA_TR_INF( "FDC: %d", FDC );
            listener_p->vOnGetFDCByITCResult( f_itc, FDC );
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

   UTreleaseInstanceOfEventMemoryManager();
   memManager_p                                = nullptr;
   MockDemEventMemoryManager::useMockSingleton = false;
}

// ------------------------------------------------------------------

} // namespace dem

} // namespace dia
