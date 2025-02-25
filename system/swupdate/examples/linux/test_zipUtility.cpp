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

/// @file         examples/linux/test_zipUtility.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "zipUtility.hpp"
#include <iostream>

using namespace bosch::bsw::swupdate::zip;
using namespace bosch::bsw;

int main(int argc, char* argv[])
{
    String zipFile;
    String outDir;
    String singleFile;
    String program = argv[0];
    if (argc == 3) {
        zipFile = argv[1];
        outDir = argv[2];
    }
    else if (argc == 4) {
        zipFile = argv[1];
        outDir = argv[2];
        singleFile = argv[3];
    }
    else {
        std::cout << "usage: " << program << " zipfile outdir or zipfile outdir singlefile" << std::endl;
        exit(1);
    }

    DecompressHandler handler(zipFile, outDir);
    Bool result = singleFile.empty() ? handler.decompress() : handler.decompress(singleFile);
    if (result) {
        std::cout << "extracted: " << handler.getInfo() << std::endl;
    }
    else {
        std::cout << "extracted failed: " << handler.getInfo() << std::endl;
    }
}
