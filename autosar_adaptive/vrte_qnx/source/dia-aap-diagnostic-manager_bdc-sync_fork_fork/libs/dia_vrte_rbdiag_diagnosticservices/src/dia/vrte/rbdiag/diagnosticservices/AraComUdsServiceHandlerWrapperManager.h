/// @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_H_INCLUDED
#define LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_H_INCLUDED

#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <map>
#include <memory>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class AraComUdsServiceHandlerWrapperManager
{
public:
   /// Get AraComUdsServiceHandlerWrapperManager singleton instance.
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static AraComUdsServiceHandlerWrapperManager& getInstance();

   /// Gets the proxy for the corresponding process identifier.
   /// In case of no proxy found, creates a new proxy with the given process identifier.
   ///
   /// This method is not thread-safe and only used at start up during configuration in the main thread.
   ///
   /// @param[in] f_processIdentifier The Process.shortName from the AUTOSAR execution manifest
   ///
   /// @returns Pointer to proxy
   ///
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> getProcessProxy( const ara::core::String& f_processIdentifier );

private:
   /// ctor
   AraComUdsServiceHandlerWrapperManager();

   /// Proxies map
   std::map<ara::core::String, std::weak_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>> m_processProxies;
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_H_INCLUDED
