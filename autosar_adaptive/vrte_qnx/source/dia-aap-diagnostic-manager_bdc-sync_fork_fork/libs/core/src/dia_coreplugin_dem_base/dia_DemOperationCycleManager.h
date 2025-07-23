/*!
 * \file
 *
 * \brief      Manager for handle Operation Cycles
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DEM_OPERATION_CYCLE_MANAGER_H_INCLUDED
#define DIA_PLUGIN_DEM_OPERATION_CYCLE_MANAGER_H_INCLUDED
// project headers
#include <dia_core.h>
#include "dia_DemOperationCycle.h"
#include "dia_IDemOperationCycleManager.h"
#include <dia_Manager.h>
#include <dia_Singleton.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace dem {

//! Operation Cycle Manager
//! - Use Manager for handling of different Operation Cycle Types
//! - Use Interface to Operation Cycle Listener \TODO
//!
//! \startuml
//!   !include dia_coreplugin_dem_base/docs/model/sequence_operation_cycle_manager.plantuml!0
//! \enduml
//!
//! \startuml
//!   !include dia_coreplugin_dem_base/docs/model/sequence_operation_cycle_state_change_SystemStateChange.plantuml!0
//! \enduml
//!
//!
class DemOperationCycleManager
   : public ukernel::Manager<dem::DemOperationCycle, UID>,
     public ukernel::Singleton<DemOperationCycleManager>,
     public IDemOperationCycleManager
{
   //! Singleton can create this Manager
   friend Singleton;

public:
   //! Install Operation Cycle to Manager
   //!
   //! \param[in] f_operationCycle_sp -- Operation Cycle which will be added to the Manager
   //! \return tDiaResult
   tDiaResult addOperationCycle( std::shared_ptr<dem::DemOperationCycle> f_operationCycle_sp ) override;

   // \override IDemOperationCycleManager
   tDiaResult removeOperationCycle( const UID f_uid ) override;

   //! \TODO: implementation is missing
   //! \param[in] f_notifyMe -- Define on which operation cycle action we want to get a notificaion
   void operationCycleStart( Notify const f_notifyMe = Notify::StartEnd ) override;

   //! Call operation cycle start of the registered Operation Cycle identified by f_uid and inform listener
   //!
   //! \param[in] f_uid      -- ID representing Operation Cycle
   //! \param[in] f_notifyMe -- Define on which operation cycle action we want to get a notificaion
   //!
   //! \return tDiaResult
   tDiaResult operationCycleStart( const UID f_uid, Notify const f_notifyMe = Notify::StartEnd ) override;
   void handleOperationCycleStart( const UID f_uid, Notify const f_notifyMe = Notify::StartEnd );


   //! Process the event that a new operation cycle has been ended and inform listener.
   //!
   //! \param[in] f_uid -- ID representing Operation Cycle
   //! \param[in] f_notifyMe -- Define on which operation cycle action we want to get a notificaion
   //!
   //! \return tDiaResult
   tDiaResult operationCycleEnd( const UID f_uid, Notify const f_notifyMe = Notify::End ) override;
   void handleOperationCycleEnd( const UID f_uid, Notify const f_notifyMe = Notify::End );

   //! register a operation cycle listener
   //!
   //! \param[in] f_listener_p -- this listener will be added to repository of operation cycle listeners DemOperationCycleManager::mListenerRep
   //!
   //! \return tDiaResult
   // TODO currently Interface class does not support shared_ptr ... should be changed!
   //virtual tDiaResult addListener ( const std::shared_ptr<IDemOperationCycleListener>& f_listener_sp );
   virtual tDiaResult addListener( IDemOperationCycleListener* f_listener_p );

   //! unregister a session listener
   //!
   //! \param[in] f_listener_p -- this listener will be removed from repository of operation cycle listeners DemOperationCycleManager::mListenerRep
   //!
   //! \return tDiaResult
   // TODO currently Interface class does not support shared_ptr ... should be changed!
   //virtual tDiaResult removeListener ( const std::shared_ptr<IDemOperationCycleListener>& f_listener_sp );
   virtual tDiaResult removeListener( IDemOperationCycleListener* f_listener_p );

   bool isSetupDoneForOperationCycle( const UID f_uid ) override;

   bool isOperationCycleActive( const UID f_uid ) override;
   void setOperationCycleActive( const UID f_uid ) override;

   // \override IDemOperationCycleManager
   size_t getNumberOfOperationCycles() const override;

protected:
   //! default class constructor
   DemOperationCycleManager();

   //! class destructor
   ~DemOperationCycleManager() override;

private:
   tDiaResult tearDownSingleton() override;

   static constexpr uint8_t m_startOperationCycleID = 0U;    //!< Identifier for Start of Operation Cycle
   static constexpr uint8_t m_endOperationCycleID   = 1U;    //!< Identifier for End of Operation Cycle
};

DemOperationCycleManager* getInstanceOfDemOperationCycleManager();
void releaseInstanceOfDemOperationCycleManager();

using t_DemOperationCycleManagerFP = DemOperationCycleManager * ( * ) ();
using t_voidFP                     = void ( * ) ();

extern t_DemOperationCycleManagerFP getInstanceOfDemOperationCycleManagerFP;
extern t_voidFP                     releaseInstanceOfDemOperationCycleManagerFP;

void setDemOperationCycleManagerFunctionPointers( t_DemOperationCycleManagerFP f_getInstanceOfDemOperationCycleManager, t_voidFP f_releaseInstanceOfDemOperationCycleManager );

} // namespace dem

} // namespace dia

#endif // DIA_PLUGIN_DEM_OPERATION_CYCLE_MANAGER_H_INCLUDED
