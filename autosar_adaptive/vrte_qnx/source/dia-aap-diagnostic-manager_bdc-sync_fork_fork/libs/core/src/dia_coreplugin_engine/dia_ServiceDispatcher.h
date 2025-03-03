/**
 * \file
 *
 * \brief   This file contains the definition of the  class
 *          that is responsible for the controlling the number of existing engines
 *          in the diagnosis application
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_SERVICE_DISPATCHER__
#define __INCLUDED_DIA_SERVICE_DISPATCHER__

#include <dia_core.h>
#include <vector>
#include <map>

namespace dia {

namespace engine {

class MessageBuffer;
class ServiceHandler;
class LookupKey;

/**
 * \class   ServiceDispatcher
 *
 * \brief   This class is responsible for controlling the number of engines existing
 *          in the diagnosis application
 *
 * \ingroup diaCoreEngine
 */

class ServiceDispatcher
{
protected:

   //! internal struct used for key comparison
   struct tclKeyComparator
   {
      //! key comparison function
      bool operator ()( const LookupKey* pKey1, const LookupKey* pKey2 ) const;
   };

   //!
   struct dia_DispatchInfo
   {
      //! default class constructor
      dia_DispatchInfo()
         : mpHandler( nullptr )
      {
      }

      //! class constructor
      dia_DispatchInfo( ServiceHandler* pHandler )
         : mpHandler( pHandler )
      {
      }

      //! class constructor
      dia_DispatchInfo( ServiceHandler* pHandler, const std::vector<tArgsType>& vecArgs )
         : mpHandler( pHandler )
      {
         for( std::size_t i = 0U; i < vecArgs.size(); ++i )
         {
            mArgs.push_back( vecArgs[i] );
         }
      }

      //! reset all info
      void vReset()
      {
         mArgs.clear();
         mpHandler = nullptr;
      }

      //! pointer to the handler that is linked to a certain key
      ServiceHandler*        mpHandler;
      //! vector of parameters that will be reported back to the handler
      std::vector<tArgsType> mArgs;
   };

public:
   //! default constructor
   ServiceDispatcher();

   //! class destructor
   virtual ~ServiceDispatcher();

#if 0
   //! add a service handler. Up to two parameters can be provided that will be reported back in case of incoming messages
   tDiaResult bAddServiceHandler( ServiceHandler* pHandler );

   //! add a service handler. Up to two parameters can be provided that will be reported back in case of incoming messages
   tDiaResult bAddServiceHandler( ServiceHandler* pHandler, const std::vector<tArgsType>& vecArgs );

   //! add a service handler for the given sessions. Up to two parameters can be provided that will be reported back in case of incoming messages
   tDiaResult bAddServiceHandler( ServiceHandler* pHandler, const std::vector<uint8_t>& vecSessions, const std::vector<tArgsType>& vecArgs );
#endif
   //! add a service handler for the given sessions. Up to two parameters can be provided that will be reported back in case of incoming messages
   tDiaResult bAddServiceHandler( LookupKey* pKey, ServiceHandler* pHandler, const std::vector<tArgsType>& vecArgs );

   //! add a generic service handler. all request for a specific sid will be passed to the generic service-handler if no other service-hander for the request can be found.
   tDiaResult bAddServiceHandler( ServiceHandler* pHandler );

   //! remove service handler
   bool bRemoveServiceHandler( LookupKey* pKey, const ServiceHandler* pHandler );

   //! Call process request by forwarding preprocess and then process request to the respective service handlers
   void vProcessRequest( UID const f_instanceId = 0U );

   //! forward post process request to the respective service handlers
   void postProcessRequest();

   //! return proper service handler
   virtual ServiceHandler* getServiceHandler( LookupKey* pKey = nullptr );

   //! Get Repo with all Service Handler
   virtual std::map<LookupKey*, dia_DispatchInfo*, tclKeyComparator> const getServiceHandlerRepo() const
   {
      return mServiceHandlerRepository;
   }

   tDiaResult setServiceHandler( ServiceHandler* pHandler, const tArgsType arg1 = 0, const tArgsType arg2 = 0 );
   virtual tDiaResult resetServiceHandler();

   virtual bool bIsServiceActive() const
   {
      return( mActiveHandlerInfo.mpHandler != nullptr );
   }

   //! dispatch a new received service to its corresponding service handler
   tDiaResult lookup( const MessageBuffer& msgBuffer );

   //! go through service handler repository and print all information about registered services.
   tDiaResult printAllServiceHandlers() const;

   //! get unique id
   virtual uint32_t getID() const
   {
      return mID;
   }

protected:
   //! This method is used to find a matching dispatcher for a given key and returns the corresponding dispatch info
   void findMatchingDispatcher( dia::engine::ServiceDispatcher::dia_DispatchInfo*& f_info_p, dia::engine::LookupKey& f_key );

   //! service handler repository
   std::map<LookupKey*, dia_DispatchInfo*, tclKeyComparator> mServiceHandlerRepository;

   //! generic service handler repository
   std::map<uint8_t, dia_DispatchInfo*> mGenericServiceHandlerRepository;

   //! active entry
   dia_DispatchInfo mActiveHandlerInfo;

   //! unique identifier
   static uint32_t mID;
};

} // namespace engine

} // namespace dia
#endif
