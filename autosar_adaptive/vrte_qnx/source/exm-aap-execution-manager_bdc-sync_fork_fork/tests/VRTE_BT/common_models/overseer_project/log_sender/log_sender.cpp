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
/// @file      log_sender.cpp
/// @brief     log_sender implementation
/// @copyright DENSO Corporation 2024
/// @author    Iulian Roman
//=============================================================================
#include <iostream>
#include <cstring>
#include "ara/core/string.h"
#include "pipc_sa/pimp/Socket.hpp"
#include "payload/LogPayload.hpp"
#include "ara/core/initialization.h"

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cerr << "Usage: " + ara::core::String(argv[0]) + "\"Log message\" " << std::endl;
        return EXIT_FAILURE;
    }

    if (strlen(argv[1]) > LOG_SIZE)
    {
        std::cerr << "Log message size bigger than the defined LOG_SIZE!" << std::endl;
        return EXIT_FAILURE;
    }

    // initialize ara::core
    auto rez = ara::core::Initialize();

    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    ara::core::Array<char, LOG_SIZE> log;
    int i = 0;
    while (argv[1][i] != '\0')
    {
        log[i] = argv[1][i];
        i++;
    }
    log[i] = '\0';
    overseer::payload::LogPayload payload{log : log};

    pipc_sa::pimp::Socket<overseer::payload::PIPC_MAXPAYLOAD, overseer::payload::PIPC_QUEUE_SIZE, true> overseerSocket;

    auto result = overseerSocket.connect("OverseerLog", pipc_sa::pimp::ConnectionMode::kStraight);
    if (result == pipc_sa::ReturnCode::kOk)
    {
        result = overseerSocket.trySend(payload);
        if (result != pipc_sa::ReturnCode::kOk)
        {
            std::cerr << "Failed to send log to Overseer with pipc error: " << pipc_sa::ToString(result) << std::endl;
        }
        else
        {
            std::cout << "\"" << ara::core::String({log.data()}) << "\" sent to Overseer!";
        }
    }
    else
    {
        std::cerr << "Connection to Overseer failed with pipc error: " << pipc_sa::ToString(result) << std::endl;
    }

    // deinitialize ara::core
    rez = ara::core::Deinitialize();
    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    return 0;
}