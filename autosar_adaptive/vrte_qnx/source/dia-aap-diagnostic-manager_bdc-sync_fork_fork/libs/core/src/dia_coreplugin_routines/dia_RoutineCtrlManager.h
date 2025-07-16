/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ROUTINES_DIA_ROUTINE_CONTROL_MANAGER_H_INCLUDED
#define DIA_PLUGIN_ROUTINES_DIA_ROUTINE_CONTROL_MANAGER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Manager.h>
#include <dia_Event.h>
#include <dia_ISessionListener.h>
#include <dia_routines.h>
#include <dia_IRoutineControlListener.h>
#include <dia_RoutineCtrlManagerFSM.h>
#include <dia_PropertyManager.h>
#include <dia_defsUds.h>
#include <dia_GetterDefaultSession.h>
#include <dia_Timer.h>
#include <dia_ITimerListener.h>
#include <dia_RoutineCtrlTimerRepo.h>

// 3rd library headers

// C++ standard library headers
#include <map>
#include <vector>

// #define ENABLE_DEBUG_TRACES_FOR_ROUTINECTRLMANAGER

namespace dia {

namespace routines {

class RoutineCtrlTimer;

class Routine;
class IRoutineControlListener;


struct StopRoutineContainer
{
   // default constructor
   StopRoutineContainer( std::shared_ptr<Routine> f_currentToBeStoppedRoutine_sp, std::vector<uint8_t>& f_param )
      : routine_sp( f_currentToBeStoppedRoutine_sp ),
        params( f_param )
   {
   }

   //! current routine to be stopped (parameter for vFsmStopRoutine())
   std::shared_ptr<Routine> routine_sp { nullptr };

   //! parameters of current routine to be stopped (parameter for vFsmStopRoutine())
   std::vector<uint8_t>     params {};
};

struct StartRoutineContainer
{
   StartRoutineContainer() = default;

   StartRoutineContainer( std::shared_ptr<Routine> f_currentToBeStartedRoutine_sp, std::vector<uint8_t>& f_param, const std::shared_ptr<ukernel::Message>& f_message_sp, uint8_t f_timerValue )
      : routine_sp( f_currentToBeStartedRoutine_sp ),
        params( f_param ),
        message_sp( f_message_sp ),
        timerValue( f_timerValue )
   {
   }

   //! current routine to be started (parameter for vFsmStartRoutine())
   std::shared_ptr<Routine>          routine_sp { nullptr };

   //! parameters of current routine to be started (parameter for vFsmStartRoutine())
   std::vector<uint8_t>              params {};

   //! message of current routine to be started (parameter for vFsmStartRoutine())
   std::shared_ptr<ukernel::Message> message_sp { nullptr };

   //! timeout value of current routine to be started (parameter for vFsmStartRoutine())
   uint8_t                           timerValue { DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE };
};

struct InformListenerContainer
{
   InformListenerContainer( std::shared_ptr<Routine> f_routine_sp )
      : routine_sp( f_routine_sp )
   {
   }

   //! current routine to be informed listener (parameter for vFsmInformListener())
   std::shared_ptr<Routine> routine_sp { nullptr };
};

class RoutineCtrlManager
   : public ukernel::Manager<Routine, UID>,
     protected dia_RoutineCtrlManagerFSM::FsmBehaviour,
     public engine::ISessionListenerImpl,
     public IRoutineControl,
     public ukernel::ITimerListener,
     public engine::GetterDefaultSession
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( RoutineCtrlManager );

   /**
    * \brief copy constructor
    */
   RoutineCtrlManager( const RoutineCtrlManager& /*obj*/ ) = delete;

\
   /**
    * \brief assignment operator
    */
   RoutineCtrlManager& operator =( const RoutineCtrlManager& /*obj*/ )& = delete;

public:

   //! initialize the FSM
   virtual void initialize();

   //! generate a sub function key
   uint32_t generateSubFunctionKey( uint8_t const f_svcId, uint16_t const f_routineId ) const
   {
      return( ( static_cast<uint32_t>( f_svcId ) << 16U ) | static_cast<uint32_t>( f_routineId ) );
   }

   //! teardown method used for cleanup tasks like releasing memory from heap
   virtual tDiaResult tearDown();

   //! install a signal handler
   tDiaResult addRoutine( std::shared_ptr<Routine> f_routine_sp );

   //! install a signal handler
   tDiaResult removeRoutine( UID f_uid );

   //! return the number of signals in the signal repository
   uint16_t numberOfRoutines() const;

   //! update the RoutineCtrl status
   virtual void vUpdateRoutineCtrlStatus();

   //! post an event into the engine manager message queue
   tDiaResult postEvent( std::shared_ptr<ukernel::Event> f_event_sp );

   //! get the current status of the RoutineCtrl
   RoutineStatus getRoutineControlStatus();

   //! check if the result of the specified signal is available
   bool isResultReady( UID f_uid );

   const std::map<UID, std::shared_ptr<Routine>>& getRoutines() const;

   //! start the specified routine
   tDiaResult startRoutine( UID f_uid, std::vector<uint8_t>& f_params, uint8_t f_timerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) override;

   //! stop the specified routine
   tDiaResult stopRoutine( UID f_uid, std::vector<uint8_t>& f_params ) override;

   //! return control back to the ECU for the specified signal
   tDiaResult requestRoutineResult( UID f_uid, std::vector<uint8_t>& f_results ) override;

   //! query for a certain routine
   tDiaResult queryRoutine( UID f_uid, std::shared_ptr<Routine>& f_routine_sp ) override;

   //! query for a certain routine
   tDiaResult queryRoutineByUdsRoutineID( uint16_t f_udsRoutineID, std::shared_ptr<Routine>& f_routine_sp ) override;

   //! query for a certain routine
   tDiaResult onRoutineTimeout( UID f_uid ) override;

   //! \brief Cancel service processing for a certain routine
   //!
   //! \param[in] f_uid - UID for routine identifier
   //!
   //! \return Result of cancelling routine
   //! \retval DIA_SUCCESS     - onRoutineCancel done successfully
   //! \retval DIA_E_NOT_FOUND - Routine was not found
   //!
   //! \details called when cancel service processing for the routine
   virtual tDiaResult onRoutineCancel( UID f_uid ) override;

   //! called by the session control object to notify about a session change
   void vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId ) override;

   //! method used by routine objects to inform about an update
   virtual void vOnRoutineUpdate( Routine& f_routine );

   //! \brief Cancellation confirmed notification
   //!
   //! \param[in] routine - Routine
   //!
   //! \details there was an service processing cancellation confirmed of the given routine
   virtual void vOnRoutineCanceled( Routine& f_routine );

   //! derived from ITimerListener, will be called when timer is elapsed
   void vOnTimerElapsed( ukernel::TimerID f_id ) override;

protected:
   //! default class constructor
   RoutineCtrlManager();

   //! class destructor
   ~RoutineCtrlManager() override;

   // FSM methods
   void vFsmAddRoutine( void* pArg ) override;
   void vFsmCollectRoutines( void* pArg ) override;
   void vFsmHandleTimeout( void* pArg ) override;
   void vFsmRemoveRoutine( void* pArg ) override;
   void vFsmReset( void* pArg ) override;
   void vFsmStopNextRoutine( void* pArg ) override;
   void vFsmStartRoutine( void* pArg ) override;
   void vFsmStopRoutine( void* pArg ) override;
   void vFsmResetCurrentToBeStartedRoutineDelayed( void* pArg ) override;
   void vFsmInformListener( void* pArg ) override;
   void vFsmRoutineUpdate( void* pArg ) override;
   void vFsmHandleTimerExpired( void* pArg ) override;
   void vFsmInit( void* pArg ) override;
   void vFsmHandleRoutineCanceled( void* pArg ) override;

   // FSM guards
   bool bFsmIsNoRoutineActive( void* pArg ) override;
   bool bFsmCurrentToBeRemovedRoutinesEmpty( void* pArg ) override;
   bool bFsmCurrentToBeStartedRoutineDelayed( void* pArg )  override;

   //! add a routine to the list of activated routines
   void addCurrentActivatedRoutine( std::shared_ptr<Routine> f_value_sp )
   {
      m_currentActivatedRoutines.push_back( f_value_sp );
   }

   //! pop the last routine from the list of activated routines
   std::shared_ptr<Routine> popCurrentActivatedRoutines()
   {
      if( !m_currentActivatedRoutines.empty() )
      {
         auto ret_sp = m_currentActivatedRoutines.back();
         m_currentActivatedRoutines.pop_back();

         return ret_sp;
      }

      return nullptr;
   }

   //! add a routine to the list of routines to be removed
   void addCurrentToBeRemovedRoutine( std::shared_ptr<Routine> f_value_sp )
   {
      m_currentToBeRemovedRoutines.push_back( f_value_sp );
   }

   void setCurrentToBeStartedRoutineContainer( std::shared_ptr<StartRoutineContainer> f_value_sp )
   {
      m_currentToBeStartedRoutineContainer_sp = f_value_sp;
   }

   //! pop the last routine from the list of routines to be removed
   std::shared_ptr<Routine> popCurrentToBeRemovedRoutines()
   {
      if( !m_currentToBeRemovedRoutines.empty() )
      {
         auto ret_sp = m_currentToBeRemovedRoutines.back();
         m_currentToBeRemovedRoutines.pop_back();

         return ret_sp;
      }

      return nullptr;
   }

   //! This function returns the configured min bytes from BytesLengthMap. If nothing has been configured, 0U is returned
   uint32_t getMinBytes( std::shared_ptr<Routine> f_routine_sp, uint8_t f_subId );

   //! status of the routines (e.g. used in generic measurement value)
   RoutineStatus m_routineCtrlStatus { RoutineStatus::UNKNOWN };

   #ifdef ENABLE_DEBUG_TRACES_FOR_ROUTINECTRLMANAGER
   //! dump the routines to logfile (enable for debugging)
   void traceRoutines();
   #endif


   //! setup a timer for the routine
   void setupTimer( std::shared_ptr<Routine> f_routine_sp );

   //! \todo timer value, currently hard coded, has to be made configurable
   const uint32_t m_timerValue_ms { 15000U }; // 15s

   //! the current session ID
   uint8_t m_newSessionId { engine::defsUds::DIA_C_U8_UDS_SESSION_INVALID };

   //! pointer to the FSM object
   dia_RoutineCtrlManagerFSM::Fsm* m_fsm_p { nullptr };

   //! timer used for short term adjustment of signals
   RoutineCtrlTimer* m_timer_p { nullptr };

   //! a map which holds all routines which are currently active and support the stop operation
   std::map<UID, std::shared_ptr<Routine>> m_activeStoppableRoutines;

   //! an iterator to the currently active stoppable routine
   std::map<UID, std::shared_ptr<Routine>>::iterator m_activeStoppableRoutineIter;

   //! list of current activated routines (parameter for vFsmAddRoutine())
   std::list<std::shared_ptr<Routine>> m_currentActivatedRoutines {};

   //! list of current to be removed routines (parameter for vFsmRemoveRoutine())
   std::list<std::shared_ptr<Routine>> m_currentToBeRemovedRoutines {};

   //! flag to indicate that the current routine to be started is delayed (parameter for vFsmRoutineUpdate())
   bool                                   m_currentToBeStartedRoutineDelayed { false };
   std::shared_ptr<StartRoutineContainer> m_currentToBeStartedRoutineContainer_sp { nullptr };

   // Timer-Repo for stopping the routines <<TimerId, timer_sp>, routine_sp>
   TimerRepository m_timerRepository;

   void setInternalStopOperationIsRunning( bool f_value )
   {
      DIA_TR_SCOPE();
      DIA_TR_INF( "f_value = %d", f_value );
      m_internalStopOperationIsRunning = f_value;
   }

   bool getInternalStopOperationIsRunning() const
   {
      return m_internalStopOperationIsRunning;
   }

   //! flag to indicate that the internal stop operation is active
   bool m_internalStopOperationIsRunning { false };
};

RoutineCtrlManager* getInstanceOfRoutineControlManager();
void releaseInstanceOfRoutineControlManager();

using t_RoutineCtrlManagerFP = RoutineCtrlManager * ( * ) ();
using t_voidFP               = void ( * ) ();
extern t_RoutineCtrlManagerFP g_getInstanceOfRoutineCtrlManagerFP;
extern t_voidFP               g_releaseInstanceOfRoutineCtrlManagerFP;
extern void setRoutineCtrlManagerFunctionPointers
(
   t_RoutineCtrlManagerFP getInstanceOfRoutineCtrlManager,
   t_voidFP               releaseInstanceOfRoutineCtrlManager
);


template<class T, typename ... Args>
void addRoutineControl( char const* className, Args... args )
{
   DIA_TR_SCOPE();

   if( nullptr == className )
   {
      DIA_TR_ERR( "classname is nullptr" );

      return;
   }
   DIA_TR_INF( "addRoutineControl:%s", className );
   routines::RoutineCtrlManager* routineCtrlManager = getInstanceOfRoutineControlManager();

   if( routineCtrlManager )
   {
      std::shared_ptr<routines::Routine> pRoutine = std::make_shared<T>( className, args ... );
      (void) routineCtrlManager->addRoutine( pRoutine );
   }
   else
   {
      DIA_TR_FAT( "routines::RoutineCtrlManager::getInstance() returns nullptr" );
   }
}

} // namespace routines

} // namespace dia
#endif // DIA_PLUGIN_ROUTINES_DIA_ROUTINE_CONTROL_MANAGER_H_INCLUDED
