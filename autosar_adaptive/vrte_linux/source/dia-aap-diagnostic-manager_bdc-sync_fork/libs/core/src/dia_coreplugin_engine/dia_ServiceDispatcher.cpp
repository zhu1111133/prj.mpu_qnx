/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>
#include "dia_ServiceHandlerWrapper.h"
#include "dia_LookupKey.h"
#include "dia_MessageBuffer.h"
#include "dia_ServiceDispatcher.h"
#include "dia_NRCGenerator.h"
#include <dia_Tracelogger.h>


#include "dia_EngineServer.h"
#include <dia_EngineManager.h>

namespace dia {

namespace engine {

uint32_t ServiceDispatcher::mID = 0U;

//------------------------------------------------------------------------------

bool ServiceDispatcher::tclKeyComparator::operator ()( const LookupKey* pKey1, const LookupKey* pKey2 ) const
{
   return( ( *pKey1 ) < ( *pKey2 ) );
}

//------------------------------------------------------------------------------

ServiceDispatcher::ServiceDispatcher( void )
{
   DIA_TR_SCOPE();
   mActiveHandlerInfo.vReset();
}

//------------------------------------------------------------------------------

ServiceDispatcher::~ServiceDispatcher( void )
{
}

//------------------------------------------------------------------------------

#if 0
tDiaResult ServiceDispatcher::bAddServiceHandler( ServiceHandler* pHandler )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( pHandler )
   {
      std::vector<LookupKey*> keys;

      if( pHandler->makeLookupKeys( keys ) == DIA_SUCCESS )
      {
         DIA_DBG_TR_INF( "ADDING KEYS TO LOOKUP TABLE FOR DISPATCHING INCOMING REQUESTS TO THE RIGHT SERVICE HANDLER ..." );

         for( uint16_t i = 0; i < keys.size(); i++ )
         {
            std::map<LookupKey*, dia_DispatchInfo*, tclKeyComparator>::iterator iter = mServiceHandlerRepository.find( keys[i] );

            if( iter == mServiceHandlerRepository.end() )
            {
               // service handler does not exist so we can add it to the repository
               mServiceHandlerRepository[keys[i]] = new dia_DispatchInfo( pHandler );
            }
            else
            {
               // this method does not overwrite existing entries
            }
         }

         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_INF( "FAILED TO RETRIEVE KEYS FROM SERVICE HANDLER !!!" );
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult ServiceDispatcher::bAddServiceHandler( ServiceHandler* pHandler, const std::vector<void*>& vecArgs )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( pHandler )
   {
      std::vector<LookupKey*> keys;

      if( pHandler->makeLookupKeys( keys ) == DIA_SUCCESS )
      {
         for( uint16_t i = 0; i < keys.size(); i++ )
         {
            //DIA_TR_INF("key[%02d]: SID=0x%02x DID=0x%04x", i, keys[i]->getSID(), keys[i]->getSubFuncID()) ;

            std::map<LookupKey*, dia_DispatchInfo*, tclKeyComparator>::iterator iter = mServiceHandlerRepository.find( keys[i] );

            if( iter == mServiceHandlerRepository.end() )
            {
               // service handler does not exist so we can add it to the repository
               mServiceHandlerRepository[keys[i]] = new dia_DispatchInfo( pHandler, vecArgs );
            }
            else
            {
               // this method does not overwrite existing entries
            }
         }

         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_INF( "FAILED TO RETRIEVE KEYS FROM SERVICE HANDLER !!!" );
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult ServiceDispatcher::bAddServiceHandler( ServiceHandler* pHandler, const std::vector<uint8_t>& /*vecSessions*/, const std::vector<void*>& vecArgs )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( pHandler )
   {
      std::vector<LookupKey*> keys;

      if( pHandler->makeLookupKeys( keys ) == DIA_SUCCESS )
      {
         DIA_DBG_TR_INF( "ADDING KEYS TO LOOKUP TABLE FOR DISPATCHING INCOMING REQUESTS TO THE RIGHT SERVICE HANDLER ..." );

         for( uint16_t i = 0; i < keys.size(); i++ )
         {
            //DIA_TR_INF("key[%02d]: SID=0x%02x DID=0x%04x", i, keys[i]->getSID(), keys[i]->getSubFuncID()) ;

            std::map<LookupKey*, dia_DispatchInfo*, tclKeyComparator>::iterator iter = mServiceHandlerRepository.find( keys[i] );

            if( iter != mServiceHandlerRepository.end() )
            {
               // service handler does already exist so we need to replace it
               DIA_TR_INF( "REMOVING EXISTING KEY FROM LOOKUP TABLE ..." );
               delete mServiceHandlerRepository[keys[i]];
               mServiceHandlerRepository[keys[i]] = 0;
            }

            mServiceHandlerRepository[keys[i]] = new dia_DispatchInfo( pHandler, vecArgs );
         }

         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_INF( "FAILED TO RETRIEVE KEYS FROM SERVICE HANDLER !!!" );
      }
   }

   return retCode;
}
#endif

//------------------------------------------------------------------------------

tDiaResult ServiceDispatcher::bAddServiceHandler( ServiceHandler* pHandler )
{
   DIA_TR_SCOPE();

   if( nullptr == pHandler )
   {
      DIA_TR_ERR( "ServiceDispatcher::bAddServiceHandler(generic): no handler." );

      return DIA_FAILED;
   }
   uint8_t genericSid = pHandler->getGenericSid();

   if( 0 == genericSid )
   {
      DIA_TR_ERR( "ServiceDispatcher::bAddServiceHandler(generic): no sid." );

      return DIA_FAILED;
   }
   DIA_TR_INF( "ServiceDispatcher::bAddServiceHandler(generic): sid=0x%02x", genericSid );
   auto iter = mGenericServiceHandlerRepository.find( genericSid );

   if( iter != mGenericServiceHandlerRepository.end() )
   {
      delete iter->second;
      iter->second = new dia_DispatchInfo( pHandler );
   }
   else
   {
      mGenericServiceHandlerRepository[genericSid] = new dia_DispatchInfo( pHandler );
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult ServiceDispatcher::bAddServiceHandler( LookupKey* pKey, ServiceHandler* pHandler, const std::vector<tArgsType>& vecArgs )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( ( nullptr != pKey ) && ( nullptr != pHandler ) )
   {
      DIA_DBG_TR_INF( "key: SID=0x%02x DID=0x%04x", pKey->getSID(), pKey->getSubFuncID() );

      std::map<LookupKey*, dia_DispatchInfo*, tclKeyComparator>::iterator iter = mServiceHandlerRepository.find( pKey );

      if( iter != mServiceHandlerRepository.end() )
      {
         // service handler does already exist so we need to replace it
         DIA_TR_INF( "REMOVING EXISTING KEY (SID=0x%02x DID=0x%04x) FROM LOOKUP TABLE ...", pKey->getSID(), pKey->getSubFuncID() );
         delete mServiceHandlerRepository[pKey];
         mServiceHandlerRepository[pKey] = 0;
      }

      mServiceHandlerRepository[pKey] = new dia_DispatchInfo( pHandler, vecArgs );
      retCode                         = DIA_SUCCESS;
   }

   return retCode;
}

//------------------------------------------------------------------------------

bool ServiceDispatcher::bRemoveServiceHandler( LookupKey* pKey, const ServiceHandler* pHandler )
{
   DIA_TR_SCOPE();

   bool retCode = false;

   const std::map<LookupKey*, dia_DispatchInfo*, tclKeyComparator>::const_iterator iter = mServiceHandlerRepository.find( pKey );

   if( iter != mServiceHandlerRepository.end() )
   {
      dia_DispatchInfo* pInfo = mServiceHandlerRepository[pKey];

      // service handler does exist so we remove it if it matches pHandler
      if( pInfo->mpHandler == pHandler )
      {
         mServiceHandlerRepository.erase( pKey );
         delete pInfo;
         retCode = true;
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

void ServiceDispatcher::vProcessRequest( UID const f_instanceId )
{
   DIA_TR_SCOPE();

   if( nullptr != mActiveHandlerInfo.mpHandler )
   {
//    DIA_TR_INF(" ### FORWARDING KEY TO SERVICE HANDLER ###");

      const char* pServiceHandlerName = mActiveHandlerInfo.mpHandler->getName();

      if( nullptr != pServiceHandlerName )
      {
         DIA_TR_INF( "SvcHandlerName: '%s'", pServiceHandlerName );
      }

      DIA_TR_INF( "Calling ->vPreProcessRequest()" );
      DIA_TRC_QNX_EVENT( DIA_TRC_QNX_EVENT_PROCESSREQUEST, "Calling ->vPreProcessRequest()" );
      mActiveHandlerInfo.mpHandler->vPreProcessRequest();

      DIA_TR_INF( "Calling ->vProcessRequest(<args>)" );
      DIA_TRC_QNX_EVENT( DIA_TRC_QNX_EVENT_PROCESSREQUEST, "Calling ->vProcessRequest(<args>)" );
      mActiveHandlerInfo.mpHandler->setInstanceId( f_instanceId );
      mActiveHandlerInfo.mpHandler->vProcessRequest( mActiveHandlerInfo.mArgs );
      DIA_TR_INF( "Returning from ->vProcessRequest(<args>)" );
      DIA_TRC_QNX_EVENT( DIA_TRC_QNX_EVENT_PROCESSREQUEST, "Returning from ->vProcessRequest(<args>)" );
   }
}

//------------------------------------------------------------------------------

void ServiceDispatcher::postProcessRequest()
{
   DIA_TR_SCOPE();

   if( nullptr != mActiveHandlerInfo.mpHandler )
   {
      const char* pServiceHandlerName = mActiveHandlerInfo.mpHandler->getName();

      if( nullptr != pServiceHandlerName )
      {
         DIA_TR_INF( "SvcHandlerName: '%s'", pServiceHandlerName );
      }

      DIA_TR_INF( "Calling ->postProcessRequest()" );
      DIA_TRC_QNX_EVENT( DIA_TRC_QNX_EVENT_PROCESSREQUEST, "Calling ->postProcessRequest()" );
      mActiveHandlerInfo.mpHandler->postProcessRequest();
   }
   else
   {
      DIA_TR_WRN( "mpHandler is a nullptr" );
   }
}

//--------------------------------------------------------------------------------------------

//! \TODO: TDB Method should be subdivided for better reading
tDiaResult ServiceDispatcher::lookup( const MessageBuffer& msgBuffer )
{
   DIA_TR_SCOPE();

   tDiaResult        retCode { DIA_FAILED };
   dia_DispatchInfo* pInfo { nullptr };

   if( DIA_EN_PROTOCOL_UDS == msgBuffer.getProtocol() )
   {
      DIA_TR_INF( "DIA_EN_PROTOCOL_UDS" );
      LookupKey key( msgBuffer );

      std::map<LookupKey*, dia_DispatchInfo*, tclKeyComparator>::iterator itSrvHdlRepo { mServiceHandlerRepository.find( &key ) };

      // to track if we found a dispatcher to handle the message for given SID + DID
      if( itSrvHdlRepo != mServiceHandlerRepository.end() )
      {
         DIA_TR_INF( "LookupKeyUDS found. 0x%02x 0x%08x", key.getSID(), key.getSubFuncID() );
         pInfo = itSrvHdlRepo->second;
      }
      // check if we have to process a message which is internal + validation is disabled
      // we will check other sessions if a Service Handler is registered for the given pair of SID + DID
      else if( msgBuffer.isInternal() && msgBuffer.isValidationSuppressed() )
      {
         DIA_DBG_TR_INF( "Handling an internal msg without validation. We try to find a session which supports this Sid + Did pair." );

         EngineManager* pEngineMgr { getInstanceOfEngineManager() };

         if( nullptr != pEngineMgr )
         {
            // get all engines
            std::map<UID, Engine*> const& pEngineMap { pEngineMgr->getEngines() };
            DIA_DBG_TR_INF( "pEngineMap size == %u", pEngineMap.size() );

            for( auto& cIter : pEngineMap )
            {
               // early break out stop on first match
               if( nullptr != pInfo )
               {
                  break;
               }

               EngineServer* pEngine { nullptr };

               if( ( DIA_SUCCESS == pEngineMgr->queryEngineServer( cIter.first, &pEngine ) ) && ( nullptr != pEngine ) )
               {
                  if( nullptr != pEngine )
                  {
                     std::vector<ServiceDispatcher*> dispatcherList { pEngine->getDispatchers() };
                     DIA_TR_INF( " dispatcherList size == %u", dispatcherList.size() );

                     for( auto& item : dispatcherList )
                     {
                        if( nullptr != item )
                        {
                           DIA_DBG_TR_INF( "Testing Size Dispatcher %u", item->getServiceHandlerRepo().size() );

                           std::map<LookupKey*, dia_DispatchInfo*, tclKeyComparator>           srvHdlRepo { item->getServiceHandlerRepo() };
                           std::map<LookupKey*, dia_DispatchInfo*, tclKeyComparator>::iterator itSrvHdlRepo { srvHdlRepo.find( &key ) };

                           DIA_DBG_TR_INF( "srvHdlRepo Size %u", srvHdlRepo.size() );

                           if( itSrvHdlRepo != srvHdlRepo.end() )
                           {
                              DIA_TR_INF( "LookupKeyUDS found in another Session. 0x%02x 0x%08x", key.getSID(), key.getSubFuncID() );

                              // first matching Dispatcher found. set true for early exit
                              pInfo = itSrvHdlRepo->second;
                              break;
                           }
                           else
                           {
                              DIA_DBG_TR_INF( "No LookupKey for internal msg handling found in this iteration." );
                           }
                        }
                     }
                  }
               }
            }
         }
      }

      if( nullptr == pInfo )
      {
         uint8_t sid = msgBuffer.u8GetServiceId();
         DIA_TR_INF( "LookupKeyUDS NOT FOUND. "
                     "mServiceHandlerRepository.size()=%u "
                     "mGenericServiceHandlerRepository.size()=%u sid=0x%02x",
                     (uint32_t) mServiceHandlerRepository.size(),
                     (uint32_t) mGenericServiceHandlerRepository.size(),
                     sid );

         // check if service-handler can be found by sid only.
         auto genericSrvHandlerIter = mGenericServiceHandlerRepository.find( sid );

         if( genericSrvHandlerIter != mGenericServiceHandlerRepository.end() )
         {
            DIA_TR_INF( "got generic service-handler for sid=0x%02x", sid );
            pInfo = genericSrvHandlerIter->second;
         }
      }
   }
#if defined( DIA_ENABLE_DBG_TRACE )
   if( nullptr == pInfo )
   {
      printAllServiceHandlers();
   }
#endif

   if( nullptr != pInfo )
   {
      mActiveHandlerInfo.mpHandler = new ServiceHandlerWrapper( pInfo->mpHandler );

      for( std::size_t i = 0U; i < pInfo->mArgs.size(); i++ )
      {
         mActiveHandlerInfo.mArgs.push_back( pInfo->mArgs[i] );
      }
      DIA_TR_INF( "<--- Leaving dia_tclServiceDispatcher::lookup (found in map)" );
      retCode = DIA_SUCCESS;
   }
   else
   {
      // cleanup
      delete mActiveHandlerInfo.mpHandler;
      mActiveHandlerInfo.vReset();

      // not found in lookup table
      mActiveHandlerInfo.mpHandler = new ServiceHandlerWrapper( getInstanceOfNRCGenerator( DIA_E_SERVICE_HANDLER_NOT_AVAILABLE ) );

      DIA_TR_INF( "<--- Leaving ServiceDispatcher::lookup (not found in map)" );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult ServiceDispatcher::setServiceHandler( ServiceHandler* pHandler, const tArgsType arg1, const tArgsType arg2 )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( nullptr != pHandler )
   {
      // cleanup
      delete mActiveHandlerInfo.mpHandler;
      mActiveHandlerInfo.vReset();

      // assign handler info
      mActiveHandlerInfo.mpHandler = pHandler;

      if( !isArgEmpty( arg1 ) )
      {
         mActiveHandlerInfo.mArgs.push_back( arg1 );
      }

      if( !isArgEmpty( arg2 ) )
      {
         mActiveHandlerInfo.mArgs.push_back( arg2 );
      }

      retCode = DIA_SUCCESS;
   }

   return retCode;
}

//------------------------------------------------------------------------------

ServiceHandler* ServiceDispatcher::getServiceHandler( LookupKey* pKey )
{
   DIA_TR_SCOPE();

   ServiceHandler* pHandler = nullptr;

   if( nullptr != pKey )
   {
      const std::map<LookupKey*, dia_DispatchInfo*, tclKeyComparator>::const_iterator iter = mServiceHandlerRepository.find( pKey );

      if( iter != mServiceHandlerRepository.end() )
      {
         // service handler has been found in repository
         pHandler = mServiceHandlerRepository[pKey]->mpHandler;
      }
   }
   else
   {
      DIA_TR_INF( "returned mActiveHandlerInfo.mpHandler" );
      pHandler = mActiveHandlerInfo.mpHandler;
   }

   DIA_TR_INF( "returned 0x%08X", pHandler );

   return pHandler;
}

//-----------------------------------------------------------------------------

tDiaResult ServiceDispatcher::resetServiceHandler()
{
   DIA_TR_SCOPE();

   // cleanup
   delete mActiveHandlerInfo.mpHandler;
   mActiveHandlerInfo.vReset();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult ServiceDispatcher::printAllServiceHandlers() const
{
   tDiaResult retVal = DIA_SUCCESS;

   const size_t numServHandlers = mServiceHandlerRepository.size();

   DIA_TR_INF( " ============================================================== " );
   DIA_TR_INF( " ======== START: INFO ABOUT AVAILABLE SERVICE HANDLERS ======== " );
   DIA_TR_INF( " ======== NUMBER OF SERVICE HANDLERS: %d ====================== ", numServHandlers );
   DIA_TR_INF( " ============================================================== " );

   uint32_t i = 0U;

   for( auto it = mServiceHandlerRepository.begin(); it != mServiceHandlerRepository.end(); ++it )
   {
      const LookupKey*        pLk = it->first;
      const dia_DispatchInfo* pDi = it->second;

      if( ( nullptr == pLk ) || ( nullptr == pDi ) )
      {
         DIA_TR_ERR( "[%03d] NULL PTR. pLk=0x%X pDi=0x%X", i, pLk, pDi );
         retVal = DIA_FAILED;
         break;
      }

      const ServiceHandler* pSh = pDi->mpHandler;

      if( nullptr == pSh )
      {
         DIA_TR_ERR( "[%03d] NULL PTR. pSh=0x%X", i, pSh );
         retVal = DIA_FAILED;
         break;
      }

      DIA_TR_INF( "[%03d] SID=0x%02X DID=0x%02X Len=0x%02X Par=0x%02X "
                  "Name=%s",
                  i, pLk->getSID(), pLk->getSubFuncID(), pLk->getSizeOfSubFuncID(), pLk->getParaType(),
                  pSh->getName() );

      ++i;
   }

   if( DIA_SUCCESS == retVal )
   {
      DIA_TR_INF( " ============================================================== " );
      DIA_TR_INF( " ========= END: INFO ABOUT AVAILABLE SERVICE HANDLERS ========= " );
      DIA_TR_INF( " ============================================================== " );
   }
   else
   {
      DIA_TR_INF( " =============================================================== " );
      DIA_TR_INF( " =======> !!! NULL PTR ERROR !!! BREAK!!! <===================== " );
      DIA_TR_INF( " =============================================================== " );
   }

   return retVal;
}

} // namespace engine

} // namespace dia
