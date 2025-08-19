/*!
 * \copyright  (c) 2023 Robert Bosch GmbH
 */

#ifndef LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_APP_STATE_MANAGEMENT_ADAPTER_H_
#define LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_APP_STATE_MANAGEMENT_ADAPTER_H_

#include <dia_core.h>
#include <dia_Adapter.h>

namespace dia {

class dia_VrteAppStateManagementAdapter
   : public ukernel::Adapter
{
public:

   dia_VrteAppStateManagementAdapter()
      : Adapter( "dia_VrteTraceAdapter" )
   {
   }

   ~dia_VrteAppStateManagementAdapter() override
   {
   }

   tDiaResult setup() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult shutdown() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult install() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deinstall() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult activate() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deactivate() override
   {
      return DIA_SUCCESS;
   }
};

} /* namespace dia */

#endif /* LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_APP_STATE_MANAGEMENT_ADAPTER_H_ */
