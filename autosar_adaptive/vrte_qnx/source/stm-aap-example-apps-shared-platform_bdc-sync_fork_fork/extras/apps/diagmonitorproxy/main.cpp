//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//=============================================================================

#include "app.hpp"
#include "aracomutils.hpp"
#include "filewatcher.hpp"
#include "logging.hpp"
#include "stringutils.hpp"

#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor_proxy.h"
#include <ara/com/runtime/runtime.h>
#include <ara/com/types.h>

#include <cstdlib>  // EXIT_FAILURE
#include <map>
#include <memory>
#include <utility>  // pair
#include <vector>

static constexpr char c_AppName[]       = "/ara-diagmonapp";
static constexpr char c_aralogContext[] = "DIAM";

// Pairs of aralog instance identifier and proxy name.
// These instance identifiers are defined in
// stm_project/extras/plugins/ara_com/diagnostic_monitor/diagnosticmonitorplugin.cpp
static const std::vector<std::pair<std::string, std::string>> c_proxies {
   { "rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_rbdiag_eventmanagement/STM_DefaultFGStateTransitionFault_Event__rCRbDiagMonitor", "DefaultFG" },
#ifdef CM_ACTIVATED
   { "rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_rbdiag_eventmanagement/STM_ComponentStateTransitionFault_Event__rCRbDiagMonitor", "CM" },
#endif
   { "rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_rbdiag_eventmanagement/STM_MachineFGStateTransitionFault_Event__rCRbDiagMonitor", "MachineFG" } };


inline ara::core::Vector<::com::ServiceHandle> getProxyHandles( const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   constexpr std::uint32_t                                  SERVICE_MINOR_VERSION_DUMMY { 0U };
   ara::core::Result<ara::com::InstanceIdentifierContainer> instanceIds = ara::com::runtime::ResolveInstanceIDs( f_instanceSpecifier );

   if( !instanceIds.HasValue() )
   {
      LOG_FATAL() << "No instance IDs found for instance specifier:";

      ara::core::Abort( "No instance IDs found for instance specifier:" );
   }

   ara::core::Vector<::com::ServiceHandle> returnValue;

   returnValue.reserve( instanceIds.Value().size() );

   for( const ara::com::InstanceIdentifier& instanceId : instanceIds.Value() )
   {
      // This is using ara::com internals to create a handle without FindService
      ::com::ServiceHandle handle { instanceId.getDeploymentType(), instanceId.getInstanceId(), instanceId.getServiceId(), SERVICE_MINOR_VERSION_DUMMY };
      returnValue.emplace_back( std::move( handle ) );
   }

   return returnValue;
}

inline ::com::ServiceHandle getSingleProxyHandle( const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   auto serviceHandles { getProxyHandles( f_instanceSpecifier ) };

   if( serviceHandles.empty() )
   {
      LOG_FATAL() << "No instance IDs found for instance specifier:";
      ara::core::Abort( "No instance IDs found for instance specifier:" );
   }

   if( serviceHandles.size() > 1U )
   {
      LOG_WARN() << " There are more than 1 instance IDs for instance specifier: " << f_instanceSpecifier.ToString().data();
   }

   return serviceHandles.front();
}

int main( int argc, const char** argv )
{
   // Check envvars
   char* cecucfg_envvar_rootfolder = std::getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
   if (cecucfg_envvar_rootfolder != nullptr)
   {
      std::string ecucfg_envvar_rootfolder(cecucfg_envvar_rootfolder);
      LOG_INFO() << "ECUCFG_ENV_VAR_ROOTFOLDER: " << ecucfg_envvar_rootfolder ;
   }
   char* cprocessid = std::getenv("PROCESSIDENTIFIER");
   if (cprocessid != nullptr)
   {
      std::string processid(cprocessid);
      LOG_INFO() << "PROCESSIDENTIFIER: " << processid ;
   }

   CApp app( c_AppName, c_aralogContext );

   if( !app.init() )
   {
      return EXIT_FAILURE;
   }

   using proxy_t    = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy;
   using notifier_t = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction;

   std::vector<std::pair<std::unique_ptr<proxy_t>, std::string>> proxies;

   for(const auto& proxyConfig : c_proxies)
   {
      const auto& instance_id = std::get<0>( proxyConfig );
      const auto& name        = std::get<1>( proxyConfig );

      LOG_INFO() << "ConnectSync<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::"
         "CRbDiagMonitorProxy>(FNV1A32("
                 << quote( "rb_stm$" + instance_id ) << "))";
      // Approach using service discovery via find service. As for now disabled.
      // proxies.push_back( { ConnectSync_WithRetries<proxy_t>( getSingleProxyHandle( ara::core::InstanceSpecifier( instance_id ) ) ), name } );
      // Approach connecting directly to the provided interface using directly the instance_id
      proxies.push_back( { std::make_unique<proxy_t>( getSingleProxyHandle( ara::core::InstanceSpecifier( instance_id ) ) ), name } );
   }

   for(auto& proxyPair : proxies)
   {
      auto& proxy = std::get<0>( proxyPair );
      auto& name  = std::get<1>( proxyPair );

      if( nullptr == proxy.get() )
      {
         LOG_WARN() << "DiagnosticMonitor proxy is null";
         continue;
      }
      Subscribe<ara::com::ProxyEvent<notifier_t>, notifier_t>( proxy->m_monitorAction, [&](const notifier_t& f_value)
      {
         static const std::map<notifier_t, std::string> notifier2string = {
            { notifier_t::kClearPrestore,      "kClearPrestore"      },
            { notifier_t::kFailed,             "kFailed"             },
            { notifier_t::kFdcThreshodReached, "kFdcThreshodReached" },
            { notifier_t::kPassed,             "kPassed"             },
            { notifier_t::kPrestore,           "kPrestore"           },
            { notifier_t::kResetTestFailed,    "kResetTestFailed"    } };

         std::string str = std::to_string( static_cast<uint8_t>( f_value ) );

         const auto it = notifier2string.find( f_value );

         if( it != notifier2string.end() )
         {
            str = it->second;
         }

         LOG_INFO() << "New value of DiagMonitor.Notify for " << quote( name ) << " : " << quote( str );
      } );
   }

   LOG_INFO() << argc;
   std::string inputtedReason = argc > 1 ? argv[1] : "";

   if( !inputtedReason.empty() )
   {
      bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason reason;

      if( "kClear" == inputtedReason )
      {
         reason = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kClear;
      }
      else if( "kReenabled" == inputtedReason )
      {
         reason = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled;
      }
      else
      {
         LOG_ERROR() << "Invalid init reason: " << quote( inputtedReason );

         return EXIT_FAILURE;
      }

      for(auto& proxyPair : proxies)
      {
         auto& proxy = std::get<0>( proxyPair );
         LOG_INFO() << "Calling initMonitor(" << quote( inputtedReason ) << ")";
         proxy->initMonitor( reason );
      }
   }

   LOG_INFO() << c_aralogContext << ": startup complete";

   app.waitForSigterm();

   return app.deinit();
}
