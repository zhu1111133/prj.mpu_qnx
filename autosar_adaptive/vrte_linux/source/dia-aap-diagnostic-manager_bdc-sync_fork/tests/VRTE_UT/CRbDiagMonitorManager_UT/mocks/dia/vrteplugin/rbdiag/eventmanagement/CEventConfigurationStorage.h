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
#include <gmock/gmock.h>
namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

//! Class CEventConfigurationStorage encapsulates the event configuration knowlege.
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

   MOCK_METHOD1( getItcByMonitorIdentifier, ara::core::Optional<dia::dem::ITC>( const ara::com::InstanceIdentifier& f_instance_identifier ) );

   MOCK_METHOD1( getMonitorIdentifierByItc, ara::core::Optional<std::string>( dia::dem::ITC f_itc ) );

   std::map<std::string, dia::dem::ITC> m_instanceItcMpg;
   std::map<dia::dem::ITC, std::string> m_itcInstanceMpg;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
