/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_SECURITY_MODULE__
#define __INCLUDED_DIA_SECURITY_MODULE__

#include <dia_core.h>
#include <dia_security.h>

namespace dia {

namespace security {

class SecurityModule
   : public ukernel::ObjectWithUID
{
public:
   //! (deprecated) default class constructor
   ~SecurityModule() override;

   //!
   virtual tDiaResult setup( void )
   {
      return DIA_SUCCESS;
   }

   virtual tDiaResult shutdown( void )
   {
      return DIA_SUCCESS;
   }

   //! lock the security module
   virtual tDiaResult lockAccess( SecurityLockLevelID lockLevelID = DIA_UID_SECURITY_LOCK_LEVEL_LOCKED ) = 0;  //lint !e1735 Info: verified that subclasses use same default parameter

   //! lock the security module
   virtual tDiaResult unlockAccess( void ) = 0;

   //! return the locking state
   virtual bool isAccessLocked( void ) const
   {
      return mIsAccessLocked;
   }

protected:
   //! (deprecated) default class constructor without implementation
   SecurityModule( void ) = delete;

   //! class constructor to be used by subclasses
   SecurityModule( std::string const f_Name );

protected:
   //! locking status
   bool mIsAccessLocked;
};

} // namespace security

} // namespace dia

#endif /* __INCLUDED_DIA_SECURITY_MODULE__ */
