/*!
 * \file
 *
 * \brief      Mock for class ApplicationStateManagementAdapterVRTE
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2021 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_UCORE_APPLICATION_STATE_MANAGEMENT_ADAPTER_VRTE_H_INCLUDED
#define DIA_UCORE_APPLICATION_STATE_MANAGEMENT_ADAPTER_VRTE_H_INCLUDED

#include <dia_core.h>
#include <dia_ApplicationStateManagementAdapter.h>

namespace dia {

namespace ukernel {

class ApplicationState;

class ApplicationStateManagementAdapterVRTE
   : public ApplicationStateManagementAdapter
{
public:
   ApplicationStateManagementAdapterVRTE()
   {
   }

   ~ApplicationStateManagementAdapterVRTE() noexcept override
   {
   }

   std::unique_ptr<std::map<UID, std::shared_ptr<ApplicationState>>> makeApplicationStates() override
   {
      return nullptr;
   }

   tDiaResult start() override
   {
      return DIA_SUCCESS;
   }

   //! Needs improvement
   tDiaResult stop() override
   {
      return DIA_SUCCESS;
   }
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_APPLICATION_STATE_MANAGEMENT_ADAPTER_VRTE_H_INCLUDED
