/*!
 * \file
 *
 * \brief      DoIP
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018-2020 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_DoIP.h"
#include <sstream>


/*
   not in namespace dia:
   implement intentionally missing static method required by DoIP-lib
 */

namespace dia {

namespace doip {

DoIP_Channel* dia_DoIP_Factory::createChannel( DoIP_Connection& oConn,
                                               DoIP_ChannelType type,
                                               uint8_t          busNumber,
                                               uint16_t         testerSA,
                                               uint16_t         targetSA,
                                               uint32_t         baseaddr,
                                               uint8_t          addrext )
{
   DoIPChannelCreationParams
      chnCreationParams( oConn,
                         type,
                         busNumber,
                         testerSA,
                         targetSA,
                         baseaddr,
                         addrext );

   DIA_TR_INF( "createChannel:: con=%p", &oConn );

   return DoIP::getInstance()->createDoIPChannel( chnCreationParams );
}

void DoIP::removeServer( DoIPServer* /*server*/ )
{
   // todo: is this really a use-case???
}

DoIP_RoutingActivationTarget const* DoIP::getTarget( uint16_t targetSA ) const
{
   for( uint32_t i = 0U; i < _cfg->numTargets; ++i )
   {
      if( _cfg->targets[i].targetSA == targetSA )
      {
         return &_cfg->targets[i].routingActivationTarget;
      }
   }

   return nullptr;
}

DoIP::DoIP()
   : _lock( "DoIP" ),
     _cfg( nullptr ),
     _localCfg( nullptr ),
     _ethBus( nullptr ),
     m_poDoIPProtocol( nullptr ),
     m_doIPServer_p( nullptr ),
     _doipFactory( nullptr )
{
};

void DoIP::shutdown()
{
   DIA_TR_SCOPE();

   if( nullptr != _ethBus )
   {
      _ethBus->shutdown();
   }
}

DoIP::~DoIP()
{
   delete m_doIPServer_p;
   m_doIPServer_p = nullptr;

   delete _ethBus;
   _ethBus = nullptr;
}

bool DoIP::configure( DoIPCfg const& cfg )
{
   DIA_TR_SCOPE();

   _cfg      = &cfg;
   _localCfg = cfg.localCfg;

   if( nullptr == _localCfg )
   {
      DIA_TR_ERR( "!!! localCfg == nullptr" );

      return false;
   }

   char const* device = _localCfg->ethInterfaceName.c_str();
   bool        allOk  = true;

   _doipFactory = new dia_DoIP_Factory();

   if( !_doipFactory )
   {
      allOk = false;
   }

   if( allOk )
   {
      _ethBus = new EthernetDoIPBus( _localCfg->busNumber, device, getLock() );

      if( !_ethBus )
      {
         allOk = false;
      }
   }

   if( allOk )
   {
      m_poDoIPProtocol = _ethBus->poSetDoIPConfig( *_localCfg, *_doipFactory );

      if( _localCfg->vin.length() )
      {
         // todo: why unsigned char for VIN, it is supposed to be a string
         char const* vinStr = _localCfg->vin.c_str();
         // printf("%s", vinStr);
         uint8_t vinLen = (uint8_t) _localCfg->vin.length();

         m_poDoIPProtocol->vSetVIN( (uint8_t const*) vinStr, vinLen );
      }

      // create routes without targets
      for( uint32_t i = 0U; i < cfg.numRoutes; ++i )
      {
         uint16_t                  routeNumber = cfg.routes[i].routeNumber;
         bool                      bAuthRequ   = cfg.routes[i].bAuthRequ;
         DoIP_RoutingActivationCfg routeCfg;
         routeCfg.bAuthRequ   = bAuthRequ;
         _routes[routeNumber] = routeCfg;
      }

      // add targets to routes
      for( uint32_t i = 0U; i < cfg.numRouteTargets; ++i )
      {
         uint16_t                   routeNumber = cfg.routeTargets[i].routeNumber;
         uint16_t                   targetSA    = cfg.routeTargets[i].targetSA;
         DoIP_RoutingActivationCfg* route       = getRoute( routeNumber );

         if( !route )
         {
            continue;
         }
         DoIP_RoutingActivationTarget const* target = getTarget( targetSA );

         if( !target )
         {
            continue;
         }
         route->targetCfg.push_back( *target );
      }

      // create testers
      for( uint32_t i = 0U; i < cfg.numTesters; ++i )
      {
         uint16_t testerSA                = cfg.testers[i].testerSA;
         uint16_t numEchoBytesDiagAckNack = cfg.testers[i].numEchoBytesDiagAckNack;
         uint8_t  priority                = cfg.testers[i].priority;
         _testers[testerSA] = m_poDoIPProtocol->poAddTesterCfg( testerSA, numEchoBytesDiagAckNack, priority );
      }

      // add routes to testers
      for( uint32_t i = 0U; i < cfg.numTesterRoutes; ++i )
      {
         uint16_t                   testerSA    = cfg.testerRoutes[i].testerSA;
         uint8_t                    routeNumber = cfg.testerRoutes[i].routeNumber;
         DoIP_TesterCfg*            tester      = getTester( testerSA );
         DoIP_RoutingActivationCfg* route       = getRoute( routeNumber );

         if( tester && route )
         {
            tester->oRouteActCfg[routeNumber] = *route;
         }
      }

      m_doIPServer_p = new DoIPServer( this, _ethBus, *_localCfg );

      for( uint32_t i = 0U; i < cfg.numDoIPChannelCreators; ++i )
      {
         _doIPChannelFactory.registerCreator( cfg.doIPChannelCreators[i] );
      }
   }

   return allOk;
}

bool DoIP::startCommunication()
{
   if( nullptr != _ethBus )
   {
      return _ethBus->bStart();
   }

   DIA_TR_ERR( "_ethBus is nullptr" );

   return false;
}

DoIP_RoutingActivationCfg* DoIP::getRoute( uint16_t routeNumber )
{
   std::map<uint16_t, DoIP_RoutingActivationCfg>::iterator iter = _routes.find( routeNumber );

   if( iter == _routes.end() )
   {
      return 0;
   }

   return &( iter->second );
}

DoIP_TesterCfg* DoIP::getTester( uint16_t testerSA )
{
   std::map<uint16_t, DoIP_TesterCfg*>::iterator iter = _testers.find( testerSA );

   if( iter == _testers.end() )
   {
      return 0;
   }

   return iter->second;
}

DoIP_Channel* DoIP::createDoIPChannel( DoIPChannelCreationParams const& chnCreationParams )
{
   DoIP_Channel* channel = _doIPChannelFactory.createChannel( chnCreationParams );

   DIA_TR_INF( "created:%p", channel );

   return channel;
}

EthernetDoIPBus::EthernetDoIPBus( uint8_t u8Number, char const* device, ukernel::Lock& lock )
   : tclEthernetBus( u8Number, device ),
     mDoipLock( lock )
{
}

EthernetDoIPBus::EthernetDoIPBus( uint8_t u8Number, sockaddr_in rAddr, ukernel::Lock& lock )
   : tclEthernetBus( u8Number, rAddr ),
     mDoipLock( lock )
{
}

bool EthernetDoIPBus::bStart()
{
   if( !tclEthernetBus::bStart() )
   {
      DIA_TR_WRN( "!!! dia_DoIP::tclEthernetBus::bStart => failed." );

      return false;
   }

   return true;
}

bool EthernetDoIPBus::bStop()
{
   tclEthernetBus::bStop();

   return true;
}

void EthernetDoIPBus::shutdown()
{
   DIA_TR_SCOPE();
   bStop();
   tclEthernetBus::shutdown();
}

bool EthernetDoIPBus::bEnterCriticalSection()
{
   return mDoipLock.lock();
}

bool EthernetDoIPBus::bLeaveCriticalSection()
{
   return mDoipLock.unlock();
}

DIA_IMPL_SINGLETON( DoIP );


DoIPServer::DoIPServer( DoIP* diagDoIP, tclEthernetBus* poBus, const DoIPLocalCfg& localCfg )
   : DoIPServerBase( poBus, localCfg.localTargetSA, localCfg.vin.c_str(), static_cast<uint8_t>( localCfg.vin.length() ) ),
     _diagDoIP( diagDoIP )
{
}

DoIPServer::~DoIPServer()
{
   _diagDoIP->removeServer( this );
}

void DoIPChannelFactory::registerCreator( IDoIPChannelCreator* creator )
{
   _creators->push_back( creator );
}

DoIP_Channel* DoIPChannelFactory::createChannel( DoIPChannelCreationParams const& chnCreationParams )
{
   DoIP_Channel* chan = nullptr;

   // try to find a creator for the requested DoIP-channel
   for( auto iter = _creators->begin(); iter != _creators->end(); ++iter )
   {
      IDoIPChannelCreator* creator = *iter;

      if( creator->fits( chnCreationParams.type, chnCreationParams.testerSA, chnCreationParams.targetSA ) )
      {
         chan = creator->createChannel( chnCreationParams );
         break;
      }
   }
   DIA_TR_INF( "created:%p", chan );

   return chan;
}

} // namespace doip

} // namespace dia
