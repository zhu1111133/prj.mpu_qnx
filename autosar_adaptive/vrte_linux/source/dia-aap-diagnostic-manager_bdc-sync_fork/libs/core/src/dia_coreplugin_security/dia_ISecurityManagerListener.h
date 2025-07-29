/*!
 * \file
 *
 * \brief      Listener interface for the security manager
 *
 * \details    This interface is used to receive security level change
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */


#ifndef __INCLUDED_DIA_INTERFACE_SECURITY_MANAGER_LISTENER__
#define __INCLUDED_DIA_INTERFACE_SECURITY_MANAGER_LISTENER__

#include "dia_ISecurityManager.h"
#include <dia_Listener.h>
#include <dia_Notifier.h>

namespace dia {

namespace security {

/// @brief ISecurityManagerListener class
/// @version ISecurityManagerListener_MAJOR_1
/// @version ISecurityManagerListener_MINOR_0
class ISecurityManagerListener
   : public virtual ukernel::Listener
{
public:
   DIA_DECL_INTERFACE_IID( IID_SECURITY_MANAGER_LISTENER )

public:
   //! overloaded method from dia_IServiceListener
//    virtual void vOnSecurityLevelChange (  ) = 0;

protected:
   //! virtual base class destructor
   ~ISecurityManagerListener() override
   {
   }
};

/**
 *
 *  \class ISecurityLevelListenerImpl
 *
 */

class ISecurityManagerListenerImpl
   : public ISecurityManagerListener
{
public:
   //! overloaded method from dia_IServiceListener
//    virtual void vOnSecurityLevelChange (  ) {}

protected:
   //! virtual base class destructor
   ~ISecurityManagerListenerImpl() override
   {
   }
};

/**
 *
 *  \class ISecurityNotifier
 *
 */

//lint -e665 review result: lint does not handle the macro properly 665:

class ISecurityManagerNotifier
   : public ISecurityManagerListener,
     public ukernel::Notifier<ISecurityManagerListener>
{
public:
   //! overloaded method from dia_IServiceListener
//    DIA_M_ADD_NOTIFIER_NO_ARG (vOnSecurityLevelChange)
#if 0 // syncmerge
   virtual void vOnSecurityLevelChange( const dia_SecurityLevel& secLevel, dia_eSecurityLevelStatus newStatus, dia_eSecurityLevelStatus oldStatus )
   {
      std::list<void*> listenerRep = mListenerRep;

      for( std::list<void*>::iterator it = listenerRep.begin(); it != listenerRep.end(); ++it )
      {
         if( *it )
         {
            convertListenerType( *it )->vOnSecurityLevelChange( secLevel, newStatus, oldStatus );
         }
      }
   }
#endif
};

//lint +e665

} // namespace security

} // namespace dia
#endif /* __INCLUDED_DIA_INTERFACE_SECURITY_MANAGER_LISTENER__ */
