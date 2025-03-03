/*!
 * \file
 *
 * \brief      Application State
 *
 * \details    Application State handling to trigger actions on entering or leaving a state.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_APPLICATION_STATE_H_INCLUDED
#define DIA_UCORE_APPLICATION_STATE_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_ObjectWithUID.h>

// 3rd library headers

// C++ standard library headers
#include <functional>
#include <list>


namespace dia {

namespace ukernel {

class IApplicationStateListener;

//! \startuml
//!   !include dia_ukernel/docs/model/ApplicationState/static_structure_application_state.plantuml!0
//! \enduml
class ApplicationState
   : public ObjectWithUID
{
public:
   ApplicationState( std::string const f_appStateName );

   ~ApplicationState() override = default;

   virtual tDiaResult addEntryEvent( const std::string& f_evName );
   virtual tDiaResult addExitEvent( const std::string& f_evName );

   virtual tDiaResult addEntryAction( std::function<void()> f_action );
   virtual tDiaResult addExitAction( std::function<void()> f_action );

   virtual tDiaResult setStateReachedAction( std::function<void()> f_action )
   {
      m_stateReachedAction = f_action;

      return DIA_SUCCESS;
   }

   //   virtual tDiaResult addApplicationStateListener ( std::shared_ptr<IApplicationStateListener> pListener );
   //   virtual tDiaResult removeApplicationStateListener ( std::shared_ptr<IApplicationStateListener> pListener );

   virtual void enter();
   virtual void leave();

   virtual void onStateEntered();

protected:
   std::list<std::string>           m_entryEventRepo;
   std::list<std::string>           m_exitEventRepo;
   std::list<std::function<void()>> m_entryActionRepo;
   std::list<std::function<void()>> m_exitActionRepo;
   std::function<void()>            m_stateReachedAction = nullptr;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_APPLICATION_STATE_H_INCLUDED
