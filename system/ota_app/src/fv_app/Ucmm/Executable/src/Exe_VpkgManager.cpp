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

/// @file         src/app/Ucmm/main.cpp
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
#include "mpfilechannel.hpp"
#include "lifecyclecounter.hpp"
#include "logcontextcapturer.hpp"
#include "asynclogwriter.hpp"
#include "componentsmanager.hpp"
#include "functionmanager.hpp"
#include "componentParameterRef.hpp"
#include "commonpath.hpp"
#include "executable.hpp"

#include "ucmmprovider.hpp"
#include "jsonpersistence.hpp"
#include "cmdline.hpp"

namespace Executable
{
extern "C" {
/* PRQA S 3854 EOF #RB_DEVIATION_PJ-W3_qacpp_3854 */
/* PRQA S 3855 EOF #RB_DEVIATION_PJ-W3_qacpp_3855 */
static void signalHandler(std::int32_t signal)
{
    std::ignore = signal;
    Executable::stopMain.store(true);
}
}
}  // namespace Executable

namespace bosch
{
namespace bsw
{
namespace ucmm
{
/* PRQA S 4143 EOF #RB_DEVIATION_PJ-W3_qacpp_4143 */
constexpr UInt64 comApiTimeoutMicroSec = 20000000;
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::log::AralogChannel;
using bosch::bsw::swupdate::log::AsyncLogWriter;
using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::FileChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
using bosch::bsw::swupdate::log::MPFileChannel;
using bosch::bsw::swupdate::option::CmdLine;
//using bosch::bsw::swupdate::per::AraPersistence;
using bosch::bsw::swupdate::per::JsonPersistence;
using bosch::bsw::swupdate::per::Persistence;
using bosch::bsw::swupdate::utl::LifeCycleCounter;
using bosch::bsw::ucmm::ComponentParameterRef;
using bosch::bsw::ucmm::ComponentsManager;
using bosch::bsw::ucmm::DataMgr;
using bosch::bsw::ucmm::FunctionManager;
using bosch::bsw::ucmm::OtaPersistence;
using bosch::bsw::ucmm::UCMMProvider;
using bosch::bsw::ucmm::UCMRequesterMgr;
using bosch::bsw::ucmm::VdaProvider;
using bosch::bsw::ucmm::VsmProvider;

using bosch::bsw::Char;
using bosch::bsw::Int16;
using bosch::bsw::Int32;
using bosch::bsw::String;
using bosch::bsw::UInt16;
using bosch::bsw::UInt32;

// PRQA S 1510 EOF # RB_DEVIATION_PJ-W3_rcma_1510
// PRQA S 2427 EOF # RB_DEVIATION_PJ-W3_qacpp_2427

inline uint8_t readOtaMode() {
    std::ifstream file("/ota/bsw/persist/mode.db");
    if (!file) {
        return 1; // no file, normal
    }
    
    std::string line;
    if (std::getline(file, line)) {
        try {
            int val = std::stoi(line);
            if (val == 0) return 0; // update
            if (val == 1) return 1; // normal
        } catch (...) {
            
        }
    }
    return 1; // default, normal
}


int main(int argc, char* argv[])
{
    try {
        bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("Main");
        constexpr Int32 MAX_ARGS_NUM = 4;
        if (argc > MAX_ARGS_NUM) {
            std::cout << "Input args is larger then " << MAX_ARGS_NUM << std::endl;
            return EXIT_FAILURE;
        }
        else if (argc > 1) {
            if (argv == nullptr) {
                std::cout << "Input args is null!" << std::endl;
                return EXIT_FAILURE;
            }
        }
        else {
        }

        std::unique_ptr<CmdLine> cmdLinePtr;

        /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
        cmdLinePtr = std::make_unique<CmdLine>(argc, argv);

        const std::string APP_NAME{"/UCMM"};  // unique identifier

        /* PRQA S 5022 EOF #RB_DEVIATION_PJ-W3_certcppcm_5022 */
        std::ignore = std::signal(SIGINT, &Executable::signalHandler);
        std::ignore = std::signal(SIGTERM, &Executable::signalHandler);

        const ara::core::Result<void> rt{ara::core::Initialize()};

        if (rt.HasValue() == false) {
            const ara::core::ErrorCode ec{rt.Error()};
            std::cout << "ara::core could not be initialized. Error: " << ec.Message() << "[" << ec.SupportData() << "]";
            return EXIT_FAILURE;
        }

        //const AralogChannel::Ptr aralogChannel = std::make_shared<AralogChannel>("VPKG", "UCMM", LogLevel::LInfo);
        const ConsoleChannel::Ptr consoleChannel = std::make_shared<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        const FileChannel::Ptr fileChannel = std::make_shared<FileChannel>(String("FileChannel"), bosch::bsw::ota_paths::LOG_DIR + "/vpkg_manager.log", LogLevel::LInfo);
        const MPFileChannel::Ptr mpfileChannel = std::make_shared<MPFileChannel>(bosch::bsw::ota_paths::ERROR_LOG_LOCK_FILE, String("VPKG"), String("MPFileChannel"), bosch::bsw::ota_paths::ERROR_LOG_FILE);
        Logger::Ptr logger = Logger::get();
        //logger->add(aralogChannel);
        logger->add(consoleChannel);
        logger->add(fileChannel);
        logger->add(mpfileChannel);
        AsyncLogWriter::Ptr logWriter = std::make_shared<AsyncLogWriter>();
        logger->setWriter(logWriter);

        uint8_t otaMode = readOtaMode();
        // use block to make sure no more component log written to logger after AsyncLogWriter and Logger destroy.
        {
			
            Persistence::Ptr araPersistence = std::make_shared<JsonPersistence>(bosch::bsw::ota_paths::BASE_DIR + "/persist/vpkg.db");
            DataMgr::Ptr dataMgr = std::make_shared<DataMgr>(logger);
            ComponentParameterRef parameterRef(logger, araPersistence, dataMgr);
            std::ignore = ara::Runtime::GetInstance(APP_NAME);

            const LogLevel level = static_cast<LogLevel>(OtaPersistence::getLogLevel(araPersistence, static_cast<UInt16>(LogLevel::LDebug)));
            logger->setLevel(level);

            // use error log for printing out these info in mpfileChannel
            Log_Error(logger) << "***********************************************************************";
            Log_Error(logger) << bosch::bsw::ucmm::project_buildid();
            Log_Error(logger) << "CommitID :" << bosch::bsw::ucmm::commitid_string();
            Log_Error(logger) << "Level :" << static_cast<UInt32>(level);
            Log_Error(logger) << "Cycle: " << LifeCycleCounter::Instance().readLifeCycleCounter();
            Log_Error(logger) << "***********************************************************************";

            std::stringstream buildinfo;
            bosch::bsw::swupdate::utl::printFile(buildinfo, "/opt/buildinfo.txt");
            Log_Info(logger) << "buildinfo:";
            Log_Info(logger) << buildinfo.str();

            std::ostringstream ss;
            araPersistence->save(ss);
            Log_Info(logger) << "configuration: ";
            Log_Info(logger) << ss.str();

            // 0 - update mode
            if (otaMode == 0)
            {
                const auto componentsManager = std::make_unique<ComponentsManager>(std::make_unique<::ara::exec::ExecutionClient>(), parameterRef);
                Log_Info(logger) << "start components ...";
                componentsManager->start(
                    std::make_unique<FunctionManager>(parameterRef, std::make_unique<Event>(EventId::EventFunctionManager)),
                    std::make_unique<UCMMProvider>(parameterRef, std::make_unique<Event>(EventId::EventUcmmProvider), ara::com::InstanceIdentifier("829"), ara::com::MethodCallProcessingMode::kEvent),
                    std::make_unique<VdaProvider>(parameterRef, std::make_unique<Event>(EventId::EventVdaProvider), ara::com::InstanceIdentifier("6829"), ara::com::MethodCallProcessingMode::kEvent),
                    std::make_unique<VsmProvider>(parameterRef, std::make_unique<Event>(EventId::EventVsmProvider), ara::com::InstanceIdentifier("6230"), ara::com::MethodCallProcessingMode::kEvent),
                    std::make_unique<UCMRequesterMgr>(parameterRef, std::make_unique<Event>(EventId::EventUcmRequesterMgr), cmdLinePtr->getUcmNumber())
				);
                std::ignore = sleep(3);

                Log_Info(logger) << "[VpkgMgr]: Finish.";

                // Wait for someone to stop the executable via a SIGINT (ctrl+C)
                while (Executable::stopMain.load() == false) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(500));
                }
                Log_Info(logger) << "Main: Stopped!";

                std::cout << "Main: Stopped!" << std::endl;
                componentsManager->stop();
            }
            else
            {
                const std::unique_ptr<ComponentsManager> componentsManager = std::make_unique<ComponentsManager>(std::make_unique<::ara::exec::ExecutionClient>(), parameterRef); 
                Log_Info(logger) << "[VpkgMgr]: Start nothing.";
                componentsManager->startNormal();
                // Wait for someone to stop the executable via a SIGINT (ctrl+C)
                while (Executable::stopMain.load() == false) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(500));
                }
                Log_Info(logger) << "Main: Stopped!";
            }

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
