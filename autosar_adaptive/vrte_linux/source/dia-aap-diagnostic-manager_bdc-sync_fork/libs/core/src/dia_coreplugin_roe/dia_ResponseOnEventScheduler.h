/*!
 * \file       dia_ResponseOnEventScheduler.h
 *
 * \brief      ROE Scheduler base class
 *
 * \details    ROE Scheduler base class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_RESPONSE_ON_EVENT_ISCHEDULER_H_INCLUDED
#define DIA_COREPLUGIN_RESPONSE_ON_EVENT_ISCHEDULER_H_INCLUDED

#include <dia_core.h>
#include <dia_ITimerListener.h>
#include <dia_Event.h>
#include <dia_Message.h>

#include <atomic>
#include <chrono>

#include "dia_ResponseOnEventTypes.h"
#include "dia_ResponseOnEventSchedulerFSM.h"
#include "dia_ResponseOnEventConfiguration.h"

namespace dia {

namespace engine {

class MessageBuffer;
class EngineUds;

}

namespace ukernel {

class Timer;

}

namespace roe {

class ResponseOnEventTimer;
struct ResponseOnEventConfiguration;

// RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "false positive, analyzed with PWI #35001", false);
class ResponseOnEventScheduler
   : public dia_ResponseOnEventSchedulerFSM::FsmBehaviour,
     public ukernel::ITimerListener
{
public:
   using TClock     = std::chrono::steady_clock;
   using TTimePoint = TClock::time_point;
   using TDuration  = std::chrono::duration<double, std::milli>;

   class OnChangeOfDataIdentifierEventParams
   {
public:
      OnChangeOfDataIdentifierEventParams( uint16_t f_did, uint8_t f_sid, std::vector<uint8_t>&& f_serviceParameters )
         : m_did{ f_did },
           m_sid{ f_sid },
           m_serviceParameters{ std::move( f_serviceParameters ) }
      {
      }

      //! get the did
      uint16_t getDID() const
      {
         return m_did;
      }

      //! get the service if of the STRT(serviceToRespondTo)
      uint8_t getSTRT_SID() const
      {
         return m_sid;
      }

      //! get rvalue-ref to the STRT parameters
      std::vector<uint8_t> && releaseSTRT_Parameters()
      {
         return std::move( m_serviceParameters );
      }

private:
      uint16_t             m_did;                //!< DID of the configured event
      uint8_t              m_sid;                //!< SID of the STRT
      std::vector<uint8_t> m_serviceParameters;  //!< parameters for the STRT
   };

   ResponseOnEventScheduler( ResponseOnEventTimer& f_timer, ResponseOnEventConfiguration f_config, ESchedulerType f_type )
      : Object(),
        ukernel::Listener(),
        FsmBehaviour(),
        ITimerListener(),
        m_timer{ f_timer },
        m_configuration{ f_config },
        m_schedulerType{ f_type }
   {
      DIA_TR_SCOPE();
   }

   ~ResponseOnEventScheduler() override
   {
   }

   //! copy constructor no implementation
   ResponseOnEventScheduler( ResponseOnEventScheduler const& ) = delete;

   //! assignment operator no implementation
   ResponseOnEventScheduler& operator=( ResponseOnEventScheduler const& ) = delete;

   //! move constructor no implementation
   ResponseOnEventScheduler( ResponseOnEventScheduler&& ) = delete;

   //! move assignment operator no implementation
   ResponseOnEventScheduler& operator=( ResponseOnEventScheduler&& ) = delete;

   //! setup the scheduler
   virtual tDiaResult setup();

   //! tearDown the scheduler
   virtual tDiaResult tearDown() = 0;

   //! get the scheduler type
   ESchedulerType getSchedulerType() const
   {
      return m_schedulerType;
   }

   //! [thread safe] get the number of events configured
   virtual uint32_t getNumberOfConfiguredEvents() = 0;

   //! post an event to be proceessed async
   static tDiaResult postEvent( std::shared_ptr<ukernel::Event>&& f_event_sp );

   //! post a functor to be proceessed async
   template<typename TFunctor>
   static tDiaResult postFunctorEvent( TFunctor&& f_functor )
   {
      DIA_TR_SCOPE();

      std::shared_ptr<ukernel::Event> newEvent_sp { std::make_shared<ukernel::Event>( "ROE_SCHEDULER_EVENT", std::forward<TFunctor>( f_functor ) ) };

      if( nullptr == newEvent_sp )
      {
         DIA_TR_ERR( "Failed to allocate new event!" );

         return DIA_FAILED;
      }

      return postEvent( std::move( newEvent_sp ) );
   }

   //! post a fsm event to be proceessed async
   virtual tDiaResult postEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent f_event, void* f_arg_p ) const;

   //! post the start event to be proceessed async
   virtual tDiaResult postStartEvent();

   //! post the stop event to be proceessed async
   virtual tDiaResult postStopEvent();

   //! post the clear event to be proceessed async
   virtual tDiaResult postClearEvent() const;

   //! is this scheduler running
   bool isRunning() const
   {
      return m_isRunning.load( std::memory_order_acquire );
   }

protected:

   //! post a functor to be proceessed async
   template<typename TFunctor>
   static tDiaResult postFunctorEventOnConversationManagerThread( TFunctor&& f_functor )
   {
      DIA_TR_SCOPE();

      std::shared_ptr<ukernel::Event> newEvent_sp { std::make_shared<ukernel::Event>( "ROE_SCHEDULER_EVENT", std::forward<TFunctor>( f_functor ) ) };

      if( nullptr == newEvent_sp )
      {
         DIA_TR_ERR( "Failed to allocate new event!" );

         return DIA_FAILED;
      }

      return postEventOnConversationManagerThread( newEvent_sp );
   }

   //! post a fsm event to be proceessed async on the ConversationManager's thread
   static tDiaResult postEventOnConversationManagerThread( std::shared_ptr<ukernel::Event>& f_event_sp );

   // FSM actions
   void vFsmStartScheduler( void* pArg ) override;
   void vFsmStopScheduler( void* pArg ) override;
   void vFsmMarkAsPendingStart( void* pArg ) override;
   void vFsmUnmarkAsPendingStart( void* pArg ) override;

   // FSM guards
   bool bHasAnyEvents( void* pArg ) override;
   bool bIsMarkedAsPendingStart( void* pArg ) override;

   //! process STRT( attempt to start internal UDS request without reseting the S3Server timer )
   //! returns DIA_FAILED if an error occurred
   //! returns DIA_E_NOT_AVAILABLE if the request could not be created due to no DoIp channel or engine busy
   //! returns DIA_SUCCESS if the STRT was triggered successfully
   tDiaResult processServiceToRespondTo( ResponseOnEventServiceToRespondToRecord const& f_serviceToRespondTo );

   //! get the configuration of this scheduler
   ResponseOnEventConfiguration const& getConfiguration() const
   {
      return m_configuration;
   }

   //! query the UDS engine
   static dia::engine::EngineUds* queryEngineUds();

private:
   //! build STRT message
   std::shared_ptr<ukernel::Message> buildSTRTMessage( ResponseOnEventServiceToRespondToRecord const& f_serviceToRespondTo );

   //! generate a UDS request for the STRT as if the tester created it
   virtual tDiaResult triggerServiceToRespondTo( ResponseOnEventServiceToRespondToRecord const& f_serviceToRespondTo );

   //! check if there is a connected DoIp channel for the given address
   //! returns DIA_FAILED if an error occurred
   //! returns DIA_E_NOT_AVAILABLE if there is no DoIp channel for the address
   //! returns DIA_SUCCESS if there is a valid DoIp channel for the address
   static tDiaResult checkDoIpChannelExists( TesterSA f_testerAddress );

   //! check if a conversation can be established
   //! returns DIA_FAILED if an error occurred
   //! returns DIA_E_NOT_AVAILABLE if a conversation is not possible
   //! returns DIA_SUCCESS if a conversation is possible
   static tDiaResult checkConversationIsPossible();

private:
   std::atomic<bool>                                     m_isRunning { false };               //!< is this scheduler running (started)
   std::atomic<bool>                                     m_isPendingStart { false };          //!< is this scheduler pending start
   std::unique_ptr<dia_ResponseOnEventSchedulerFSM::Fsm> m_fsm_up { nullptr };                //!< fsm instance
   ResponseOnEventTimer&                                 m_timer;                             //!< reference to the timer ticking this scheduler
   ResponseOnEventConfiguration const                    m_configuration;                     //!< configuration data
   ESchedulerType const                                  m_schedulerType;                     //!< type of this scheduler instance
};

} //roe

} //dia

#endif
