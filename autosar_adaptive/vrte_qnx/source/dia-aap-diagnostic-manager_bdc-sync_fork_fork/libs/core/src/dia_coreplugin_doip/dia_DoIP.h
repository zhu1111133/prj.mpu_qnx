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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DIA_DOIP_H_INCLUDED
#define DIA_PLUGIN_DOIP_DIA_DOIP_H_INCLUDED
// project headers
#include <dia_ActiveObject.h>
#include <dia_Message.h>

#include "doipserver/DoIP_Channel.h"
#include "doipserver/DoIP_Connection.h"
#include "doipserver/DoIP_Factory.h"
#include "doipserver/DoIP_IThread.h"
#include "doipserver/DoIP_Lock.h"
#include "doipserver/DoIP_Protocol.h"
#include "doipserver/DoIP_DoIPServerBase.h"

#include <dia_core.h>
#include <dia_Lock.h>
#include <dia_trace.h>
#include <dia_Thread.h>
#include <udd_CommChannelConfig.h>
#include <udd_types.h>
#include <dia_EthernetDoIPBus.h>
#include <dia_DoIPChannelFactory.h>

// 3rd library headers

// C++ standard library headers
#include <fstream>
#include <sstream>
#include <streambuf>
#include <string>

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

   void setPriority( int f_priority ) override
   {
      return diaThread.setPriority( f_priority );
   }

   void setStackSize( size_t f_stackSize ) override
   {
      return diaThread.setStackSize( f_stackSize );
   }

   void setScheduler( int f_scheduler ) override
   {
      return diaThread.setScheduler( f_scheduler );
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

   //! @brief Creates a DoIP channel.
   //!
   //! This function creates a DoIP channel based on the provided parameters.
   //!
   //! \param[in] f_conn_r    -- The DoIP connection.
   //! \param[in] f_type      -- The type of the DoIP channel.
   //! \param[in] f_busNumber -- The bus number.
   //! \param[in] f_testerSa  -- The tester source address.
   //! \param[in] f_targetSa  -- The target source address.
   //! \param[in] f_baseAddr  -- The base address.
   //! \param[in] f_addrExt   -- The address extension.
   //!
   //! \return A pointer to the created DoIP channel.
   DoIP_Channel* createChannel( DoIP_Connection& f_conn_r, DoIP_ChannelType f_type, uint8_t f_busNumber, uint16_t f_testerSa,
                                uint16_t f_targetSa, uint32_t f_baseAddr, uint8_t f_addrExt ) override;

   //! @brief Creates a new DoIP thread.
   //!
   //! This function creates a new DoIP thread with the specified name.
   //!
   //! \param[in] f_name -- The name of the thread.
   //!
   //! \return A pointer to the newly created DoIP thread.
   DoIP_IThread* createThread( std::string const& f_name ) override
   {
      return new dia_DoIPThread( f_name );
   }
};

class DoIPChannel;

class IDoIPSender
{
public:
   virtual ~IDoIPSender()
   {
   }

   [[deprecated("Use >> virtual void onDiagnosisResponse( std::shared_ptr<ukernel::Message> f_msgTx ) << instead.")]]
   virtual void onDiagnosisResponse( uint8_t const f_messageBuffer[], uint32_t f_messageLength )
   {
      std::vector<uint8_t> tmp;

      tmp.insert( tmp.begin(), f_messageBuffer, f_messageBuffer + f_messageLength );

      auto data { std::make_shared<std::vector<uint8_t>>( tmp ) };
      auto msgTx { std::make_shared<ukernel::Message>() };

      msgTx->assignData( data );
   }

   //! @brief Handles the response received during diagnosis.
   //!
   //! This function is called when a diagnosis response is received. It takes a shared pointer
   //! to a `ukernel::Message` object as a parameter. The implementation of this function should
   //! handle the received response accordingly.
   //!
   //! @param f_msgTx -- A shared pointer to the `ukernel::Message` object representing the diagnosis response.
   //!
   virtual void onDiagnosisResponse( std::shared_ptr<ukernel::Message> f_msgTx ) = 0;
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

   virtual uint32_t rxStartOfReception( DoIPChannel& f_channel, uint32_t f_len )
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
   virtual void vCallCancelEvent( const DoIPChannel& f_channel )                                   = 0;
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

   void onDiagnosisResponse( std::shared_ptr<ukernel::Message> f_msgTx ) override
   {
      DIA_TR_SCOPE();
      oConn.bChannel_Transmit( this, f_msgTx );
   }

   // interface dia_IDoIPSender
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

   void vCallCancelEvent() override
   {
      DIA_TR_SCOPE();
      mListener.vCallCancelEvent( *this );
   }

   uint16_t getTesterAddress() const
   {
      return oConn.u16GetTesterAddress();
   }

   uint8_t getTesterPriority() const
   {
      return oConn.u8GetTesterPriority();
   }

   sockaddr_in getRemoteAddr() const
   {
      return oConn.getRemoteAddr();
   }

   uint16_t getRemotePortNumber() const
   {
      return oConn.getRemotePortNumber();
   }

   sockaddr_in getLocalAddr() const
   {
      return oConn.getLocalAddr();
   }

   uint16_t getLocalPortNumber() const
   {
      return oConn.getLocalPortNumber();
   }

   uint32_t getTcpMaxMessageSize() const
   {
      return oConn.getTcpMaxMessageSize();
   }

   ReceiveBuffer const & getReceiveBuffer() const
   {
      return oConn.getReceiveBuffer();
   }

private:
   IDoIPChannelListener& mListener;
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

   DoIP( const DoIP& ) = delete;

   DoIP( DoIP&& ) = delete;

   DoIP& operator=( const DoIP& ) = delete;

   DoIP& operator=( DoIP&& ) = delete;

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
