/*!
 * \file
 *
 * \brief CEventConfigurationStorage class header
 *
 * \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CEVENTCONFIGURATIONSTORAGE_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CEVENTCONFIGURATIONSTORAGE_H_

#include <ara/com/types.h>
#include <ara/core/optional.h>
#include <dia_core.h>
#include <dia_ConfigurationManager.h>
#include <dia_dem_types.h>
#include <aradiagd_flatcfg_generated.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

//! Class CEventConfigurationStorage encapsulates the event configuration knowlege.
class CEventConfigurationStorage
{
public:
   //! ctor
   CEventConfigurationStorage( dia::ukernel::ConfigurationManager& f_configurationManager );

   //! dtor
   virtual ~CEventConfigurationStorage();

   //! method to get attributes available in diagnosticEvents
   void initEventConfigurationStorage();

   //! Method that returns the ITC (internal trouble code or event) for a certain monitorinstance identifier.
   ara::core::Optional<dia::dem::ITC> getItcByMonitorIdentifier( const ara::com::InstanceIdentifier& f_instance_identifier );

   //! Method that returns the monitor identifiers for a certain ITC.
   ara::core::Optional<std::string> getMonitorIdentifierByItc( dia::dem::ITC f_itc );

private:
   //! Pointer to the ConfigurationManager instance.
   dia::ukernel::ConfigurationManager&                                 m_configurationManager;
   std::vector<std::pair<ara::com::InstanceIdentifier, dia::dem::ITC>> m_instanceItcMpg;
   std::map<dia::dem::ITC, std::string>                                m_itcInstanceMpg;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
