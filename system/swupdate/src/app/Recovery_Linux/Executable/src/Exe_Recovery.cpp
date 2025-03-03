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

/// @file         src/app/Ucm/main.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <unistd.h>

#include <algorithm>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

#include "cmdline.hpp"
#include "componentParameterRef.hpp"
#include "componentsmanager.hpp"
#include "consolechannel.hpp"
#include "driveupdaterprovider.hpp"
#include "powerrequeseter.hpp"
#include "filechannel.hpp"
#include "functionmanager.hpp"
#include "jsonpersistence.hpp"
#include "lifecyclecounter.hpp"
#include "logcontextcapturer.hpp"
#include "asynclogwriter.hpp"
#include "version.h"
#include "fileUtility.hpp"
#include "Exe_Config.hpp"
#include "executable.hpp"

namespace Executable
{
static void signalHandler(std::int32_t signal)
{
    std::ignore = signal;
    Executable::stopMain.store(true);
}
}  // namespace Executable

using namespace bosch::bsw::recovery;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::log::AsyncLogWriter;
using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::FileChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
using bosch::bsw::swupdate::option::CmdLine;
using bosch::bsw::swupdate::per::JsonPersistence;
using bosch::bsw::swupdate::per::JsonType;
using bosch::bsw::swupdate::utl::LifeCycleCounter;

using bosch::bsw::Char;
using bosch::bsw::Int16;
using bosch::bsw::Int32;
using bosch::bsw::String;
using bosch::bsw::UInt16;
using bosch::bsw::UInt32;

inline const Char* logComponentName() { return "Exe_Recovery"; }

Int32 main(Int32 argc, char* argv[])
{
    std::unique_ptr<CmdLine> cmdLinePtr;
    try {
        cmdLinePtr = std::make_unique<CmdLine>(argc, argv);
    }
    catch (...) {
        std::cout << "CmdLine make_unique error!";
        return EXIT_FAILURE;
    }

    const std::string APP_NAME{"UCM1"};  // unique identifier

    ConsoleChannel::Ptr consoleChannel = std::make_shared<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
    FileChannel::Ptr fileChannel = std::make_shared<FileChannel>(String("FileChannel"), String("/mnt/update.log"), LogLevel::LInfo);
    Logger::Ptr logger = Logger::get();
    logger->add(consoleChannel);
    logger->add(fileChannel);
    AsyncLogWriter::Ptr logWriter = std::make_shared<AsyncLogWriter>();
    logger->setWriter(logWriter);

    // use block to make sure no more component log written to logger after AsyncLogWriter and Logger destroy.
    {
        Persistence::Ptr araPersistence;

        if (cmdLinePtr->getName() == "master") {
            araPersistence = std::make_shared<JsonPersistence>(MasterSocCfg, JsonType::kStr);
        }
        else if (cmdLinePtr->getName() == "slave") {
            araPersistence = std::make_shared<JsonPersistence>(SalveSocCfg, JsonType::kStr);
        }
        else {
            araPersistence = std::make_shared<JsonPersistence>(DebugSocCfg, JsonType::kStr);
        }

        DataMgr::Ptr dataMgr = std::make_shared<DataMgr>(logger, araPersistence);
        ComponentParameterRef parameterRef(logger, araPersistence, dataMgr);

        LogLevel level = static_cast<LogLevel>((OtaPersistence::getLogLevel(araPersistence, static_cast<UInt16>(LogLevel::LTrace))));
        logger->setLevel(level);

        Log_Info(logger) << "***********************************************************************";
        Log_Warn(logger) << project_buildid();
        Log_Warn(logger) << "CommitID :" << commitid_string();
        Log_Warn(logger) << "Soc Variant : " << cmdLinePtr->getName();

        Log_Info(logger) << "***********************************************************************";

        std::signal(SIGINT, &Executable::signalHandler);
        std::signal(SIGTERM, &Executable::signalHandler);

        auto componentsManager = std::make_unique<ComponentsManager>(parameterRef);

        componentsManager->start(
            std::make_unique<FunctionManager>(parameterRef, std::make_unique<Event>(EventId::EventFunctionManager), OtaPersistence::getCurrentSocVariant(araPersistence, 1)),
            std::make_unique<DriveUpdaterProvider>(parameterRef, std::make_unique<Event>(EventId::EventDriveUpdaterProvider)),
            std::make_unique<WebProvider>(parameterRef, std::make_unique<Event>(EventId::EventWebProvider)),
            std::make_unique<SecurityRequester>(parameterRef, std::make_unique<Event>(EventId::EventSecurityRequester)),
            std::make_unique<PowerRequeseter>(parameterRef, std::make_unique<Event>(EventId::EventPowerRequester)));

        sleep(3);

        Log_Warn(logger) << "[Recovery]: Finish.";

        // Wait for someone to stop the executable via a SIGINT (ctrl+C)
        while (Executable::stopMain.load() == false) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        Log_Info(logger) << "Main: Stopped!";

        std::cout << "Main: Stopped!" << std::endl;
        componentsManager->stop();
    }

    Log_Info(logger) << "Main: Return";
    logger->fini();
    // make sure logWriter is destroyed before logger
    logWriter.reset();

    return (0);
}