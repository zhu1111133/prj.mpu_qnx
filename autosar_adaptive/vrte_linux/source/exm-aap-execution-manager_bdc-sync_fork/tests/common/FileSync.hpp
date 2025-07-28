//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FileSync.hpp
/// @brief     Declaration/Definition of FileSync
/// @author    Arnaud Riess
//=============================================================================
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
    FileSync()
    {
    }

    static bool LockIfPossible(const char* file_name)
    {
        // this is an atomic "create if not exist"
        int fd = open(file_name, O_CREAT | O_EXCL, 0777);
        return (fd>0);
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
