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
/// @author    Shota Inoue
//====================================================================================

#include <fstream>
#include <iostream>
#include <chrono>
#include <stdio.h>
#include <ara/log/logger.h>

#include "T_common.hpp"

/*  function that read counter from file */
int countByFile(const char* filename)
{
    std::fstream file(filename, std::ios_base::in);
    std::string readValue;
    int ret = 0;

    std::getline(file, readValue);
    file.close();

    // if the file does not exist, an exception (std::invalid_argument) is raised because std::stoi() fails.
    try
    {
        ret = std::stoi(readValue, nullptr, 10);
    }
    catch (std::invalid_argument& err)
    {
        ret = 0;
    }
    return ret;
}

/*  function that write counter to file */
void countUpdateByFile(const char* filename, int value)
{
    std::fstream file(filename, std::ios_base::out);
    std::string writeValue = std::to_string(value);

    file << writeValue;
    file.flush();
    file.close();
    return;
}