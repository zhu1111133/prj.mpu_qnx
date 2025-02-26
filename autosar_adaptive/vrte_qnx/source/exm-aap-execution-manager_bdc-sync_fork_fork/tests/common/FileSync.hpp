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
/// @file      FileSync.hpp
/// @brief     Declaration/Definition of FileSync
/// @author    Arnaud Riess
//====================================================================================
#ifndef FILESYNC_HPP_
#define FILESYNC_HPP_

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fstream>

class FileSync
{
public:
    /// @brief Default constructor
    FileSync() {}

    static bool LockIfPossible(const char* file_name)
    {
        // this is an atomic "create if not exist"
        int fd = open(file_name, O_CREAT | O_EXCL, 0777);
        return (fd > 0);
    }

    // Checks for the existence of a file
    static bool Exists(const char* file_name)
    {
        std::ifstream fs(file_name);
        return fs.good();
    }

private:
};

#endif // FILESYNC_HPP_
