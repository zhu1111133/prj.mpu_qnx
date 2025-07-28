/*!
 * \file
 *
 * \brief      Extended Data Collection Strategy -- concrete implementation VRTE
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    src
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers
#include <memory>
#include <list>
#include <queue>          // std::queue
#include <limits>

// project headers  
#include <dia_DemExtendedDataCollectionStrategyVRTE.h>
#include "dia_DemExtendedDataRecord.h"
#include "dia_DemEventRecord.h"
#include "dia_Message.h"
#include "dia_MessageBuffer.h"
#include "dia_MessageBufferUDS.h"
#include <dia_EngineUds.h>
#include <dia_Event.h>
#include "udd_IDriver.h"
#include <dia_utilities.h>
#include <dia_IDem.h>
#include <dia_InterfaceManager.h>

#include <dia_MicroCore.h>
#include <dia_defsUds.h>
#include <dia_DemFeatureToggle.h>

#include <dia_EngineManager.h>
#include <dia_Engine.h>
#include <dia_EngineServer.h>
#include <dia_EngineServerConfiguration.h>
#include <dia_LookupKey.h>
#include <dia_ServiceAccessInfo.h>


namespace dia {

namespace dem {

bool                                                                                      ExtendedDataCollectionStrategyVRTE::m_SetupIsDone { false };
bool                                                                                      ExtendedDataCollectionStrategyVRTE::m_Processing { false };
std::queue<std::pair<EventRecord const&, std::list<std::shared_ptr<ExtendedDataRecord>>>> ExtendedDataCollectionStrategyVRTE::m_Queue {};
std::list<std::shared_ptr<ExtendedDataRecord>>::iterator                                  m_ExtendedDataRecordIt;


// ----------------------------------------------------------------------------

ExtendedDataCollectionStrategyVRTE* getInstanceOfExtendedDataCollectionStrategyVRTE()
{
   DIA_TR_SCOPE();

   return ExtendedDataCollectionStrategyVRTE::getInstance();
}

// ------------------------------------------------------------------

void releaseInstanceOfExtendedDataCollectionStrategyVRTE()
{
   DIA_TR_SCOPE();

   return ExtendedDataCollectionStrategyVRTE::deleteInstance();
}

// ----------------------------------------------------------------------------

ExtendedDataCollectionStrategyVRTE::ExtendedDataCollectionStrategyVRTE()
   : ukernel::Object(),
     ExtendedDataCollectionStrategy( "ExtendedDataCollectionStrategyVRTE" ),
     Singleton_ExtData<ExtendedDataCollectionStrategyVRTE>()
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------

ExtendedDataCollectionStrategyVRTE::~ExtendedDataCollectionStrategyVRTE()
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      this->tearDown();
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA
}

// ----------------------------------------------------------------------------

tDiaResult ExtendedDataCollectionStrategyVRTE::setup()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      if( !m_SetupIsDone )
      {
         m_SetupIsDone = true;
      }
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult ExtendedDataCollectionStrategyVRTE::tearDown()
{
   DIA_TR_SCOPE();

   m_SetupIsDone = false;
   m_Processing  = false;

   std::queue<std::pair<EventRecord const&, std::list<std::shared_ptr<ExtendedDataRecord>>>> emptyQueue;

   std::swap( m_Queue, emptyQueue );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

void ExtendedDataCollectionStrategyVRTE::onReadExtDataRecResponse( engine::MessageBuffer const* const f_pMsgBuffer )
{
   DIA_TR_SCOPE();

   if( nullptr == f_pMsgBuffer )
   {
      DIA_TR_WRN( "f_pMsgBuffer is a nullptr." );

      return;
   }

   // SID (1 byte) + EDRN (1 Byte)
   constexpr uint32_t HEADER_SIZE { 2U };

   if( dia::dem::FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      if( !m_Queue.empty() )
      {
         std::pair<EventRecord const&, std::list<std::shared_ptr<ExtendedDataRecord>>> queueElement { m_Queue.front() };

         DIA_TR_INF( "queueElement.second size = %u", queueElement.second.size() );

         if( ( ( m_Queue.front() ).second.end() != m_ExtendedDataRecordIt ) && ( nullptr != *m_ExtendedDataRecordIt ) )
         {
            // write data back into extended records
            DIA_TR_INF( "write data back into extended record number %d", ( *m_ExtendedDataRecordIt )->getExtendedRecordNumber() );

            if( !( ( *m_ExtendedDataRecordIt )->m_ExtendedDataRepo.empty() ) )
            {
               auto& item { ( *m_ExtendedDataRecordIt )->m_ExtendedDataRepo[0] };

               if( nullptr != item )
               {
                  if( static_cast<uint32_t>( f_pMsgBuffer->u32GetDataLength() ) > HEADER_SIZE )
                  {
                     // skip first 2 bytes
                     for( uint32_t j { HEADER_SIZE }; j < f_pMsgBuffer->u32GetDataLength(); ++j )
                     {
                        item->m_Data.push_back( f_pMsgBuffer->getDataU8( j ) );
                     }
                  }
               }
               else
               {
                  DIA_TR_WRN( "m_ExtendedDataRepo returns nullptr" );
               }
            }
            else
            {
               DIA_TR_INF( "m_ExtendedDataRepo is empty." );
            }
         }
         else
         {
            DIA_TR_INF( "*m_ExtendedDataRecordIt is a nullptr." );
         }

         ++m_ExtendedDataRecordIt;

         if( ( m_Queue.front() ).second.end() == m_ExtendedDataRecordIt )
         {
            m_Queue.pop();
            DIA_TR_INF( "%u elements are left over in the Queue.", m_Queue.size() );

            m_ExtendedDataRecordIt = ( m_Queue.front() ).second.begin();
         }

         if( 0U == m_Queue.size() )
         {
            // set processing to stopped
            m_Processing = false;
         }

         // re-check if elements are left over in the queue
         dia::IDem* pInterface { nullptr };

         // query DEM interface and call method to process Queue
         if( ( ukernel::queryInterface<dia::IDem>( &pInterface ) == DIA_SUCCESS ) && ( nullptr != pInterface ) )
         {
            auto tmpObj { getInstanceOfExtendedDataCollectionStrategyVRTE() };

            if( nullptr != tmpObj )
            {
               DIA_TR_INF( "Pushing to Queue." );
               auto pEvent { std::make_shared<ukernel::Event>(
                                std::string( "EV_EXTENDED_DATA_COLLECTION" ),
                                [tmpObj]
                        {
                           tmpObj->handleQueue();
                        }
                                ) };

               (void) pInterface->postMessage( pEvent );
            }
            else
            {
               DIA_TR_WRN( "getInstanceOfExtendedDataCollectionStrategyVRTE() delivered nullptr." );
            }
         }
      }
      else
      {
         DIA_TR_WRN( "m_Queue is empty!" );
      }
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA

   return;
}

// ----------------------------------------------------------------------------

tDiaResult ExtendedDataCollectionStrategyVRTE::collectExtendedData( EventRecord const& f_EventRecord, std::list<std::shared_ptr<ExtendedDataRecord>>& f_pRecords )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      if( m_SetupIsDone )
      {
         m_Queue.push( { f_EventRecord, f_pRecords } );

         DIA_TR_INF( "%u ExtendedDataRecord elements are in the Queue.", m_Queue.size() );

         if( false == m_Processing )
         {
            m_ExtendedDataRecordIt = ( m_Queue.front() ).second.begin();
            DIA_TR_INF( "calling handleQueue" );
            retCode = this->handleQueue();
         }
      }
      else
      {
         DIA_TR_WRN( "ExtendedData Collection strategy is not setup correctly." );
      }
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult ExtendedDataCollectionStrategyVRTE::handleQueue()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_NOT_AVAILABLE };

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      if( !m_Queue.empty() )
      {
         DIA_TR_INF( "ExtendedDataCollection m_Queue.size == %u", m_Queue.size() );

         auto queueElement { m_Queue.front() };
         DIA_TR_INF( "ExtendedDataCollection queueElement.second.size == %u", queueElement.second.size() );

         if( queueElement.second.empty() )
         {
            DIA_TR_INF( "Records vector is empty." );

            return DIA_FAILED;
         }

         if( nullptr != *m_ExtendedDataRecordIt )
         {
            m_Processing = true;

            DIA_TR_INF( "Create internal request to read a single ExtendedDataRecordNumber." );

            uint8_t txBuffer[2] = { engine::defsUds::DIA_C_U8_UDS_SID_READEXTDATARECBYELEM, ( *m_ExtendedDataRecordIt )->getExtendedRecordNumber() };

            dia::engine::MessageBufferUDS* pMsgBuffer = new dia::engine::MessageBufferUDS(
               &txBuffer[0],
               uint16_t( sizeof( txBuffer ) ),
               ExtendedDataCollectionStrategyVRTE::onReadExtDataRecResponse,
               dia::engine::MessageBuffer::holds_request,
               tCookieType( this ),
               true,
               true );

            if( nullptr == pMsgBuffer )
            {
               DIA_TR_ERR( "Out of memory !!" );
            }
            else
            {
               auto               engineMgr_p = engine::getInstanceOfEngineManager();
               engine::EngineUds* engineUds_p { nullptr };

               if( nullptr != engineMgr_p )
               {
                  engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p );
               }
               else
               {
                  DIA_TR_WRN( "engineMgr_p is nullptr." );
               }

               if( nullptr != engineUds_p )
               {
                  engineUds_p->vEmit( new dia::engine::EventReqRx( pMsgBuffer ) );
                  retCode = DIA_SUCCESS;
               }
               else
               {
                  DIA_TR_ERR( "Failed: queryEngineUdsServer()" );
               }
            }
         }
         else
         {
            DIA_TR_ERR( "*m_ExtendedDataRecordIt null pointer check failed. This should not happen." );
         }
      }
      else
      {
         DIA_TR_WRN( "Skipped without processing: m_Processing == %s and Queue empty == ", m_Processing ? "True" : "False",
                     m_Queue.empty() ? "True" : "False" );
      }
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA

   return retCode;
}

// ----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
