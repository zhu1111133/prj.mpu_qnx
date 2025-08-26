/*
 * dia_EngineConfig.cpp
 *
 *  Created on: 10.06.2013
 *      Author: stc2hi
 */
#include <dia_EngineConfig.h>
#include <dia_EngineServer.h>
#include <dia_Session.h>
#include <dia_SecurityLevel.h>
#include <dia_EngineServer.h>
#include <dia_MessageBuffer.h>
#include <dia_LookupKey.h>
#include <dia_Session.h>
#include <dia_ConfigurationManager.h>
#include <set>
#include <string.h>
#include <dia_PropertyManager.h>
#include <dia_defsProps.h>

using namespace std;
using namespace dia;
using namespace dia::engine;
using namespace dia::engine::defsUds;
using namespace security;
using namespace props;

// This structure is to store the Internal non-uds services of diagnostics
static EngineServerConfiguration::ServiceInfo serviceInfoInternalRep[] = {
   //Trace Service that can be used to activate traces, switch between trace levels and contexts via CAN
   { DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE,                  DIA_C_U8_UDS_SERVICE_SUPPORTED, 0x01, { 0x01, 0x02, 0x03 }, { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } }, //Trace activation
   { DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES,              DIA_C_U8_UDS_SERVICE_SUPPORTED, 0x01, { 0x01, 0x02, 0x03 }, { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } }, //Utilities
   { DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER, DIA_C_U8_UDS_SERVICE_SUPPORTED, 0x01, { 0x01, 0x02, 0x03 }, { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } }, //Context Update Trigger
};

// For internal services only one line with DID 0x0000 is necessary. The check for subfunctions will be made in the service handlers itself
static EngineServerConfiguration::ServiceDataItem serviceDataInfoInternalRep[] = {
//    SID                                      DID     DIDlen RunLevelv            SuppSessions        SuppSecurityLevels                   BytesLengthMap                                                         BytesRespLengthMap
   { DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE,                  0x0000, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x01, 0x02, 0x03 }, { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE }, { { 0u, std::make_pair( 0u, std::numeric_limits<uint8_t>::max() ) } }, { { 0u, std::make_pair( 0u, std::numeric_limits<uint8_t>::max() ) } } },
   { DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES,              0x0000, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x01, 0x02, 0x03 }, { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE }, { { 0u, std::make_pair( 0u, std::numeric_limits<uint8_t>::max() ) } }, { { 0u, std::make_pair( 0u, std::numeric_limits<uint8_t>::max() ) } } },
   { DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER, 0x0000, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x01, 0x02, 0x03 }, { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE }, { { 0u, std::make_pair( 0u, std::numeric_limits<uint8_t>::max() ) } }, { { 0u, std::make_pair( 0u, std::numeric_limits<uint8_t>::max() ) } } }
#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   ,{ DIA_C_U8_UDS_SID_READEXTDATARECBYELEM,                0x0001, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x01, 0x02, 0x03 }, { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE }, { { 0u, std::make_pair( 0u, std::numeric_limits<uint8_t>::max() ) } } }//ReadEDRecordByDataElement for EDRN 1
   ,{ DIA_C_U8_UDS_SID_READEXTDATARECBYELEM,                0x0002, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x01, 0x02, 0x03 }, { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE }, { { 0u, std::make_pair( 0u, std::numeric_limits<uint8_t>::max() ) } } }//ReadEDRecordByDataElement for EDRN 2
   ,{ DIA_C_U8_UDS_SID_READEXTDATARECBYELEM,                0x0003, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x01, 0x02, 0x03 }, { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE }, { { 0u, std::make_pair( 0u, std::numeric_limits<uint8_t>::max() ) } } }//ReadEDRecordByDataElement for EDRN 3
   ,{ DIA_C_U8_UDS_SID_READEXTDATARECBYELEM,                0x0004, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x01, 0x02, 0x03 }, { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE }, { { 0u, std::make_pair( 0u, std::numeric_limits<uint8_t>::max() ) } } }//ReadEDRecordByDataElement for EDRN 4
   ,{ DIA_C_U8_UDS_SID_READEXTDATARECBYELEM,                0x0005, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x01, 0x02, 0x03 }, { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE }, { { 0u, std::make_pair( 0u, std::numeric_limits<uint8_t>::max() ) } } }//ReadEDRecordByDataElement for EDRN 5
#endif
};

dia_EngineConfig::dia_EngineConfig( void )
   : engine::EngineServerConfiguration( "dia_EngineConfig" )
{
   DIA_TR_SCOPE();

   (void) dia_EngineConfig::loadConfiguration();
   (void) dia_EngineConfig::loadConfigurationInternal();
}

dia_EngineConfig::~dia_EngineConfig( void )
{
}

tDiaResult dia_EngineConfig::loadConfiguration()
{
   DIA_TR_SCOPE();
   ukernel::ConfigurationManager* pConfigurationManager = ukernel::getInstanceOfConfigurationManager();

   if( nullptr == pConfigurationManager )
   {
      return DIA_FAILED;
   }

   vector<ServiceInfo>      srvInfoRep;
   vector<ServiceDataItem>  srvDataRep;
   std::vector<std::string> sessionsPath { "DCM", "SessionParams" };
   std::vector<std::string> serviceTablePath { "DCM", "ServiceTable" };

   auto servicetableCfgItems = pConfigurationManager->queryConfigurationItem( serviceTablePath );

   if( nullptr != servicetableCfgItems )
   {
      for( unsigned int idx = 0U; idx < servicetableCfgItems->getNumberOfChildren(); ++idx )
      {
         auto serviceInfoCfg = servicetableCfgItems->getChildren( idx );

         if( nullptr != serviceInfoCfg )
         {
            uint8_t            sid {};
            ServiceInfo        serviceInfo;
            std::set<uint8_t>  supportedSessions;
            std::set<uint32_t> reqSecLvls;

            serviceInfoCfg->getAttributeByID( "ServiceId", sid );
            serviceInfo.mSID        = sid;
            serviceInfo.mAccessInfo = DIA_C_U8_UDS_SERVICE_SUPPORTED;

            for( unsigned int idx1 = 0U; idx1 < serviceInfoCfg->getNumberOfChildren(); ++idx1 )
            {
               ServiceDataItem serviceDataItem;

               auto serviceDataCfg = serviceInfoCfg->getChildren( idx1 );

               if( nullptr != serviceDataCfg )
               {
                  uint16_t subFuncId { 0u };
                  serviceDataCfg->getAttributeByID( "SubFuncId", subFuncId );
                  uint8_t runLevel { 0u };
                  serviceDataCfg->getAttributeByID( "RunLevel", runLevel );
                  uint16_t didLen { 0u };
                  serviceDataCfg->getAttributeByID( "LengthOfDID", didLen );
                  std::vector<uint8_t> allowedSessions;
                  serviceDataCfg->getAttributeByID( "allowedSessions", allowedSessions );
                  std::vector<uint32_t> reqSecaLvls;
                  serviceDataCfg->getAttributeByID( "reqSecLvls", reqSecaLvls );

                  std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap;

                  if( DIA_SUCCESS != serviceDataCfg->getAttributeByID( "BytesLengthMap", bytesLengthMap ) )
                  {
                     DIA_TR_INF( "BytesLengthMap couldn't be read." );
                     std::pair<uint32_t, uint32_t> tmpLength = std::make_pair( 0u, std::numeric_limits<uint32_t>::max() );
                     bytesLengthMap[0] = tmpLength;
                  }
                  std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesRespLengthMap;

                  if( DIA_SUCCESS != serviceDataCfg->getAttributeByID( "BytesRespLengthMap", bytesRespLengthMap ) )
                  {
                     DIA_TR_INF( "BytesRespLengthMap couldn't be read." );
                     std::pair<uint32_t, uint32_t> tmpLength = std::make_pair( 0u, std::numeric_limits<uint32_t>::max() );
                     bytesRespLengthMap[0] = tmpLength;
                  }

                  supportedSessions.insert( allowedSessions.begin(), allowedSessions.end() );
                  reqSecLvls.insert( reqSecaLvls.begin(), reqSecaLvls.end() );

                  serviceDataItem.mSID                     = sid;
                  serviceDataItem.mDID                     = subFuncId;
                  serviceDataItem.mDIDLen                  = didLen;
                  serviceDataItem.mRunLevel                = runLevel;
                  serviceDataItem.mBytesLengthMap          = bytesLengthMap;
                  serviceDataItem.mBytesRespLengthMap      = bytesRespLengthMap;
                  serviceDataItem.mSupportedSessions       = allowedSessions;
                  serviceDataItem.mSupportedSecurityLevels = reqSecaLvls;
                  serviceInfo.mDIDLen                      = didLen;

   #if defined( DIA_ENABLE_DBG_TRACE )
                  DIA_DBG_TR_VRB( "serviceDataItem  mSID                     = %u (0x%x)", static_cast<uint32_t>( serviceDataItem.mSID ), static_cast<uint32_t>( serviceDataItem.mSID ) );
                  DIA_DBG_TR_VRB( "serviceDataItem  mDID                     = %u (0x%x)", static_cast<uint32_t>( serviceDataItem.mDID ), static_cast<uint32_t>( serviceDataItem.mDID ) );
                  DIA_DBG_TR_VRB( "serviceDataItem  mDIDLen                  = %u", static_cast<uint32_t>( serviceDataItem.mDIDLen ) );
                  DIA_DBG_TR_VRB( "serviceDataItem  mRunLevel                = %u", static_cast<uint32_t>( serviceDataItem.mRunLevel ) );

                  for( auto const element : serviceDataItem.mSupportedSessions )
                  {
                     DIA_DBG_TR_VRB( "serviceDataItem  mSupportedSessions       = %u", static_cast<uint32_t>( element ) );
                  }

                  for( auto const element : serviceDataItem.mSupportedSecurityLevels )
                  {
                     DIA_DBG_TR_VRB( "serviceDataItem  mSupportedSecurityLevels = %u", static_cast<uint32_t>( element ) );
                  }

                  for( auto val : serviceDataItem.mBytesLengthMap )
                  {
                     DIA_DBG_TR_VRB( "serviceDataItem  mBytesLengthMap Key = %u", static_cast<uint32_t>( val.first ) );
                     DIA_DBG_TR_VRB( "serviceDataItem  mBytesLengthMap Min = %u", static_cast<uint32_t>( val.second.first ) );
                     DIA_DBG_TR_VRB( "serviceDataItem  mBytesLengthMap Max = %u", static_cast<uint32_t>( val.second.second ) );
                  }

                  for( auto val : serviceDataItem.mBytesRespLengthMap )
                  {
                     DIA_DBG_TR_VRB( "serviceDataItem  mBytesRespLengthMap Key = %u", static_cast<uint32_t>( val.first ) );
                     DIA_DBG_TR_VRB( "serviceDataItem  mBytesRespLengthMap Min = %u", static_cast<uint32_t>( val.second.first ) );
                     DIA_DBG_TR_VRB( "serviceDataItem  mBytesRespLengthMap Max = %u", static_cast<uint32_t>( val.second.second ) );
                  }
   #endif // DIA_ENABLE_DBG_TRACE
                  srvDataRep.push_back( serviceDataItem );
               }
               else
               {
                  DIA_TR_ERR( "Service Data config item not found" );
               }
            }

            size_t index { 0U };
            memset( &serviceInfo.mSupportedSessions, 0, sizeof( serviceInfo.mSupportedSessions ) );
            memset( &serviceInfo.mSupportedSecurityLevels, 0, sizeof( serviceInfo.mSupportedSecurityLevels ) );

            for( auto iterAllowedSession = supportedSessions.begin(); iterAllowedSession != supportedSessions.end() && index < DIA_C_U16_MAX_SESSION_PER_ENGINE; ++iterAllowedSession )
            {
               serviceInfo.mSupportedSessions[index++] = *iterAllowedSession;
            }
            index = 0U;

            for( auto iterReqSecaLvls = reqSecLvls.begin(); iterReqSecaLvls != reqSecLvls.end() && index < DIA_C_U16_MAX_SECURITY_LEVELS_PER_ENGINE; ++iterReqSecaLvls )
            {
               serviceInfo.mSupportedSecurityLevels[index++] = *iterReqSecaLvls;
            }
            supportedSessions.clear();
            reqSecLvls.clear();
            srvInfoRep.push_back( serviceInfo );
         }
         else
         {
            DIA_TR_ERR( "Service Info config not found" );
         }
      }
      DIA_TR_INF( "DIA SERVICE ACCESS INFORMATION " );

      for( const auto& elem: srvInfoRep )
      {
         DIA_TR_INF( "SID = 0x%x, Access info = %d  DID Length = %d", elem.mSID, elem.mAccessInfo, elem.mDIDLen );
         DIA_TR_INF( "Supported sessions = %d, %d, %d", elem.mSupportedSessions[0], elem.mSupportedSessions[1], elem.mSupportedSessions[2], elem.mSupportedSessions[3] );
         DIA_TR_INF( "Req Sec Levels = %x, %x, %x", elem.mSupportedSecurityLevels[0], elem.mSupportedSecurityLevels[1], elem.mSupportedSecurityLevels[2], elem.mSupportedSecurityLevels[3] );
      }

      DIA_TR_INF( "SERVICE SUBFUNCTION ACCESS INFORMATION" );

      for( const auto& elem: srvDataRep )
      {
         DIA_TR_INF( "SID = 0x%x  DID = 0x%x  DID Length = %d  Run Level = %d ", elem.mSID, elem.mDID, elem.mDIDLen, elem.mRunLevel );
         DIA_TR_INF( "Supported sessions = %d, %d, %d", elem.mSupportedSessions[0], elem.mSupportedSessions[1], elem.mSupportedSessions[2], elem.mSupportedSessions[3] );
         DIA_TR_INF( "Req Sec Levels = %x, %x, %x", elem.mSupportedSecurityLevels[0], elem.mSupportedSecurityLevels[1], elem.mSupportedSecurityLevels[2], elem.mSupportedSecurityLevels[3] );
      }
   }
   else
   {
      DIA_TR_ERR( "Config item ServiceTable not found" );
   }

   DIA_TR_INF( "### LOADING SUPPORTED SESSIONS (VRTE Prototype) ###" );
   loadSessions( sessionsPath );

   DIA_TR_INF( "### LOADING SERVICE ACCESS INFORMATION (VRTE Prototype) ###" );
   loadServiceInfo( srvInfoRep );

   DIA_TR_INF( "### LOADING SERVICE SUBFUNCTION ACCESS INFORMATION (VRTE Prototype) ###" );
   loadServiceInfo( srvDataRep );

   DIA_TR_INF( "### LOADING SESSION TIMING PARAMETERS INFORMATION (VRTE Prototype) ###" );
   loadSessionTimingParameters( sessionsPath );

   DIA_TR_INF( "### LOADING DIAGNOSTIC COMMON PROPERTIES (VRTE Prototype) ###" );
   loadDiagCommonProperties();

   DIA_TR_INF( "### LOADING MANUFACTURER AND SUPPLIER CHECK PARAMETERS ###" );
   (void) loadManufacturerSupplierConfiguration();

   return DIA_SUCCESS;
}

tDiaResult dia_EngineConfig::loadConfigurationInternal( void )
{
   DIA_TR_SCOPE();

   if( sizeof( serviceInfoInternalRep ) )
   {
      DIA_TR_INF( "### LOADING SERVICE ACCESS INFORMATION - INTERNAL (VRTE Prototype) ###" );
      uint16_t            repSize = static_cast<uint16_t>( sizeof( serviceInfoInternalRep ) / sizeof( serviceInfoInternalRep[0] ) );
      vector<ServiceInfo> srvInfoRep( serviceInfoInternalRep, serviceInfoInternalRep + repSize );

      loadServiceInfo( srvInfoRep );
   }
   else
   {
      DIA_TR_INF( "serviceInfoInternalRep is empty." );
   }

   if( sizeof( serviceDataInfoInternalRep ) )
   {
      DIA_TR_INF( "### LOADING SERVICE SUBFUNCTION ACCESS INFORMATION - INTERNAL (VRTE Prototype) ###" );
      uint16_t                repSize    = static_cast<uint16_t>( sizeof( serviceDataInfoInternalRep ) / sizeof( serviceDataInfoInternalRep[0] ) );
      vector<ServiceDataItem> srvDataRep = vector<ServiceDataItem>( serviceDataInfoInternalRep, serviceDataInfoInternalRep + repSize );

      loadServiceInfo( srvDataRep );
   }
   else
   {
      DIA_TR_INF( "serviceDataInfoInternalRep is empty." );
   }

   return DIA_SUCCESS;
}

tDiaResult dia_EngineConfig::loadManufacturerSupplierConfiguration()
{
   DIA_TR_SCOPE();

   ukernel::ConfigurationManager* pConfigurationManager = ukernel::getInstanceOfConfigurationManager();
   // Extract the parameters from Engine config
   std::vector<std::string> coreEngineConfigPath { "DCM", "CoreEngine", "ManufacturerSupplierValidation" };
   auto                     coreEngineCfgItems = pConfigurationManager->queryConfigurationItem( coreEngineConfigPath );

   if( nullptr != coreEngineCfgItems )
   {
      //extract the values from ECUCFG and set it
      coreEngineCfgItems->getAttributeByID( "ManufacturerValidation", mPermissionCheckManufacturerValue );
      coreEngineCfgItems->getAttributeByID( "SupplierValidation", mPermissionCheckSupplierValue );

      DIA_TR_INF( "ManufacturerValidation: %u ,SupplierValidation:%u ", mPermissionCheckManufacturerValue, mPermissionCheckSupplierValue );
   }
   else
   {
      DIA_TR_ERR( "CoreEngine config item not found" );
   }

   return DIA_SUCCESS;
}

void dia_EngineConfig::loadDiagCommonProperties()
{
   DIA_TR_SCOPE();
   uint16_t p2CounterMax { 0U };
   // Get value from Config
   ukernel::ConfigurationManager* pConfigurationManager = ukernel::getInstanceOfConfigurationManager();

   if( nullptr != pConfigurationManager )
   {
      // Extract the parameters from config
      std::vector<std::string> diagCommonPropsPath { "DCM", "DiagnosticCommonProps" };
      auto                     diagCommonPropItems = pConfigurationManager->queryConfigurationItem( diagCommonPropsPath );

      if( nullptr != diagCommonPropItems )
      {
         // extract the values from ConfigTree and set it
         tDiaResult retCode = diagCommonPropItems->getAttributeByID( "maxNumberOfResponsePending", p2CounterMax );

         if( DIA_SUCCESS == retCode )
         {
            DIA_TR_INF( "p2CounterMax: %u  ", p2CounterMax );
            props::PropertyManager* propMgr = props::getInstanceOfPropertyManager();

            if( nullptr != propMgr )
            {
               if( DIA_SUCCESS != propMgr->setProperty( dia::props::DIA_PROP_MAX_RESPONSE_PENDING_NRC, p2CounterMax ) )
               {
                  DIA_TR_WRN( "setProperty( props::DIA_PROP_MAX_RESPONSE_PENDING_NRC, p2CounterMax) failed" );
               }
            }
         }
         else
         {
            DIA_TR_WRN( "Could not read value for p2CounterMax" );
         }
      }
      else
      {
         DIA_TR_WRN( "diagCommonPropsPath is a nullptr" );
      }
   }
   else
   {
      DIA_TR_WRN( "ConfigurationManager is a nullptr" );
   }
}
