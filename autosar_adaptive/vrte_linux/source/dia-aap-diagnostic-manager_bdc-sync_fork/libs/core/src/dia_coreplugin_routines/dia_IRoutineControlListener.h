/*!
 * \file
 *
 * \brief      interface of dia_IRoutineControlListener
 *
 * \details    The listener-class covers methods with requested diagnosis responses from SAFeature to service handler. The reception and processing on service handler side is not verified with a return value.
 *             For details about the available methods see the list below.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_INTERFACE_ROUTINECONTROL_LISTENER__
#define __INCLUDED_DIA_INTERFACE_ROUTINECONTROL_LISTENER__

#include "dia_IRoutineControl.h"

/**
 *
 *  \class IRoutineControlListener
 *
 */
namespace dia {

namespace routines {

///#define IID_ROUTINE_CONTROL_LISTENER                      ((dia::IID) 0xe112561f) // {7D87CC2E-E982-4566-9137-38EE8E8FBB11} TODO
constexpr IID IID_ROUTINE_CONTROL_LISTENER = 0x9e69988;

/// @brief IRoutineControlListener class
/// @version IRoutineControlListener_MAJOR_1
/// @version IRoutineControlListener_MINOR_0
class IRoutineControlListener
   : public virtual ukernel::Listener
{
public:
//   DIA_DECL_INTERFACE_VERSION_MAJOR_MINOR(1,0)
   static IID getUID( void )
   {
      return IID_ROUTINE_CONTROL_LISTENER;
   }

public:
   //! there was an update of the given routine
   virtual void vOnRoutineUpdate( Routine& routine ) = 0;

   //! \brief Cancellation confirmed notification
   //!
   //! \param[in] routine - Routine
   //!
   //! \details there was an service processing cancellation confirmed of the given routine
   virtual void vOnRoutineCanceled( Routine& routine ) = 0;

protected:
   //! virtual base class destructor
   ~IRoutineControlListener() override
   {
   }
};

/**
 *
 *  \class IRoutineControlListenerImpl
 *
 */

class IRoutineControlListenerImpl
   : public IRoutineControlListener
{
public:
   //! there was an update of the given routine
   void vOnRoutineUpdate( Routine& /*routine*/ ) override
   {
   }

   //! \brief Cancellation confirmed notification
   //!
   //! \param[in] routine - Routine
   //!
   //! \details there was an service processing cancellation confirmed of the given routine
   void vOnRoutineCanceled( Routine& /*routine*/ ) override
   {
   }

protected:
   //! virtual base class destructor
   ~IRoutineControlListenerImpl() override
   {
   }
};

/**
 *
 *  \class IRoutineControlNotifier
 *
 */

//lint -e665 review result: lint does not handle the macro properly 665:

class IRoutineControlNotifier
   : public IRoutineControlListener,
     public ukernel::Notifier<IRoutineControlListener>
{
public:
   //! there was an update of the given routine
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnRoutineUpdate, Routine& )
#if 0 // syncmerge
   virtual void vOnRoutineUpdate( dia_Routine& routine )
   {
      std::list<void*> listenerRep = mListenerRep;

      for( std::list<void*>::iterator it = listenerRep.begin(); it != listenerRep.end(); ++it )
      {
         if( *it )
         {
            convertListenerType( *it )->vOnRoutineUpdate( routine );
         }
      }
   }
#endif

   //! \brief Cancellation confirmed notification
   //!
   //! \param[in] routine - Routine
   //!
   //! \details there was an service processing cancellation confirmed of the given routine
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnRoutineCanceled, Routine& )
};

} // namespace routines

} // namespace dia
//lint +e665

#endif /* __INCLUDED_DIA_INTERFACE_ROUTINECONTROL_LISTENER__ */
