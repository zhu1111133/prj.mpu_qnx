/*!
 * \file
 *
 * \brief      Class that can be activated
 *
 * \details    Class that can be activated
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ukernel
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_INTERFACE_ACTIVATABLE__
#define __INCLUDED_DIA_INTERFACE_ACTIVATABLE__
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class IActivatable
{
public:
   virtual ~IActivatable() = default;

   virtual dia::tDiaResult activate()   = 0;
   virtual dia::tDiaResult deactivate() = 0;
};

} // namespace ukernel

} // namespace dia
#endif /* __INCLUDED_DIA_INTERFACE_ACTIVATABLE__ */
