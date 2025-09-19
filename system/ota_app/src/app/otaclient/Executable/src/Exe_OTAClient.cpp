// Copyright (c) 2024 ETAS Ltd.
// This software release is preview software and not a released  product
// version. It is provided to you for evaluation and testing purposes.
// You are hereby granted a non-transferable, non-sublicenseable,
// temporary right to use the preview software release for the
// aforementioned purpose only. You are prohibited from using the
// results generated during evaluation and/or testing in applications
// without the benefit of your own quality assurance testing, and are
// likewise barred from forwarding the said resultsto third parties for
// applications. In the event that you deploy the preview software for
// testing a series production product, you shall be responsible to
// verify the results with the use of series products in each case and
// with suitable scope.
// You are prohibited from distributing, modifying and/or adapting,
// reverse assembling or reverse compiling the preview software,  or to
// translate it by any other means. You are only entitled to make copies
// of the preview software as may be required for reasonable and
// sufficient evaluation and/or testing.
// ETAS shall retain all rights and title in the preview software and
// documentation (including but not limited to copyright, patents,
// trademarks and other intellectual property rights).
// You have consented to provide ETAS with feedback regarding the use of
// preview software, in particular with respect to new features in a
// manner suitably clear and comprehensible to ETAS.
// THIS PREVIEW SOFTWARE IS PROVIDED "AS IS" WITHOUT ANY EXPRESS OR
// IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
// IN NO EVENT SHALL ETAS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
// ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
// TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
// THE USE OF THIS PREVIEW SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
// OF SUCH DAMAGE, EXCEPT AS EXPRESSLY REQUIRED BY MANDATORY LAW.

#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
//#include <ara/per/file_storage.h>
//#include <ara/per/key_value_storage.h>

#include <chrono>
#include <thread>
#include <cstdlib>
#include <iostream>
#include <stdlib.h>
#include <unistd.h>

#include <ara/runtime.h> /*PRQA S 1012 ++*/
#include "version.h"

#include "consolechannel.hpp"
#include "filechannel.hpp"
#include "mpfilechannel.hpp"
#include "aralogchannel.hpp"
#include "lifecyclecounter.hpp"
#include "logcontextcapturer.hpp"
#include "asynclogwriter.hpp"
#include "componentsmanager.hpp"
#include "functionmanager.hpp"
#include "componentParameterRef.hpp"
#include "jsonpersistence.hpp"
#include "commonpath.hpp"
#include "executable.hpp"

//#include "daprovider.hpp"
//#include "stmrequester.hpp"
//#include "ucmmrequester.hpp"
//#include "variantrequester.hpp"
//#include "vehicledatarequester.hpp"
//#include "vdarequester.hpp"
//#include "vsmrequester.hpp"
//#include "diagprovider.hpp"

//using namespace ara::per;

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

//using bosch::bsw::otaclient::BootChainProvider;
using bosch::bsw::otaclient::ComponentParameterRef;
using bosch::bsw::otaclient::ComponentsManager;
//using bosch::bsw::otaclient::DaProvider;
using bosch::bsw::otaclient::DataMgr;
//using bosch::bsw::otaclient::DiagProvider;
//using bosch::bsw::otaclient::DiagRequester;
using bosch::bsw::otaclient::FunctionManager;
using bosch::bsw::otaclient::OtaPersistence;
//using bosch::bsw::otaclient::SecurityRequester;
//using bosch::bsw::otaclient::StmRequester;
//using bosch::bsw::otaclient::UCMMRequester;
//using bosch::bsw::otaclient::VariantRequester;
//using bosch::bsw::otaclient::VdaRequester;
//using bosch::bsw::otaclient::VehicleDataRequester;
//using bosch::bsw::otaclient::VsmRequester;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::log::AralogChannel;
using bosch::bsw::swupdate::log::AsyncLogWriter;
using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::FileChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
using bosch::bsw::swupdate::log::MPFileChannel;
//using bosch::bsw::swupdate::per::AraPersistence;
using bosch::bsw::swupdate::per::JsonPersistence;
using bosch::bsw::swupdate::per::Persistence;
using bosch::bsw::swupdate::utl::LifeCycleCounter;

using bosch::bsw::Char;
using bosch::bsw::Int16;
using bosch::bsw::Int32;
using bosch::bsw::String;
using bosch::bsw::UInt16;
using bosch::bsw::UInt32;

int main(int argc, char* argv[])
{
    try {
        bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("Main");
        Int32 payloadSize = 0;
        if (argc == 2 && argv[1] != nullptr) {
            payloadSize = std::stoi(argv[1]);
        }
        const std::string APP_NAME{"/ota_client"};  // unique identifier

        /* PRQA S 5022 EOF #RB_DEVIATION_PJ-W3_certcppcm_5022 */
        std::ignore = signal(SIGINT, &Executable::signalHandler);
        std::ignore = signal(SIGTERM, &Executable::signalHandler);

        const ara::core::Result<void> rt{ara::core::Initialize()};

        if (rt.HasValue() == false) {
            const ara::core::ErrorCode ec{rt.Error()};
            std::cout << "ara::core could not be initialized. Error: " << ec.Message() << "[" << ec.SupportData() << "]";
            return EXIT_FAILURE;
        }

        const AralogChannel::Ptr aralogChannel = std::make_shared<AralogChannel>("OTA", "OTAClient", LogLevel::LTrace);
        const ConsoleChannel::Ptr consoleChannel = std::make_shared<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        const FileChannel::Ptr fileChannel = std::make_shared<FileChannel>(String("FileChannel"), bosch::bsw::ota_paths::LOG_DIR + "/otaclient.log", LogLevel::LTrace);
        const MPFileChannel::Ptr mpfileChannel = std::make_shared<MPFileChannel>(bosch::bsw::ota_paths::ERROR_LOG_LOCK_FILE, String("OTAClient"), String("MPFileChannel"), bosch::bsw::ota_paths::ERROR_LOG_FILE);
        Logger::Ptr logger = Logger::get();
        logger->add(aralogChannel);
        logger->add(consoleChannel);
        logger->add(fileChannel);
        logger->add(mpfileChannel);
        AsyncLogWriter::Ptr logWriter = std::make_shared<AsyncLogWriter>();
        logger->setWriter(logWriter);

        // use block to make sure no more component log written to logger after AsyncLogWriter and Logger destroy.
        {
            //    Persistence::Ptr araPersistence = std::make_shared<AraPersistence>(String("dbOTAClient"));
            Persistence::Ptr araPersistence = std::make_shared<JsonPersistence>(bosch::bsw::ota_paths::BASE_DIR + "/persist/ota.db");
            DataMgr::Ptr dataMgr = std::make_shared<DataMgr>(logger, araPersistence);
            ComponentParameterRef parameterRef(logger, araPersistence, dataMgr);
            std::ignore = ara::Runtime::GetInstance(APP_NAME);

            const LogLevel level = static_cast<LogLevel>(OtaPersistence::getLogLevel(araPersistence, static_cast<UInt16>(LogLevel::LDebug)));
            logger->setLevel(level);

            // use error log for printing out these info in mpfileChannel
            Log_Error(logger) << "***********************************************************************";
            //Log_Error(logger) << bosch::bsw::otaclient::project_buildid();
            //Log_Error(logger) << "CommitID :" << bosch::bsw::otaclient::commitid_string();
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

            const auto componentsManager = std::make_unique<ComponentsManager>(std::make_unique<::ara::exec::ExecutionClient>(), parameterRef);

            Log_Info(logger) << "start components ...";
            /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
            componentsManager->start(
                std::make_unique<FunctionManager>(parameterRef, std::make_unique<Event>(EventId::EventFunctionManager))
                //std::make_shared<DiagProvider>(parameterRef, std::make_unique<Event>(EventId::EventDiagProvider)),
                //std::make_shared<DaProvider>(parameterRef, std::make_unique<Event>(EventId::EventDaProvider)),
                //std::make_unique<StmRequester>(parameterRef, std::make_unique<Event>(EventId::EventStmRequester)),
                //std::make_unique<UCMMRequester>(parameterRef, std::make_unique<Event>(EventId::EventUcmmRequester), payloadSize),
                //std::make_unique<VariantRequester>(parameterRef, std::make_unique<Event>(EventId::EventVariantRequester)),
                //std::make_unique<VehicleDataRequester>(parameterRef, std::make_unique<Event>(EventId::EventVehicleDataRequester)),
                //std::make_unique<VdaRequester>(parameterRef, std::make_unique<Event>(EventId::EventVdaRequester)),
                //std::make_unique<VsmRequester>(parameterRef, std::make_unique<Event>(EventId::EventVsmRequester)),
                //std::make_unique<DiagRequester>(parameterRef, std::make_unique<Event>(EventId::EventDiagRequester)),
                //std::make_unique<SecurityRequester>(parameterRef, std::make_unique<Event>(EventId::EventSecurityRequester)),
                //std::make_unique<BootChainProvider>(parameterRef, std::make_unique<Event>(EventId::EventBootChainProvider))
                );

            std::ignore = sleep(3);

            Log_Info(logger) << "[Exe_OTAClient]: Finish.";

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