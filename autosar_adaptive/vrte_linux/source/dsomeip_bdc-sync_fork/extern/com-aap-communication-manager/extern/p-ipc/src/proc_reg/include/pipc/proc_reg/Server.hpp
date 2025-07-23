/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PROG_REG_SERVER_HPP
#define PIPC_PROG_REG_SERVER_HPP

#ifdef __QNX__
#    include "pipc/proc_reg/qnx/Server.hpp"
#else
#    include "pipc/proc_reg/linux/Server.hpp"
#endif

#endif // PIPC_PROG_REG_SERVER_HPP
