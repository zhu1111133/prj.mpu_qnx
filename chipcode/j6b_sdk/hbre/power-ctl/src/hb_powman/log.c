//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <syslog.h>

#include "log.h"


//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void __attribute__ ((constructor)) log_constructor()
{
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
    openlog(PWR_LOG_IDENT, LOG_CONS | LOG_PERROR | LOG_PID | LOG_NDELAY, LOG_USER);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void __attribute__ ((destructor)) log_destructor()
{

    closelog();
}
