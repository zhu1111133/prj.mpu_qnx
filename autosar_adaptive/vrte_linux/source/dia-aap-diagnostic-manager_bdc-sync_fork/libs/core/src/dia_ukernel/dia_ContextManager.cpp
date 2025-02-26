/*!
 * \file
 *
 * \brief      ContextManager Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers

// 3rd library headers

// project headers
#include <dia_ContextManager.h>
#include <dia_HashCalculator.h>
#include <algorithm>

namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON( ContextManager )

t_ContextManagerFP g_getInstanceOfContextManagerFP = ContextManager::getInstance;
t_voidFP g_releaseInstanceOfContextManagerFP = ContextManager::deleteInstance;

void setContextManagerFunctionPointers
(
   t_ContextManagerFP getInstanceOfContextManager,
   t_voidFP           releaseInstanceOfContextManager
)
{
   g_getInstanceOfContextManagerFP     = getInstanceOfContextManager;
   g_releaseInstanceOfContextManagerFP = releaseInstanceOfContextManager;
}

ContextManager* getInstanceOfContextManager()
{
   return g_getInstanceOfContextManagerFP();
}

void releaseInstanceOfContextManager()
{
   g_releaseInstanceOfContextManagerFP();
}

ContextManager::ContextManager()
   : dia_ContextManagerFSM::FsmBehaviour()
{
   DIA_TR_SCOPE();
}

ContextManager::~ContextManager()
{
}

tDiaResult ContextManager::acceptEvent( dia_ContextManagerFSM::FsmEvent f_event, void* f_arg_p ) const
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Accept Event Id=%d ('%s')", f_event, dia_ContextManagerFSM::getEventName( f_event ) );

   if( nullptr != m_fsm_p )
   {
      DIA_TR_INF( "ContextManagerFSM: State before: %s", m_fsm_p->getStateName() );
      m_fsm_p->acceptEvent( f_event, f_arg_p );
      DIA_TR_INF( "ContextManagerFSM: State after : %s", m_fsm_p->getStateName() );

      return DIA_SUCCESS;
   }
   else
   {
      DIA_TR_WRN( "event not accepted - m_fsm_p is nullptr" );
   }

   return DIA_FAILED;
}

tDiaResult ContextManager::activate()
{
   return acceptEvent( ukernel::dia_ContextManagerFSM::FsmEvent::evActivate );
}

tDiaResult ContextManager::deactivate()
{
   return acceptEvent( ukernel::dia_ContextManagerFSM::FsmEvent::evDeactivate );
}

tDiaResult ContextManager::install()
{
   return acceptEvent( ukernel::dia_ContextManagerFSM::FsmEvent::evInstall );
}

tDiaResult ContextManager::deinstall()
{
   return acceptEvent( ukernel::dia_ContextManagerFSM::FsmEvent::evDeinstall );
}

tDiaResult ContextManager::setup()
{
   DIA_TR_SCOPE();

   // create the state machine object
   m_fsm_p = dia_ContextManagerFSM::Fsm::createFSM( this );
   if( nullptr == m_fsm_p )
   {
      DIA_TR_ERR( "-- STATE MACHINE INITIALIZATION FAILED ###" );

      return DIA_FAILED;
   }

   // install trace callbacks
   m_fsm_p->setOnProcessEventCallback(
      []( const std::string& f_evName, const std::string& f_stateName )
         {
            DIA_TR_LAMBDA_MIN( "ContextManager-FSM: process event \"%s\" in state \"%s\"", f_evName.c_str(), f_stateName.c_str() );
         }
      );
   m_fsm_p->setOnDeferEventCallback(
      []( const std::string& f_evName, const std::string& f_stateName )
         {
            DIA_TR_LAMBDA_MIN( "ContextManager-FSM: defer event \"%s\" in state \"%s\"", f_evName.c_str(), f_stateName.c_str() );
         }
      );
   m_fsm_p->setOnTriggerEventCallback(
      []( const std::string& f_evName, const std::string& f_stateName )
         {
            DIA_TR_LAMBDA_MIN( "ContextManager-FSM: trigger event \"%s\" in state \"%s\"", f_evName.c_str(), f_stateName.c_str() );
         }
      );

   return DIA_SUCCESS;
}

tDiaResult ContextManager::tearDown()
{
   DIA_TR_SCOPE();

   m_factoryMethodsInstall.clear();
   m_factoryMethodsActivate.clear();
   m_factoryMethodsDeactivate.clear();
   m_factoryMethodsDeinstall.clear();

   return DIA_SUCCESS;
}

void ContextManager::vFsmResetErrorCode( void* )
{
   DIA_TR_SCOPE();
   m_errorStatus = DIA_E_NO_ERROR;
}

tDiaResult ContextManager::performFactoryMethods( std::vector<FactoryMethod_t>& f_factoryMethods )
{
   DIA_TR_SCOPE();

   // perform for each context all factory methods
   for(auto context : m_contextRepo)
   {
      for( auto item : f_factoryMethods )
      {
         UID const  uid { context.first };
         if( nullptr != item.second )
         {
            tDiaResult factoryMethodResult = item.second( uid );

            if( DIA_SUCCESS != factoryMethodResult )
            {
               DIA_TR_ERR( "perform factory method failed" );
               m_errorStatus = DIA_FAILED;
            }
         }
      }
   }
   f_factoryMethods.clear();

   return DIA_SUCCESS;
}

void ContextManager::vFsmInstall( void* )
{
   DIA_TR_SCOPE();

   (void) performFactoryMethods( m_factoryMethodsInstall );

   if( DIA_E_NO_ERROR == m_errorStatus )
   {
      (void) acceptEvent( dia_ContextManagerFSM::FsmEvent::evInstallFinished );
   }
   else
   {
      (void) acceptEvent( dia_ContextManagerFSM::FsmEvent::evError );
   }
}

void ContextManager::vFsmActivate( void* )
{
   DIA_TR_SCOPE();

   (void) performFactoryMethods( m_factoryMethodsActivate );

   if( DIA_E_NO_ERROR == m_errorStatus )
   {
      (void) acceptEvent( dia_ContextManagerFSM::FsmEvent::evActivateFinished );
   }
   else
   {
      (void) acceptEvent( dia_ContextManagerFSM::FsmEvent::evError );
   }
}

void ContextManager::vFsmDeactivate( void* )
{
   DIA_TR_SCOPE();

   // since the deactivate vector has been filled in the activation phase in sync with the activation vector,
   // it now needs to be reversed to deactivate in the opposite order as the activation
   std::reverse( m_factoryMethodsDeactivate.begin(), m_factoryMethodsDeactivate.end() );
   (void) performFactoryMethods( m_factoryMethodsDeactivate );

   if( DIA_E_NO_ERROR == m_errorStatus )
   {
      (void) acceptEvent( dia_ContextManagerFSM::FsmEvent::evDeactivateFinished );
   }
   else
   {
      (void) acceptEvent( dia_ContextManagerFSM::FsmEvent::evError );
   }
}

void ContextManager::vFsmDeinstall( void* )
{
   DIA_TR_SCOPE();

   // since the deinstall vector has been filled in the installation phase in sync with the installation vector,
   // it now needs to be reversed to deinstall in the opposite order as the installation
   std::reverse( m_factoryMethodsDeinstall.begin(), m_factoryMethodsDeinstall.end() );
   (void) performFactoryMethods( m_factoryMethodsDeinstall );

   if( DIA_E_NO_ERROR == m_errorStatus )
   {
      (void) acceptEvent( dia_ContextManagerFSM::FsmEvent::evDeinstallFinished );
   }
   else
   {
      (void) acceptEvent( dia_ContextManagerFSM::FsmEvent::evError );
   }
}

void ContextManager::vFsmHandleError( void* )
{
   DIA_TR_SCOPE();
}

tDiaResult ContextManager::createContext
(
   std::string const&      f_name,
   loadFunction_t const&   f_loadFunction_fp,
   removeFunction_t const& f_removeFunction_fp,
   UID&                    f_uid
)
{
   DIA_TR_SCOPE();

   if( nullptr == f_loadFunction_fp )
   {
      DIA_TR_ERR( "f_loadFunction_fp is nullptr" );

      return DIA_FAILED;
   }

   if( nullptr == f_removeFunction_fp )
   {
      DIA_TR_ERR( "f_removeFunction_fp is nullptr" );

      return DIA_FAILED;
   }

   if( "" == f_name )
   {
      DIA_TR_ERR( "f_name is empty" );

      return DIA_FAILED;
   }

   std::shared_ptr<ContextConfiguration> contextConfiguration_sp { std::make_shared<ContextConfiguration>() };

   if( nullptr == contextConfiguration_sp )
   {
      DIA_TR_FAT( "out of memory" );

      return DIA_FAILED;
   }

   contextConfiguration_sp->setConfigurationLoader( f_loadFunction_fp );

   ContextItem contextItem( f_name, f_removeFunction_fp );

   // create new context
   std::shared_ptr<Context> context_sp { std::make_shared<Context>( f_name, contextConfiguration_sp ) };

   if( nullptr == context_sp )
   {
      DIA_TR_FAT( "out of memory" );

      return DIA_FAILED;
   }

   context_sp->addContextItem( contextItem );

   // add new context to context repo
   f_uid = context_sp->getUID();

   m_contextRepo[f_uid] = context_sp;

   return DIA_SUCCESS;
}

tDiaResult ContextManager::removeContext( UID f_uid )
{
   DIA_TR_SCOPE();
   auto uid_it = m_contextRepo.find( f_uid );

   if( m_contextRepo.end() == uid_it )
   {
      return DIA_FAILED;
   }
   else
   {
      (void) m_contextRepo.erase( uid_it );
   }

   return DIA_SUCCESS;
}

std::shared_ptr<Context> ContextManager::queryContext( UID f_uid )
{
   DIA_TR_SCOPE();
   auto uid_it = m_contextRepo.find( f_uid );

   if( m_contextRepo.end() == uid_it )
   {
      DIA_TR_ERR( "Cannot find uid %u", f_uid );

      return nullptr;
   }

   return uid_it->second;
}

tDiaResult ContextManager::registerFactoryMethodInstall( std::string const& f_name, std::function<tDiaResult (UID f_uid)> const& f_factoryMethod_fp )
{
   DIA_TR_SCOPE();
   UID const uid { ukernel::getHashCodeFromString( f_name ) };

   m_factoryMethodsInstall.push_back( FactoryMethod_t( uid, f_factoryMethod_fp ) );

   return DIA_SUCCESS;
}

tDiaResult ContextManager::registerFactoryMethodActivate( std::string const& f_name, std::function<tDiaResult (UID f_uid)> const& f_factoryMethod_fp )
{
   DIA_TR_SCOPE();
   UID const uid { ukernel::getHashCodeFromString( f_name ) };

   m_factoryMethodsActivate.push_back( FactoryMethod_t( uid, f_factoryMethod_fp ) );

   return DIA_SUCCESS;
}

tDiaResult ContextManager::registerFactoryMethodDeactivate( std::string const& f_name, std::function<tDiaResult (UID f_uid)> const& f_factoryMethod_fp )
{
   DIA_TR_SCOPE();

   UID const uid { ukernel::getHashCodeFromString( f_name ) };

   m_factoryMethodsDeactivate.push_back( FactoryMethod_t( uid, f_factoryMethod_fp ) );

   return DIA_SUCCESS;
}

tDiaResult ContextManager::registerFactoryMethodDeinstall( std::string const& f_name, std::function<tDiaResult (UID f_uid)> const& f_factoryMethod_fp )
{
   DIA_TR_SCOPE();

   UID const uid { ukernel::getHashCodeFromString( f_name ) };

   m_factoryMethodsDeinstall.push_back( FactoryMethod_t( uid, f_factoryMethod_fp ) );

   return DIA_SUCCESS;
}

} // namespace ukernel

} // namespace dia
