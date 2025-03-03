/*!
 * \file
 *
 * \brief CRbDiagDTCInformationManager class header
 *
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGDTCINFORMATIONMANAGER_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGDTCINFORMATIONMANAGER_H_

#include <map>
#include <dia_core.h>
#include <dia_ConfigurationManager.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace dtcinformation {

namespace skeleton {

class CRbDiagDTCInformationSkeleton;     // forward declaration to avoid header include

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

//! CRbDiagDTCInformationManager manages all DTCInformation in a private map.
class CRbDiagDTCInformationManager
{
public:
   //! ctor
   CRbDiagDTCInformationManager( dia::ukernel::ConfigurationManager& )
   {
   }

   CRbDiagDTCInformationManager()
   {
   }

   //! dtor
   ~CRbDiagDTCInformationManager()
   {
   }

   //! Method activate is called in activation phase of plugin CVrtePluginRbDiagEventManagement to trigger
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
