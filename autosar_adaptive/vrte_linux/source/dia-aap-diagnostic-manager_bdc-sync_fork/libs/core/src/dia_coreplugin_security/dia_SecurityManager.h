/*!
 * \file
 *
 * \brief      Entry point to the security framework. Responsible for maintaining system security
 *             levels.
 *
 * \details    Class dia_SecurityManager is the central entry point to the security framework
 *             of the diagnosis core. maintaining system security levels.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2015 Robert Bosch GmbH. All rights reserved.
 *
 */

#ifndef __INCLUDED_DIA_SECURITY_MANAGER__
#define __INCLUDED_DIA_SECURITY_MANAGER__

#include "dia_ISecurityManager.h"
#include "dia_ISecurityManagerListener.h"
#include "dia_ISecurityLevelListener.h"
#include <dia_core.h>
#include <dia_Manager.h>
#include <dia_security.h>
#include <dia_ISessionListener.h>
#include <dia_MessageBuffer.h>

namespace dia {

namespace security {

class SecurityLevel;
class SecurityTimer;

class SecurityManager
   : public ukernel::Manager<SecurityLevel, UID>,
     public ISecurityManager,
     public engine::ISessionListener,
     public engine::IValidationResultListener
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( SecurityManager );

public:
   // Overwrite ISecurityManager
   //! @override
   tDiaResult addSecurityLevel( std::shared_ptr<SecurityLevel> pSecLevel ) override;

   //! @override
   tDiaResult removeSecurityLevel( UID f_uid ) override;

   //! @override
   void getActiveLevels( std::list<std::shared_ptr<SecurityLevel>>& activeLevels ) override;

   //! @override
   std::shared_ptr<SecurityLevel> pGetLevel( UID f_uid ) override;

   //! @override
   std::shared_ptr<SecurityLevel> pGetLevelUDS( uint8_t udsID ) override;

   //! @override
   SecurityLevelStatus getStatus( UID uid ) override;

   //! @override
   //! return the access types for this security level
   tDiaResult getAccessTypes( std::vector<uint16_t>& accessTypes ) override;

   //! @override
   tDiaResult addListener( std::shared_ptr<ISecurityLevelListener> pListener ) override;

   //! @override
   tDiaResult removeListener( std::shared_ptr<ISecurityLevelListener> pListener ) override;

   //! @override
   tDiaResult requestSeed( std::shared_ptr<SecurityLevel> f_level_sp ) override;

   //! @override
   tDiaResult acceptKey( std::shared_ptr<SecurityLevel> f_level_sp, std::vector<uint8_t>& f_keyValue ) override;

   //! @override
   void onSeedResult( tDiaResult& f_resultCode, std::vector<uint8_t> const& f_seedValue, security::SecurityLevel const& f_secLevel ) override;

   //! @override
   void onKeyValidationResult( tDiaResult f_resultCode, security::SecurityLevel const& f_secLevel ) override;

   //! @override
   void onCancellationConfirmed( security::SecurityLevel const& f_secLevel ) override;

   //! repository used to map access types to security level objects
   const std::map<uint16_t, std::shared_ptr<SecurityLevel>>& getAccessTypeMapping( void ) const
   {
      return mAccessTypeRep;
   }

   virtual tDiaResult lock( void );
   virtual tDiaResult unlock( void );


   //! called by the session control object to notify about a session change
   void vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId ) override;
   void setInterfaceListener();
   void unsetInterfaceListener();
   void vOnValidatedRequestResult( const tDiaResult validatedRequestResult, dia::engine::MessageBuffer const& request ) override;

   virtual tDiaResult initialize( void );

   virtual tDiaResult finalize( void )
   {
      return DIA_SUCCESS;
   }

   virtual void onSecurityLevelUpdate( SecurityLevel& secLevel );

   void dumpPluginRepository();

protected:
   //! default class constructor
   SecurityManager( void );

   //! class destructor
   ~SecurityManager() override;

protected:
   std::list<UID>                                     mActiveLevelRep; //!< repository of security levels
   std::map<uint16_t, std::shared_ptr<SecurityLevel>> mAccessTypeRep;  //!< repository used to map access types to security level objects
   std::list<std::shared_ptr<ISecurityLevelListener>> mListenerRep;    //!< repository of security listeners
};

SecurityManager* getInstanceOfSecurityManager( void );
void releaseInstanceOfSecurityManager( void );

typedef SecurityManager*(* t_SecurityManagerFP)();
typedef void (* t_voidFP)();
extern t_SecurityManagerFP g_getInstanceOfSecurityManagerFP;
extern t_voidFP            g_releaseInstanceOfSecurityManagerFP;
extern void setSecurityManagerFunctionPointers
(
   t_SecurityManagerFP getInstanceOfSecurityManager,
   t_voidFP            releaseInstanceOfSecurityManager
);

} // namespace security

} // namespace dia

#endif /* __INCLUDED_DIA_SECURITY_MANAGER__ */
