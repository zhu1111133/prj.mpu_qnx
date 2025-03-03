/*!
 * \file
 *
 * \brief      Configuration for a server engine
 *
 * \details    Configuration for a server engine
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_core.h>
#include <dia_MicroCore.h>
#include <dia_Factory.h>
#include <dia_ConfigurationManager.h>

#include "dia_defsUds.h"
#include "dia_ConfigurationItem.h"
#include "dia_EngineServer.h"
#include "dia_EngineServerConfiguration.h"

#include "dia_EngineManager.h"
#include "dia_SessionController.h"
#include "dia_SessionTimingParameter.h"

#include "dia_ServiceAccessInfo.h"
#include "dia_LookupKey.h"
#include "dia_Session.h"
#include "dia_MessageBuffer.h"

#include <dia_security.h>

#include <algorithm>
#include <map>
#include <math.h>       // ceil

#include <dia_Validator.h>

namespace dia {

namespace engine {

using namespace engine::defsUds;

// ------------------------------------------------------------------------------------------------

// load information about the supported diagnostic services like SessionControl, ECUReset, ...
tDiaResult EngineServerConfiguration::updateServiceInfo( std::map<uint8_t, std::shared_ptr<ServiceAccessInfo>> const& f_SrvInfo )
{
   DIA_TR_SCOPE();

   for( auto const& iter : f_SrvInfo )
   {
      if( nullptr != iter.second )
      {
         // add/overwrite value
         mServiceRep[iter.second->getServiceID()] = iter.second;
      }
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

// load information about the supported diagnostic services like SessionControl, ECUReset, ...
tDiaResult EngineServerConfiguration::updateServiceInfo( std::vector<std::shared_ptr<ServiceAccessInfo>> const& f_SrvInfo )
{
   DIA_TR_SCOPE();

   for( auto const& iter : f_SrvInfo )
   {
      // add/overwrite value
      if( nullptr != iter )
      {
         mServiceRep[iter->getServiceID()] = iter;
      }
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EngineServerConfiguration::updateServiceSubfunctionInfo( std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> const& f_SrvSubfuncInfo )
{
   DIA_TR_SCOPE();

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>>::const_iterator iter = f_SrvSubfuncInfo.begin();

   for( ; iter != f_SrvSubfuncInfo.end(); ++iter )
   {
      std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>> const& accessInfoRep { iter->second };

      if( !accessInfoRep.empty() )
      {
         // iterate over all service access info item
         std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>::const_iterator iter2 { accessInfoRep.begin() };

         for( ; iter2 != accessInfoRep.end(); ++iter2 )
         {
            uint32_t const                     sessionID { iter2->first };
            std::shared_ptr<ServiceAccessInfo> pAccessInfo { iter2->second };

            if( nullptr != pAccessInfo )
            {
               uint32_t const key { calcSubFuncKey( pAccessInfo ) };
               DIA_DBG_TR_VRB( "SubFunctionKey = 0x%x", key );

               // add/overwrite value
               ( mSubFuncRep[key] )[sessionID] = pAccessInfo;
            }
         }
      }
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EngineServerConfiguration::getServiceInfos( std::vector<ServiceAccessInfo const*>& f_AccessInfos ) const
{
   DIA_TR_SCOPE();
   f_AccessInfos.clear();

   for( auto sidIter = mServiceRep.begin(); sidIter != mServiceRep.end(); ++sidIter )
   {
      ServiceAccessInfo* accessInfo = sidIter->second.get();

      if( nullptr != accessInfo )
      {
         f_AccessInfos.push_back( accessInfo );
      }
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EngineServerConfiguration::getSubfunctionInfos( std::vector<ServiceAccessInfo>& f_AccessInfos ) const
{
   DIA_TR_SCOPE();
   f_AccessInfos.clear();

   for( auto const& keyIter : mSubFuncRep )
   {
      for( auto const& sessionIter : keyIter.second )
      {
         ServiceAccessInfo* accessInfo = sessionIter.second.get();

         if( nullptr != accessInfo )
         {
            ServiceAccessInfo accessInfoCopy = *accessInfo;
            // set list of session to the specified session
            uint8_t session = static_cast<uint8_t>( keyIter.first );
            accessInfoCopy.setSessions( std::vector<uint8_t>{ session } );
            f_AccessInfos.push_back( accessInfoCopy );
         }
      }
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EngineServerConfiguration::loadSessions( std::vector<uint8_t> const& f_SupportedSessions )
{
   DIA_TR_SCOPE();
   mSupportedSessions = f_SupportedSessions;

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

//! Will overwrite current mSupportedSessions std::vector.
//! We are search for "SessionId" Attribute to get all supported Sessions.
//! Please see Configuration Section in our UserDocumentation for more Details on the structure of this ConfigSubTree.
tDiaResult EngineServerConfiguration::loadSessions( std::vector<std::string> const& f_ConfigTreePath )
{
   DIA_TR_SCOPE();
   tDiaResult result { DIA_SUCCESS };

   // Get access to configuration manager
   ukernel::ConfigurationManager* pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

   if( nullptr != pConfigurationManager )
   {
      // query configuration node
      std::shared_ptr<ukernel::ConfigurationItem const> const sessions_configItem = pConfigurationManager->queryConfigurationItem( f_ConfigTreePath );

      if( nullptr != sessions_configItem )
      {
         std::vector<uint8_t> tmp_supportedSessionsVector;

         // iterate through all sessions and add them to supportedSession array
         for( std::size_t i { 0U }; i < sessions_configItem->getNumberOfChildren(); ++i )
         {
            // const ServiceInfo& item = srvInfoRep[ i ];
            std::shared_ptr<ukernel::ConfigurationItem const> const sessions_configItem_child { sessions_configItem->getChildren( static_cast<uint32_t>( i ) ) };

            if( nullptr != sessions_configItem_child )
            {
               uint8_t session { 0U };
               sessions_configItem_child->getAttributeByID( "SessionId", session );
               DIA_DBG_TR_INF( "Loaded SessionId == %u", session );
               tmp_supportedSessionsVector.push_back( session );
            }
            else
            {
               DIA_TR_WRN( "sessions_configItem_child is a nullptr." );
               result = DIA_FAILED;
            }
         }
         // replace of supported session vector
         mSupportedSessions = tmp_supportedSessionsVector;
      }
      else
      {
         DIA_TR_WRN( "sessions_configItem is a nullptr." );
         result = DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_WRN( "configurationManager is a nullptr." );

      result = DIA_E_INVALID_POINTER;
   }

   return result;
}

// ------------------------------------------------------------------------------------------------

void EngineServerConfiguration::loadSessionTimingParameters( t_SessionTimingParameterMap const& f_SessionTimingParametersMap )
{
   DIA_TR_SCOPE();
   mSessionTimingParameters = f_SessionTimingParametersMap;
}

// ------------------------------------------------------------------------------------------------

//! Will overwrite  existing UDS_SESSIONs in mSessionTimingParameters.
//!
//! Please see Configuration Section in our UserDocumentation for more Details on the structure of this ConfigSubTree.
//! \TODO: currently we dont set any default values. If a Attribute is not available, the value is currently {0U}!
void EngineServerConfiguration::loadSessionTimingParameters( std::vector<std::string> const& f_ConfigTreePath )
{
   DIA_TR_SCOPE();
   // Get access to configuration manager
   ukernel::ConfigurationManager* pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

   if( nullptr != pConfigurationManager )
   {
      // query configuration node
      std::shared_ptr<ukernel::ConfigurationItem const> const sessions_configItem { pConfigurationManager->queryConfigurationItem( f_ConfigTreePath ) };

      if( nullptr != sessions_configItem )
      {
         // Add each row of allowed sessions to the AccessControl object
         for( std::size_t i { 0U }; i < sessions_configItem->getNumberOfChildren(); ++i )
         {
            // const ServiceInfo& item = srvInfoRep[ i ];
            std::shared_ptr<ukernel::ConfigurationItem const> const sessions_configItem_child { sessions_configItem->getChildren( static_cast<uint32_t>( i ) ) };

            if( nullptr != sessions_configItem_child )
            {
               // \TODO handle default values!
               uint8_t session { 0U };
               sessions_configItem_child->getAttributeByID( "SessionId", session );
               uint16_t p2ServerMax { 0U };
               sessions_configItem_child->getAttributeByID( "P2ServerMax", p2ServerMax );
               uint32_t p2StarServerMax { 0U };
               sessions_configItem_child->getAttributeByID( "P2StarServerMax", p2StarServerMax );
               uint16_t p2ServerMaxThreshold { 0U };
               sessions_configItem_child->getAttributeByID( "P2ServerMaxThreshold", p2ServerMaxThreshold );
               uint32_t p2StarServerMaxThreshold { 0U };
               sessions_configItem_child->getAttributeByID( "P2StarServerMaxThreshold", p2StarServerMaxThreshold );

               DIA_TR_INF( "SessionId                  = %u", session );
               DIA_TR_INF( "p2ServerMax                = %u", p2ServerMax );
               DIA_TR_INF( "p2StarServerMax            = %u", p2StarServerMax );
               DIA_TR_INF( "p2ServerMaxThreshold       = %u", p2ServerMaxThreshold );
               DIA_TR_INF( "p2StarServerMaxThreshold   = %u", p2StarServerMaxThreshold );

               // this will overwrite existing UDS_SESSIONs
               mSessionTimingParameters[session] = engine::SessionTimingParameter( p2ServerMax, p2StarServerMax, p2ServerMaxThreshold, p2StarServerMaxThreshold );
            }
            else
            {
               DIA_TR_WRN( "sessions_configItem_child is a nullptr." );
            }
         }
      }
      else
      {
         DIA_TR_WRN( "sessions_configItem is a nullptr." );
      }
   }
   else
   {
      DIA_TR_WRN( "pConfigurationManager is a nullptr." );
   }
}

// ------------------------------------------------------------------------------------------------

void EngineServerConfiguration::addToSupportedSessions( const std::vector<uint8_t>& f_supportedSessions )
{
   // check if we already have the session in our Sessions repo.
   // Only add it, if it is not present yet
   for( auto const iter1 : f_supportedSessions )
   {
      bool found { false };

      for( auto const iter2 : mSupportedSessions )
      {
         if( iter1 == iter2 )
         {
            found = true;
            break;
         }
      }

      if( !found )
      {
         mSupportedSessions.push_back( iter1 );
      }
   }

   DIA_TR_INF( "mSupportedSessions.size(): %d", mSupportedSessions.size() );

#if defined( DIA_ENABLE_DBG_TRACE )
   for( auto const iter : mSupportedSessions )
   {
      DIA_DBG_TR_INF( "    +--> 0x%02x", iter );
   }
#endif // DIA_ENABLE_DBG_TRACE
}

// ------------------------------------------------------------------------------------------------

//! Will NOT overwrite existing Sessions
tDiaResult EngineServerConfiguration::updateSessions( std::vector<uint8_t> const& f_SupportedSessions )
{
   DIA_TR_SCOPE();

   addToSupportedSessions( f_SupportedSessions );

   // mSupportedSessions now contains all available sessions
   for( auto iter3 : mSupportedSessions )
   {
      // we need to update existing ServiceAccessInfo item used for session control service
      uint32_t const subFuncKey { calcSubFuncKey( DIA_C_U8_UDS_SID_SESSION_CONTROL, iter3 ) };

      DIA_DBG_TR_INF( "+-----------------------------------------------------------------+" );
      DIA_DBG_TR_INF( "| Searching for Key 0x%08x in mSubFuncRep                         |", subFuncKey );
      DIA_DBG_TR_INF( "+-----------------------------------------------------------------+" );

      std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>>::iterator iter { mSubFuncRep.find( subFuncKey ) };

      if( iter != mSubFuncRep.end() )
      {
         DIA_TR_INF( "Updating AccessInfo for Key 0x%08x", subFuncKey );

         // update the sessions for the found session control subfunction
         std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>& accessInfoRep { iter->second };
         DIA_DBG_TR_INF( "Looping over pair<sessionID,AccessInfo*> elements (%d elements found)", accessInfoRep.size() );
         std::shared_ptr<ServiceAccessInfo> pAccessInfo { nullptr };

         for( auto elem : accessInfoRep )
         {
            DIA_TR_INF( "  +-->: sessionID 0x%08x", elem.first );
            elem.second->setSessions( mSupportedSessions );
            pAccessInfo = elem.second;
            DIA_TR_INF( "Updating AccessInfo for Key 0x%08x in session 0x%02x done", subFuncKey, elem.first );
         }

         for( auto n : mSupportedSessions )
         {
            if( ( accessInfoRep.find( n ) == accessInfoRep.end() ) && ( pAccessInfo != nullptr ) )
            {
               accessInfoRep[n] = pAccessInfo;
            }
         }
      }
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EngineServerConfiguration::updateSessions( std::vector<std::string> const& f_ConfigTreePath )
{
   DIA_TR_SCOPE();
   tDiaResult result { DIA_FAILED };

   // Get access to configuration manager
   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   if( nullptr != configurationManager_p )
   {
      // query configuration node for the session information
      std::shared_ptr<ukernel::ConfigurationItem const> services_configItem { configurationManager_p->queryConfigurationItem( f_ConfigTreePath ) };

      if( nullptr != services_configItem )
      {
         // iterate over the configuration of each session
         for( std::size_t i { 0U }; i < services_configItem->getNumberOfChildren(); ++i )
         {
            std::shared_ptr<ukernel::ConfigurationItem const> const services_configItem_child { services_configItem->getChildren( static_cast<uint32_t>( i ) ) };

            if( nullptr != services_configItem_child )
            {
               std::string factoryMethodName;

               if( DIA_SUCCESS == services_configItem_child->getAttributeByID( "FactoryMethod", factoryMethodName ) )
               {
                  ukernel::MicroCore* const microCore_p { ukernel::getInstanceOfMicroCore() };

                  if( ( nullptr != microCore_p ) && ( !factoryMethodName.empty() ) )
                  {
                     ukernel::Factory& factory { microCore_p->getFactoryRef() };

                     auto sessionFactoryMethod { factory.getFactoryMethod( factoryMethodName ) };

                     if( nullptr != sessionFactoryMethod )
                     {
                        std::vector<std::string> searchPathToSession { f_ConfigTreePath };
                        searchPathToSession.push_back( services_configItem_child->getName() );
                        DIA_TR_INF( "Creating Session Object via Factory Method" );
                        DIA_TR_INF( "Child: %s ", services_configItem_child->getName() );
                        result = sessionFactoryMethod( searchPathToSession );
                     }
                  }
                  else
                  {
                     DIA_TR_WRN( "microCore_p is a nullptr or factoryMethodName is empty" );
                  }
               }
               else
               {
                  // create session object (default)
                  uint8_t sessionID { 0U };
                  services_configItem_child->getAttributeByID( "SessionId", sessionID );

                  uint16_t p2ServerMax { 0U };
                  services_configItem_child->getAttributeByID( "P2ServerMax", p2ServerMax );
                  uint32_t p2StarServerMax { 0U };
                  services_configItem_child->getAttributeByID( "P2StarServerMax", p2StarServerMax );
                  uint16_t p2ServerMaxThreshold { 0U };
                  services_configItem_child->getAttributeByID( "P2ServerMaxThreshold", p2ServerMaxThreshold );
                  uint32_t p2StarServerMaxThreshold { 0U };
                  services_configItem_child->getAttributeByID( "P2StarServerMaxThreshold", p2StarServerMaxThreshold );
                  const engine::SessionTimingParameter sessionTimings { engine::SessionTimingParameter( p2ServerMax, p2StarServerMax, p2ServerMaxThreshold,
                                                                                                        p2StarServerMaxThreshold ) };

                  EngineServer* engine_p { nullptr };

                  if( ( engine::getInstanceOfEngineManager() && engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engine_p ) == DIA_SUCCESS ) &&
                      ( nullptr != engine_p ) )
                  {
                     //! return a reference to the service provider configuration
                     // \TODO shouldn't we use return from ->updateSession(...) ?
                     auto sessionController_p { engine_p->getSessionController() };

                     if( nullptr != sessionController_p )
                     {
                        DIA_TR_INF( "Creating Session Object via Default Method" );
                        (void) sessionController_p->updateSession( new Session( sessionID, *engine_p, sessionTimings ) );
                        result = DIA_SUCCESS;
                     }
                  }
               }
            }
            else
            {
               DIA_TR_WRN( "services_configItem_child is a nullptr." );
            }
         }
      }
      else
      {
         DIA_TR_WRN( "services_configItem is a nullptr." );
      }
   }
   else
   {
      DIA_TR_WRN( "pConfigurationManager is a nullptr." );

      result = DIA_E_INVALID_POINTER;
   }

   return result;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EngineServerConfiguration::loadServiceInfo( std::vector<std::string> const& f_ConfigTreePath )
{
   DIA_TR_SCOPE();
   tDiaResult result { DIA_SUCCESS };

   // Get access to configuration manager
   ukernel::ConfigurationManager* pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

   if( nullptr != pConfigurationManager )
   {
#if defined( DIA_ENABLE_DBG_TRACE )
      std::string f_ConfigTreePathStr = "";

      for( auto v : f_ConfigTreePath )
      {
         f_ConfigTreePathStr += v + " ";
      }
      DIA_DBG_TR_VRB( "ConfigTree Path %s", f_ConfigTreePath );
#endif // DIA_ENABLE_DBG_TRACE

      // query configuration node
      std::shared_ptr<ukernel::ConfigurationItem const> const services_configItem { pConfigurationManager->queryConfigurationItem( f_ConfigTreePath ) };

      if( nullptr != services_configItem )
      {
         // Add each row of allowed sessions to the AccessControl object
         for( std::size_t i { 0U }; i < services_configItem->getNumberOfChildren(); ++i )
         {
            // const ServiceInfo& item = srvInfoRep[ i ];
            std::shared_ptr<ukernel::ConfigurationItem const> const services_configItem_child { services_configItem->getChildren( static_cast<uint32_t>( i ) ) };

            if( nullptr != services_configItem_child )
            {
               DIA_TR_INF( "Loading Session %s", services_configItem_child->getName() );

               uint8_t accessInfo { 0U };
               result = services_configItem_child->getAttributeByID( "AccessInfo", accessInfo );

               if( ( DIA_SUCCESS != result ) || ( DIA_C_U8_UDS_SERVICE_NOT_SUPPORTED != accessInfo ) )
               {
                  // Create a vector of the allowed sessions.
                  std::vector<uint8_t> sessions;
                  services_configItem_child->getAttributeByID( "SupportedSessions", sessions );

                  // Create a vector of the allowed security levels
                  std::vector<UID> secLevels;
                  services_configItem_child->getAttributeByID( "SupportedSecurityLevels", secLevels );

                  // create the data item
                  uint8_t SID { 0U };
                  services_configItem_child->getAttributeByID( "ServiceId", SID );
                  uint16_t DIDLen { 0U };
                  services_configItem_child->getAttributeByID( "LengthOfDID", DIDLen );

                  std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap;
                  services_configItem_child->getAttributeByID( "BytesLengthMap", bytesLengthMap );

#if defined( DIA_ENABLE_DBG_TRACE )
                  std::string tmp_sessions;

                  for( auto const& value : sessions )
                  {
                     tmp_sessions += std::to_string( value ) + " ";
                  }

                  std::string tmp_secLevels;

                  for( auto const& value : secLevels )
                  {
                     tmp_secLevels += std::to_string( value ) + " ";
                  }

                  DIA_DBG_TR_VRB( "  ServiceId                 = %hhu", SID );
                  DIA_DBG_TR_VRB( "  SupportedSessions         = %s", tmp_sessions );
                  DIA_DBG_TR_VRB( "  SupportedSecurityLevels   = %s", tmp_secLevels );
                  DIA_DBG_TR_VRB( "  LengthOfDID               = %hu", DIDLen );

                  for( auto val : bytesLengthMap )
                  {
                     DIA_DBG_TR_VRB( "  BytesLengthMap Key = %u", static_cast<uint32_t>( val.first ) );
                     DIA_DBG_TR_VRB( "  BytesLengthMap Min = %u", static_cast<uint32_t>( val.second.first ) );
                     DIA_DBG_TR_VRB( "  BytesLengthMap Max = %u", static_cast<uint32_t>( val.second.second ) );
                  }
#endif // DIA_ENABLE_DBG_TRACE

                  std::shared_ptr<ServiceAccessInfo> accessInfoItem_sp { std::make_shared<ServiceAccessInfo>( SID, static_cast<uint8_t>( DIDLen ), sessions, secLevels, bytesLengthMap ) };
                  DIA_TR_INF( "accessInfoItem_sp SID 0x%02x DIDLen: %hu ", SID, DIDLen );

                  accessInfoItem_sp->setSupportMode( accessInfo );
                  // add/overwrite the new info item to the lookup table
                  mServiceRep[SID] = accessInfoItem_sp;

                  // handle subfunctions of this session item
                  for( std::size_t subIdx = 0U; subIdx < services_configItem_child->getNumberOfChildren(); ++subIdx )
                  {
                     // const ServiceInfo& item = srvInfoRep[ i ];
                     std::shared_ptr<ukernel::ConfigurationItem const> const services_configItem_child_sub = services_configItem_child->getChildren( static_cast<uint32_t>( subIdx ) );

                     if( nullptr != services_configItem_child_sub )
                     {
                        DIA_TR_INF( "Loading Subfunction %s", services_configItem_child_sub->getName() );

                        // Create a vector of the allowed sessions.
                        std::vector<uint8_t> sessions { 0U };
                        services_configItem_child_sub->getAttributeByID( "SupportedSessions", sessions );

                        // Create a vector of the allowed security levels
                        std::vector<UID> secLevels { 0U };
                        services_configItem_child_sub->getAttributeByID( "SupportedSecurityLevels", secLevels );

                        uint8_t serviceId { 0U };
                        services_configItem_child_sub->getAttributeByID( "ServiceId", serviceId );
                        uint8_t accessInfo_subFunc { 0U };
                        services_configItem_child_sub->getAttributeByID( "AccessInfo", accessInfo_subFunc );
                        uint16_t DID_subFunc { 0U };
                        services_configItem_child_sub->getAttributeByID( "DID", DID_subFunc );
                        uint16_t DIDLen_subFunc { 0U };
                        services_configItem_child_sub->getAttributeByID( "LengthOfDID", DIDLen_subFunc );
                        uint8_t RunLevel { 0U };
                        services_configItem_child_sub->getAttributeByID( "Runlevel", RunLevel );
                        std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap {};
                        services_configItem_child->getAttributeByID( "BytesLengthMap", bytesLengthMap );
                        std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesRespLengthMap {};
                        services_configItem_child->getAttributeByID( "BytesRespLengthMap", bytesRespLengthMap );

#if defined( DIA_ENABLE_DBG_TRACE )
                        DIA_TR_INF( "ServiceAccessInfo serviceId: %hhu accessInfo: %hhu DID_subFunc: %hu DIDLen: %hu RunLevel: %hhu ", serviceId,
                                    accessInfo_subFunc, DID_subFunc, DIDLen, RunLevel );

                        std::string tmp_sessions;

                        for( auto const& value : sessions )
                        {
                           tmp_sessions += std::to_string( value ) + " ";
                        }

                        std::string tmp_secLevels;

                        for( auto const& value : secLevels )
                        {
                           tmp_secLevels += std::to_string( value ) + " ";
                        }

                        DIA_DBG_TR_VRB( "  ServiceId                 = %hhu", serviceId );
                        DIA_DBG_TR_VRB( "  AccessInfo                = %u", accessInfo_subFunc );
                        DIA_DBG_TR_VRB( "  DID_subFunc               = %u", DID_subFunc );
                        DIA_DBG_TR_VRB( "  LengthOfDID               = %hu", DIDLen_subFunc );
                        DIA_DBG_TR_VRB( "  RunLevel                  = %hhu", RunLevel );
                        DIA_DBG_TR_VRB( "  SupportedSessions         = %s", tmp_sessions );
                        DIA_DBG_TR_VRB( "  SupportedSecurityLevels   = %s", tmp_secLevels );

                        for( auto val : bytesLengthMap )
                        {
                           DIA_DBG_TR_VRB( "serviceDataItem  mBytesLengthMap Key = %hu", val.first );
                           DIA_DBG_TR_VRB( "serviceDataItem  mBytesLengthMap Min = %u", val.second.first );
                           DIA_DBG_TR_VRB( "serviceDataItem  mBytesLengthMap Max = %u", val.second.second );
                        }

                        for( auto val : bytesRespLengthMap )
                        {
                           DIA_DBG_TR_VRB( "serviceDataItem  mBytesRespLengthMap Key = %hu", val.first );
                           DIA_DBG_TR_VRB( "serviceDataItem  mBytesRespLengthMap Min = %u", val.second.first );
                           DIA_DBG_TR_VRB( "serviceDataItem  mBytesRespLengthMap Max = %u", val.second.second );
                        }
#endif // DIA_ENABLE_DBG_TRACE

                        // create the data item
                        std::shared_ptr<ServiceAccessInfo> pAccessDataItem(
                           new ServiceAccessInfo( serviceId, DID_subFunc, (uint8_t) DIDLen_subFunc, RunLevel, sessions, secLevels, bytesLengthMap, bytesRespLengthMap ) );

                        if( nullptr != pAccessDataItem )
                        {
                           uint32_t const key = calcSubFuncKey( pAccessDataItem );
                           DIA_DBG_TR_VRB( "SubFunctionKey = 0x%x", key );

                           // iterate over all sessions configured for the given service access info item
                           std::vector<uint8_t>::const_iterator sessionIter = sessions.begin();

                           for( ; sessionIter != sessions.end(); ++sessionIter )
                           {
                              // add/overwrite value
                              ( mSubFuncRep[key] )[*sessionIter] = pAccessDataItem;
                           }
                        }
                        else
                        {
                           // tbd
                        }
                     }
                     else
                     {
                        DIA_TR_WRN( "services_configItem_child_sub is a nullptr." );
                     }
                  }
               }
            }
            else
            {
               DIA_TR_WRN( "services_configItem_child is a nullptr" );
            }
         }
      }
      else
      {
         DIA_TR_WRN( "services_configItem is a nullptr" );
      }
   }
   else
   {
      DIA_TR_WRN( "pConfigurationManager is a nullptr." );

      result = DIA_E_INVALID_POINTER;
   }

   return result;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EngineServerConfiguration::loadServiceInfo( std::vector<ServiceInfo> const& f_SrvInfoRep )
{
   DIA_TR_SCOPE();

   // Add each row of allowed sessions to the AccessControl object
   for( std::size_t i = 0U; i < f_SrvInfoRep.size(); ++i )
   {
      const ServiceInfo& item = f_SrvInfoRep[i];

      if( DIA_C_U8_UDS_SERVICE_NOT_SUPPORTED != item.mAccessInfo )
      {
         // Create a vector of the allowed sessions.
         std::vector<uint8_t> sessions;

         for( uint16_t j = 0U; j < DIA_C_U16_MAX_SESSION_PER_ENGINE; ++j )
         {
            if( item.mSupportedSessions[j] != 0x00U )
            {
               sessions.push_back( item.mSupportedSessions[j] );
            }
         }

         // Create a vector of the allowed security levels
         std::vector<UID> secLevels;
         secLevels.reserve( DIA_C_U16_MAX_SECURITY_LEVELS_PER_ENGINE );

         for( uint16_t k = 0U; k < DIA_C_U16_MAX_SECURITY_LEVELS_PER_ENGINE; ++k )
         {
            secLevels.push_back( item.mSupportedSecurityLevels[k] );
         }

#ifdef DIA_ENABLE_DBG_TRACE
         std::string tmp_sessions;

         for( auto const& value : sessions )
         {
            tmp_sessions = tmp_sessions + std::to_string( value ) + " ";
         }

         std::string tmp_secLevels;

         for( auto const& value : secLevels )
         {
            tmp_secLevels = tmp_secLevels + std::to_string( value ) + " ";
         }

         DIA_DBG_TR_VRB( "Values for ServiceAccessInfo" );
         DIA_DBG_TR_VRB( " SID       = %hhu ", item.mSID );
         DIA_DBG_TR_VRB( " DIDLen    = %hu ", item.mDIDLen );
         DIA_DBG_TR_VRB( " sessions  = %s ", tmp_sessions );
         DIA_DBG_TR_VRB( " secLevels = %s ", tmp_secLevels );
#endif // DIA_ENABLE_DBG_TRACE

         // create the data item
         std::shared_ptr<ServiceAccessInfo> accessInfoItem_sp { std::make_shared<ServiceAccessInfo>( item.mSID, (uint8_t) item.mDIDLen, sessions, secLevels ) };

         DIA_TR_INF( "accessInfoItem_sp SID 0x%02x DIDLen: %u ", item.mSID, item.mDIDLen );

         accessInfoItem_sp->setSupportMode( item.mAccessInfo );
         // add the new info item to the lookup table
         mServiceRep[item.mSID] = accessInfoItem_sp;
      }
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EngineServerConfiguration::loadServiceInfo( std::vector<ServiceDataItem> const& f_SrvDataRep )
{
   DIA_TR_SCOPE();

   for( std::vector<ServiceDataItem>::const_iterator srvDataIter = f_SrvDataRep.begin();
        srvDataIter != f_SrvDataRep.end(); ++srvDataIter )
   {
      ServiceDataItem const& item = *srvDataIter;

#if defined( DIA_ENABLE_DBG_TRACE )
      DIA_DBG_TR_VRB( "Values to generate ServiceAccessInfo" );
      std::string tmp_sessions;

      for( auto const& value : item.mSupportedSessions )
      {
         tmp_sessions = tmp_sessions + std::to_string( value ) + " ";
      }

      std::string tmp_secLevels;

      for( auto const& value : item.mSupportedSecurityLevels )
      {
         tmp_secLevels = tmp_secLevels + std::to_string( value ) + " ";
      }

      DIA_DBG_TR_VRB( "  ServiceId                 = %u", static_cast<uint32_t>( item.mSID ) );
      DIA_DBG_TR_VRB( "  DataIdentifier            = %u", static_cast<uint32_t>( item.mDID ) );
      DIA_DBG_TR_VRB( "  LengthOfDID               = %u", static_cast<uint32_t>( item.mDIDLen ) );
      DIA_DBG_TR_VRB( "  RunLevel                  = %u", static_cast<uint32_t>( item.mRunLevel ) );

      DIA_DBG_TR_VRB( "  SupportedSessions         = %s", tmp_sessions );
      DIA_DBG_TR_VRB( "  SupportedSecurityLevels   = %s", tmp_secLevels );

      for( auto val : item.mBytesLengthMap )
      {
         DIA_DBG_TR_VRB( "  mBytesLengthMap Key = %u", static_cast<uint32_t>( val.first ) );
         DIA_DBG_TR_VRB( "  mBytesLengthMap Min = %u", static_cast<uint32_t>( val.second.first ) );
         DIA_DBG_TR_VRB( "  mBytesLengthMap Max = %u", static_cast<uint32_t>( val.second.second ) );
      }

      for( auto val : item.mBytesRespLengthMap )
      {
         DIA_DBG_TR_VRB( "  mBytesRespLengthMap Key = %u", static_cast<uint32_t>( val.first ) );
         DIA_DBG_TR_VRB( "  mBytesRespLengthMap Min = %u", static_cast<uint32_t>( val.second.first ) );
         DIA_DBG_TR_VRB( "  mBytesRespLengthMap Max = %u", static_cast<uint32_t>( val.second.second ) );
      }
#endif // DIA_ENABLE_DBG_TRACE

      // create the data item
      std::shared_ptr<ServiceAccessInfo> accessDataItem_sp { std::make_shared<ServiceAccessInfo>( ServiceAccessInfo( item.mSID, item.mDID, (uint8_t) item.mDIDLen, item.mRunLevel, item.mSupportedSessions, item.mSupportedSecurityLevels, item.mBytesLengthMap, item.mBytesRespLengthMap ) ) };

      uint32_t const subFuncKey { calcSubFuncKey( accessDataItem_sp ) };
      DIA_DBG_TR_VRB( "SubFunctionKey = 0x%x", subFuncKey );

      // iterate over all sessions configured for the given service access info item
      for( auto sessionIter = item.mSupportedSessions.begin(); sessionIter != item.mSupportedSessions.end(); ++sessionIter )
      {
         // add/overwrite value
         uint32_t session { static_cast<uint32_t>( *sessionIter ) };
         mSubFuncRep[subFuncKey][session] = accessDataItem_sp;
      }
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EngineServerConfiguration::validateProtocol( MessageBuffer const& f_Request ) const
{
   DIA_TR_SCOPE();

   return ( f_Request.getProtocol() == DIA_EN_PROTOCOL_UDS ) ? DIA_SUCCESS : DIA_FAILED;
}

// ------------------------------------------------------------------------------------------------

// \TODO: align interface ServiceAccessInfo and LookupKey, e.g. getServiceID vs getSID
uint32_t EngineServerConfiguration::calcSubFuncKey( std::shared_ptr<ServiceAccessInfo> const& f_Key ) const
{
   DIA_TR_SCOPE();

   uint32_t subFuncKey = std::numeric_limits<uint32_t>::max();

   if( nullptr != f_Key )
   {
      subFuncKey = calcSubFuncKey( f_Key->getServiceID(), f_Key->getSubFunctionID() );
   }
   else
   {
      DIA_TR_WRN( "Key is a nullptr, we will return std::numeric_limits<uint32_t>::max()." );
   }

   return subFuncKey;
}

// ------------------------------------------------------------------------------------------------

uint32_t EngineServerConfiguration::calcSubFuncKey( LookupKey const& f_Key ) const
{
   DIA_TR_SCOPE();

   uint32_t const subFuncKey = calcSubFuncKey( f_Key.getSID(), static_cast<uint16_t>( f_Key.getSubFuncID() ) );

   return subFuncKey;
}

// ------------------------------------------------------------------------------------------------

uint32_t EngineServerConfiguration::calcSubFuncKey( uint8_t const f_Sid, uint16_t const f_Did ) const
{
   return ( static_cast<uint32_t>( f_Sid ) << 16U ) | static_cast<uint32_t>( f_Did );
}

// ------------------------------------------------------------------------------------------------

tDiaResult EngineServerConfiguration::querySessions( LookupKey const& f_Key, std::vector<uint8_t>& f_SupportedSessions ) const
{
   DIA_TR_SCOPE();

   uint32_t const subFuncKey = calcSubFuncKey( f_Key );

   DIA_DBG_TR_INF( "KEY TO QUERY IS 0x%08x", subFuncKey );

   const std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>>::const_iterator iter = mSubFuncRep.find( subFuncKey );

   if( iter == mSubFuncRep.end() )
   {
      DIA_TR_INF( "KEY 0x%04x WAS NOT FOUND IN SERVICE ACCESS REPOSITORY !", subFuncKey );

      return DIA_FAILED;
   }

   f_SupportedSessions.clear();
   const std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>&          accessInfoRep = iter->second;
   std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>::const_iterator itemIter      = accessInfoRep.begin();

   for( ; itemIter != accessInfoRep.end(); ++itemIter )
   {
      // TODO: Why do we have itemIter->first as uint32_t if only uint8_t is needed or do we loose information here?
      f_SupportedSessions.push_back( static_cast<uint8_t>( itemIter->first ) );
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EngineServerConfiguration::querySubFuncIDs( Session const* f_session_p, uint8_t const f_service, std::vector<uint8_t>& f_supportedIdents, uint16_t const f_bitMask ) const
{
   DIA_TR_SCOPE();
   tDiaResult                              retCode { DIA_SUCCESS };
   std::map<uint8_t, std::vector<uint8_t>> mapServicesSupported; // key = high byte ; data is list of low bytes

   DIA_TR_INF( "reading all DIDs for the following limitations:" );
   DIA_TR_INF( "session = 0x%02x", f_session_p->getID() );
   DIA_TR_INF( "service = 0x%02x", f_service );

   if( f_bitMask != 0xFFFFU )
   {
      DIA_TR_INF( "bitMask = 0x%04x", f_bitMask );
   }

   /* ---------------------------------------- */
   /* 1.) Extract needed data from mSubFuncRep */
   /* ---------------------------------------- */
   // 1 ServiceAccessInfo == 1 registered Service
   for( std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>>::const_iterator it { mSubFuncRep.begin() } ; it != mSubFuncRep.end(); ++it )
   {
      uint16_t const did { static_cast<uint16_t>( it->first ) };
      uint8_t const  sid { static_cast<uint8_t>( it->first >> 16U ) };

      DIA_TR_INF( "did = 0x%04x", did );
      const std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>& itemRep { it->second };

      if( ( sid == f_service ) && ( itemRep.find( f_session_p->getID() ) != itemRep.end() ) )
      {
         DIA_TR_INF( "DID 0x%04x is written back for Service 0x%02x .", did, f_service );
         // extract high and low byte
         uint8_t const highByte { static_cast<uint8_t>( did >> 8U ) };
         uint8_t const lowByte { static_cast<uint8_t>( did ) };
         // store low byte in MAP with high-byte as key
         mapServicesSupported[highByte].push_back( lowByte );
      }
   }

   // print overall result of first step
   DIA_TR_INF( "MAP[%d] initialized with values:", mapServicesSupported.size() );

   for( std::map<uint8_t, std::vector<uint8_t>>::const_iterator it2 { mapServicesSupported.begin() }; it2 != mapServicesSupported.end(); ++it2 )
   {
      DIA_TR_INF( "MAP-Key[0x%02x] with %d elements.", it2->first, it2->second.size() );
   }

   /* ---------------------------------------------------- */
   /* 2.) Copy requested data into parameter-list variable */
   /* ---------------------------------------------------- */
   if( ( 0xFFFFU == f_bitMask /* Default */ ) || ( 0xDFFFU == f_bitMask /* Generated Mask for High Bytes */ ) )
   {
      DIA_TR_INF( "Copy list of high Bytes to return parameter." );

      for( std::map<uint8_t, std::vector<uint8_t>>::const_iterator it3 { mapServicesSupported.begin() }; it3 != mapServicesSupported.end(); ++it3 )
      {
         f_supportedIdents.push_back( it3->first );
      }
   }
   else
   {
      uint8_t const hb { static_cast<uint8_t>( f_bitMask >> 8U ) };
      auto const    itrHb { mapServicesSupported.find( hb ) };

      if( mapServicesSupported.end() != itrHb )
      {
         DIA_TR_INF( "Copy %d low Bytes from high Byte 0x%02x to return parameter.", itrHb->second.size(), hb );

         // HighByte (hb) is in map and further LowByte are available
         for( std::vector<uint8_t>::const_iterator itrLb { itrHb->second.begin() }; itrLb != itrHb->second.end(); ++itrLb )
         {
            DIA_TR_INF( "Copy high Byte 0x%02x -> Low Byte 0x%02x to response.", hb, *itrLb );
            f_supportedIdents.push_back( *itrLb );
         }
      }
      else
      {
         DIA_TR_INF( "no DIDs with high Byte 0x%02x .", hb );
      }
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<ServiceAccessInfo> EngineServerConfiguration::getSubFunctionConfiguration( MessageBuffer const& f_Request, uint8_t f_sessionID, tDiaResult& f_errorCode ) const
{
   DIA_TR_SCOPE();
   std::shared_ptr<ServiceAccessInfo> retValue_sp { nullptr };
   LookupKey const                    lookupKey( f_Request );
   uint32_t const                     subFunctionKey { calcSubFuncKey( lookupKey ) };
   auto const                         itSubFuncRepo { mSubFuncRep.find( subFunctionKey ) };

   if( itSubFuncRepo != mSubFuncRep.end() )
   {
      auto itSession { itSubFuncRepo->second.find( f_sessionID ) };

      if( itSession != itSubFuncRepo->second.end() )
      {
         retValue_sp = itSession->second;
         f_errorCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_WRN( "Warning: Cannot find sessionID %u", f_sessionID );
         f_errorCode = DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION;
      }
   }
   else
   {
      f_errorCode = DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED;
   }

   return retValue_sp;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<ServiceAccessInfo> EngineServerConfiguration::getServiceConfiguration( uint8_t const f_svcId ) const
{
   DIA_TR_SCOPE();

   std::shared_ptr<ServiceAccessInfo> info_sp { nullptr };
   auto const                         iter { mServiceRep.find( f_svcId ) };

   if( iter != mServiceRep.end() )
   {
      info_sp = iter->second;
   }

   return info_sp;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<ServiceAccessInfo> EngineServerConfiguration::getServiceConfiguration( uint8_t const f_svcId, uint8_t f_sessionID, tDiaResult& f_errorCode ) const
{
   DIA_TR_SCOPE();

   std::shared_ptr<ServiceAccessInfo> retValue_sp { nullptr };

   auto itServiceRepo { mServiceRep.find( f_svcId ) };

   if( itServiceRepo != mServiceRep.end() )
   {
      std::vector<uint8_t> const& sessions { itServiceRepo->second->getSessions() };
      auto const                  itSession { std::find( sessions.begin(), sessions.end(), f_sessionID ) };

      if( itSession != sessions.end() )
      {
         retValue_sp = itServiceRepo->second;
         f_errorCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_WRN( "Warning: Cannot find sessionID %u", f_sessionID );
         f_errorCode = DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION;
      }
   }
   else
   {
      DIA_TR_INF( "EngineServerConfiguration::getServiceConfiguration: No Service Access Information available (SID = 0x%02x)", f_svcId );
      f_errorCode = DIA_E_ACCESS_SERVICE_NOT_SUPPORTED;
   }

   return retValue_sp;
}

// ------------------------------------------------------------------------------------------------

} // namespace engine

} // namespace dia
