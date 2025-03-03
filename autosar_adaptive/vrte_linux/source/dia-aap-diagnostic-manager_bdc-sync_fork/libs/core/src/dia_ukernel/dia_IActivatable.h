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
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef __INCLUDED_DIA_INTERFACE_ACTIVATABLE__
#define __INCLUDED_DIA_INTERFACE_ACTIVATABLE__

#include <dia_core.h>

namespace dia {

namespace ukernel {

class IActivatable
{
public:
   tDiaResult activate()   = 0;
   tDiaResult deactivate() = 0;
};

} // namespace ukernel

} // namespace dia
#endif /* __INCLUDED_DIA_INTERFACE_ACTIVATABLE__ */
