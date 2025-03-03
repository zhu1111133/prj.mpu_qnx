//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PROG_REG_SERVER_HPP
#define PIPC_PROG_REG_SERVER_HPP

#ifdef __QNX__
#    include "pipc/proc_reg/qnx/Server.hpp"
#else
#    include "pipc/proc_reg/linux/Server.hpp"
#endif

#endif // PIPC_PROG_REG_SERVER_HPP
