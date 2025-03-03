/*!
 *
 * \file
 *
 * \brief      Listener for application state changes
 *
 * \details    Listener for application state changes
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_IAPPLICATION_STATE_LISTENER_H_INCLUDED
#define DIA_UCORE_IAPPLICATION_STATE_LISTENER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Listener.h>
#include <dia_Notifier.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

constexpr IID IID_APPLICATION_STATE_LISTENER = 0x25051966U; // {EB2B36A6-C584-4F0F-A282-92C78584D33B}

/// @brief IApplicationStateListener class
/// @version IApplicationStateListener_MAJOR_1
/// @version IApplicationStateListener_MINOR_0
class IApplicationStateListener
   : public virtual Listener
{
public:
   //   DIA_DECL_INTERFACE_VERSION_MAJOR_MINOR(1,0)
   static IID getIID()
   {
      return IID_APPLICATION_STATE_LISTENER;
   }

public:
   virtual void onApplicationStateEntered( UID f_stateUID )                              = 0;
   virtual void onApplicationStateEnteringFailed( UID f_stateUID, tDiaResult f_errCode ) = 0;
   virtual void onApplicationStateExited( UID f_stateUID )                               = 0;
   virtual void onApplicationStateExitingFailed( UID f_stateUID, tDiaResult f_errCode )  = 0;
   virtual void onApplicationStateChanged( UID f_newStateUID, UID f_oldStateUID )        = 0;
   virtual void onApplicationStateChangeFailure( UID f_stateUID, tDiaResult f_errCode )  = 0;

protected:
   //! virtual base class destructor
   ~IApplicationStateListener() override
   {
   }
};


class IApplicationStateListenerImpl
   : public IApplicationStateListener
{
public:
   void onApplicationStateEntered( UID /*f_stateUID*/ ) override
   {
   }

   void onApplicationStateEnteringFailed( UID /*f_stateUID*/, tDiaResult /*f_errCode*/ ) override
   {
   }

   void onApplicationStateExited( UID /*f_stateUID*/ ) override
   {
   }

   void onApplicationStateExitingFailed( UID /*f_stateUID*/, tDiaResult /*f_errCode*/ ) override
   {
   }

   void onApplicationStateChanged( UID /*f_newStateUID*/, UID /*f_oldStateUID*/ ) override
   {
   }

   void onApplicationStateChangeFailure( UID /*f_stateUID*/, tDiaResult /*f_errCode*/ ) override
   {
   }

protected:
   //! virtual base class destructor
   ~IApplicationStateListenerImpl() override
   {
   }
};


class IApplicationStateNotifier
   : public IApplicationStateListener,
     public Notifier<IApplicationStateListener>
{
public:
   DIA_M_ADD_NOTIFIER_ONE_ARG( onApplicationStateEntered, UID )
   DIA_M_ADD_NOTIFIER_TWO_ARG( onApplicationStateEnteringFailed, UID, tDiaResult )
   DIA_M_ADD_NOTIFIER_ONE_ARG( onApplicationStateExited, UID )
   DIA_M_ADD_NOTIFIER_TWO_ARG( onApplicationStateExitingFailed, UID, tDiaResult )
   DIA_M_ADD_NOTIFIER_TWO_ARG( onApplicationStateChanged, UID, UID )
   DIA_M_ADD_NOTIFIER_TWO_ARG( onApplicationStateChangeFailure, UID, tDiaResult )
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_IAPPLICATION_STATE_LISTENER_H_INCLUDED
