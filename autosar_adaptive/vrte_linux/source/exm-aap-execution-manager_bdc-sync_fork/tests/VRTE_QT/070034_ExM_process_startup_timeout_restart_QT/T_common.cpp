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
/// @author    Shota Inoue
//=============================================================================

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
    catch (std::invalid_argument &err)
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