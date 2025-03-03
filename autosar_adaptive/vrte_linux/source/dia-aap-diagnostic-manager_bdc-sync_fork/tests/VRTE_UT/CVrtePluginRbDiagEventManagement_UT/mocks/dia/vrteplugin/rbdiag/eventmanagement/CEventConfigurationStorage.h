/*!
 * \file
 *
 * \brief CEventConfigurationStorage class header
 *
 * \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CEVENTCONFIGURATIONSTORAGE_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CEVENTCONFIGURATIONSTORAGE_H_

#include <dia_core.h>
#include <dia_dem_types.h>
#include <dia_ConfigurationManager.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

//! Class CEventConfigurationStorage encapsulates the event configuration knowlege.
class CEventConfigurationStorage
{
public:
   //! ctor
   CEventConfigurationStorage( dia::ukernel::ConfigurationManager& f_configurationManager )
      : m_configurationManager( f_configurationManager )
   {
   }

   //! dtor
   ~CEventConfigurationStorage()
   {
   }

private:
   //! Pointer to the ConfigurationManager instance.
   dia::ukernel::ConfigurationManager& m_configurationManager;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
