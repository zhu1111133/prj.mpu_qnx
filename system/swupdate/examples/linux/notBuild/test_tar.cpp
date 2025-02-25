

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_tar.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks
#include "tarwrapper.hpp"
#include <iostream>
#include <unistd.h>
#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "typesdefine.hpp"

using bosch::bsw::swupdate::arc::TarWrapper;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

int main(int argc, char** argv)
{
    if (argc == 2) {
        String path{argv[1]};
        auto list = TarWrapper::list(path);
        std::cout << "size:" << list.size() <<std::endl;
        for (auto& item : list) {
            std::cout <<item.size <<" | "<< item.path<<std::endl;
        }

    }
    if (argc == 4) {
        String tarpath{argv[1]};
        String rootpath{argv[2]};
        String glob{argv[3]};
        std::cout << tarpath <<" " << rootpath << " "<< glob;
        TarWrapper::extractGlob(tarpath, rootpath, glob);
    }

    return 0;
}