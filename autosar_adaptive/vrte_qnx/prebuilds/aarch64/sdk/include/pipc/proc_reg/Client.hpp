//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PROC_REG_CLIENT_HPP
#define PIPC_PROC_REG_CLIENT_HPP

#ifdef __QNX__
#    include "pipc/proc_reg/qnx/Client.hpp"
#else
#    include "pipc/proc_reg/linux/Client.hpp"
#endif

#endif // PIPC_PROC_REG_CLIENT_HPP
