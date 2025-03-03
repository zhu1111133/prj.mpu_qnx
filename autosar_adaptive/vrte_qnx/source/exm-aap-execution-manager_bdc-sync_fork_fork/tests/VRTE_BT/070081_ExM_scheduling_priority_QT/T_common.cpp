//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      T_common.cpp
/// @brief     common processing implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Junya Sakamoto
//====================================================================================

#include <fstream>
#include <iostream>
#include <string>
#include <chrono>
#include <stdio.h>
#include <ara/log/logger.h>

#include "T_common.hpp"

/*  function that create text file */
int create_txt(const char* filename)
{
    std::ofstream file(filename, std::ios_base::out);

    if (!file)
    {
        /* Error handling for failed create txt */
        return -1;
    }

    file.close();

    if (file.fail())
    {
        /* Error handling for failed close txt */
        return -1;
    }

    return 0;
}

/*  Check exists txt*/
bool fileExists(const std::string& filename)
{
    std::ifstream ifile(filename.c_str());
    return ifile.good();
}

/*  get scheduling priority */
int get_priority()
{
    struct sched_param param;
    int ret = sched_getparam(0, &param);
    if (ret != 0)
    {
        /* Error handling for failed parameter acquisition */
        return -1;
    }

    return param.sched_priority;
}