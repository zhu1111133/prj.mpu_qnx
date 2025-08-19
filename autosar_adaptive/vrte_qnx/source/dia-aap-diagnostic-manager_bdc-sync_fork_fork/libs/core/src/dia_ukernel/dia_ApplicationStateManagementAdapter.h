/*!
 * \file
 *
 * \brief      Application State Manager Adapter
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_APPLICATION_STATE_MANAGEMENT_ADAPTER_H_INCLUDED
#define DIA_UCORE_APPLICATION_STATE_MANAGEMENT_ADAPTER_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers
#include <map>


namespace dia {

namespace ukernel {

class ApplicationState;

class ApplicationStateManagementAdapter
{
public:
   ApplicationStateManagementAdapter()
   {
   }

   virtual ~ApplicationStateManagementAdapter() noexcept
   {
   }

   virtual std::unique_ptr<std::map<UID, std::shared_ptr<ApplicationState>>> makeApplicationStates() = 0;
   virtual tDiaResult start()                                                                        = 0;
   virtual tDiaResult stop()                                                                         = 0;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_APPLICATION_STATE_MANAGEMENT_ADAPTER_H_INCLUDED
