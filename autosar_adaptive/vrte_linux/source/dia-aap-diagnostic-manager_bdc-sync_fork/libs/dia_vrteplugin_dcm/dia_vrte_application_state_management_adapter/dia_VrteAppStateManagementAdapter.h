/*!
 * \file
 *
 * \brief      VRTE ApplicationStateManaegement - Adapter
 *
 * \details    VRTE ApplicationStateManaegement - Adapter
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_app_state_management
 *
 * \copyright  (c) 2021 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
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
   dia_VrteAppStateManagementAdapter();

   ~dia_VrteAppStateManagementAdapter() override
   {
   }

   tDiaResult setup() override;
   tDiaResult shutdown() override;

   tDiaResult install() override;
   tDiaResult deinstall() override;

   tDiaResult activate() override;
   tDiaResult deactivate() override;
};

} /* namespace dia */

#endif /* LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_APP_STATE_MANAGEMENT_ADAPTER_H_ */
