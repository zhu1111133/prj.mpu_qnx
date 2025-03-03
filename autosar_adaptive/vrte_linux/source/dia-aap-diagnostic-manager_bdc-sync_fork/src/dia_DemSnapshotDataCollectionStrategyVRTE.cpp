/*!
 * \file
 *
 * \brief      Snapshot Data Collection Strategy -- concrete implementation VRTE
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    src
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers
#include <limits>
#include <list>
#include <memory>
#include <queue>          // std::queue

// project headers
#include "dia_MessageBufferUDS.h"
#include "udd_IDriver.h"
#include <dia_DemSnapshotDataCollectionStrategyVRTE.h>
#include <dia_EngineUds.h>
#include <dia_Event.h>
#include <dia_IDem.h>
#include <dia_InterfaceManager.h>
#include <dia_utilities.h>

#include <dia_defsUds.h>
#include <dia_DemFeatureToggle.h>
#include <dia_MicroCore.h>

#include "aradiagd_flatcfg_generated.h"
#include <dia_ConfigurationManager.h>
#include <dia_Engine.h>
#include <dia_EngineManager.h>
#include <dia_EngineServer.h>
#include <dia_EngineServerConfiguration.h>
#include <dia_LookupKey.h>
#include <dia_ServiceAccessInfo.h>


namespace dia {

namespace dem {

size_t                                                                                    SnapshotDataCollectionStrategyVRTE::m_DidListSize { 0U };
std::unique_ptr<engine::MultipleReadDataByIDHandler>                                      SnapshotDataCollectionStrategyVRTE::m_upMultipleReadDataByIDHandler { nullptr };
bool                                                                                      SnapshotDataCollectionStrategyVRTE::m_SetupIsDone { false };
bool                                                                                      SnapshotDataCollectionStrategyVRTE::m_Processing { false };
std::queue<std::pair<EventRecord const&, std::list<std::shared_ptr<SnapshotDataRecord>>>> SnapshotDataCollectionStrategyVRTE::m_Queue {};
std::map<uint16_t, uint32_t>                                                              SnapshotDataCollectionStrategyVRTE::m_didResponseLengths {};
bool                                                                                      SnapshotDataCollectionStrategyVRTE::m_isDidLengthLoaded { false };

// ----------------------------------------------------------------------------

SnapshotDataCollectionStrategyVRTE* getInstanceOfSnapshotDataCollectionStrategyVRTE()
{
   DIA_TR_SCOPE();

   return SnapshotDataCollectionStrategyVRTE::getInstance();
}

// ------------------------------------------------------------------

void releaseInstanceOfSnapshotDataCollectionStrategyVRTE()
{
   DIA_TR_SCOPE();

   return SnapshotDataCollectionStrategyVRTE::deleteInstance();
}

// ----------------------------------------------------------------------------

SnapshotDataCollectionStrategyVRTE::SnapshotDataCollectionStrategyVRTE()
   : ukernel::Object(),
     SnapshotDataCollectionStrategy( "SnapshotDataCollectionStrategyVRTE" ),
     Singleton<SnapshotDataCollectionStrategyVRTE>()
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------

SnapshotDataCollectionStrategyVRTE::~SnapshotDataCollectionStrategyVRTE()
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      this->tearDown();
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA
}

// ----------------------------------------------------------------------------

tDiaResult SnapshotDataCollectionStrategyVRTE::setup()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   if( !m_SetupIsDone )
   {
      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
      {
         retCode = DIA_E_INVALID_POINTER;

         m_upMultipleReadDataByIDHandler = std::make_unique<engine::MultipleReadDataByIDHandler>( std::numeric_limits<uint32_t>::max() );

         if( nullptr != m_upMultipleReadDataByIDHandler )
         {
            // uCore
            ukernel::MicroCore* const pMicroCore { ukernel::getInstanceOfMicroCore() };

            if( nullptr != pMicroCore )
            {
               // Get reference to Factory
               ukernel::Factory* pFactory { pMicroCore->getFactory() };

               if( nullptr != pFactory )
               {
                  retCode = pFactory->addFactoryMethodGeneric( m_CustomResponseMethodName, SnapshotDataCollectionStrategyVRTE::onMultipleDidResponseMethod );

                  if( DIA_SUCCESS == retCode )
                  {
                     retCode = m_upMultipleReadDataByIDHandler->setCustomResponseMethod( m_CustomResponseMethodName );

                     if( DIA_SUCCESS == retCode )
                     {
                        m_SetupIsDone = true;
                     }
                     else
                     {
                        DIA_TR_WRN( "setCustomResponseMethod failed with 0x%X", retCode );
                     }
                  }
                  else
                  {
                     DIA_TR_ERR( "Call of custom response method failed with 0x%x ", retCode );
                  }
               }
               else
               {
                  DIA_TR_ERR( "pFactory is a nullptr." );
               }
            }
            else
            {
               DIA_TR_ERR( "pMicroCore is a nullptr." );
            }
         }
         else
         {
            DIA_TR_WRN( "m_upMultipleReadDataByIDHandler is a nullptr." );
         }
      } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult SnapshotDataCollectionStrategyVRTE::tearDown()
{
   DIA_TR_SCOPE();

   m_upMultipleReadDataByIDHandler.reset( nullptr );
   m_SetupIsDone                   = false;
   m_Processing                    = false;
   m_DidListSize                   = 0U;
   m_upMultipleReadDataByIDHandler = nullptr;

   std::queue<std::pair<EventRecord const&, std::list<std::shared_ptr<SnapshotDataRecord>>>> emptyQueue;

   std::swap( m_Queue, emptyQueue );

   return DIA_SUCCESS;
}

void SnapshotDataCollectionStrategyVRTE::fillPaddingValue( std::unique_ptr<SnapshotData>& f_pSnapshotData )
{
   // if we cannot get any value we will add a single 0xFFU
   uint32_t paddingSize { 1U };

   if( !m_isDidLengthLoaded )
   {
      // load lengths of all dids from all DID Sets. This is done once.
      auto retCode = loadDidLengths();

      if( DIA_SUCCESS == retCode )
      {
         m_isDidLengthLoaded = true;
      }
   }

   auto iter = m_didResponseLengths.find( f_pSnapshotData->m_DID );

   if( m_didResponseLengths.end() != iter )
   {
      paddingSize = iter->second;
   }

   DIA_TR_WRN( "Fill the missing data with the padding value 0xFF (#elements == %u)", paddingSize );

   // check if vector has data already inside
   if( 0 == f_pSnapshotData->m_Data.capacity() )
   {
      // resize and fill within a single call (old data IS NOT inside of the vector)
      f_pSnapshotData->m_Data.resize( paddingSize, 0xFFU );
   }
   else
   {
      // resize
      f_pSnapshotData->m_Data.resize( paddingSize );
      // fill within a single call (old data IS inside of the vector)
      std::fill( f_pSnapshotData->m_Data.begin(), f_pSnapshotData->m_Data.end(), 0xFFU );
   }
}

// ----------------------------------------------------------------------------

tDiaResult SnapshotDataCollectionStrategyVRTE::onMultipleDidResponseMethod( engine::MultipleReadDataByIDHandler& f_Handler, std::shared_ptr<ukernel::Message>& )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   // TODO this should be stored inside of the service beside the payload size
   constexpr uint32_t HEADER_SIZE { 3U };

   if( dia::dem::FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      if( !m_Queue.empty() )
      {
         std::pair<EventRecord const&, std::list<std::shared_ptr<SnapshotDataRecord>>> queueElement { m_Queue.front() };
         DIA_TR_INF( "queueElement second.size == %u", queueElement.second.size() );

         std::map<uint16_t, std::vector<uint8_t>> didResponseMap;

         std::list<engine::MultipleReadDataByIDHandler::DIDWorkItem*> const& workItems { f_Handler.getProcessedWorkItems() };

         if( m_DidListSize != workItems.size() )
         {
            // \TODO: how to handle request which are failing? Since we collecting the values on a Trigger like an error occurred we cannot inform
            //        anybody about this failure. Shall we store the "particullary" received values or (everything or nothing)
            DIA_TR_WRN( "MISMATCH: Number of requested DID values %u -- received number of DID values %u", m_DidListSize, workItems.size() );
         }

         std::list<engine::MultipleReadDataByIDHandler::DIDWorkItem*>::iterator it2;

         for( auto& it2 : workItems )
         {
            didResponseMap[it2->m_DID] = it2->m_Response;
         }

         DIA_TR_INF( "queueElement.second size = %u", queueElement.second.size() );

         // write data back into snapshot records
         for( auto pRecord : queueElement.second )
         {
            if( nullptr != pRecord )
            {
               DIA_TR_INF( "m_SnapshotRecordNumber  %hhu", pRecord->getSnapshotRecordNumber() );
               DIA_TR_INF( "Walking through m_SnapshotDataRepo of size %u", pRecord->m_SnapshotDataRepo.size() );

               for( auto& item : pRecord->m_SnapshotDataRepo )
               {
                  if( nullptr != item )
                  {
                     uint16_t const did { item->m_DID };

                     auto iter { didResponseMap.find( did ) };
                     DIA_TR_INF( "Searching for DID %u", did );

                     if( iter != didResponseMap.end() )
                     {
                        DIA_TR_INF( "Found DID for RecNumber %u", pRecord->m_SnapshotRecordNumber );

                        if( static_cast<uint32_t>( iter->second.size() ) > HEADER_SIZE )
                        {
                           // we need to skip first 3 byte
                           item->m_Data = { iter->second.begin() + HEADER_SIZE, iter->second.end() };
                        }
                        else
                        {
                           fillPaddingValue( item );
                        }

#if defined ( DIA_ENABLE_DBG_TRACE )
                        std::vector<uint8_t> tmpData { iter->second.begin(), iter->second.begin() + HEADER_SIZE };
                        std::string          dataStrHead { "" };

                        for( auto const& element : tmpData )
                        {
                           dataStrHead += std::to_string( element );
                        }

                        std::string elementStr { dia::ukernel::utils::vector2string( tmpData ) };

                        DIA_DBG_TR_INF( "   Response HEAD DATA %s", dataStrHead );
                        DIA_DBG_TR_INF( "   Response HEAD DATA %s", elementStr );
#endif // #if defined (DIA_ENABLE_DBG_TRACE)
                     }
                     else
                     {
                        DIA_TR_INF( "Did %u Not found.", did );
                        fillPaddingValue( item );
                     }

#if defined ( DIA_ENABLE_DBG_TRACE )
                     std::string elementStr { dia::ukernel::utils::vector2string( item->m_Data ) };
                     DIA_DBG_TR_INF( "   Response      DATA %s", elementStr );
#endif // #if defined (DIA_ENABLE_DBG_TRACE)
                  }
               }
            }
            else
            {
               DIA_TR_INF( "pRecord is a nullptr." );
               retCode = DIA_E_INVALID_POINTER;
            }
         }

         // remove processed element from Queue
         m_Queue.pop();
         DIA_TR_INF( "%u elements are left over in the Queue.", m_Queue.size() );
         // set processing to stopped
         m_Processing = false;

         // re-check if elements are left over in the queue
         dia::IDem* pInterface { nullptr };

         // query DEM interface and call method to process Queue
         if( ( ukernel::queryInterface<dia::IDem>( &pInterface ) == DIA_SUCCESS ) && ( nullptr != pInterface ) )
         {
            auto tmpObj { getInstanceOfSnapshotDataCollectionStrategyVRTE() };

            DIA_TR_INF( "Pushing to Queue." );
            auto pEvent { std::make_shared<ukernel::Event>(
                             std::string( "EV_SNAPSHOT_DATA_COLLECTION" ),
                             [tmpObj]
                     {
                        tmpObj->handleQueue();
                     }
                             ) };

            (void) pInterface->postMessage( pEvent );
         }
      }
      else
      {
         DIA_TR_WRN( "m_Queue is empty!" );
         retCode = DIA_E_NOT_FOUND;
      }
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult SnapshotDataCollectionStrategyVRTE::fillDidsIntoSet( std::list<std::shared_ptr<SnapshotDataRecord>> const& f_pRecords, std::set<uint16_t>& f_DidSet )
{
   tDiaResult retCode { DIA_FAILED };

   if( dia::dem::FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      // clear old data
      f_DidSet.clear();

      for( auto pRecord : f_pRecords )
      {
         if( nullptr != pRecord )
         {
            DIA_TR_INF( "m_SnapshotRecordNumber  %hhu", pRecord->getSnapshotRecordNumber() );
            DIA_TR_INF( "Walking through m_SnapshotDataRepo of size %u", pRecord->m_SnapshotDataRepo.size() );

            for( auto const& item : pRecord->m_SnapshotDataRepo )
            {
               if( nullptr != item )
               {
                  uint16_t const did { item->m_DID };
                  DIA_DBG_TR_INF( "Adding DID to list for MultiDid-Handler == 0x%x", static_cast<uint32_t>( did ) );
                  f_DidSet.insert( did );
                  retCode = DIA_SUCCESS;
               }
            }
         }
         else
         {
            DIA_TR_INF( "pRecord is a nullptr." );
         }
      }
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult SnapshotDataCollectionStrategyVRTE::createAndHandleMsgFromDIDs( std::set<uint16_t> const& f_DidSet ) const
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_E_INVALID_POINTER };

   if( dia::dem::FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      if( 1U == f_DidSet.size() )
      {
         DIA_TR_INF( "Create DID request for a single DID." );

         std::vector<uint8_t> buffer { engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };

         // since we expect a single did we can use begin()
         buffer.push_back( static_cast<uint8_t>( ( *( f_DidSet.begin() ) >> 8 ) & 0xFFU ) ); // DIDB1 -- dataIdentifier [ byte#1 ] (MSB)
         buffer.push_back( static_cast<uint8_t>( ( *( f_DidSet.begin() ) >> 0 ) & 0xFFU ) ); // DIDB2 -- dataIdentifier [ byte#2 ] (LSB)

         std::shared_ptr<ukernel::Message> msgTx { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

         if( nullptr != msgTx )
         {
            // disable checks
            msgTx->setProtocol( "UDS" );
            msgTx->setInternal( true );
            msgTx->setSuppressValidation( true );
            retCode = m_upMultipleReadDataByIDHandler->handleSingleDIDMessage( msgTx );
         }
      }
      // DidSet contains a *multiple* DIDs
      else if( 1U < f_DidSet.size() )
      {
         DIA_TR_INF( "Create DID requests for a multiple DIDs." );

         if( nullptr != m_upMultipleReadDataByIDHandler )
         {
            std::vector<uint8_t> buffer { engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };

            // now we create msg to request all DIDs
            for( const uint16_t did : f_DidSet )
            {
               buffer.push_back( static_cast<uint8_t>( ( did >> 8 ) & 0xFFU ) ); // DIDB1 -- dataIdentifier [ byte#1 ] (MSB)
               buffer.push_back( static_cast<uint8_t>( ( did ) & 0xFFU ) );      // DIDB2 -- dataIdentifier [ byte#2 ] (LSB)
            }

            auto msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

            if( nullptr != msg )
            {
               msg->setProtocol( "UDS" );
               // we set message to internal and want to avoid session and security checks
               msg->setInternal( true );
               msg->setSuppressValidation( true );

               retCode = m_upMultipleReadDataByIDHandler->handleMessage( msg );
            }
         }
      }
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult SnapshotDataCollectionStrategyVRTE::collectSnapshotData( EventRecord const& f_EventRecord, std::list<std::shared_ptr<SnapshotDataRecord>>& f_pRecords )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      if( m_SetupIsDone )
      {
         m_Queue.push( { f_EventRecord, f_pRecords } );

         DIA_TR_INF( "%u elements are in the Queue.", m_Queue.size() );

         DIA_TR_INF( "calling handleQueue" );
         retCode = this->handleQueue();
      }
      else
      {
         DIA_TR_WRN( "Collection strategy is not setup correctly." );
      }
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult SnapshotDataCollectionStrategyVRTE::handleQueue()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_NOT_AVAILABLE };

   if( !m_Processing && !m_Queue.empty() )
   {
      DIA_TR_INF( "m_Queue.size == %u", m_Queue.size() );
      // set to active
      m_Processing = true;

      auto queueElement { m_Queue.front() };
      DIA_TR_INF( "queueElement.second.size == %u", queueElement.second.size() );

      if( queueElement.second.empty() )
      {
         DIA_TR_INF( "Records vector is empty." );

         return DIA_FAILED;
      }

      std::set<uint16_t> didList {};

      retCode = fillDidsIntoSet( queueElement.second, didList );

      m_DidListSize = didList.size();

      if( DIA_SUCCESS == retCode )
      {
         retCode = createAndHandleMsgFromDIDs( didList );

         if( DIA_SUCCESS != retCode )
         {
            DIA_TR_WRN( "createAndHandleMsgFromDIDs failed with error == %u", retCode );
         }
      }
      else
      {
         DIA_TR_WRN( "Filling DIDs into set failed." );
      }
   }
   else
   {
      DIA_TR_WRN( "Skipped m_Processing == %s and Queue empty == ", m_Processing ? "True" : "False", m_Queue.empty() ? "True" : "False" );
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult SnapshotDataCollectionStrategyVRTE::loadDidLengths()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   auto                                                      configManager = ukernel::getInstanceOfConfigurationManager();
   auto                                                      daemonConfigPath { std::vector<std::string>{ "DAEMON_CFG" } };
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr { nullptr };

   if( nullptr == configManager )
   {
      DIA_TR_ERR( "Cannot get instance of configuration manager" );

      return retCode;
   }
   auto daemonConfigItem = configManager->queryConfigurationItem( daemonConfigPath );

   if( nullptr == daemonConfigItem )
   {
      DIA_TR_ERR( "Cannot query configuration item  \"DAEMON_CFG\" " );

      return retCode;
   }

   (void) daemonConfigItem->getAttributeByID( "FlatBufferPointer", flatBufferPtr );

   if( ( nullptr == flatBufferPtr ) || ( nullptr == flatBufferPtr->dia_vrteplugin_rbdiag_udsservices() ) )
   {
      DIA_TR_ERR( "Flatbuffer pointer is nullptr " );

      return retCode;
   }

   auto udsServicesConfig = flatBufferPtr->dia_vrteplugin_rbdiag_udsservices()->Get( 0 ); //nullptr check already done
   auto snapshotDataDids  = udsServicesConfig->snapshotDataDids();

   if( nullptr == snapshotDataDids )
   {
      DIA_TR_ERR( "snapshotDataDids is nullptr" );

      return retCode;
   }

   for(const auto& snapshotDataDid: *snapshotDataDids)
   {
      DIA_TR_INF( "Adding snapshot did %x with length %d", snapshotDataDid->did(), snapshotDataDid->length() );
      m_didResponseLengths.insert( { snapshotDataDid->did(), snapshotDataDid->length() } );
   }
   retCode = DIA_SUCCESS;

   return retCode;
}

// ----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
