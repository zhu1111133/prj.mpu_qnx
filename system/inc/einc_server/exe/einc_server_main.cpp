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

#include <cstring>
#include <cstdlib>
#include <chrono>
#include <csignal> /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <vector>
#include <string>
#include <memory>

#include "ara/com/types.h"
#include "ara/core/initialization.h"
#include "com/bosch/wave3/einc/eincinterface_skeleton.h"//Include the header file for the service skeleton.
#include "ara/phm/supervised_entity.h"
#include "ara/phm/supervised_entities/eincphmif.h"

#include "einc_skeleton_impl.h"
#include "einc_data_handler.hpp"
#include "einc_log.h"
#include "einc_config.h"
#include "einc_task.h"
#include "einc_safety_handler.h"
#include "error/error_code.h"

#include "inc_protocol/inc_protocol.h"
#include "inc_logger_impl.hpp"

#ifdef VRTE_R2408
#include "ara/exec/execution_client.h"
#endif

namespace wave3 {
namespace einc {

#ifdef VRTE_R2408
using EincLoopCheckpoints = ara::phm::supervised_entities::eincphmif::Checkpoints;
#endif


bool _run_main = true; /*PRQA S 5003, 2641, 2642*/


void sigHandler(int32_t f_sig);
/* PRQA S 4741 EOF #RB_DEVIATION_PJ-W3_qacpp_4741 */
/* PRQA S 2642 EOF #RB_DEVIATION_PJ-W3_qacpp_4741 */
void sigHandler(int32_t f_sig)
{
    LOGI << "EINC sigHandler start exit threads";
    std::ignore = f_sig;
    // caught SIGINT or SIGTERM, now exit gracefully
    EincTask::getInstance()->stop();
    platform::inc::inc_protocol::getInstance().deinit();
    LOGI << "EINC sigHandler exit threads successful";

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    _run_main = false;
}

// EINC need report checkpoint 3-7 in 2.5s.
// The time interval between two actions is 357 ~ 833 ms

static constexpr int16_t PHM_VALID_ALIVE_PERIOD = 500;
static constexpr int16_t PHM_VALID_ALIVE_MIN_TN = 357;
static constexpr int16_t PHM_VALID_ALIVE_MAX_TN = 833;

}
}

/*PRQA S 2641 EOF #The is false positive. qacpp-6.2.0:2641*/
/*PRQA S 1059 EOF #The is false positive. rcma-4.2.0:1509*/
/*PRQA S 1510 EOF #The is false positive. rcma-4.2.0:1510*/
int32_t main(int32_t argc, char *argv[])
{
    try {
        std::cout << "Exe_EincServer start with argc : " << argc;
        const ara::core::Result<void> rt{ara::core::Initialize()};
        if (rt.HasValue() == false)
        {
            const ara::core::ErrorCode ec{rt.Error()};
            std::cout << "Einc_server ara::core could not be initialized. Error: " << ec.Message() << "[" << ec.SupportData() << "]";
            return EXIT_FAILURE;
        }

        static_cast<void>(ara::Runtime::GetInstance("/EincServer"));

        wave3::einc::EincLoggerContext::getInstance().createLogger(std::make_shared<wave3::einc::EincAraLogger>("EINC", "EINC Server Log"),
                                                    wave3::einc::LOG_LEVEL_DEBUG);

        //ara::log::Logger &logger = ara::log::CreateLogger("EINC", "EincServer trace", ara::log::LogLevel::kVerbose); 

        struct sigaction act;
        static_cast<void>(sigemptyset(&act.sa_mask));
        act.sa_handler = &wave3::einc::sigHandler;
        act.sa_flags = 0;
        if(-1 == sigaction(SIGINT, &act, nullptr))
        {
            LOGE << "Calling sigaction() failed";
            return(EXIT_FAILURE);
        }

        if(-1 == sigaction(SIGTERM, &act, nullptr))
        {
            LOGE << "Calling sigaction() failed";
            return(EXIT_FAILURE);
        }

        // QNX 8.0, do not set the SOCK environment variable.
        // QNX 7.0/7.1, need set the SOCK environment variable.
        // Set env in Vrte config file(Exe_EincServer_ExecutionManifest.arxml)
        // #ifndef jetour_qnx
        // char env_sock[] = "SOCK=/sock4";
        // if( putenv( env_sock ) != 0 ) { /*PRQA S 3840 ++*/
        //     LOGE <<  "putenv() failed setting SOCK=/sock4";
        //     return(EXIT_FAILURE);
        // }
        // #endif

        const std::string self_node = "MasterSoc";

        if(!wave3::einc::EincConfig::getInstance()->init(self_node))
        {
            LOGE << "Einc server config init failed";
            return(EXIT_FAILURE);
        }

        wave3::einc::EincSafetyHandler::getInstance()->init();

        const std::shared_ptr<platform::inc::inc_logger> logger = std::make_shared<wave3::einc::IncLoggerImpl>();
        const std::shared_ptr<platform::inc::inc_receiver> receiver = std::make_shared<wave3::einc::EincDataHandler>();
        std::string EINC_CONFIG_PATH = "/opt/app/einc/etc/inc_cfg/einc_config.json";
        const int32_t ret = platform::inc::inc_protocol::getInstance().init(EINC_CONFIG_PATH, logger, receiver);
        
        if (ret != platform::inc::ERR_NONE)
        {
            return(EXIT_FAILURE);
        }

        wave3::einc::EincTask::getInstance()->init();
        wave3::einc::EincTask::getInstance()->start();

        #ifdef VRTE_R2408
        // report kRunning to EXM
        const ara::exec::ExecutionClient client;
        const auto ara_result = client.ReportExecutionState(::ara::exec::ExecutionState::kRunning);
        if (false == ara_result.HasValue())  /*PRQA S 3706 EOF*/
        {
            LOGE << argv[0] << ": ExecutionState::kRunning FAILED";
        }
        else
        {
            LOGI << argv[0] << ": ExecutionState::kRunning successfully";
        }

        // Create Phm SupervisedEntity
        /*PRQA S 2641 EOF #The is false positive.*/
        /*PRQA S 4143 EOF #The is false positive.*/
        const ara::core::StringView einc_inst_path("Exe_EincServer/Exe_EincServer_RootSwComponent/EincPhmComponent/Prototype0");
        const ara::core::InstanceSpecifier einc_phm_inst = ara::core::InstanceSpecifier::Create(einc_inst_path).Value();
        const ara::phm::SupervisedEntity<wave3::einc::EincLoopCheckpoints> einc_phm_main(einc_phm_inst);
        #endif

        auto last_time = std::chrono::steady_clock::now();
        bool is_first_run = true;
        while (wave3::einc::_run_main)
        {
            #ifdef VRTE_R2408
            einc_phm_main.ReportCheckpoint(wave3::einc::EincLoopCheckpoints::einc_checkpoing_1);
            #endif
            const auto check_point_time = std::chrono::steady_clock::now();
            const auto time_diff = std::chrono::duration_cast<std::chrono::milliseconds>(check_point_time - last_time);

            if ((time_diff.count() < wave3::einc::PHM_VALID_ALIVE_MIN_TN) || (time_diff.count() > wave3::einc::PHM_VALID_ALIVE_MAX_TN))
            {
                if (is_first_run)
                {
                    is_first_run = false;
                }
                else
                {
                    LOGE << "Einc server ReportCheckpoint error " << time_diff.count();
                }
            }
            last_time = check_point_time;
            std::this_thread::sleep_for(std::chrono::milliseconds(wave3::einc::PHM_VALID_ALIVE_PERIOD));
        }

        LOGI << "sub threads all exit";

        std::ignore = ara::core::Deinitialize();

        // ara::core::Result<void> deinit_rt{ara::core::Deinitialize()};
        // static_cast<void>(deinit_rt);

        LOGI << "EINC Exit main";
        return(EXIT_SUCCESS);

    }
    catch (...) {
        // std::cout << "Caught an exception of EincServer";
        return EXIT_FAILURE;
    }
}

