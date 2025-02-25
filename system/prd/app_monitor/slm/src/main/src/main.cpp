#include <cstdlib>

#ifdef __QNX__
#include <sys/procmgr.h>
#include <sys/types.h>
#include <process.h>
#endif

#include <memory>
#include "em/ExecutionManager.hpp"
#include "log/Log.hpp"
#include "utils/TimeoutServer.hpp"

#include "node_parser/PrdCfgUtils.hpp"
#include "ParserFactory.hpp"
#include "NodeDepAdjuster.hpp"
#include "NodeChecker.hpp"

#include "RestartGuardClientFactory.hpp"
#include "run_contxt.hpp"
namespace Executable
{
constexpr uint32_t POLLING_TIME = 60000U;
static prd::node_parser::PrdCfgUtils s_prd_cfg_utils;
}

int32_t main(int32_t argc, char** argv)
{
    // warning: don't call log api out of main
    const std::unique_ptr<prd::Context> context{std::make_unique<prd::Context>()}; /*PRQA S 4038 EOF #RB_DEVIATION_PJ-W3_qacpp_4038*/
    if (context->CreateContext() == false) {
        return EXIT_FAILURE;  
    }

    prd::log::Logger logger;
    logger.set_logger(Executable::s_prd_cfg_utils);
    logger.set_loglevel(prd::Severity::INFO);

    PRD_Log(prd::Severity::INFO, "PRD - SLM Startup, pid:%d", getpid());

    if (Executable::s_prd_cfg_utils.parse_arguments(argc, argv) != true) {
        return EXIT_FAILURE;
    }

    {
        const std::unique_ptr<prd::INodeParser> parser{prd::NodeParserFactory::Create()};
        if (parser == nullptr) {
            PRD_Log(prd::Severity::ERROR, "INodeParser creation failed");
            return EXIT_FAILURE;
        }
        
        prd::node_adjuster::NodeDepAdjuster adjuster;
        prd::node_adjuster::NodeChecker checker;

        // prd_node is available from here
        const bool result = Executable::s_prd_cfg_utils.load_configuration(*parser, adjuster, checker, Executable::s_prd_cfg_utils.config_file());
        
        if (result != true) {
            PRD_Log(prd::Severity::ERROR, "load configuration failed");
            return EXIT_FAILURE;
        }
    }

    std::unique_ptr<prd::utils::TimeoutServer> toutserver(std::make_unique<prd::utils::TimeoutServer>(Executable::POLLING_TIME, static_cast<uint32_t>(Executable::s_prd_cfg_utils.size())));
    std::unique_ptr<prd::em::ExecutionManager> exec_manager(std::make_unique<prd::em::ExecutionManager>(Executable::s_prd_cfg_utils, toutserver.get()));
    if (not exec_manager->init()) {
        PRD_Log(prd::Severity::ERROR, "exec_manager init failed");
        return EXIT_FAILURE;
    }

    std::unique_ptr<prd::IRestartGuardClient> restart_guard_client(prd::RestartGuardClientFactory::Create());
    if (restart_guard_client) {
        const prd::RestartGuardState state = restart_guard_client->Register(Executable::s_prd_cfg_utils.config_file());
        if (state == prd::RestartGuardState::FAIL) {
            PRD_Log(prd::Severity::ERROR, "main() register restart guard failed, no chance to restart self");
        }
    }

    // Start the execution manager
    if (exec_manager->start() != true) {
        exec_manager->cancel();
    }

    // 1. used to receive the exit notification
    // 2. call cancel() to quit all the threads created
    exec_manager->wait_to_quit();

    // join, only returns on fatal error.
    exec_manager->join();

    // do not restart self at this point
    if (restart_guard_client) {
        restart_guard_client->Unregister();
        restart_guard_client.reset();
    }

    exec_manager.reset();
    toutserver.reset();
    PRD_Log(prd::Severity::ERROR, "PRD shutdown successfully");

    return EXIT_SUCCESS;
}

