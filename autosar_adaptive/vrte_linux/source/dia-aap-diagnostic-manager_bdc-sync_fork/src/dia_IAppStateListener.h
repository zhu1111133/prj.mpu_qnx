/*
 * dia_IAppStateListener.h
 *
 *  Created on: Jul 23, 2018
 *      Author: gib2hi
 */

#ifndef __INCLUDED_DIA_INTERFACE_APPSTATE_LISTENER__
#define __INCLUDED_DIA_INTERFACE_APPSTATE_LISTENER__

//#ifndef __INCLUDED_DIA_COMMON__
//#include <common/framework/application/dia_common.h>
//#endif
#include <dia_core.h>
#include <dia_Listener.h>

//#ifndef __INCLUDED_DIA_INTERFACES__
//#include <common/interfaces/dia_interfaces.h>
//#endif

/**
 *
 *  \class dia_IAppStateListener
 *
 */

#define IID_APP_STATE_LISTENER   ( (dia::IID) 0x5f390864 ) // {7893E4CA-89F1-4D52-A1DE-660257CE9626}

namespace dia {

class IAppStateListener
   : public virtual Listener
{
   DIA_DECL_INTERFACE_IID( IID_APP_STATE_LISTENER )
//   DIA_DECL_INTERFACE_VERSION_MAJOR_MINOR(1,0)

public:
   virtual void onApplicationStateChangePrepare( dia::ApplicationStateID /*srcStateID*/, dia::ApplicationStateID /*destStateID*/ )
   {
   }

   virtual void onApplicationStateChange( dia::ApplicationStateID srcStateID, dia::ApplicationStateID destStateID )
   {
      onChangeAppState( (tU32) srcStateID, (tU32) destStateID );
   }

   virtual void onApplicationStateChangeFinalize( dia::ApplicationStateID /*destStateID*/ )
   {
   }

   //! deprecated method
   virtual void onChangeAppState( tU32 /*srcStateID*/, tU32 /*destStateID*/ )
   {
   }

protected:
   //! virtual base class destructor
   virtual ~dia_IAppStateListener()
   {
   }
};

/**
 *
 *  \class dia_IAppStateListenerImpl
 *
 */

class dia_IAppStateListenerImpl
   : public dia_IAppStateListener
{
public:
   virtual void onChangeAppState( tU32 /*srcStateID*/, tU32 /*destStateID*/ )
   {
   }

protected:
   //! virtual base class destructor
   virtual ~dia_IAppStateListenerImpl()
   {
   }
};

/**
 *
 *  \class dia_IAppStateNotifier
 *
 */

//lint -e665 review result: lint does not handle the macro properly 665:

class dia_IAppStateNotifier
   : public dia_IAppStateListener,
     public dia_Notifier<dia_IAppStateListener>
{
public:
   DIA_M_ADD_NOTIFIER_TWO_ARG( onChangeAppState, tU32, tU32 )
};

}

//lint +e665

#endif /* __INCLUDED_DIA_INTERFACE_APPSTATE_LISTENER__ */
