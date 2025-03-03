/*!
 * \file
 *
 * \brief      Listener for timer resources
 *
 * \details    Listener for timer resources
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ITIMER_LISTENER_H_INCLUDED
#define DIA_UCORE_ITIMER_LISTENER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Listener.h>
#include <dia_Notifier.h>
#include <dia_Timer.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace ukernel {

constexpr IID IID_TIMER_LISTENER = 0x3f26c067U; // {EB2B36A6-C584-4F0F-A282-92C78584D33B}

/// @brief ITimerListener class
/// @version ITimerListener_MAJOR_1
/// @version ITimerListener_MINOR_0
class ITimerListener
   : public virtual ukernel::Listener
{
public:
   ITimerListener()
      : ukernel::Listener()
   {
   }

//   DIA_DECL_INTERFACE_VERSION_MAJOR_MINOR(1,0)
   static IID getIID()
   {
      return IID_TIMER_LISTENER;
   }

public:
   virtual void vOnTimerElapsed( TimerID f_id ) = 0;

protected:
   //! virtual base class destructor
   ~ITimerListener() override
   {
   }
};

/**
 *
 *  \class dia_ITimerListenerImpl
 *
 */
class dia_ITimerListenerImpl
   : public ITimerListener
{
public:
   void vOnTimerElapsed( TimerID /*f_id*/ ) override
   {
   }

protected:
   //! virtual base class destructor
   ~dia_ITimerListenerImpl() override
   {
   }
};

/**
 *
 *  \class dia_ITimerNotifier
 *
 */
class dia_ITimerNotifier
   : public ITimerListener,
     public ukernel::Notifier<ITimerListener>
{
public:
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnTimerElapsed, TimerID )
//    virtual void vOnTimerElapsed (TimerID f_Id)
//    {
//       std::list<void*> listenerRep = mListenerRep;
//       for ( std::list<void*>::iterator it = listenerRep.begin(); it != listenerRep.end(); ++it )
//       {
//          if ( *it ) convertListenerType(*it)->vOnTimerElapsed(f_Id);
//       }
//    }
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_ITIMER_LISTENER_H_INCLUDED
