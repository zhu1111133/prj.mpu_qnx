/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_FileIO.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks
#include <iostream>
#include <string>
#include <sys/statvfs.h>

int main(int argc, char** argv)
{
    if (argc != 2) {
        std::cout << "program <path>" << std::endl;
        return -1;
    }
    std::string path = argv[1];
    struct statvfs diskInfo;
    uint64_t blockSize = 0;
    uint64_t availableSize = 0;
    if (statvfs(path.c_str(), &diskInfo) == -1) {
        perror("statvfs");
        return -1;
    }
    blockSize = diskInfo.f_frsize;
    availableSize = diskInfo.f_bavail * blockSize;
    std::cout << "available Size: " << availableSize << " bytes(" << (availableSize / (1024 * 1024 * 1024)) << " G)" << std::endl;

    return 0;
}