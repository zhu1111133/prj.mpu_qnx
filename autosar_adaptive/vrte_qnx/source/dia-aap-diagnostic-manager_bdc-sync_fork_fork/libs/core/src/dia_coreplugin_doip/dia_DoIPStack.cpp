/*!
 * \file
 *
 * \brief      Core Plugin: DoIP Stack
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include "dia_DoIPStack.h"

// 3rd library headers

// C++ standard library headers
namespace dia {

namespace doip {

DoIPStack::DoIPStack()
   : m_Server( nullptr )
{
   DIA_TR_SCOPE();
}

DoIPStack::~DoIPStack()
{
   DIA_TR_SCOPE();
}

tDiaResult DoIPStack::setup( DoIPConfig const& f_Cfg )
{
   DIA_TR_SCOPE();
   std::size_t const                                       numberTargets { f_Cfg.m_Targets.size() };
   std::vector<DoIPCfg::TargetSaToRoutingActivationTarget> dia_DoIPTargets;

   dia_DoIPTargets.reserve( numberTargets );

   for( std::size_t i = 0U; i < numberTargets; ++i )
   {
      dia_DoIPTargets[i].targetSA                = f_Cfg.m_Targets[i].targetSA;
      dia_DoIPTargets[i].routingActivationTarget = f_Cfg.m_Targets[i].routingActivationTarget;
   }

   std::size_t const numberRoutes { f_Cfg.m_Routes.size() };

   std::vector<DoIPCfg::RouteNumber_to_RouteCfg> dia_DoIPRoutes;

   dia_DoIPRoutes.reserve( numberRoutes );

   for( std::size_t i = 0U; i < numberRoutes; ++i )
   {
      dia_DoIPRoutes[i].bAuthRequ   = f_Cfg.m_Routes[i].bAuthRequ;
      dia_DoIPRoutes[i].routeNumber = f_Cfg.m_Routes[i].routeNumber;
   }

   std::size_t const numberRouteTargets { f_Cfg.m_RouteTargets.size() };

   std::vector<DoIPCfg::RouteNumberToRouteTarget> dia_DoIPRouteTargets;

   dia_DoIPRouteTargets.reserve( numberRouteTargets );

   for( std::size_t i = 0U; i < numberRouteTargets; ++i )
   {
      dia_DoIPRouteTargets[i].routeNumber = f_Cfg.m_RouteTargets[i].routeNumber;
      dia_DoIPRouteTargets[i].targetSA    = f_Cfg.m_RouteTargets[i].targetSA;
   }

   std::size_t const numberTesters { f_Cfg.m_Testers.size() };

   std::vector<DoIPCfg::TesterSaToTesterCfg> dia_DoIPTesters;

   dia_DoIPTesters.reserve( numberTesters );

   for( std::size_t i = 0U; i < numberTesters; ++i )
   {
      dia_DoIPTesters[i].numEchoBytesDiagAckNack = f_Cfg.m_Testers[i].numEchoBytesDiagAckNack;
      dia_DoIPTesters[i].testerSA                = f_Cfg.m_Testers[i].testerSA;
      dia_DoIPTesters[i].priority                = f_Cfg.m_Testers[i].priority;
   }

   std::size_t const numberTesterRoutes { f_Cfg.m_TesterRoutes.size() };

   std::vector<DoIPCfg::TesterSaToRouteNumber> dia_DoIPTesterRoutes;

   dia_DoIPTesterRoutes.reserve( numberTesterRoutes );

   for( std::size_t i = 0U; i < numberTesterRoutes; ++i )
   {
      dia_DoIPTesterRoutes[i].testerSA    = f_Cfg.m_TesterRoutes[i].testerSA;
      dia_DoIPTesterRoutes[i].routeNumber = f_Cfg.m_TesterRoutes[i].routeNumber;
   }

   static doip::DoIPCfg DoIPConfig = {
      f_Cfg.localCfg,

      static_cast<uint32_t>( numberTargets ),
      dia_DoIPTargets.data(),

      static_cast<uint32_t>( numberRoutes ),
      dia_DoIPRoutes.data(),

      static_cast<uint32_t>( numberRouteTargets ),
      dia_DoIPRouteTargets.data(),

      static_cast<uint32_t>( numberTesters ),
      dia_DoIPTesters.data(),

      static_cast<uint32_t>( numberTesterRoutes ),
      dia_DoIPTesterRoutes.data(),

      f_Cfg.numDoIPChannelCreators,
      f_Cfg.doIPChannelCreators,
   };

   return setup( DoIPConfig );
}

tDiaResult DoIPStack::setup( DoIPCfg const& f_Cfg )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   m_Server = DoIP::getInstance();

   if( nullptr != m_Server )
   {
      bool const result = m_Server->configure( f_Cfg );

      // check if configuration failed
      if( !result )
      {
         DIA_TR_WRN( "Configuration of DoIP Server failed." );
         retCode = DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_WRN( "m_Server is a nullptr." );
      retCode = DIA_FAILED;
   }

   return retCode;
}

tDiaResult DoIPStack::shutdown()
{
   tDiaResult retCode = DIA_SUCCESS;

   if( nullptr != m_Server )
   {
      m_Server->shutdown();

      // m_Server must not be deleted here because it is only a pointer to the DoIP singleton
      m_Server = nullptr;
   }

   return retCode;
}

tDiaResult DoIPStack::install()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult DoIPStack::deinstall()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult DoIPStack::activate()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   if( nullptr == m_Server )
   {
      DIA_TR_ERR( "m_Server is nullptr. Make sure to setup DoIPStack before calling activate" );
      retCode = DIA_FAILED;
   }
   else
   {
      bool const result = m_Server->startCommunication();

      if( !result )
      {
         DIA_TR_WRN( "startCommunication of DoIP Server failed." );
         retCode = DIA_FAILED;
      }
   }

   return retCode;
}

tDiaResult DoIPStack::deactivate()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

} // namespace doip

} // namespace dia
