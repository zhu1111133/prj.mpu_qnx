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

#include <algorithm>
#include <chrono>
#include <iostream>
#include <thread>
/* PRQA S 1034 EOF #RB_DEVIATION_PJ-W3_qacpp_1034 */
/* PRQA S 5187 EOF #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <csignal>
#include <unistd.h>

#include <ara/runtime.h> /*PRQA S 1012 ++*/
#include "version.h"

#include "consolechannel.hpp"
#include "filechannel.hpp"
#include "aralogchannel.hpp"
#include "logcontextcapturer.hpp"
#include "asynclogwriter.hpp"
#include "componentsmanager.hpp"
#include "functionmanager.hpp"
#include "componentParameterRef.hpp"
#include "arapersistence.hpp"
#include "jsonpersistence.hpp"
#include "commonpath.hpp"
#include "executable.hpp"

#include "cmdline.hpp"

namespace Executable
{
extern "C" {
static void signalHandler(std::int32_t signal)
{
    std::ignore = signal;
    Executable::stopMain.store(true);
}
}
}  // namespace Executable

using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::log::AralogChannel;
using bosch::bsw::swupdate::log::AsyncLogWriter;
using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::FileChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
using bosch::bsw::swupdate::option::CmdLine;
using bosch::bsw::swupdate::per::AraPersistence;
using bosch::bsw::swupdate::per::JsonPersistence;
using bosch::bsw::swupdate::per::Persistence;

using bosch::bsw::param::ComponentParameterRef;
using bosch::bsw::param::ComponentsManager;
using bosch::bsw::param::FunctionManager;
using bosch::bsw::param::OtaPersistence;
using bosch::bsw::param::ParamProvider;
using bosch::bsw::param::SecurityRequester;
using bosch::bsw::param::StmRequester;

using bosch::bsw::Char;
using bosch::bsw::Int16;
using bosch::bsw::Int32;
using bosch::bsw::String;
using bosch::bsw::UInt16;
using bosch::bsw::UInt32;

inline const Char* logComponentName() { return "Exe_ParamManager"; }

Int32 main()
{
    try {
        bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("Main");
        const std::string APP_NAME{"PARAM"};  // unique identifier
        /* PRQA S 5022 EOF #RB_DEVIATION_PJ-W3_certcppcm_5022 */
        std::ignore = std::signal(SIGINT, &Executable::signalHandler);
        std::ignore = std::signal(SIGTERM, &Executable::signalHandler);

        ara::core::Result<void> rt{ara::core::Initialize()};

        if (rt.HasValue() == false) {
            ara::core::ErrorCode ec{rt.Error()};
            std::cout << "ara::core could not be initialized. Error: " << ec.Message() << "[" << ec.SupportData() << "]";
            return EXIT_FAILURE;
        }

        AralogChannel::Ptr aralogChannel = std::make_shared<AralogChannel>("PARAM", "Param_manager", LogLevel::LInfo);
        ConsoleChannel::Ptr consoleChannel = std::make_shared<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        FileChannel::Ptr fileChannel = std::make_shared<FileChannel>(String("FileChannel"), bosch::bsw::ota_paths::LOG_DIR + "/para_manager.log", LogLevel::LInfo);

        Logger::Ptr logger = Logger::get();
        logger->add(aralogChannel);
        logger->add(consoleChannel);
        logger->add(fileChannel);
        AsyncLogWriter::Ptr logWriter = std::make_shared<AsyncLogWriter>();
        logger->setWriter(logWriter);

        // use block to make sure no more component log written to logger after AsyncLogWriter and Logger destroy.
        {
            //  Persistence::Ptr araPersistence = std::make_shared<AraPersistence>(String("dbOTAClient"));
            Persistence::Ptr araPersistence = std::make_shared<JsonPersistence>(String("/cache/update/bsw/persist/param.db"));

            ComponentParameterRef parameterRef(logger, araPersistence);
            std::ignore = ara::Runtime::GetInstance(APP_NAME);

            LogLevel level = static_cast<LogLevel>(OtaPersistence::getLogLevel(araPersistence, static_cast<UInt16>(LogLevel::LDebug)));
            logger->setLevel(level);

            Log_Info(logger) << "***********************************************************************";
            Log_Warn(logger) << bosch::bsw::param::project_buildid();
            Log_Warn(logger) << "CommitID :" << bosch::bsw::param::commitid_string();
            Log_Info(logger) << "***********************************************************************";

            std::unique_ptr<ComponentsManager> componentsManager = std::make_unique<ComponentsManager>(std::make_unique<::ara::exec::ExecutionClient>(), parameterRef);

            Log_Info(logger) << "start components ...";
            componentsManager->start(
                std::make_unique<FunctionManager>(parameterRef, std::make_unique<Event>(EventId::EventParameterFunctionManager)),
                std::make_unique<SecurityRequester>(parameterRef, std::make_unique<Event>(EventId::EventSecurityRequester)),
                std::make_unique<StmRequester>(parameterRef, std::make_unique<Event>(EventId::EventStmRequester)),
                std::make_unique<ParamProvider>(parameterRef, std::make_unique<Event>(EventId::EventParameterProvider), ara::com::InstanceIdentifier("1"), ara::com::MethodCallProcessingMode::kEvent));

            std::ignore = sleep(3);

            Log_Info(logger) << "[pkg_manager_test]: Finish.";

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
        std::ignore = ara::core::Deinitialize();
    }
    catch (const std::exception& ex) {
        /* PRQA S 4038 EOF #RB_DEVIATION_PJ-W3_qac_4038*/
        std::cerr << "ara::com::ComErrorDomain::Exception!" << ex.what() << std::endl;
        return EXIT_FAILURE;
    }
    catch (...) {
        return EXIT_FAILURE;
    }
    return (0);
}
