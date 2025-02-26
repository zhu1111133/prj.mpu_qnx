//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETIMMEDIATEFSM_H_INCLUDED
#define TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETIMMEDIATEFSM_H_INCLUDED

#include <string>
#include <functional>

namespace dia {

namespace ecureset {

namespace dia_EcuResetImmediateFSM {

///////////////////////////////////////////////////////////////////////////////
//
// Forward Declarations
//
///////////////////////////////////////////////////////////////////////////////

class FsmBody;

///////////////////////////////////////////////////////////////////////////////
//
// Enums and typedefs
//
///////////////////////////////////////////////////////////////////////////////

//! enumeration of FSM events. First and last item added by SMC
enum FsmEvent
{
   evUnknown = 0,
   evCancel,
   evConditionsChecked,
   evIdle,
   evPreProcessingDone,
   evPreProcessingFailed,
   evProcessingCanceled,
   evProcessingDone,
   evProcessingFailed,
   evResetRequested,
   evTxConfirmation,
   evCount
};

///////////////////////////////////////////////////////////////////////////////
//
// Functions
//
///////////////////////////////////////////////////////////////////////////////

const char* getEventName( FsmEvent event );

///////////////////////////////////////////////////////////////////////////////
//
// Class: FsmBehaviour
//
// This is the base class for the FSM server (provides implementation for all
// actions and guards)
//
///////////////////////////////////////////////////////////////////////////////

class FsmBehaviour
{
   friend class CheckConditionsState;
   friend class IdleState;
   friend class PreProcessResetState;
   friend class ProcessResetState;
   friend class TopLevelState;
   friend class FsmBody;

public:
   virtual ~FsmBehaviour()
   {
   }

protected:
   // FSM actions
   virtual void vFsmCancelProcessing( void* pArg )             = 0;
   virtual void vFsmCheckConditions( void* pArg )              = 0;
   virtual void vFsmFinalizePreProcessing( void* pArg )        = 0;
   virtual void vFsmFinalizeProcessing( void* pArg )           = 0;
   virtual void vFsmInitialize( void* pArg )                   = 0;
   virtual void vFsmInitializePreProcessing( void* pArg )      = 0;
   virtual void vFsmInitializeProcessing( void* pArg )         = 0;
   virtual void vFsmPreProcessReset( void* pArg )              = 0;
   virtual void vFsmProcessReset( void* pArg )                 = 0;
   virtual void vFsmSendCancellationConfirmed( void* pArg )    = 0;
   virtual void vFsmSendResponse( void* pArg )                 = 0;
   virtual void vFsmSetErrorConditionsNotMatched( void* pArg ) = 0;

   // FSM guards
   virtual bool bFsmAreConditionsMatched( void* pArg )     = 0;
   virtual bool bFsmIsConditionCheckRequired( void* pArg ) = 0;
};

///////////////////////////////////////////////////////////////////////////////
//
// Class: Fsm
//
// This is the finite state machine class 'dia_EcuResetImmediateFSM'.
//
///////////////////////////////////////////////////////////////////////////////

class Fsm
{
   //! we grant the body class access to our protected section
   friend class FsmBody;

public:
   //! factory method used to create an FSM object in two stages
   static bool createFSM( Fsm** ppFSM, FsmBehaviour* behaviour, void* pInitArg = 0 );

   //! copy constructor without implementation
   Fsm( const Fsm& obj ) = delete;

   //! assignment operator without implementation
   Fsm& operator =( const Fsm& obj ) = delete;

   //! class destructor
   virtual ~Fsm();

   //! this method is used to stimulate the FSM with events
   virtual void acceptEvent( FsmEvent event, void* pArg );

   //! return the name of the current state
   virtual const char* getStateName() const;

   using CbFsmEventInfo = std::function<void ( const std::string& evName, const std::string& stateName )>;

   void setOnProcessEventCallback( CbFsmEventInfo cbFunc )
   {
      mOnProcessEvent = cbFunc;
   }

   void setOnDeferEventCallback( CbFsmEventInfo cbFunc )
   {
      mOnDeferEvent = cbFunc;
   }

   void setOnTriggerEventCallback( CbFsmEventInfo cbFunc )
   {
      mOnTriggerEvent = cbFunc;
   }

protected:
   //! protected default constructor to avoid usage
   Fsm();

   //! class constructor
   Fsm( FsmBehaviour* behaviour );

   //! setup and initialize the state machine
   virtual bool init( void* pInitArg = 0 );

protected:
   //! pointer to the server that provides the implementation for the actions and guards
   FsmBehaviour* mpBehaviour;
   //! body of the FSM implementation
   FsmBody* mpBody;
   //! callbacks for tracing
   CbFsmEventInfo mOnProcessEvent = nullptr;
   CbFsmEventInfo mOnDeferEvent   = nullptr;
   CbFsmEventInfo mOnTriggerEvent = nullptr;
};

} // namespace dia_EcuResetImmediateFSM

} // namespace ecureset

} // namespace dia

#endif // TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETIMMEDIATEFSM_H_INCLUDED
