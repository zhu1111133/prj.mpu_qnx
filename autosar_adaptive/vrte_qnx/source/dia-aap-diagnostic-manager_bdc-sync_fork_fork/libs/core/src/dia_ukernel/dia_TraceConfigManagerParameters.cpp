/*!
 * \file
 *
 * \brief      This is a debug extension used for tracing the contents of the ConfigTree.
 *
 * \details    Can be activated with setting of DIA_ENABLE_DBG_TRACE.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_core.h>

#ifdef DIA_ENABLE_DBG_TRACE
#include <dia_TraceConfigManagerParameters.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace ukernel {

void TraceParameters::handleDoIp()
{
   DIA_TR_INF( "EXTFLATCFG: Data from %s", m_rootNameDoip.c_str() );

   dia::ukernel::ConfigurationManager const* const configurationManager_p { dia::ukernel::getInstanceOfConfigurationManager() };

   if( nullptr == configurationManager_p )
   {
      DIA_TR_WRN( "EXTFLATCFG: configurationManager_p is nullptr" );

      return;
   }
   std::vector<std::string>                                searchPath { m_rootNameDoip };
   std::shared_ptr<ukernel::ConfigurationItem const> const configItem_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItem_sp )
   {
      traceSearchPath( searchPath );

      handleStringValue( configItem_sp, "EthernetName" );
      handleStringValue( configItem_sp, "Eid" );
      handleStringValue( configItem_sp, "Gid" );
      handleNumericalValue<uint8_t>( configItem_sp, "BusNumberEthernet" );
      handleNumericalValue<uint8_t>( configItem_sp, "DoIpProtocolVersion" );
      handleNumericalValue<uint16_t>( configItem_sp, "DoIpSaLocal" );
      handleNumericalValue<uint8_t>( configItem_sp, "RouteNumberLocal" );
      handleNumericalValue<uint16_t>( configItem_sp, "Port" );
      handleStringValue( configItem_sp, "Vin" );
      handleStringValue( configItem_sp, "DynamicVinFactoryMethodName" );
      handleBooleanValue( configItem_sp, "OemSpecificRoutingActivationResponseBytesUsed" );
      handleBooleanValue( configItem_sp, "GidVinStatusByteUsed" );
   }
   else
   {
      DIA_TR_INF( "EXTFLATCFG: configItem_sp is nullptr" );
   }

   searchPath.clear();
   searchPath.push_back( m_rootNameDoip );
   searchPath.push_back( "Server" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemServer_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemServer_sp )
   {
      traceSearchPath( searchPath );

      handleNumericalValue<uint32_t>( configItemServer_sp, "AliveCheckResponseTimeout" );
      handleNumericalValue<uint32_t>( configItemServer_sp, "GeneralInactivityTime" );
      handleNumericalValue<uint32_t>( configItemServer_sp, "InitialInactivityTime" );
      handleNumericalValue<uint32_t>( configItemServer_sp, "InitialVehicleAnnouncementTime" );
      handleNumericalValue<uint16_t>( configItemServer_sp, "MaxUdpRequestPerMessage" );
      handleNumericalValue<uint32_t>( configItemServer_sp, "TcpBufferSize" );
      handleNumericalValue<uint32_t>( configItemServer_sp, "TcpMaxMessageSize" );
      handleNumericalValue<uint32_t>( configItemServer_sp, "UdpBufferSize" );
      handleNumericalValue<uint32_t>( configItemServer_sp, "VehicleAnnouncementInterval" );
      handleNumericalValue<uint8_t>( configItemServer_sp, "VehicleAnnouncementRepetition" );
   }

   searchPath.clear();
   searchPath.push_back( m_rootNameDoip );
   searchPath.push_back( "Server" );
   searchPath.push_back( "Thread" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemServerThread_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemServerThread_sp )
   {
      traceSearchPath( searchPath );

      handleNumericalValue<int32_t>( configItemServerThread_sp, "Priority" );
      handleNumericalValue<int32_t>( configItemServerThread_sp, "Scheduler" );
   }
   else
   {
      DIA_TR_INF( "EXTFLATCFG: configItemServerThread_sp is nullptr" );
   }

   searchPath.clear();
   searchPath.push_back( m_rootNameDoip );
   searchPath.push_back( "Server" );
   searchPath.push_back( "TargetSaToRoutingActivationTarget" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemServerTargetSaToRoutingActivationTarget_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemServerTargetSaToRoutingActivationTarget_sp )
   {
      traceSearchPath( searchPath );

      for( std::size_t i { 0U }; i < configItemServerTargetSaToRoutingActivationTarget_sp->getNumberOfChildren(); ++i )
      {
         std::shared_ptr<ukernel::ConfigurationItem const> const doIPConfigItemChild_sp { configItemServerTargetSaToRoutingActivationTarget_sp->getChildren( static_cast<uint32_t>( i ) ) };

         if( doIPConfigItemChild_sp )
         {
            handleNumericalValue<uint16_t>( doIPConfigItemChild_sp, "TargetSa" );
            handleNumericalValue<uint16_t>( doIPConfigItemChild_sp, "TargetRouting" );
            handleNumericalValue<uint8_t>( doIPConfigItemChild_sp, "BusNumber" );
         }
      }
   }
   else
   {
      DIA_TR_INF( "EXTFLATCFG: configItemServerTargetSaToRoutingActivationTarget_sp is nullptr" );
   }

   searchPath.clear();
   searchPath.push_back( m_rootNameDoip );
   searchPath.push_back( "Server" );
   searchPath.push_back( "RouteNumberToRouteTarget" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemServerRouteNumberToRouteTarget_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemServerRouteNumberToRouteTarget_sp )
   {
      traceSearchPath( searchPath );

      for( std::size_t i { 0U }; i < configItemServerRouteNumberToRouteTarget_sp->getNumberOfChildren(); ++i )
      {
         std::shared_ptr<ukernel::ConfigurationItem const> const doIPConfigItemChild_sp { configItemServerRouteNumberToRouteTarget_sp->getChildren( static_cast<uint32_t>( i ) ) };

         if( doIPConfigItemChild_sp )
         {
            handleNumericalValue<uint8_t>( doIPConfigItemChild_sp, "RouteNumber" );
            handleNumericalValue<uint16_t>( doIPConfigItemChild_sp, "TargetSa" );
         }
      }
   }

   searchPath.clear();
   searchPath.push_back( m_rootNameDoip );
   searchPath.push_back( "Server" );
   searchPath.push_back( "TesterSaToRouteNumber" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemServerTesterSaToRouteNumber_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemServerTesterSaToRouteNumber_sp )
   {
      traceSearchPath( searchPath );

      for( std::size_t i { 0U }; i < configItemServerTesterSaToRouteNumber_sp->getNumberOfChildren(); ++i )
      {
         std::shared_ptr<ukernel::ConfigurationItem const> const doIPConfigItemChild_sp { configItemServerTesterSaToRouteNumber_sp->getChildren( static_cast<uint32_t>( i ) ) };

         if( doIPConfigItemChild_sp )
         {
            handleNumericalValue<uint8_t>( doIPConfigItemChild_sp, "RouteNumber" );
            handleNumericalValue<uint16_t>( doIPConfigItemChild_sp, "TesterSa" );
         }
      }
   }
   else
   {
      DIA_TR_INF( "EXTFLATCFG: configItemServerTesterSaToRouteNumber_sp is nullptr" );
   }

   searchPath.clear();
   searchPath.push_back( m_rootNameDoip );
   searchPath.push_back( "Server" );
   searchPath.push_back( "TesterSaToTesterCfg" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemServerTesterSaToTesterCfg_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemServerTesterSaToTesterCfg_sp )
   {
      traceSearchPath( searchPath );

      for( std::size_t i { 0U }; i < configItemServerTesterSaToTesterCfg_sp->getNumberOfChildren(); ++i )
      {
         std::shared_ptr<ukernel::ConfigurationItem const> const doIPConfigItemChild_sp { configItemServerTesterSaToTesterCfg_sp->getChildren( static_cast<uint32_t>( i ) ) };

         if( doIPConfigItemChild_sp )
         {
            handleNumericalValue<uint16_t>( doIPConfigItemChild_sp, "TesterSa" );
            handleNumericalValue<uint16_t>( doIPConfigItemChild_sp, "NumEchoBytesDiagAckNack" );
            handleNumericalValue<uint8_t>( doIPConfigItemChild_sp, "Priority" );
         }
      }
   }
   else
   {
      DIA_TR_INF( "EXTFLATCFG: configItemServerTesterSaToTesterCfg_sp is nullptr" );
   }
}

void TraceParameters::handleUds()
{
   dia::ukernel::ConfigurationManager const* const configurationManager_p { dia::ukernel::getInstanceOfConfigurationManager() };

   if( nullptr == configurationManager_p )
   {
      DIA_TR_WRN( "EXTFLATCFG: configurationManager_p is nullptr" );

      return;
   }

   std::vector<std::string> searchPath { m_rootNameUds };

   DIA_TR_INF( "EXTFLATCFG: Data from %s", m_rootNameUds.c_str() );

   searchPath.push_back( "ConversationManager" );
   searchPath.push_back( "Thread" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemUdsConversationManagerThread_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemUdsConversationManagerThread_sp )
   {
      traceSearchPath( searchPath );

      handleNumericalValue<int32_t>( configItemUdsConversationManagerThread_sp, "Priority" );
      handleNumericalValue<int32_t>( configItemUdsConversationManagerThread_sp, "Scheduler" );
   }
   else
   {
      DIA_TR_INF( "EXTFLATCFG: configItemUdsConversationManagerThread_sp is nullptr" );
   }

   searchPath.clear();
   searchPath.push_back( m_rootNameUds );
   searchPath.push_back( "Engine" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemUdsEngine_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemUdsEngine_sp )
   {
      traceSearchPath( searchPath );

      handleNumericalValue<uint32_t>( configItemUdsEngine_sp, "MaxTimeValidationAndConfirmation" );
      handleNumericalValue<uint32_t>( configItemUdsEngine_sp, "MaxTimeWaitConfAndQuit" );
   }
   else
   {
      DIA_TR_INF( "EXTFLATCFG: configItemUdsEngine_sp is nullptr" );
   }

   searchPath.clear();
   searchPath.push_back( m_rootNameUds );
   searchPath.push_back( "Engine" );
   searchPath.push_back( "Thread" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemUdsEngineThread_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemUdsEngineThread_sp )
   {
      traceSearchPath( searchPath );

      handleNumericalValue<int32_t>( configItemUdsEngineThread_sp, "Priority" );
      handleNumericalValue<int32_t>( configItemUdsEngineThread_sp, "Scheduler" );
   }
   else
   {
      DIA_TR_INF( "EXTFLATCFG: configItemUdsEngineThread_sp is nullptr" );
   }

   searchPath.clear();
   searchPath.push_back( m_rootNameUds );
   searchPath.push_back( "ServiceHandler" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemUdsServiceHandler_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemUdsServiceHandler_sp )
   {
      traceSearchPath( searchPath );

      handleNumericalValue<uint32_t>( configItemUdsServiceHandler_sp, "MaxProcessingTime" );
   }
   else
   {
      DIA_TR_INF( "EXTFLATCFG: configItemUdsServiceHandler_sp is nullptr" );
   }
}

void TraceParameters::handleUcore()
{
   dia::ukernel::ConfigurationManager const* const configurationManager_p { dia::ukernel::getInstanceOfConfigurationManager() };

   if( nullptr == configurationManager_p )
   {
      DIA_TR_WRN( "EXTFLATCFG: configurationManager_p is nullptr" );

      return;
   }

   std::vector<std::string> searchPath { m_rootNameUCore };

   DIA_TR_INF( "EXTFLATCFG: Data from %s", m_rootNameUCore.c_str() );

   searchPath.push_back( m_rootNameUCore );
   searchPath.push_back( "Timer" );
   searchPath.push_back( "Thread" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemuCoreTimerThread_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemuCoreTimerThread_sp )
   {
      traceSearchPath( searchPath );

      handleNumericalValue<int32_t>( configItemuCoreTimerThread_sp, "Priority" );
      handleNumericalValue<int32_t>( configItemuCoreTimerThread_sp, "Scheduler" );
   }
   else
   {
      DIA_TR_INF( "EXTFLATCFG: configItemuCoreTimerThread_sp is nullptr" );
   }

   searchPath.clear();
   searchPath.push_back( m_rootNameUCore );
   searchPath.push_back( "Thread" );
   std::shared_ptr<ukernel::ConfigurationItem const> const configItemuCore_sp { configurationManager_p->queryConfigurationItem( searchPath ) };

   if( configItemuCore_sp )
   {
      traceSearchPath( searchPath );

      handleNumericalValue<int32_t>( configItemuCore_sp, "Priority" );
      handleNumericalValue<int32_t>( configItemuCore_sp, "Scheduler" );
   }
   else
   {
      DIA_TR_INF( "EXTFLATCFG: configItemuCore_sp is nullptr" );
   }
}

TraceParameters::TraceParameters( std::string const& f_rootNameDoip, std::string const& f_rootNameUds, std::string const& f_rootNameUCore )
   : m_rootNameDoip( f_rootNameDoip ),
     m_rootNameUds( f_rootNameUds ),
     m_rootNameUCore( f_rootNameUCore )
{
   DIA_TR_SCOPE();

   handleDoIp();
   handleUds();
   handleUcore();
}

} // namespace ukernel

} // namespace dia
#endif // DIA_ENABLE_DBG_TRACE
