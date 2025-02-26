/*!
 * \file
 *
 * \brief CRbDiagMonitorManager class header
 *
 * \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORMANAGER_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORMANAGER_H_

#include <dia/vrteplugin/rbdiag/eventmanagement/CEventConfigurationStorage.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagMonitorWrapper.h>
namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace monitor {

namespace proxy {

class CRbDiagMonitorProxy;     // forward declaration to avoid header include

}

}

}

}

}

}

}

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

//! CRbDiagMonitorManager manages all monitors of all applications in a private map.
class CRbDiagMonitorManager
{
public:
   //! ctor
   CRbDiagMonitorManager( CEventConfigurationStorage& )
   {
   }

   CRbDiagMonitorManager()
   {
   }

   //! dtor
   ~CRbDiagMonitorManager()
   {
   }

   //! Method activate is called in activation phase of plugin CVrtePluginRbDiagEventManagement to trigger
   //! creation of wrappers for all applicatoin monitors and register to monitor and DEM events.
   dia::tDiaResult activate()
   {
      if( is_success == true )
      {
         return dia::DIA_SUCCESS;
      }

      return dia::DIA_FAILED;
   }

   //! Method deactivate is called in deactivation phase of plugin CVrtePluginRbDiagEventManagement to unregister and clean up.
   dia::tDiaResult deactivate()
   {
      if( is_success == true )
      {
         return dia::DIA_SUCCESS;
      }

      return dia::DIA_FAILED;
   }

   static bool is_success;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
