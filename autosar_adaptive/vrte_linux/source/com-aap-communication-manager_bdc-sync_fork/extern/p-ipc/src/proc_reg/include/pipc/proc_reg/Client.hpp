/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PROC_REG_CLIENT_HPP
#define PIPC_PROC_REG_CLIENT_HPP

#ifdef __QNX__
#    include "pipc/proc_reg/qnx/Client.hpp"
#else
#    include "pipc/proc_reg/linux/Client.hpp"
#endif

#endif // PIPC_PROC_REG_CLIENT_HPP
