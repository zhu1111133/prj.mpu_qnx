//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_SRC_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CEVENTCONFIGURATIONSTORAGE_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_SRC_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CEVENTCONFIGURATIONSTORAGE_H_INCLUDED

#include <ara/com/types.h>
#include <ara/core/optional.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <aradiagd_flatcfg_generated.h>
#include <com/Types.hpp>
#include <dia_ConfigurationManager.h>
#include <dia_DemTypes.h>
#include <dia_core.h>
#include <functional>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

//! Class CEventConfigurationStorage encapsulates the event configuration knowledge.
class CEventConfigurationStorage final
{
public:
   //! ctor
   CEventConfigurationStorage( dia::ukernel::ConfigurationManager& );

   //! Method that returns the configuration for a certain monitor instance identifier.
   std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> getConfig( const ara::core::String& f_instance_identifier );

   //! Method returns ara::com monitorHandles.
   const ara::core::Vector<::com::ServiceHandle>& getMonitorHandles() const;

   //! Method that returns the monitor identifiers for a certain ITC.
   ara::core::Optional<ara::core::StringView> getMonitorIdentifierByItc( dia::dem::ITC f_itc );

private:

   //! Insert the configuration for a single event inte the internal data structures
   void insertEventConfiguration( std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> );

   //! Parse the event configuration from flatcfg
   void initEventConfigurationStorage( dia::ukernel::ConfigurationManager& );

   //! Mapping instance specifier to the config. std::less<> is used here to allow find() to compare String and StringView
   std::map<ara::core::String, std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent>, std::less< >> m_instanceConfigMapping {};

   //! Mapping the ITC to the instance identifier
   std::map<dia::dem::ITC, ara::core::String> m_itcInstanceMapping {};

   //! ara::com monitor handles
   ara::core::Vector<::com::ServiceHandle> m_monitorHandles {};
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_SRC_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CEVENTCONFIGURATIONSTORAGE_H_INCLUDED
