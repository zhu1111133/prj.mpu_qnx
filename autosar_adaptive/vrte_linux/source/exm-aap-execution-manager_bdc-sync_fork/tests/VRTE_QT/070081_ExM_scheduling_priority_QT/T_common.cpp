// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO Corporation. All rights reserved.
// 
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_common.cpp
/// @brief     common processing implementation
/// @copyright DENSO Corporation 2023
/// @author    Junya Sakamoto
//=============================================================================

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

    if(!file)
    {
        /* Error handling for failed create txt */
        return -1;
    }

    file.close();

    if(file.fail())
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