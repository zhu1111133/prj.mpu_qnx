/*!
 * \file
 *
 * \brief      Core Plugin: DoIP
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include "dia_CorePluginDoIP.h"

#include <dia_LockScope.h>
#include <dia_MicroCore.h>
#include <dia_Factory.h>

#include <udd_DriverFacade.h>
#include "dia_CommChannelDoIP.h"
#include "dia_DoIP.h"

// for ConfigurationTree
#include <dia_ConfigurationManager.h>
#include <dia_Logger.h>
#include <dia_ContextManager.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace doip {

//-----------------------------------------------------------------------------

CorePluginDoIP::CorePluginDoIP( std::string const f_name )
   : ukernel::Object(),
     Plugin( f_name ),
     m_SyncObj( std::string( std::string( getName() ) + "_LK" ).c_str() )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

CorePluginDoIP::~CorePluginDoIP()
{
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginDoIP::setup()
{
   DIA_TR_SCOPE();

   // read configuration from Factory or ConfigTree
   tDiaResult retCode { readConfigurationForDoIP() };

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginDoIP::shutdown()
{
   DIA_TR_SCOPE();

   ukernel::LockScope mScopeLock( m_SyncObj );

   tDiaResult retCode { shutdownChannelDoIP() };

   return retCode;
}

//-----------------------------------------------------------------------------

//! \TODO: Current Version of DoIP can not be splitted easily for Installation and Activation
tDiaResult CorePluginDoIP::factoryMethodActivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method(activate) with ctxtId 0x%08X", getName(), f_ctxtId );

   ukernel::LockScope mScopeLock( m_SyncObj );
   tDiaResult         retCode { makeChannelDoIP() };

   if( DIA_SUCCESS != retCode )
   {
      DIA_TR_WRN( "makeChannelDoIP DoIP Plugin failed." );
   }

   // activate DoIPStack
   if( nullptr != m_DoIPStack )
   {
      retCode = m_DoIPStack->activate();
   }
   else
   {
      DIA_TR_FAT( "m_DoIPStack is a nullptr." );
   }

   if( DIA_SUCCESS == retCode )
   {
      // create the communication channel instance
      CommChannelDoIP* pCommChannelDoIP = getInstanceOfCommChannelDoIP();

      if( nullptr != pCommChannelDoIP )
      {
         registerCommunicationChannels( pCommChannelDoIP );

#ifdef __SIMULATION_MODE__
         DoIPSenderMock* pDoIPSender = new DoIPSenderMock;
         pCommChannelDoIP->setSender( pDoIPSender );
#endif
      }
      else
      {
         retCode = DIA_FAILED;
         DIA_TR_WRN( "getInstanceOfCommChannelDoIP failed." );
      }
   }
   else
   {
      DIA_TR_ERR( "Activation of DoIPStack failed." );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginDoIP::readConfigurationForDoIP()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   // check if we have a Factory or need to create a DoIP-config here
   if( !m_FactoryMethod.empty() )
   {
      // uCore
      ukernel::MicroCore* const pMicroCore { ukernel::getInstanceOfMicroCore() };

      if( nullptr != pMicroCore )
      {
         // Get reference to Factory
         ukernel::Factory& factory { pMicroCore->getFactoryRef() };

         auto const retCodeCallFactory = factory.callFactoryMethodGeneric<GenericDoIPCfg>( m_FactoryMethod );

         // check if we could call the factory method
         if( DIA_SUCCESS == retCodeCallFactory.first )
         {
            m_DoIP_Cfg = retCodeCallFactory.second;
         }
         else
         {
            DIA_TR_INF( "Creating DoIP Config via Factory Method failed. We parse DoIP Config by our own." );
            m_DoIP_Cfg = readDataFromConfigurationTree( { "DoIP" } );
         }
      }
      else
      {
         DIA_TR_WRN( "pMicroCore is a nullptr" );
      }
   }
   else
   {
      // \TODO create here config
      DIA_TR_WRN( "m_FactoryMethod is empty" );
      m_DoIP_Cfg = readDataFromConfigurationTree( { "DoIP" } );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

GenericDoIPCfg CorePluginDoIP::readDataFromConfigurationTree( std::vector<std::string> const& f_ConfigPath )
{
   DIA_TR_SCOPE();
   //! DoIP Creator
   static doip::DoipChannelCreator creator;

   //! TargetSaToRoutingActivationTarget array generator
   static std::vector<doip::DoIPConfig::TargetSaToRoutingActivationTarget> dia_DoIPTargets = [&f_ConfigPath]() -> std::vector<doip::DoIPConfig::TargetSaToRoutingActivationTarget>
                                                                                             {
                                                                                                ukernel::ConfigurationManager const* const pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

                                                                                                std::vector<doip::DoIPConfig::TargetSaToRoutingActivationTarget> retVal;

                                                                                                if( nullptr == pConfigurationManager )
                                                                                                {
                                                                                                   DIA_TR_WRN( "ukernel::getInstanceOfConfigurationManager( ) returned a nullptr." );
                                                                                                }
                                                                                                else
                                                                                                {
                                                                                                   std::vector<std::string> l_ConfigPath;

                                                                                                   l_ConfigPath.insert( std::end( l_ConfigPath ), std::begin( f_ConfigPath ), std::end( f_ConfigPath ) );
                                                                                                   l_ConfigPath.push_back( "Server" );
                                                                                                   l_ConfigPath.push_back( "TargetSaToRoutingActivationTarget" );

                                                                                                   // query configuration item
                                                                                                   std::shared_ptr<ukernel::ConfigurationItem const> const DoIP_ConfigItem { pConfigurationManager->queryConfigurationItem( l_ConfigPath ) };

                                                                                                   if( nullptr == DoIP_ConfigItem )
                                                                                                   {
                                                                                                      DIA_TR_WRN( "Query configuration item from TargetSaToRoutingActivationTarget returned a nullptr." );
                                                                                                   }
                                                                                                   else
                                                                                                   {
                                                                                                      DIA_TR_INF( "%s has #OfChildren = %u", DoIP_ConfigItem->getName(), DoIP_ConfigItem->getNumberOfChildren() );

                                                                                                      for( std::size_t i { 0U }; i < DoIP_ConfigItem->getNumberOfChildren(); ++i )
                                                                                                      {
                                                                                                         std::shared_ptr<ukernel::ConfigurationItem const> const DoIP_ConfigItem_child { DoIP_ConfigItem->getChildren( static_cast<uint32_t>( i ) ) };

                                                                                                         if( nullptr != DoIP_ConfigItem_child )
                                                                                                         {
                                                                                                            DIA_TR_INF( "Loading TargetSA to Routing Activation Target %s", DoIP_ConfigItem_child->getName() );
                                                                                                            uint16_t   l_TargetSa { 0U };
                                                                                                            tDiaResult result { DoIP_ConfigItem_child->getAttributeByID( "TargetSa", l_TargetSa ) };

                                                                                                            if( DIA_SUCCESS != result )
                                                                                                            {
                                                                                                               DIA_TR_WRN( "getAttributeByID: for TargetSa failed." );
                                                                                                            }

                                                                                                            uint8_t l_Type { 0U };
                                                                                                            result = DoIP_ConfigItem_child->getAttributeByID( "Type", l_Type );

                                                                                                            if( DIA_SUCCESS != result )
                                                                                                            {
                                                                                                               DIA_TR_INF( "getAttributeByID: for Type failed." );
                                                                                                            }

                                                                                                            uint16_t l_TargetRouting { 0U };
                                                                                                            result = DoIP_ConfigItem_child->getAttributeByID( "TargetRouting", l_TargetRouting );

                                                                                                            if( DIA_SUCCESS != result )
                                                                                                            {
                                                                                                               DIA_TR_WRN( "getAttributeByID: for TargetRouting failed." );
                                                                                                            }

                                                                                                            uint32_t l_TargetBaseAddr { 0U };
                                                                                                            result = DoIP_ConfigItem_child->getAttributeByID( "TargetBaseAddr", l_TargetBaseAddr );

                                                                                                            if( DIA_SUCCESS != result )
                                                                                                            {
                                                                                                               DIA_TR_INF( "getAttributeByID: for TargetBaseAddr failed." );
                                                                                                            }

                                                                                                            uint16_t l_TargetAddrExt { 0U };
                                                                                                            result = DoIP_ConfigItem_child->getAttributeByID( "TargetAddrExt", l_TargetAddrExt );

                                                                                                            if( DIA_SUCCESS != result )
                                                                                                            {
                                                                                                               DIA_TR_INF( "getAttributeByID: for TargetAddrExt failed." );
                                                                                                            }

                                                                                                            uint8_t l_BusNumber { 0U };
                                                                                                            result = DoIP_ConfigItem_child->getAttributeByID( "BusNumber", l_BusNumber );

                                                                                                            if( DIA_SUCCESS != result )
                                                                                                            {
                                                                                                               DIA_TR_WRN( "getAttributeByID: for BusNumber failed." );
                                                                                                            }

                                                                                                            retVal.push_back( { l_TargetSa, { static_cast<DoIP_ChannelType>( l_Type ), l_TargetRouting, l_TargetBaseAddr, l_TargetAddrExt, l_BusNumber } } );
                                                                                                         }
                                                                                                      }
                                                                                                   }
                                                                                                }

                                                                                                return retVal;
                                                                                             } ();

   //! RouteNumber_to_RouteCfg array generator
   static std::vector<doip::DoIPConfig::RouteNumber_to_RouteCfg> dia_DoIPRoutes = [&f_ConfigPath]() -> std::vector<doip::DoIPConfig::RouteNumber_to_RouteCfg>
                                                                                  {
                                                                                     std::vector<doip::DoIPConfig::RouteNumber_to_RouteCfg> retVal;

                                                                                     ukernel::ConfigurationManager const* const pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

                                                                                     if( nullptr == pConfigurationManager )
                                                                                     {
                                                                                        DIA_TR_WRN( "ukernel::getInstanceOfConfigurationManager( ) returned a nullptr." );
                                                                                     }
                                                                                     else
                                                                                     {
                                                                                        std::vector<std::string> l_ConfigPath;

                                                                                        l_ConfigPath.insert( std::end( l_ConfigPath ), std::begin( f_ConfigPath ), std::end( f_ConfigPath ) );

                                                                                        // query configuration item
                                                                                        std::shared_ptr<ukernel::ConfigurationItem const> const DoIP_ConfigItem { pConfigurationManager->queryConfigurationItem( l_ConfigPath ) };

                                                                                        uint8_t l_route_number_local { 2U };
                                                                                        bool    l_authentication_required { false };

                                                                                        if( nullptr != DoIP_ConfigItem )
                                                                                        {
                                                                                           DoIP_ConfigItem->getAttributeByID( "RouteNumberLocal", l_route_number_local );
                                                                                           DoIP_ConfigItem->getAttributeByID( "AuthenticationRequired", l_authentication_required );

                                                                                           retVal.push_back( { l_route_number_local, l_authentication_required } );
                                                                                        }
                                                                                     }

                                                                                     return retVal;
                                                                                  } ();

   //! RouteNumberToRouteTarget array generator
   static const std::vector<doip::DoIPConfig::RouteNumberToRouteTarget> dia_DoIPRouteTargets = [&f_ConfigPath]() -> std::vector<doip::DoIPConfig::RouteNumberToRouteTarget>
                                                                                               {
                                                                                                  DIA_TR_INF( "Create doip::DoIPConfig::RouteNumberToRouteTarget" );
                                                                                                  std::vector<doip::DoIPConfig::RouteNumberToRouteTarget> retVal;

                                                                                                  ukernel::ConfigurationManager const* const pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

                                                                                                  if( nullptr == pConfigurationManager )
                                                                                                  {
                                                                                                     DIA_TR_WRN( "ukernel::getInstanceOfConfigurationManager( ) returned a nullptr." );
                                                                                                  }
                                                                                                  else
                                                                                                  {
                                                                                                     std::vector<std::string> l_ConfigPath;

                                                                                                     l_ConfigPath.insert( std::end( l_ConfigPath ), std::begin( f_ConfigPath ), std::end( f_ConfigPath ) );
                                                                                                     l_ConfigPath.push_back( "Server" );
                                                                                                     l_ConfigPath.push_back( "RouteNumberToRouteTarget" );

                                                                                                     // query configuration item
                                                                                                     std::shared_ptr<ukernel::ConfigurationItem const> const DoIP_ConfigItem { pConfigurationManager->queryConfigurationItem( l_ConfigPath ) };

                                                                                                     if( nullptr == DoIP_ConfigItem )
                                                                                                     {
                                                                                                        DIA_TR_WRN( "Query configuration item from RouteNumberToRouteTarget returned a nullptr." );
                                                                                                     }
                                                                                                     else
                                                                                                     {
                                                                                                        DIA_TR_INF( "%s has #OfChildren = %u", DoIP_ConfigItem->getName(), DoIP_ConfigItem->getNumberOfChildren() );

                                                                                                        for( std::size_t i { 0U }; i < DoIP_ConfigItem->getNumberOfChildren(); ++i )
                                                                                                        {
                                                                                                           std::shared_ptr<ukernel::ConfigurationItem const> const DoIP_ConfigItem_child { DoIP_ConfigItem->getChildren( static_cast<uint32_t>( i ) ) };

                                                                                                           if( nullptr != DoIP_ConfigItem_child )
                                                                                                           {
                                                                                                              uint16_t   l_TargetSa { 0U };
                                                                                                              tDiaResult result { DoIP_ConfigItem_child->getAttributeByID( "TargetSa", l_TargetSa ) };

                                                                                                              if( DIA_SUCCESS != result )
                                                                                                              {
                                                                                                                 DIA_TR_WRN( "getAttributeByID: for TargetSa failed." );
                                                                                                              }

                                                                                                              uint8_t l_RouteNumber { 0U };
                                                                                                              result = DoIP_ConfigItem_child->getAttributeByID( "RouteNumber", l_RouteNumber );

                                                                                                              if( DIA_SUCCESS != result )
                                                                                                              {
                                                                                                                 DIA_TR_WRN( "getAttributeByID: for RouteNumber failed." );
                                                                                                              }

                                                                                                              retVal.push_back( { l_RouteNumber, l_TargetSa } );
                                                                                                           }
                                                                                                        }
                                                                                                     }
                                                                                                  }

                                                                                                  return retVal;
                                                                                               } ();

   //! TesterSaToTesterCfg array generator
   static const std::vector<doip::DoIPConfig::TesterSaToTesterCfg> dia_DoIPTesters = [&f_ConfigPath]() -> std::vector<doip::DoIPConfig::TesterSaToTesterCfg>
                                                                                     {
                                                                                        DIA_TR_INF( "Create doip::DoIPConfig::TesterSaToTesterCfg" );
                                                                                        std::vector<doip::DoIPConfig::TesterSaToTesterCfg> retVal;

                                                                                        ukernel::ConfigurationManager const* const pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

                                                                                        if( nullptr == pConfigurationManager )
                                                                                        {
                                                                                           DIA_TR_WRN( "ukernel::getInstanceOfConfigurationManager( ) returned a nullptr." );
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                           std::vector<std::string> l_ConfigPath;

                                                                                           l_ConfigPath.insert( std::end( l_ConfigPath ), std::begin( f_ConfigPath ), std::end( f_ConfigPath ) );
                                                                                           l_ConfigPath.push_back( "Server" );
                                                                                           l_ConfigPath.push_back( "TesterSaToTesterCfg" );

                                                                                           // query configuration item
                                                                                           std::shared_ptr<ukernel::ConfigurationItem const> const DoIP_ConfigItem { pConfigurationManager->queryConfigurationItem( l_ConfigPath ) };

                                                                                           if( nullptr == DoIP_ConfigItem )
                                                                                           {
                                                                                              DIA_TR_WRN( "Query configuration item from TesterSaToTesterCfg returned a nullptr." );
                                                                                           }
                                                                                           else
                                                                                           {
                                                                                              DIA_TR_INF( "%s has #OfChildren = %u", DoIP_ConfigItem->getName(), DoIP_ConfigItem->getNumberOfChildren() );

                                                                                              for( std::size_t i { 0U }; i < DoIP_ConfigItem->getNumberOfChildren(); ++i )
                                                                                              {
                                                                                                 std::shared_ptr<ukernel::ConfigurationItem const> const DoIP_ConfigItem_child { DoIP_ConfigItem->getChildren( static_cast<uint32_t>( i ) ) };

                                                                                                 if( nullptr != DoIP_ConfigItem_child )
                                                                                                 {
                                                                                                    uint16_t   valueTesterSa { 0U };
                                                                                                    tDiaResult result { DoIP_ConfigItem_child->getAttributeByID( "TesterSa", valueTesterSa ) };

                                                                                                    if( DIA_SUCCESS != result )
                                                                                                    {
                                                                                                       DIA_TR_WRN( "getAttributeByID: for TesterSa failed." );
                                                                                                    }

                                                                                                    uint16_t valueNumEchoBytesDiagAckNack { 20U };
                                                                                                    result = DoIP_ConfigItem_child->getAttributeByID( "NumEchoBytesDiagAckNack", valueNumEchoBytesDiagAckNack );

                                                                                                    if( DIA_SUCCESS != result )
                                                                                                    {
                                                                                                       DIA_TR_WRN( "getAttributeByID: for NumEchoBytesDiagAckNack failed." );
                                                                                                    }

                                                                                                    uint8_t valuePriority { 0U };
                                                                                                    result = DoIP_ConfigItem_child->getAttributeByID( "Priority", valuePriority );

                                                                                                    if( DIA_SUCCESS != result )
                                                                                                    {
                                                                                                       DIA_TR_WRN( "getAttributeByID: for Priority failed." );
                                                                                                    }

                                                                                                    retVal.push_back( { valueTesterSa, valueNumEchoBytesDiagAckNack, valuePriority } );
                                                                                                 }
                                                                                              }
                                                                                           }
                                                                                        }

                                                                                        return retVal;
                                                                                     } ();

   //! TesterSaToRouteNumber array generator
   static const std::vector<doip::DoIPConfig::TesterSaToRouteNumber> dia_DoIPTesterRoutes = [&f_ConfigPath]() -> std::vector<doip::DoIPConfig::TesterSaToRouteNumber>
                                                                                            {
                                                                                               DIA_TR_INF( "Create doip::DoIPConfig::TesterSaToRouteNumber" );
                                                                                               std::vector<doip::DoIPConfig::TesterSaToRouteNumber> retVal;

                                                                                               ukernel::ConfigurationManager const* const pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

                                                                                               if( nullptr == pConfigurationManager )
                                                                                               {
                                                                                                  DIA_TR_WRN( "ukernel::getInstanceOfConfigurationManager( ) returned a nullptr." );
                                                                                               }
                                                                                               else
                                                                                               {
                                                                                                  std::vector<std::string> l_ConfigPath;

                                                                                                  l_ConfigPath.insert( std::end( l_ConfigPath ), std::begin( f_ConfigPath ), std::end( f_ConfigPath ) );
                                                                                                  l_ConfigPath.push_back( "Server" );
                                                                                                  l_ConfigPath.push_back( "TesterSaToRouteNumber" );

                                                                                                  // query configuration item
                                                                                                  std::shared_ptr<ukernel::ConfigurationItem const> const DoIP_ConfigItem { pConfigurationManager->queryConfigurationItem( l_ConfigPath ) };

                                                                                                  if( nullptr == DoIP_ConfigItem )
                                                                                                  {
                                                                                                     DIA_TR_WRN( "Query configuration item from TesterSaToRouteNumber returned a nullptr." );
                                                                                                  }
                                                                                                  else
                                                                                                  {
                                                                                                     DIA_TR_INF( "%s has #OfChildren = %u", DoIP_ConfigItem->getName(), DoIP_ConfigItem->getNumberOfChildren() );

                                                                                                     for( std::size_t i { 0U }; i < DoIP_ConfigItem->getNumberOfChildren(); ++i )
                                                                                                     {
                                                                                                        std::shared_ptr<ukernel::ConfigurationItem const> const DoIP_ConfigItem_child { DoIP_ConfigItem->getChildren( static_cast<uint32_t>( i ) ) };

                                                                                                        if( nullptr != DoIP_ConfigItem_child )
                                                                                                        {
                                                                                                           uint16_t   valueTesterSa { 0U };
                                                                                                           tDiaResult result { DoIP_ConfigItem_child->getAttributeByID( "TesterSa", valueTesterSa ) };

                                                                                                           if( DIA_SUCCESS != result )
                                                                                                           {
                                                                                                              DIA_TR_WRN( "getAttributeByID: for TesterSa failed." );
                                                                                                           }

                                                                                                           uint8_t valueRouteNumber { 2U };
                                                                                                           result = DoIP_ConfigItem_child->getAttributeByID( "RouteNumber", valueRouteNumber );

                                                                                                           if( DIA_SUCCESS != result )
                                                                                                           {
                                                                                                              DIA_TR_WRN( "getAttributeByID: for RouteNumber failed." );
                                                                                                           }

                                                                                                           retVal.push_back( { valueTesterSa, valueRouteNumber } );
                                                                                                        }
                                                                                                     }
                                                                                                  }
                                                                                               }

                                                                                               return retVal;
                                                                                            } ();

   //! dia_DoIPLocalCfg array generator
   static const DoIPLocalCfg dia_DoIPLocalCfg = [&f_ConfigPath]( ) -> DoIPLocalCfg
                                                {
                                                   uint8_t l_doIpProtocolVersion { 0x02U };
                                                   uint8_t l_doIpProtocolVersionInv { 0xFDU };

                                                   std::string l_EthernetName { dia::doip::FeatureToggle::FEATURE_COMMCHANNEL_DOIP_ETHERNETNAME_INIT_VALUE };
                                                   uint8_t     l_BusNumberEthernet { 0U };
                                                   uint16_t    l_Port { 13400U };
                                                   uint16_t    l_doipSaLocal { 0U };
                                                   std::string l_eid { "000000000000" };
                                                   std::string l_GID { "000000000000" };
                                                   std::string l_VIN { "00000000000000000" };
                                                   bool        l_OEM_Specific_Routing_Activation_Response_Bytes_Used { false };
                                                   bool        l_GID_VIN_Status_Byte_Used { false };
                                                   uint32_t    l_DoIP_Config_Parameter { 0U };
                                                   uint8_t     l_u8DoIP_Config_Parameter { 0U };
                                                   uint32_t    l_AliveCheckResponseTimeout { 500U };
                                                   uint32_t    l_GeneralInactivityTime { 300000U };
                                                   uint32_t    l_InitialInactivityTime { 2000U };
                                                   uint32_t    l_InitialVehicleAnnouncementTime { 100U };
                                                   uint32_t    l_VehicleAnnouncementInterval { 500U };
                                                   uint8_t     l_Vehicle_Announcement_Repetition { 3U };
                                                   uint32_t    l_TCPBufferSize { 131072U };
                                                   uint32_t    l_TcpMaxMessageSize { 1048596U };
                                                   uint32_t    l_UdpBufferSize { 128U };

                                                   ukernel::ConfigurationManager const* const pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

                                                   if( nullptr == pConfigurationManager )
                                                   {
                                                      DIA_TR_WRN( "ukernel::getInstanceOfConfigurationManager( ) returned a nullptr." );
                                                   }
                                                   else
                                                   {
                                                      std::vector<std::string> l_ConfigPath;

                                                      l_ConfigPath.insert( std::end( l_ConfigPath ), std::begin( f_ConfigPath ), std::end( f_ConfigPath ) );

                                                      // query configuration item
                                                      std::shared_ptr<ukernel::ConfigurationItem const> const DoIP_ConfigItem { pConfigurationManager->queryConfigurationItem( l_ConfigPath ) };

                                                      if( nullptr != DoIP_ConfigItem )
                                                      {
                                                         DoIP_ConfigItem->getAttributeByID( "DoIpProtocolVersion", l_doIpProtocolVersion );
                                                         l_doIpProtocolVersionInv = static_cast<uint8_t>( ~l_doIpProtocolVersion );
                                                         DoIP_ConfigItem->getAttributeByID( "EthernetName", l_EthernetName );
                                                         DoIP_ConfigItem->getAttributeByID( "BusNumberEthernet", l_BusNumberEthernet );
                                                         DoIP_ConfigItem->getAttributeByID( "Port", l_Port );
                                                         DoIP_ConfigItem->getAttributeByID( "DoIpSaLocal", l_doipSaLocal );

                                                         // \TODO this should not be part of DoIP Config Subtree
                                                         DoIP_ConfigItem->getAttributeByID( "Eid", l_eid );
                                                         DoIP_ConfigItem->getAttributeByID( "Gid", l_GID );
                                                         DoIP_ConfigItem->getAttributeByID( "Vin", l_VIN );

                                                         DoIP_ConfigItem->getAttributeByID( "OemSpecificRoutingActivationResponseBytesUsed",
                                                                                            l_OEM_Specific_Routing_Activation_Response_Bytes_Used );
                                                         DoIP_ConfigItem->getAttributeByID( "GidVinStatusByteUsed", l_GID_VIN_Status_Byte_Used );

                                                         l_ConfigPath.insert( std::end( l_ConfigPath ), "Server" );
                                                         std::shared_ptr<ukernel::ConfigurationItem const> const DoIP_ConfigServerItem { pConfigurationManager->queryConfigurationItem(
                                                                                                                                            l_ConfigPath ) };

                                                         if( nullptr != DoIP_ConfigServerItem )
                                                         {
                                                            tDiaResult result { DoIP_ConfigServerItem->getAttributeByID( "AliveCheckResponseTimeout", l_DoIP_Config_Parameter ) };

                                                            if( DIA_SUCCESS == result )
                                                            {
                                                               l_AliveCheckResponseTimeout = l_DoIP_Config_Parameter;
                                                            }
                                                            result = DoIP_ConfigServerItem->getAttributeByID( "GeneralInactivityTime", l_DoIP_Config_Parameter );

                                                            if( DIA_SUCCESS == result )
                                                            {
                                                               l_GeneralInactivityTime = l_DoIP_Config_Parameter;
                                                            }
                                                            result = DoIP_ConfigServerItem->getAttributeByID( "InitialInactivityTime", l_DoIP_Config_Parameter );

                                                            if( DIA_SUCCESS == result )
                                                            {
                                                               l_InitialInactivityTime = l_DoIP_Config_Parameter;
                                                            }
                                                            result = DoIP_ConfigServerItem->getAttributeByID( "InitialVehicleAnnouncementTime", l_DoIP_Config_Parameter );

                                                            if( DIA_SUCCESS == result )
                                                            {
                                                               l_InitialVehicleAnnouncementTime = l_DoIP_Config_Parameter;
                                                            }
                                                            result = DoIP_ConfigServerItem->getAttributeByID( "VehicleAnnouncementInterval", l_DoIP_Config_Parameter );

                                                            if( DIA_SUCCESS == result )
                                                            {
                                                               l_VehicleAnnouncementInterval = l_DoIP_Config_Parameter;
                                                            }
                                                            result = DoIP_ConfigServerItem->getAttributeByID( "VehicleAnnouncementRepetition", l_u8DoIP_Config_Parameter );

                                                            if( DIA_SUCCESS == result )
                                                            {
                                                               l_Vehicle_Announcement_Repetition = l_u8DoIP_Config_Parameter;
                                                            }

                                                            result = DoIP_ConfigServerItem->getAttributeByID( "TcpBufferSize", l_DoIP_Config_Parameter );

                                                            if( DIA_SUCCESS == result )
                                                            {
                                                               l_TCPBufferSize = l_DoIP_Config_Parameter;
                                                            }
                                                            result = DoIP_ConfigServerItem->getAttributeByID( "TcpMaxMessageSize", l_DoIP_Config_Parameter );

                                                            if( DIA_SUCCESS == result )
                                                            {
                                                               l_TcpMaxMessageSize = l_DoIP_Config_Parameter;
                                                            }
                                                            result = DoIP_ConfigServerItem->getAttributeByID( "UdpBufferSize", l_DoIP_Config_Parameter );

                                                            if( DIA_SUCCESS == result )
                                                            {
                                                               l_UdpBufferSize = l_DoIP_Config_Parameter;
                                                            }
                                                         }
                                                      }
                                                   }

                                                   return { l_doIpProtocolVersion,
                                                            l_doIpProtocolVersionInv,
                                                            l_EthernetName,
                                                            l_BusNumberEthernet,
                                                            l_Port,
                                                            l_doipSaLocal,
                                                            l_eid,
                                                            l_GID,
                                                            l_VIN,
                                                            l_OEM_Specific_Routing_Activation_Response_Bytes_Used,
                                                            l_GID_VIN_Status_Byte_Used,
                                                            l_AliveCheckResponseTimeout,
                                                            l_GeneralInactivityTime,
                                                            l_InitialInactivityTime,
                                                            l_InitialVehicleAnnouncementTime,
                                                            l_VehicleAnnouncementInterval,
                                                            l_Vehicle_Announcement_Repetition,
                                                            l_TCPBufferSize,
                                                            l_TcpMaxMessageSize,
                                                            l_UdpBufferSize };
                                                }();

   static doip::IDoIPChannelCreator* DoIPChannelCreators[] = { &creator };

   static doip::DoIPConfig dia_DoIPConfig = {
      &dia_DoIPLocalCfg,

      dia_DoIPTargets,
      dia_DoIPRoutes,
      dia_DoIPRouteTargets,
      dia_DoIPTesters,
      dia_DoIPTesterRoutes,

      DIA_NUM_ARR_ELEMS( DoIPChannelCreators ),
      DoIPChannelCreators,
   };

   return dia_DoIPConfig;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginDoIP::makeChannelDoIP()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   m_DoIPStack = std::make_unique<DoIPStack>();

   // use config generated by Factory or from ConfigTree
   tDiaResult retCodeDoIPSetup { m_DoIPStack->setup( m_DoIP_Cfg ) };

   if( DIA_SUCCESS != retCodeDoIPSetup )
   {
      DIA_TR_WRN( "DoIPStack setup failed." );
      retCode = retCodeDoIPSetup;
   }
   else
   {
      tDiaResult retCodeDoIPInstall { m_DoIPStack->install() };

      if( DIA_SUCCESS != retCodeDoIPInstall )
      {
         DIA_TR_WRN( "DoIPStack install failed." );
      }

      retCode = retCodeDoIPInstall;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginDoIP::shutdownChannelDoIP()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   if( nullptr != m_DoIPStack )
   {
      retCode = m_DoIPStack->shutdown();
      m_DoIPStack.reset( nullptr );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

void CorePluginDoIP::registerCommunicationChannels( CommChannelDoIP* f_pCommChannelDoIP )
{
   DIA_TR_SCOPE();

   if( nullptr == f_pCommChannelDoIP )
   {
      DIA_TR_WRN( "Unable to register the DoIP commchannel. Invalid pointer." );

      return;
   }

   // we might use the same communication channel for multiple engines. we need to register the communication channel for every configured engine mapping
   auto pCommChannelMgr = udd::getInstanceOfFacadeUDD();

   if( nullptr != pCommChannelMgr )
   {
      ukernel::ConfigurationManager const* const pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

      if( nullptr != pConfigurationManager )
      {
         std::vector<std::string> const& configTreePathTP { "TPLayer", "CommChannels" };
         // query configuration item
         std::shared_ptr<ukernel::ConfigurationItem const> const configItemCommChannels { pConfigurationManager->queryConfigurationItem( configTreePathTP ) };

         if( nullptr != configItemCommChannels )
         {
            DIA_TR_INF( "%s has #OfChildren = %u", configItemCommChannels->getName(), configItemCommChannels->getNumberOfChildren() );

            for( std::size_t childIndex { 0U }; childIndex < configItemCommChannels->getNumberOfChildren(); ++childIndex )
            {
               std::shared_ptr<ukernel::ConfigurationItem const> const configItemCommChannel { configItemCommChannels->getChildren( static_cast<uint32_t>( childIndex ) ) };

               if( nullptr != configItemCommChannel )
               {
                  DIA_TR_INF( "CorePluginDoIP: Checking protocol type of configured commchannel %s", configItemCommChannel->getName() );
                  std::string protocolName;
                  tDiaResult  result { configItemCommChannel->getAttributeByID( "TransportProtocol", protocolName ) };

                  if( DIA_SUCCESS == result )
                  {
                     if( "DoIP" == protocolName )
                     {
                        DIA_TR_INF( "CorePluginDoIP: Detected DoIP channel configuration" );
                        std::string engineMapping;
                        result = configItemCommChannel->getAttributeByID( "InstanceIdentifier", engineMapping );

                        if( DIA_SUCCESS == result )
                        {
                           auto channelUID = ukernel::getHashCodeFromString( engineMapping );

                           if( DIA_SUCCESS != pCommChannelMgr->addCommChannel( channelUID, *f_pCommChannelDoIP ) )
                           {
                              DIA_TR_WRN( "Registration of DoIP communication channel failed" );
                           }
                        }
                        else
                        {
                           DIA_TR_WRN( "CorePluginDoIP: Detected DoIP channel configuration without instance identifier!" );
                        }
                     }
                     else
                     {
                        DIA_TR_INF( "CorePluginDoIP: Skipping channel configuration. Wrong protocol type %s detected", protocolName.c_str() );
                     }
                  }
                  else
                  {
                     DIA_TR_WRN( "getAttributeByID: for TransportProtocol failed." );
                  }
               }
            }
         }
         else
         {
            std::string configTreePathTPString;

            for( const auto& part : configTreePathTP )
            {
               configTreePathTPString.append( part );
               configTreePathTPString.append( " / " );
            }

            DIA_TR_WRN( "Could not find Config Item: %s.", configTreePathTPString );
         }
      }
      else
      {
         DIA_TR_WRN( "ukernel::getInstanceOfConfigurationManager( ) returned a nullptr." );
      }
   }
   else
   {
      DIA_TR_WRN( "udd::getInstanceOfFacadeUDD() returned a nullptr." );
   }
}

} // namespace doip

} // namespace dia
