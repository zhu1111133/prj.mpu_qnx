//! @copyright 2023 ETAS GmbH. All rights reserved.

#include "AraComUdsServiceHandlerWrapperManager.h"
#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapper.h>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

AraComUdsServiceHandlerWrapperManager::AraComUdsServiceHandlerWrapperManager()
   : m_processProxies{}
{
}

AraComUdsServiceHandlerWrapperManager& AraComUdsServiceHandlerWrapperManager::getInstance()
{
   // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "analyzed with PWI #35645", true);
   static AraComUdsServiceHandlerWrapperManager instance {};

   return instance;
}

std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> AraComUdsServiceHandlerWrapperManager::getProcessProxy( const ara::core::String& f_processIdentifier )
{
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> processProxy;
   const auto                                                                        it = m_processProxies.find( f_processIdentifier );

   if( it != m_processProxies.end() )
   {
      processProxy = ( it->second ).lock();

      if( nullptr != processProxy.get() )
      {
         return processProxy;
      }
   }

   processProxy                          = std::make_shared<dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapper>( f_processIdentifier );
   m_processProxies[f_processIdentifier] = processProxy;

   return processProxy;
}

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia
