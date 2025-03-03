/*!
 * \file
 *
 * \brief   listener of ISessionListener
 *
 * \details The listener-class covers methods with requested diagnosis responses from SAFeature to service handler. The reception and processing on service handler side is not verified with a return value.
 *          For details about the available methods see the list below.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_INTERFACE_SESSION_LISTENER__
#define __INCLUDED_DIA_INTERFACE_SESSION_LISTENER__

#include <dia_core.h>
#include <dia_Listener.h>
#include <dia_Notifier.h>

namespace dia {

namespace engine {

/// #define IID_SESSION_LISTENER                              ((dia::IID) 0x470bf545) // {42284F86-B2C4-4519-BAAF-708B4DF482A6} TODO
constexpr IID IID_SESSION_LISTENER = 0x60883b85;

/// @brief ISessionListener class
/// @version ISessionListener_MAJOR_1
/// @version ISessionListener_MINOR_0
class ISessionListener
   : public virtual ukernel::Listener
{
public:
//   DIA_DECL_INTERFACE_VERSION_MAJOR_MINOR(1,0)
   static IID getUID( void )
   {
      return IID_SESSION_LISTENER;
   }

public:
   //! method called when the session is changed
   virtual void vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId ) = 0;

   //! method called when a session's internal state has changed
//   virtual void vOnSessionEvent ( uint8_t sessionID, OSAL_tEventMask mask ) = 0;

protected:
   //! virtual base class destructor
   ~ISessionListener() override
   {
   }
};

/**
 *
 *  \class ISessionListenerImpl
 *
 */

class ISessionListenerImpl
   : public ISessionListener
{
public:
   //! method called when the session is changed
   void vOnSessionChanged( const uint8_t /*newSessionId*/, const uint8_t /*oldSessionId*/ ) override
   {
   }

   //! method called when a session's internal state has changed
//   virtual void vOnSessionEvent ( uint8_t /*sessionID*/, OSAL_tEventMask /*mask*/ ) {}

protected:
   //! virtual base class destructor
   ~ISessionListenerImpl() override
   {
   }
};

/**
 *
 *  \class ISessionNotifier
 *
 */

//lint -e665 review result: lint does not handle the macro properly 665:

class ISessionNotifier
   : public ISessionListener,
     public ukernel::Notifier<ISessionListener>
{
public:
   //! method called when the session is changed
   DIA_M_ADD_NOTIFIER_TWO_ARG( vOnSessionChanged, const uint8_t, const uint8_t )
};

//lint +e665

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_INTERFACE_SESSION_LISTENER__ */
