/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_app_state_management
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_ADAPTER_APP_STATE_MANAGEMENT_CORE_ADAPTER_APP_STATE_MANAGEMENT_H_INCLUDED
#define DIA_ADAPTER_APP_STATE_MANAGEMENT_CORE_ADAPTER_APP_STATE_MANAGEMENT_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Adapter.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace adapter_app_state_management {

class CoreAdapter_AppStateManagement
   : public ukernel::Adapter
{
public:
   //! Constructor
   CoreAdapter_AppStateManagement( std::string const f_name );

   //! Destructor
   ~CoreAdapter_AppStateManagement() override;

   //! Setup this adapter
   tDiaResult setup() override;

   //! Shutdown this adapter
   tDiaResult shutdown() override;

   //! Install this adapter
   tDiaResult install() override;

   //! Deinstall this adapter
   tDiaResult deinstall() override;

   //! Activate this adapter
   tDiaResult activate() override;

   //! Deactivate this adapter
   tDiaResult deactivate() override;
};

} // namespace adapter_app_state_management

} // namespace dia

#endif // DIA_ADAPTER_APP_STATE_MANAGEMENT_CORE_ADAPTER_APP_STATE_MANAGEMENT_H_INCLUDED
