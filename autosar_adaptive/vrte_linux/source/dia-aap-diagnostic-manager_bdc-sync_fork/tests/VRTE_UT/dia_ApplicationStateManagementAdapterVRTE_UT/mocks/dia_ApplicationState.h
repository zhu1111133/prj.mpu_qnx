/*!
 * \file
 *
 * \brief      Application State
 *
 * \details    Application State
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_APPLICATIONSTATE_MOCK_H_INCLUDED
#define DIA_APPLICATIONSTATE_MOCK_H_INCLUDED

#include <dia_core.h>
#include <dia_ObjectWithUID.h>

#include <functional>
#include <list>

namespace dia {

namespace ukernel {

class IApplicationStateListener;

class ApplicationState
   : public ObjectWithUID
{
public:
   ApplicationState( const std::string& f_AppStateName )
      : ObjectWithUID( f_AppStateName )
   {
   }

   ~ApplicationState() override
   {
   }

   virtual tDiaResult addEntryEvent( const std::string& )
   {
      return DIA_SUCCESS;
   };

   virtual tDiaResult addExitEvent( const std::string& )
   {
      return DIA_SUCCESS;
   };

   virtual tDiaResult addEntryAction( std::function<void()> )
   {
      return DIA_SUCCESS;
   };

   virtual tDiaResult addExitAction( std::function<void()> )
   {
      return DIA_SUCCESS;
   };

   virtual tDiaResult setStateReachedAction( std::function<void()> )
   {
      return DIA_SUCCESS;
   }

   virtual void enter()
   {
   };

   virtual void leave()
   {
   };

   virtual void onStateEntered()
   {
   };
};

} // namespace ukernel

} // namespace dia

#endif // DIA_APPLICATIONSTATE_MOCK_H_INCLUDED
