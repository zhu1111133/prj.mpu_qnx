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
   tDiaResult addSecurityLevel( std::shared_ptr<SecurityLevel> f_secLevel_sp ) override;

   //! @override
   tDiaResult removeSecurityLevel( UID f_uid ) override;

   //! @override
   void getActiveLevels( std::list<std::shared_ptr<SecurityLevel>>& f_activeLevels ) override;

   //! @override
   std::shared_ptr<SecurityLevel> pGetLevel( UID f_uid ) override;

   //! @override
   std::shared_ptr<SecurityLevel> pGetLevelUDS( uint8_t f_udsID ) override;

   //! @override
   SecurityLevelStatus getStatus( UID f_uid ) override;

   //! @override
   //! return the access types for this security level
   tDiaResult getAccessTypes( std::vector<uint16_t>& f_accessTypes ) override;

   //! @override
   tDiaResult addListener( std::shared_ptr<ISecurityLevelListener> f_listener_sp ) override;

   //! @override
   tDiaResult removeListener( std::shared_ptr<ISecurityLevelListener> f_listener_sp ) override;

   //! @override
   tDiaResult requestSeed( std::shared_ptr<SecurityLevel> f_level_sp ) override;

   //! @override
   tDiaResult acceptKey( std::shared_ptr<SecurityLevel> f_level_sp, std::vector<uint8_t>& f_keyValue, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) override;

   //! @override
   void onSeedResult( tDiaResult& f_resultCode, std::vector<uint8_t> const& f_seedValue, security::SecurityLevel const& f_secLevel ) override;

   //! @override
   void onKeyValidationResult( tDiaResult f_resultCode, security::SecurityLevel const& f_secLevel ) override;

   //! @override
   void onCancellationConfirmed( security::SecurityLevel const& f_secLevel ) override;

   //! repository used to map access types to security level objects
   const std::map<uint16_t, std::shared_ptr<SecurityLevel>>& getAccessTypeMapping() const
   {
      return mAccessTypeRep;
   }

   virtual tDiaResult lock();
   virtual tDiaResult unlock();


   //! called by the session control object to notify about a session change
   void vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId ) override;
   void setInterfaceListener();
   void unsetInterfaceListener();
   void vOnValidatedRequestResult( const tDiaResult f_validatedRequestResult, dia::engine::MessageBuffer const& f_request ) override;

   virtual tDiaResult initialize();

   virtual tDiaResult finalize()
   {
      return DIA_SUCCESS;
   }

   virtual void onSecurityLevelUpdate( SecurityLevel& f_secLevel );

   void dumpPluginRepository();

protected:
   //! default class constructor
   SecurityManager();

   //! class destructor
   ~SecurityManager() override;

private:
   void processInvalidRequestResult( dia::engine::MessageBuffer const& f_request );

protected:
   std::list<UID> mActiveLevelRep;                                     //!< repository of security levels

   std::map<uint16_t, std::shared_ptr<SecurityLevel>> mAccessTypeRep;  //!< repository used to map access types to security level objects
   std::list<std::shared_ptr<ISecurityLevelListener>> mListenerRep;    //!< repository of security listeners
};

SecurityManager* getInstanceOfSecurityManager( void );
void releaseInstanceOfSecurityManager( void );

using t_SecurityManagerFP = SecurityManager * ( * ) ();
using t_voidFP            = void ( * ) ();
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
