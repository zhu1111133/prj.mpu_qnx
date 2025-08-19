/*!
 * \copyright  (c) 2018-2023 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_MICRO_CORE_H_INCLUDED
#define DIA_UCORE_MICRO_CORE_H_INCLUDED

#include <dia_core.h>
#include <dia_ApplicationStateManagementAdapterVRTE.h>

namespace dia {

namespace ukernel {

class MicroCore
{
public:
   static tDiaResult setAppStateAdapter( std::unique_ptr<ApplicationStateManagementAdapterVRTE> f_pAdapter );

   static tDiaResult setAppStateAdapter_return;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_MICRO_CORE_H_INCLUDED
