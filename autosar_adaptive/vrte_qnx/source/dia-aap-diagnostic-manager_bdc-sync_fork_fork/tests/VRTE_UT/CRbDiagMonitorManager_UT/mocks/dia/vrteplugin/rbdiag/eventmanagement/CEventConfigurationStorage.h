//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CEVENTCONFIGURATIONSTORAGE_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CEVENTCONFIGURATIONSTORAGE_H_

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
class CEventConfigurationStorage
{
public:
   //! ctor
   CEventConfigurationStorage()
   {
   }

   //! dtor
   virtual ~CEventConfigurationStorage()
   {
   }

   MOCK_METHOD( ara::core::Optional<ara::core::StringView>, getMonitorIdentifierByItc, ( dia::dem::ITC f_itc ) );
   MOCK_METHOD( std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent>, getConfig, ( const ara::core::String& f_instance_identifier ) );
   MOCK_METHOD( const std::vector<::com::ServiceHandle>&, getMonitorHandles, ( ) );
   std::map<dia::dem::ITC, ara::core::String> m_itcInstanceMapping;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
