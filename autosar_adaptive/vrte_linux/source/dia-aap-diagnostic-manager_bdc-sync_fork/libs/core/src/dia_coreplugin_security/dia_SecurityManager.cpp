/*!
 * \file
 *
 * \brief      tbd
 *
 * \details    tbd
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2015 Robert Bosch GmbH. All rights reserved.
 *
 */

//----------------------------------------------------------------------------

#include "dia_security.h"
#include "dia_SecurityManager.h"
#include "dia_SecurityLevel.h"
#include <dia_defsUds.h>
#include <dia_core.h>
#include <dia_InterfaceManager.h>
#include <dia_ServiceHandlerGenericSecurityAccess.h>

#include <algorithm>

namespace dia {

namespace security {

t_SecurityManagerFP g_getInstanceOfSecurityManagerFP     = SecurityManager::getInstance;
t_voidFP            g_releaseInstanceOfSecurityManagerFP = SecurityManager::deleteInstance;

void setSecurityManagerFunctionPointers
(
   t_SecurityManagerFP getInstanceOfSecurityManager,
   t_voidFP            releaseInstanceOfSecurityManager
)
{
   g_getInstanceOfSecurityManagerFP     = getInstanceOfSecurityManager;
   g_releaseInstanceOfSecurityManagerFP = releaseInstanceOfSecurityManager;
}

SecurityManager* getInstanceOfSecurityManager()
{
   return g_getInstanceOfSecurityManagerFP();
}

void releaseInstanceOfSecurityManager()
{
   g_releaseInstanceOfSecurityManagerFP();
}

DIA_IMPL_SINGLETON( SecurityManager )

//------------------------------------------------------------------------------

SecurityManager::SecurityManager( void )
   : ukernel::Object(),
     ukernel::Listener(),
     Manager<SecurityLevel, UID>( "dia::SecurityManager" ),
     ISecurityManager(),
     engine::ISessionListener(),
     engine::IValidationResultListener()
{
   DIA_TR_SCOPE();
   (void) ukernel::setInterfaceListener<ISessionListener>( this );
}

//------------------------------------------------------------------------------

SecurityManager::~SecurityManager( void )
{
   mAccessTypeRep.clear();

   (void) ukernel::unsetInterfaceListener<ISessionListener>( this );
   (void) ukernel::unsetInterfaceListener<IValidationResultListener>( this );
}

//------------------------------------------------------------------------------

void SecurityManager::setInterfaceListener()
{
   DIA_TR_SCOPE();
   (void) ukernel::setInterfaceListener<IValidationResultListener>( this );
}

//------------------------------------------------------------------------------

void SecurityManager::unsetInterfaceListener()
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterfaceListener<IValidationResultListener>( this );
}

//------------------------------------------------------------------------------

tDiaResult SecurityManager::addSecurityLevel( std::shared_ptr<SecurityLevel> pLevel )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = this->addPlugin( pLevel );

   if( retCode == DIA_SUCCESS )
   {
      /*const char**/ std::string levelName( pLevel->getName() );

      std::vector<uint16_t> accessTypes;
      pLevel->getConfiguration().getAccessTypes( accessTypes );

      for( auto /*std::vector<uint16_t>::iterator*/ vecIter = accessTypes.begin(); vecIter != accessTypes.end(); ++vecIter )
      {
         uint16_t accessType = ( *vecIter );

         // add the access type if it was not already added before
         std::map<uint16_t, std::shared_ptr<SecurityLevel>>::iterator accessTypeIter = mAccessTypeRep.find( accessType );

         if( accessTypeIter == mAccessTypeRep.end() )
         {
            mAccessTypeRep[accessType] = pLevel;
            DIA_TR_INF( "ADDED ACCESS TYPE 0x%04x FOR SECURITY LEVEL \"%s\"", accessType, pLevel->getName().c_str() /*levelName*/ );
         }
         else
         {
            DIA_TR_INF( "ACCESS TYPE 0x%04x FOR SECURITY LEVEL \"%s\" NOT ADDED (ALREADY EXISTS) !!", accessType, pLevel->getName().c_str() /*levelName*/ );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "addPlugin() failed" );
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult SecurityManager::removeSecurityLevel( UID f_uid )
{
   DIA_TR_SCOPE();

   std::shared_ptr<SecurityLevel> pLevel  = nullptr;
   tDiaResult                     retCode = queryPluginByKey( f_uid, pLevel );

   if( nullptr != pLevel )
   {
      // erase all access types for the given level from the access type repository
      std::vector<uint16_t> accessTypes;
      pLevel->getConfiguration().getAccessTypes( accessTypes );

      for( auto vecIter = accessTypes.begin(); vecIter != accessTypes.end(); ++vecIter )
      {
         uint16_t accessType = ( *vecIter );

         auto accessIter = mAccessTypeRep.find( accessType );

         if( ( accessIter != mAccessTypeRep.end() ) )
         {
            mAccessTypeRep.erase( accessType );
         }
      }

      // erase the object pointer from the level repository
      retCode = removePlugin( pLevel->getUID() );
   }

   return retCode;
}

//------------------------------------------------------------------------------

void SecurityManager::onSecurityLevelUpdate( SecurityLevel& secLevel )
{
   DIA_TR_SCOPE();
   bool                needToNotify = false;
   SecurityLevelStatus oldStatus    = SecurityLevelStatus::UNKNOWN;

   auto activeIter = std::find( mActiveLevelRep.begin(), mActiveLevelRep.end(), secLevel.getUID() );

   if( secLevel.isActive() && ( activeIter == mActiveLevelRep.end() ) )
   {
      // security level state changed from 'not active' to 'active'
      DIA_TR_INF( "level state changed from not active to active" );
      mActiveLevelRep.push_back( secLevel.getUID() );
      oldStatus    = SecurityLevelStatus::NOT_ACTIVE;
      needToNotify = true;
   }
   else if( !( secLevel.isActive() ) && ( activeIter != mActiveLevelRep.end() ) )
   {
      // security level state changed from 'active' to 'not active'
      DIA_TR_INF( "level state changed from active to not active" );
      mActiveLevelRep.erase( activeIter );
      oldStatus    = SecurityLevelStatus::ACTIVE;
      needToNotify = true;
   }
   else
   {
      // nothing to do
   }

   if( needToNotify )
   {
      for( auto iter = mListenerRep.begin(); iter != mListenerRep.end(); ++iter )
      {
         DIA_TR_INF( "Changing Level" );
         ( *iter )->vOnSecurityLevelChange( secLevel, secLevel.getStatus(), oldStatus );
      }
   }
}

//------------------------------------------------------------------------------

void SecurityManager::dumpPluginRepository()
{
   DIA_TR_SCOPE();

   for( auto curPluginMapEntry: mPluginRep )
   {
      std::shared_ptr<SecurityLevel> curLevel_sp { curPluginMapEntry.second };

      if( nullptr != curLevel_sp )
      {
         curLevel_sp->dump();
      }
   }
}

//------------------------------------------------------------------------------

tDiaResult SecurityManager::addListener( std::shared_ptr<ISecurityLevelListener> pListener )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( pListener )
   {
      // check if the corresponding object is already registered
      auto iter = find( mListenerRep.begin(), mListenerRep.end(), pListener );

      if( iter == mListenerRep.end() )
      {
         DIA_TR_INF( "new listener added" );
         mListenerRep.push_back( pListener );
         retCode = DIA_SUCCESS;
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult SecurityManager::removeListener( std::shared_ptr<ISecurityLevelListener> pListener )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( pListener )
   {
      // check if the corresponding object is already registered
      auto iter = find( mListenerRep.begin(), mListenerRep.end(), pListener );

      if( iter != mListenerRep.end() )
      {
         mListenerRep.erase( iter );
         retCode = DIA_SUCCESS;
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

void SecurityManager::getActiveLevels( std::list<std::shared_ptr<SecurityLevel>>& activeLevels )
{
   DIA_TR_SCOPE();

   for( auto activeIter = mActiveLevelRep.begin(); activeIter != mActiveLevelRep.end(); ++activeIter )
   {
      std::shared_ptr<SecurityLevel> pSecLevel = pGetLevel( *activeIter );

      if( pSecLevel )
      {
         activeLevels.push_back( pSecLevel );
      }
   }
}

//------------------------------------------------------------------------------

std::shared_ptr<SecurityLevel> SecurityManager::pGetLevel( UID f_uid )
{
   DIA_TR_SCOPE();

   std::shared_ptr<SecurityLevel> pLevel = nullptr;

   (void) queryPluginByKey( f_uid, pLevel );

   return pLevel;
}

//-----------------------------------------------------------------------------

std::shared_ptr<SecurityLevel> SecurityManager::pGetLevelUDS( uint8_t udsID )
{
   DIA_TR_SCOPE();

   std::shared_ptr<SecurityLevel> pLevel = nullptr;

   auto iter = mAccessTypeRep.find( udsID );

   if( iter != mAccessTypeRep.end() )
   {
      pLevel = mAccessTypeRep[udsID];
   }

   return pLevel;
}

//------------------------------------------------------------------------------

void SecurityManager::vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId )
{
   DIA_TR_SCOPE();

   for( auto mapEntry : mPluginRep )
   {
      std::shared_ptr<SecurityLevel> pActLevel = mapEntry.second;

      if( nullptr != pActLevel )
      {
         pActLevel->onSessionChange( f_newSessionId, f_oldSessionId );
      }
   }
}

//------------------------------------------------------------------------------

void SecurityManager::vOnValidatedRequestResult( const tDiaResult validatedRequestResult, dia::engine::MessageBuffer const& request )
{
   DIA_TR_SCOPE();
   uint8_t const svcId { request.getDataU8( 0U ) };

   if( dia::engine::defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS == svcId )
   {
      for( auto mapEntry : mPluginRep )
      {
         std::shared_ptr<SecurityLevel> pActLevel = mapEntry.second;

         if( nullptr != pActLevel )
         {
            pActLevel->onValidatedRequestResult( validatedRequestResult );
         }
      }
   }
}

//-----------------------------------------------------------------------------

SecurityLevelStatus SecurityManager::getStatus( UID uid )
{
   DIA_TR_SCOPE();

   const std::shared_ptr<SecurityLevel> pLevel = pGetLevel( uid );

   return ( pLevel ) ? pLevel->getStatus() : SecurityLevelStatus::UNKNOWN;
}

//-----------------------------------------------------------------------------

tDiaResult SecurityManager::initialize( void )
{
   DIA_TR_SCOPE();

   for( auto mapEntry : mPluginRep )
   {
      std::shared_ptr<SecurityLevel> pActLevel = mapEntry.second;

      if( pActLevel != 0 )
      {
         pActLevel->initialize();
      }
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult SecurityManager::lock( void )
{
   DIA_TR_SCOPE();

   for( auto mapEntry : mPluginRep )
   {
      std::shared_ptr<SecurityLevel> pActLevel = mapEntry.second;

      if( pActLevel != 0 )
      {
         pActLevel->lock();
      }
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult SecurityManager::unlock( void )
{
   DIA_TR_SCOPE();

   for( auto mapEntry : mPluginRep )
   {
      std::shared_ptr<SecurityLevel> pActLevel = mapEntry.second;

      if( pActLevel != 0 )
      {
         pActLevel->unlock();
      }
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult SecurityManager::getAccessTypes( std::vector<uint16_t>& accessTypes )
{
   DIA_TR_SCOPE();

   for( auto mapEntry : mAccessTypeRep )
   {
      std::shared_ptr<SecurityLevel> pLevel = mapEntry.second;

      if( pLevel != 0 )
      {
         pLevel->getConfiguration().getAccessTypes( accessTypes );
      }
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult SecurityManager::requestSeed( std::shared_ptr<SecurityLevel> f_level_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == f_level_sp )
   {
      DIA_TR_ERR( "Unable to request seed. Invalid Pointer." );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode { f_level_sp->getSeed() };

   if( DIA_SUCCESS == retCode )
   {
      // seed requested successfully. Inform all security levels that a new seed key policy was started
      for( auto curPluginMapEntry: mPluginRep )
      {
         std::shared_ptr<SecurityLevel> curLevel_sp { curPluginMapEntry.second };
         curLevel_sp->onSeedKeyPolicyStarted( *f_level_sp );
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult SecurityManager::acceptKey( std::shared_ptr<SecurityLevel> f_level_sp, std::vector<uint8_t>& f_keyValue )
{
   DIA_TR_SCOPE();

   if( nullptr == f_level_sp )
   {
      DIA_TR_ERR( "Unable to accept key. Invalid Pointer f_level_sp" );

      return DIA_E_INVALID_POINTER;
   }

   // Valid key received. Inform all security levels that a key was received.
   for( auto curPluginMapEntry: mPluginRep )
   {
      std::shared_ptr<SecurityLevel> curLevel_sp { curPluginMapEntry.second };
      curLevel_sp->onKeyReceived( *f_level_sp, f_keyValue );
   }

   return f_level_sp->acceptKey( f_keyValue );
}

//------------------------------------------------------------------------------

void SecurityManager::onSeedResult( tDiaResult& f_resultCode, std::vector<uint8_t> const& f_seedValue, security::SecurityLevel const& f_secLevel )
{
   ServiceHandlerGenericSecurityAccess::onSeedResult( f_resultCode, f_seedValue, f_secLevel );
}

//------------------------------------------------------------------------------

//! provision of key validation result
void SecurityManager::onKeyValidationResult( tDiaResult f_resultCode, security::SecurityLevel const& f_secLevel )
{
   DIA_TR_SCOPE();

   if( DIA_SUCCESS == f_resultCode )
   {
      // Valid key received. Inform all security levels that a security level was unlocked.
      for( auto curPluginMapEntry: mPluginRep )
      {
         std::shared_ptr<SecurityLevel> curLevel_sp { curPluginMapEntry.second };
         curLevel_sp->onSecurityLevelActivated( f_secLevel );
      }
   }
   ServiceHandlerGenericSecurityAccess::onKeyValidationResult( f_resultCode, f_secLevel );
}

//------------------------------------------------------------------------------

void SecurityManager::onCancellationConfirmed( const security::SecurityLevel& f_secLevel )
{
   ServiceHandlerGenericSecurityAccess::onCancellationConfirmed( f_secLevel );
}

} // namespace security

} // namespace dia
