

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

/// @file         examples/linux/testgetopt.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <iostream>
#include <unistd.h>
#include "jsonHelper.hpp"

int main(int argc, char** argv)
{
    int c;
    char* arg_a = nullptr;
    char* arg_b = nullptr;
    char* arg_c = nullptr;
    // Weird clause
    // Option a 不需要参数
    // Option bc 带参数
    while ((c = getopt(argc, argv, "ab:c::")) != -1) {
        switch (c) {
        case 'a': {
            std::cout << "Got option a." << std::endl;
            arg_a = optarg;
            std::cout << "Argument for option a: " << std::endl;
            if (arg_a) {
                std::cout << arg_a << std::endl;
            }
            break;
        }
        case 'b': {
            std::cout << "Got option b." << std::endl;
            arg_b = optarg;
            std::cout << "Argument for option b: " << std::endl;
            if (arg_b) {
                std::cout << arg_b << std::endl;
            }
            break;
        }
        case 'c': {
            std::cout << "Got option c." << std::endl;
            arg_c = optarg;
            std::cout << "Argument for option c: " << std::endl;
            if (arg_c) {
                std::cout << arg_c << std::endl;
            }
            break;
        }
        case '?': {
            std::cout << "Got unknown option." << std::endl;
            break;
        }
        default: {
            std::cout << "Got unknown parse returns: " << c << std::endl;
        }
        }
    }
    for (int i = optind; i < argc; i++) {
        std::cout << "Non-option argument: " << std::endl;
        std::cout << argv[i] << std::endl;
    }
}
