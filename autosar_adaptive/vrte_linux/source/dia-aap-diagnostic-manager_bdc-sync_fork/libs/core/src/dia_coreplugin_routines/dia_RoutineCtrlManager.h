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
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_ROUTINE_CONTROL_MANAGER__
#define __INCLUDED_DIA_ROUTINE_CONTROL_MANAGER__

#include <dia_core.h>
#include <dia_Manager.h>
#include <dia_ISessionListener.h>
#include <dia_routines.h>
#include <dia_IRoutineControlListener.h>
#include <dia_RoutineCtrlManagerFSM.h>
#include <map>
#include <vector>

namespace dia {

namespace routines {

class RoutineCtrlTimer;

class Routine;
class IRoutineControlListener;

class RoutineCtrlManager
   : public ukernel::Manager<Routine, UID>,
     protected dia_RoutineCtrlManagerFSM::FsmBehaviour,
     public engine::ISessionListenerImpl,
     public IRoutineControl
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( RoutineCtrlManager );
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( RoutineCtrlManager );

public:
   //! setup method used to allocate memory on the heap etc.
   virtual tDiaResult setup();

   //! teardown method used for cleanup tasks like releasing memory from heap
   virtual tDiaResult tearDown();

   //! setup shall only performed once
   virtual bool isSetup() const
   {
      return mIsSetup;
   }

   //! install a signal handler
   tDiaResult addRoutine( std::shared_ptr<Routine> pRoutine );

   //! install a signal handler
   tDiaResult removeRoutine( UID uid );

   //! return the number of signals in the signal repository
   uint16_t numberOfRoutines() const;

   //! update the RoutineCtrl status
   virtual void vUpdateRoutineCtrlStatus();

   //!
   RoutineStatus getRoutineControlStatus();

   //! check if the result of the specified signal is available
//   bool bIsResultReady ( UID uID/* dia_eRoutineID ID*/ );
   //! check if the result of the specified signal is available
   bool isResultReady( UID uID /* dia_eRoutineID ID*/ );

   const std::map<UID, std::shared_ptr<Routine> /*Routine**/>& getRoutines() const;

   //
   // Methods defined in dia_IRoutineControl interface
   //

   //! start the specified routine
   tDiaResult startRoutine( UID uid, std::vector<uint8_t>& params, uint8_t timerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) override;  //lint !e1735 Info: verified that same default parameter is used as in base class

   //! stop the specified routine
   tDiaResult stopRoutine( UID uid, std::vector<uint8_t>& params ) override;

   //! return control back to the ECU for the specified signal
   tDiaResult requestRoutineResult( UID uID /* dia_eRoutineID ID*/, std::vector<uint8_t>& results ) override;

   //! query for a certain routine
   tDiaResult queryRoutine( UID uID /* dia_eRoutineID id*/, std::shared_ptr<Routine>& /*Routine***/ ppRoutine ) override;

   //! query for a certain routine
   tDiaResult queryRoutineByUdsRoutineID( uint16_t udsRoutineID, std::shared_ptr<Routine>& /*Routine***/ ppRoutine ) override;

   //! query for a certain routine
   tDiaResult onRoutineTimeout( UID uID /* dia_eRoutineID id*/ ) override;

   //! \brief Cancel service processing for a certain routine
   //!
   //! \param[in] uID - UID for routine identifier
   //!
   //! \return Result of cancelling routine
   //! \retval DIA_SUCCESS     - onRoutineCancel done successfully
   //! \retval DIA_E_NOT_FOUND - Routine was not found
   //!
   //! \details called when cancel service processing for the routine
   virtual tDiaResult onRoutineCancel( UID uID /* dia_eRoutineID id*/ ) override;

   //
   // Methods defined in SessionListener interface
   //

   virtual tDiaResult configureSessionHandling( uint8_t currentSession, uint8_t nextSession, bool stopMode = true );
   virtual tDiaResult configureSessionHandling( uint8_t currentSession, bool stopMode                      = true );

   //! called by the session control object to notify about a session change
   void vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId ) override;

   //! method used by routine objects to inform about an update
   virtual void vOnRoutineUpdate( Routine& routine );

   //! \brief Cancellation confirmed notification
   //!
   //! \param[in] routine - Routine
   //!
   //! \details there was an service processing cancellation confirmed of the given routine
   virtual void vOnRoutineCanceled( Routine& routine );

   //! add a listener for the signal with the given UID
   virtual tDiaResult addRoutineControlListener( UID uid, IRoutineControlListener* pListener );

   //! remove a listener
   virtual tDiaResult removeRoutineControlListener( UID uid, IRoutineControlListener* pListener );

protected:
   //! default class constructor
   RoutineCtrlManager();

   //! class destructor
   ~RoutineCtrlManager() override;

   void vFsmAddRoutine( void* pArg ) override;
   void vFsmCollectRoutines( void* pArg ) override;
   void vFsmHandleTimeout( void* pArg ) override;
   void vFsmRemoveRoutine( void* pArg ) override;
   void vFsmReset( void* pArg ) override;
   void vFsmStopNextRoutine( void* pArg ) override;

   // FSM guards
   bool bFsmIsNoRoutineActive( void* pArg ) override;

protected:
   //! status of the routines (e.g. used in generic measurement value)
   RoutineStatus mRoutineCtrlStatus { RoutineStatus::UNKNOWN };

   //! pointer to the FSM object
   dia_RoutineCtrlManagerFSM::Fsm* mpFSM { nullptr };

   //! flag to indicate whether setup() was already called
   bool mIsSetup { false };

   //! repository of routines controlled by this manager class
//   std::map<UID /*dia_eRoutineID */,Routine*> mRoutineRep;
//   std::map<UID /*dia_eRoutineID */,Routine*>::iterator mRoutineRepIter;
//   std::map<_UID /*dia_eRoutineID */,Routine*>::const_iterator mRoutineRepCIter;

   //! timer used for short term adjustment of signals
   RoutineCtrlTimer* mpTimer;

   //
//   std::vector<UID /*dia_eRoutineID*/> mActiveRoutines;
   std::map<UID, std::shared_ptr<Routine>>           mActiveRoutines;
   std::map<UID, std::shared_ptr<Routine>>::iterator mActiveRoutineIter;
   std::map<uint16_t, bool>                          mSessionHandlingRep;

   bool mIsResultReady { false };

   //! map of listeners
   std::map<UID, IRoutineControlListener*> mListenerRep;
};

RoutineCtrlManager* getInstanceOfRoutineControlManager();
void releaseInstanceOfRoutineControlManager();

typedef RoutineCtrlManager*(* t_RoutineCtrlManagerFP)();
typedef void (* t_voidFP)();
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
   DIA_TR_INF( "addRoutineControl:%s", className ? className : "unknown" );
   routines::RoutineCtrlManager* routineCtrlManager = routines::RoutineCtrlManager::getInstance();

   if( routineCtrlManager )
   {
      std::shared_ptr<routines::Routine> pRoutine = std::make_shared<T>( className, args ... );

      if( pRoutine )
      {
         (void) routineCtrlManager->addRoutine( pRoutine );
      }
   }
}

} // namespace routines

} // namespace dia
#endif /* __INCLUDED_DIA_ROUTINE_CONTROL_MANAGER__ */
