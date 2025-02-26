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
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DIA_DOIP_H_INCLUDED
#define DIA_PLUGIN_DOIP_DIA_DOIP_H_INCLUDED

#include <fstream>
#include <sstream>
#include <streambuf>
#include <string>

#include "doipserver/DoIP_Channel.h"
#include "doipserver/DoIP_Connection.h"
#include "doipserver/DoIP_Factory.h"
#include "doipserver/DoIP_IThread.h"
#include "doipserver/DoIP_Lock.h"
#include "doipserver/DoIP_Protocol.h"
#include "doipserver/DoIP_DoIPServerBase.h"
#include <dia_ActiveObject.h>
#include <dia_core.h>
#include <dia_Lock.h>
#include <dia_trace.h>
#include <dia_Thread.h>
#include <udd_CommChannelConfig.h>
#include <udd_types.h>


namespace dia {

namespace doip {

class dia_DoIPThread
   : public DoIP_IThread
{
public:
   dia_DoIPThread( std::string const& name )
      : DoIP_IThread(),
        diaThread( name )
   {
   }

   bool start( void* (threadFn) ( void* ), void* param = nullptr ) override
   {
      return( diaThread.start( threadFn, param ) == DIA_SUCCESS );
   }

   void join() override
   {
      return diaThread.join();
   }

   void setPriority( int priority ) override
   {
      return diaThread.setPriority( priority );
   }

   void setStackSize( size_t stackSize ) override
   {
      return diaThread.setStackSize( stackSize );
   }

   void setScheduler( int scheduler ) override
   {
      return diaThread.setScheduler( scheduler );
   }

   void setName( std::string const& f_name ) override
   {
      return diaThread.setName( f_name );
   }

   void setDetached() override
   {
      return diaThread.setDetached();
   }

   int64_t getThreadID() const override
   {
      return diaThread.getThreadID();
   }

   std::string const& getName() const override
   {
      return diaThread.getName();
   }

private:
   dia::ukernel::Thread diaThread;
};

class dia_DoIP_Factory
   : public DoIP_Factory
{
protected:
   DoIP_Channel* createChannel( DoIP_Connection& oConn, DoIP_ChannelType type, uint8_t busNumber, uint16_t testerSA,
                                uint16_t targetSA, uint32_t baseaddr, uint8_t addrext ) override;

   DoIP_IThread* createThread( std::string const& name ) override
   {
      return new dia_DoIPThread( name );
   }
};

class DoIPChannel;

class IDoIPSender
{
public:
   virtual ~IDoIPSender()
   {
   }

   virtual void onDiagnosisResponse( uint8_t const f_messageBuffer[], uint32_t f_messageLength ) = 0;
};

/*
 * Interface that has to be implemented by user of DoIP_Channnel
 *
 */
class IDoIPChannelListener
{
public:
   virtual ~IDoIPChannelListener()
   {
   }

   virtual uint32_t rxStartOfReception( DoIPChannel const& f_channel, uint32_t f_len )
   {
      (void) f_channel;
      (void) f_len;

      return 0U;
   }

   virtual void vTxConfirmation( const DoIPChannel& f_channel, bool f_ok )
   {
      (void) f_channel;
      (void) f_ok;
   }

   virtual void vRxError( const DoIPChannel& /*channel*/, uint32_t /*u32Error*/ )
   {
   }

   virtual void vRxIndication( const DoIPChannel& f_channel, uint8_t f_au8Data[], uint32_t f_len ) = 0;
   virtual void onDoipChnDestroy( const DoIPChannel& f_channel )                                   = 0;
};


/*
 * We have to derive our eth-implementation from tclEthernetBus, since methods for locking are pure virtual.
 * We use standard locking of fc_diagnosis
 */

class CentralLock
   : public DoIP_Lock
{
public:
   CentralLock( ukernel::Lock& lock )
      : DoIP_Lock(),
        mDiaLock( lock )
   {
   }

   bool lock() override
   {
      return( mDiaLock.lock() == DIA_SUCCESS );
   }

   bool unlock() override
   {
      return( mDiaLock.unlock() == DIA_SUCCESS );
   }

   bool amIOwner() override
   {
      return mDiaLock.amIOwner();
   }

private:
   ukernel::Lock& mDiaLock;
};

class EthernetDoIPBus
   : public tclEthernetBus
{
public:
   EthernetDoIPBus( uint8_t u8Number, char const* device, ukernel::Lock& lock );

   EthernetDoIPBus( uint8_t u8Number, sockaddr_in rAddr, ukernel::Lock& lock );

   ~EthernetDoIPBus() override
   {
   }

   void shutdown() override;
   bool bStart() override;
   bool bStop() override;


   virtual DoIP_Lock& getLock() override
   {
      return mDoipLock;
   }

protected:
   bool bEnterCriticalSection() override;
   bool bLeaveCriticalSection() override;

private:
   CentralLock mDoipLock;
};


class IDoIPChannelCreator;


/*
 * Routing-configuration of our server.
 * This configuration is expected to be hard-coded
 *
 * \attention This struct will be removed in the near future! Replaced via std::vector version
 */
struct DoIPCfg
{
   struct TargetSaToRoutingActivationTarget
   {
      uint16_t                     targetSA;
      DoIP_RoutingActivationTarget routingActivationTarget;
   };

   struct RouteNumber_to_RouteCfg
   {
      uint8_t  routeNumber;
      uint16_t bAuthRequ; // why u16 and at other locations bool?
   };

   struct RouteNumberToRouteTarget
   {
      uint8_t  routeNumber;
      uint16_t targetSA;
   };

   struct TesterSaToTesterCfg
   {
      uint16_t testerSA;
      uint16_t numEchoBytesDiagAckNack;
      uint8_t  priority;
   };

   struct TesterSaToRouteNumber
   {
      uint16_t testerSA;
      uint8_t  routeNumber;
   };

   DoIPLocalCfg const*                      localCfg;
   // list of target that can be part of a route key:targetSA

   uint32_t                                 numTargets;
   TargetSaToRoutingActivationTarget const* targets;

   // list of routes, key:routeNumber val:bAuthRequ
   uint32_t                                 numRoutes;
   RouteNumber_to_RouteCfg const*           routes;

   // list of targets key:routeNumber
   uint32_t                                 numRouteTargets;
   RouteNumberToRouteTarget const*          routeTargets;

   // list of testers. each tester can have one or more routes key:testerSA val:numEchoBytesDiagAckNack
   uint32_t                                 numTesters;
   TesterSaToTesterCfg const*               testers;

   // all routes, key:testerSA val:routeNumber
   uint32_t                                 numTesterRoutes;
   TesterSaToRouteNumber const*             testerRoutes;

   // creators for supported DoIP-channels
   uint32_t                                 numDoIPChannelCreators;
   IDoIPChannelCreator**                    doIPChannelCreators;
};


/*! New version of DoIPCfg. We are now using std::vector to create the Routes dynamically.
 *  Old version will be removed in near future and DoIP Stack will be adjusted.
 */
struct DoIPConfig
{
   struct TargetSaToRoutingActivationTarget
   {
      uint16_t                     targetSA;
      DoIP_RoutingActivationTarget routingActivationTarget;
   };

   struct RouteNumber_to_RouteCfg
   {
      uint8_t  routeNumber;
      uint16_t bAuthRequ; // why u16 and at other locations bool?
   };

   struct RouteNumberToRouteTarget
   {
      uint8_t  routeNumber;
      uint16_t targetSA;
   };

   struct TesterSaToTesterCfg
   {
      uint16_t testerSA { 0U };
      uint16_t numEchoBytesDiagAckNack { 20U };
      uint8_t  priority { 0U };
   };

   struct TesterSaToRouteNumber
   {
      uint16_t testerSA;
      uint8_t  routeNumber;
   };

   DoIPLocalCfg const*                            localCfg;
   // list of target that can be part of a route key:targetSA
   std::vector<TargetSaToRoutingActivationTarget> m_Targets;

   // list of routes, key:routeNumber val:bAuthRequ
   std::vector<RouteNumber_to_RouteCfg>           m_Routes;

   // list of targets key:routeNumber
   std::vector<RouteNumberToRouteTarget>          m_RouteTargets;

   // list of testers. each tester can have one or more routes key:testerSA val:numEchoBytesDiagAckNack
   std::vector<TesterSaToTesterCfg>               m_Testers;

   // all routes, key:testerSA val:routeNumber
   std::vector<TesterSaToRouteNumber>             m_TesterRoutes;

   // creators for supported DoIP-channels
   uint32_t                                       numDoIPChannelCreators;
   IDoIPChannelCreator**                          doIPChannelCreators;
};


class DoIP;

class DoIPServer
   : public DoIPServerBase
{
public:
   DoIPServer( DoIP* diagDoIP, tclEthernetBus* poBus, const DoIPLocalCfg& localCfg );

   ~DoIPServer() override;


   void vAddDoIPChannel( DoIP_Channel* /*poChan*/ ) override // called from DoIP stack during routing activation
   {
      // do nothing
   }

   void vRemoveDoIPChannel( DoIP_Channel* /*poChan*/ ) override // called from DoIP stack when channels are closed
   {
      // do nothing
   }

   void vPowerModeRequest( void ) override // called from DoIP stack during during connection setup
   {
      vPowerModeResponse( 0x01U );         // return PowerMode ok
   }

   void vRoutingActivationAuthenticationReq( uint16_t sourceAddr, uint8_t activationType,
                                             uint8_t* AuthenticationReqData ) override
   {
      (void) sourceAddr;
      (void) activationType;
      vRoutingActivationAuthenticationResp( true, AuthenticationReqData ); // TODO: implement real authentication
   }

private:
   DoIP* _diagDoIP;
};


struct DoIPChannelCreationParams
{
   DoIP_Connection& oConn;
   DoIP_ChannelType type;
   uint8_t          busNumber;
   uint16_t         testerSA;
   uint16_t         targetSA;
   uint32_t         baseaddr;
   uint8_t          addrext;

   DoIPChannelCreationParams( DoIP_Connection& oConn_,
                              DoIP_ChannelType type_,
                              uint8_t          busNumber_,
                              uint16_t         testerSA_,
                              uint16_t         targetSA_,
                              uint32_t         baseaddr_ = 0U,
                              uint8_t          addrext_  = 0U )
      : oConn( oConn_ ),
        type( type_ ),
        busNumber( busNumber_ ),
        testerSA( testerSA_ ),
        targetSA( targetSA_ ),
        baseaddr( baseaddr_ ),
        addrext( addrext_ )
   {
   }
};


/*
 * We need to derive from DoIP_Channel to have a channel in the sense of the DoIP-stack.
 * Additionally include interface dia_IDoIPSender to allow user (CommChannel) to send
 * messages via dia_DoIPChannel
 */
class DoIPChannel
   : public DoIP_Channel,
     public IDoIPSender
{
public:
   DoIPChannel( DoIP_Connection& oConn, uint16_t u16TargetAddress, IDoIPChannelListener& listener )
      : DoIP_Channel( oConn, u16TargetAddress ),
        IDoIPSender(),
        mListener( listener )
   {
      DIA_TR_INF( "DoIPChannel::DoIPChannel() con=%p", &oConn );
   }

   ~DoIPChannel() override
   {
      mListener.onDoipChnDestroy( *this );
   }

   void vTraceStackDump() const override
   {
   }

   // interface dia_IDoIPSender
   void onDiagnosisResponse( uint8_t const f_messageBuffer[], uint32_t f_messageLength ) override
   {
      oConn.bChannel_Transmit( this, f_messageBuffer, f_messageLength );
   }

   uint32_t rxStartOfReception( uint32_t f_len ) override
   {
      uint32_t retVal = 0U; // default result

      retVal = mListener.rxStartOfReception( *this, f_len );

      return retVal;
   }

   void vRxIndication( uint8_t f_au8Data[], uint32_t f_len ) override
   {
      mListener.vRxIndication( *this, f_au8Data, f_len );
   }

   void vTxConfirmation( bool bOk ) override
   {
      mListener.vTxConfirmation( *this, bOk );
   }

   void vRxError( uint32_t u32Error ) override
   {
      mListener.vRxError( *this, u32Error );
   }

   uint16_t getTesterAddress() const
   {
      return oConn.u16GetTesterAddress();
   }

   uint8_t getTesterPriority() const
   {
      return oConn.u8GetTesterPriority();
   }

private:
   IDoIPChannelListener& mListener;
};


/*
 * Provider of comm-channels have to provide a ChannelCreator object.
 * When DoIP-stack indicates a new tester (connection),
 * dia_DoIP will search a DoIPChannelCreator that fits and ask it to create a channel.
 */
class IDoIPChannelCreator
{
public:
   virtual bool fits( DoIP_ChannelType type, uint16_t testerSA, uint16_t targetSA )          = 0;
   virtual DoIP_Channel* createChannel( DoIPChannelCreationParams const& chnCreationParams ) = 0;
};


/*
 * Factory to create DoIP-channel on request form DoIP-stack.
 */
class DoIPChannelFactory
{
   /*
    * method called indirectly by DoIP-stack.
    * try to find a creator and create DoIP-channel
    */

public:

   DoIPChannelFactory()
   {
      DIA_TR_SCOPE();
      _creators = new std::list<IDoIPChannelCreator*>();
   }

   virtual ~DoIPChannelFactory()
   {
      DIA_TR_SCOPE();

      if( nullptr != _creators )
      {
         _creators->clear();
         delete _creators;
         _creators = nullptr;
      }
   }

   DoIPChannelFactory( DoIPChannelFactory& ) = delete;

   DoIPChannelFactory( DoIPChannelFactory&& ) = delete;

   DoIPChannelFactory & operator=( DoIPChannelFactory& )  = delete;
   DoIPChannelFactory & operator=( DoIPChannelFactory&& ) = delete;

   void registerCreator( IDoIPChannelCreator* creator );

   DoIP_Channel* createChannel( DoIPChannelCreationParams const& chnCreationParams );

private:
   std::list<IDoIPChannelCreator*>* _creators { nullptr };
};


class DoIP
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( DoIP );

public:

   /*
    * Config
    * Target: key=targetSA
    * targetSA
    * channelType
    * targetBaseAddr
    * targetAddrExt
    * busNumer
    * Route: key=routeNumber
    * routeNumber
    * bAuthRequest
    * std::list<Target>
    * Tester: key=testerSA
    * testerSA
    * numEchoBytesDiagAckNack
    * std::list<Route>
    * Channel: keys:pair<Target, Tester>
    * Target
    * Tester
    * poCon
    */

   void removeServer( DoIPServer* server );

   DoIP_RoutingActivationTarget const* getTarget( uint16_t targetSA ) const;

   //  ethInterfaceName=eth0
   // localUdsAdress=0x0815
   DoIP();

   void shutdown();

   ~DoIP();

   bool configure( DoIPCfg const& cfg );

   bool startCommunication();

   DoIP_RoutingActivationCfg* getRoute( uint16_t routeNumber );

   DoIP_TesterCfg* getTester( uint16_t testerSA );

   DoIP_Channel* createDoIPChannel( DoIPChannelCreationParams const& chnCreationParams );

   ukernel::Lock& getLock()
   {
      return _lock;
   }

private:
   ukernel::Lock _lock;

   // configuration
   DoIPCfg const*      _cfg { nullptr };
   DoIPLocalCfg const* _localCfg { nullptr };

   // data and created objects accordign to configuration
   std::map<uint16_t, DoIP_TesterCfg*>           _testers;
   std::map<uint16_t, DoIP_RoutingActivationCfg> _routes;
   DoIPChannelFactory                            _doIPChannelFactory;

   // instances of classes that are derived from doip-lib
   EthernetDoIPBus*  _ethBus { nullptr };
   DoIP_Protocol*    m_poDoIPProtocol { nullptr };
   DoIPServer*       m_doIPServer_p { nullptr };
   dia_DoIP_Factory* _doipFactory { nullptr };
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DIA_DOIP_H_INCLUDED
