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
 * \copyright  (c) 2015-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_INTERFACE_SECURITY_LEVEL_LISTENER__
#define __INCLUDED_DIA_INTERFACE_SECURITY_LEVEL_LISTENER__

#include <dia_SecurityLevel.h>

#include <dia_core.h>

namespace dia {

namespace security {

class SecurityLevel;
enum class SecurityLevelStatus;

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr dia::IID IID_SECURITY          = 0xbd4fc177;  // {34FDEE6A-6E61-476E-A7B6-2FE1E85628D8}
constexpr dia::IID IID_SECURITY_LISTENER = 0xc0457179;

/// @brief ISecurityLevelListener class
/// @version ISecurityLevelListener_MAJOR_1
/// @version ISecurityLevelListener_MINOR_0
class ISecurityLevelListener
   : public virtual ukernel::Listener
{
public:
//   DIA_DECL_INTERFACE_VERSION_MAJOR_MINOR(1,0)
   static IID getUID( void )
   {
      return IID_SECURITY_LISTENER;
   }

public:
   //! overloaded method from dia_IServiceListener
   virtual void vOnSecurityLevelChange( const SecurityLevel& secLevel, SecurityLevelStatus newStatus, SecurityLevelStatus oldStatus ) = 0;

protected:
   //! virtual base class destructor
   ~ISecurityLevelListener() override
   {
   }
};

/**
 *
 *  \class ISecurityLevelListenerImpl
 *
 */

class ISecurityLevelListenerImpl
   : public ISecurityLevelListener
{
public:
   //! overloaded method from dia_IServiceListener
   void vOnSecurityLevelChange( const SecurityLevel& /*secLevel*/, SecurityLevelStatus /*newStatus*/, SecurityLevelStatus /*oldStatus*/ ) override
   {
   }

protected:
   //! virtual base class destructor
   ~ISecurityLevelListenerImpl() override
   {
   }
};

/**
 *
 *  \class ISecurityNotifier
 *
 */

//lint -e665 review result: lint does not handle the macro properly 665:

class ISecurityLevelNotifier
   : public ISecurityLevelListener,
     public ukernel::Notifier<ISecurityLevelListener>
{
public:
   //! overloaded method from dia_IServiceListener
   DIA_M_ADD_NOTIFIER_THREE_ARG( vOnSecurityLevelChange, const SecurityLevel&, SecurityLevelStatus, SecurityLevelStatus )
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
#endif /* __INCLUDED_DIA_INTERFACE_SECURITY_LEVEL_LISTENER__ */
