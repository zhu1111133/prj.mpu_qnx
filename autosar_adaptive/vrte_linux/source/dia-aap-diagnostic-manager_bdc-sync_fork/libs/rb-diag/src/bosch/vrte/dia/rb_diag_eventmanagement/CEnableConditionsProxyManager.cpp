/*!
 * \file
 *
 * \brief CEnableConditionsProxyManager class implementation
 *
 * \copyright (c) 2023 Robert Bosch GmbH. All rights reserved.
 */

#include "CEnableConditionsProxyManager.h"
#include "bosch/vrte/dia/rb_diag_common/Logger.h"
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComProxyFactory.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

CEnableConditionsProxyManager::CEnableConditionsProxyManager( std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticMonitor const> f_monitorPtr, EnableConditionsStateCallback f_callback )
   : m_enableConditionsCallback{ f_callback },
     m_enableConditionsState{ true },
     m_proxies{},
     m_proxiesMutex{}
{
   initializeProxies( f_monitorPtr );
}

//----------------------------------------------------------------------------------------

CEnableConditionsProxyManager::~CEnableConditionsProxyManager()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   std::lock_guard<std::mutex> lock( m_proxiesMutex );

   m_proxies.clear();
}

//----------------------------------------------------------------------------------------

void CEnableConditionsProxyManager::initializeProxies( std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticMonitor const> f_monitorPtr )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( ( nullptr == f_monitorPtr ) || ( nullptr == f_monitorPtr->conditionsMonitor() ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogInfo() << __func__ << ": enableConditions not configured";

      return;
   }

   for( auto const& condition : *f_monitorPtr->conditionsMonitor() )
   {
      if( ( nullptr == condition->conditionInstanceSpecifier() ) ||
          ( nullptr == condition->conditionProcessIdentifier() ) )
      {
         continue;
      }

      ara::core::String condition_instance_identifier_string { ara::core::String( condition->conditionProcessIdentifier()->str() + u8"$" + condition->conditionInstanceSpecifier()->str() ) };

      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << "- condition_instance_identifier_string =" << condition_instance_identifier_string;

      ara::com::InstanceIdentifier conditionInstanceIdentifier { ara::com::InstanceIdentifier( bosch::vrte::dia::rb_diag_common::StringHasher::hash( condition_instance_identifier_string ) ) };

      // get the proxy handle
      ara_com::CRbDiagConditionProxy::HandleType proxyHandle { ara_com::CAraComProxyFactory::getProxyHandle( conditionInstanceIdentifier ) };

      // create the EnableCondition proxy
      createEnableConditionProxy( proxyHandle );
   }
}

//----------------------------------------------------------------------------------------

void CEnableConditionsProxyManager::createEnableConditionProxy( ara_com::CRbDiagConditionProxy::HandleType const& f_handle )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   std::lock_guard<std::mutex> lock( m_proxiesMutex );

   ara::com::InstanceIdentifier instanceIdentifier { f_handle.GetInstanceId() };
   std::string                  instance_id { std::string( instanceIdentifier.ToString().data(), instanceIdentifier.ToString().size() ) };

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << "instance_ID: " << instance_id;

   if( m_proxies.find( instance_id ) == m_proxies.end() )
   {
      // build the proxy and register a callback to be executed when the state of the condition changes
      // @dynmalloc - std::make_unique uses dynamic memory allocation
      std::unique_ptr<ara_com::CAraComRbDiagEnableConditionsProxy> conditionProxy_up { std::make_unique<ara_com::CAraComRbDiagEnableConditionsProxy>( f_handle, [this] (std::string const& f_instanceID, ara_com::EEnableConditionState f_newState)
                     {
                        this->handleEnableConditionStateChanged( f_instanceID, f_newState );
                     } ) };

      // get the initial state of the EnableCondition
      ara_com::EEnableConditionState initialConditionState = conditionProxy_up->getEnableConditionState();

      // @dynmalloc - m_proxies uses dynamic memory allocation
      (void) m_proxies.insert( { instance_id, std::make_pair( std::move( conditionProxy_up ), initialConditionState ) } );

      // compute the new state of the EnableConditions
      if( ara_com::EEnableConditionState::kConditionTrue == initialConditionState )
      {
         m_enableConditionsState = getEnableConditionsState();
      }
      else
      {
         m_enableConditionsState = false;
      }
   }
   else
   {
      // nothing to do
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << "proxy handle already exists in the internal repo";
   }
}

//----------------------------------------------------------------------------------------
void CEnableConditionsProxyManager::handleEnableConditionStateChanged( std::string const& f_instanceID, ara_com::EEnableConditionState f_newState )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   std::lock_guard<std::mutex> lock( m_proxiesMutex );

   // update the state of the condition that reported the change
   m_proxies[f_instanceID].second = f_newState;

   // compute the new state of the EnableConditions
   bool newState { false };

   if( ara_com::EEnableConditionState::kConditionTrue == f_newState )
   {
      newState = getEnableConditionsState();
   }

   if( m_enableConditionsState != newState )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << "enable conditions oldState:" << m_enableConditionsState << "newState:" << newState;
      m_enableConditionsState = newState;

      if( m_enableConditionsCallback )
      {
         m_enableConditionsCallback( m_enableConditionsState );
      }
      else
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << "no monitor callback registered";
      }
   }
   else
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << "enable conditions state not changed";
   }
}

//----------------------------------------------------------------------------------------

bool CEnableConditionsProxyManager::getEnableConditionsState()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   for( auto const& it : m_proxies)
   {
      if( ara_com::EEnableConditionState::kConditionFalse == it.second.second )
      {
         // if one of the condition is not satisfied, return false
         // i.e. we need to ignore the result reported by the monitor
         return false;
      }
   }

   return true;
}

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace dia

} // namespace bosch
