#include "prj.hpp"
#include "main_common_helper.hpp"

int32_t main(int32_t argc, char** argv)
{
    const int32_t MAX_ARGS_NUM = 3;
    if(argc > MAX_ARGS_NUM) {
        std::cout << "Input args is larger then " << MAX_ARGS_NUM << std::endl;
        return EXIT_FAILURE;
    } else if(argc > 1) {
        if(argv == nullptr) {
            std::cout << "Input args is null!" << std::endl;
            return EXIT_FAILURE;
        } else {}
    } else {}

    try {
        int32_t returnCode = Executable::init_ara_core();
        if (returnCode != EXIT_SUCCESS){
            return returnCode;
        }
    } catch (...) {
        return EXIT_FAILURE;
    }

    auto isRet = Executable::create_instance_specifier();
    if (isRet.HasValue() == false)
    {
        return EXIT_FAILURE;
    }

    int32_t returnCode = stm::init_log(argc, argv);
    if (EXIT_SUCCESS != returnCode)
    {
        return returnCode;
    }

    // Scope for all the created objects. This ensures the destruction of all the objects before
    // ara::core::Deinitialize is called and eventually exit of main
    {
        auto                                        instanceSpecifierObj = isRet.Value();
        SupervisedEntity<Checkpoints> se0StmMainPrototype0(instanceSpecifierObj);
        se0StmMainPrototype0.ReportCheckpoint(Checkpoints::se0_stm_main_start);
        LOG_INFO << "Report Checkpoint Checkpoints::se0_stm_main_start";

        LOG_INFO << "Instance Specifier metamodel path of se0_stm_main : " << instanceSpecifierObj.ToString().data();
        LOG_INFO << "stm - GIT-HASH:" << stm::GitHash();

        stm::pluginmanager::CPluginManager pluginManager;
        Executable::load_plugins(pluginManager);

        // Initialize the ara::com runtime. This should be done before plugins containing ara::com
        // interfaces are used by the plugin manager
        static_cast<void>(ara::Runtime::GetInstance(std::string("/rb-stm")));

        stm::ecucfg::CConfigManagerProject    ecucfg;
        bool                             isEcuCfgLoaded = ecucfg.reloadEcuCfg();
        stm::persistency::CPersistencyHandler persistency(stm::PER_SYSMODE_RPORT_NAME);
        persistency.Initialize();

        stm::sh::SupervisionHandlerProject supervision(ecucfg.getAliveReferenceCycle() / ecucfg.getExpectedAliveIndications(),se0StmMainPrototype0);
        stm::sm::CStartupManager        sm(persistency);

        stm::fgm::CFunctionGroupManagerProject fg_mgr(pluginManager, ecucfg);
        stm::msg_loop::EventHelper pm_event_helper{EventId::EventPowerManager};
        stm::pm::EPLReporter   epl_reporter;
        stm::pm::PowerManager power_mgr{epl_reporter, pm_event_helper};
        stm::pm::HeartBeat heart_beat{1000,pm_event_helper};

        stm::pm::AppInitDoneNotifier notifer;

        stm::launch::TriggerOutAppMIf appm_if{};
        stm::launch::AppStateCollector app_state_collector{notifer, power_mgr, appm_if};
        appm_if.SetAppStateCollector(app_state_collector);
        stm::launch::AppStateCollector::ConditionMetHelper app_state_collect_condition_met_helper{app_state_collector};
        app_state_collect_condition_met_helper.AddCondition<stm::launch::AppStateCollectionCondition::ASW_LAUNCH_DECISION_MADE>();
        app_state_collect_condition_met_helper.AddCondition<stm::launch::AppStateCollectionCondition::SYS_MODE_IS_ON>();
        app_state_collector.SetConditionMetHelper(app_state_collect_condition_met_helper);

        stm::eh::DiagActiveRequestImpl diag_req;

        stm::eh::UpdateRequestSkeletonImpl update_request_skeleton{persistency};
        bool is_update_session_active = update_request_skeleton.IsUpdateSessionActive();
        stm::msg_loop::EventHelper launcher_event_helper{EventId::EventLauncher};
        stm::launch::FgStateCollector fg_state_collector{power_mgr, power_mgr, nullptr};

        std::vector<stm::ecu::SysModeType> allowed_modes = {
            stm::ecu::SysModeType::On,
            stm::ecu::SysModeType::CF,
            stm::ecu::SysModeType::HIL,
            stm::ecu::SysModeType::HOL,
            stm::ecu::SysModeType::DV,
            stm::ecu::SysModeType::EOL
        };
        stm::launch::AswLauncher asw_launcher{
            launcher_event_helper,
            is_update_session_active,
            allowed_modes};

        asw_launcher.AddObserver(&fg_state_collector);
        asw_launcher.AddObserver(&app_state_collector);
        stm::launch::AswLauncher::ConditionMetHelper asw_condition_met_helper{asw_launcher};
        asw_condition_met_helper.AddCondition<stm::launch::AswLaunchCondition::SYSMODE_FG_STARTUP>();
        asw_launcher.SetConditionMetHelper(asw_condition_met_helper);


        stm::launch::Launcher launcher{launcher_event_helper, fg_state_collector, asw_launcher};
        stm::launch::Launcher::ConditionMetHelper bsw_condition_met_helper{launcher};
        bsw_condition_met_helper.AddCondition<stm::launch::BswLaunchCondition::MACHINE_FG_STARTUP>();
        launcher.SetConditionMetHelper(bsw_condition_met_helper);

#ifdef ECU_EP_MASTER
        stm::msg_loop::EventHelper sysmode_event_helper{EventId::EventEcuModeManager};
        auto sysmode_mgr_ptr = std::make_shared<stm::ecu::SysModeMgr>(sysmode_event_helper);
        auto mcu_proxy_ptr   = std::make_shared<stm::ecu::McuSysModeProxy>(sysmode_event_helper,sysmode_mgr_ptr);
        auto sysModeSetImplPtr = std::make_shared<stm::ecu::SysModeSetImpl>(sysmode_mgr_ptr);
        auto sysModeGetImplPtr = std::make_shared<stm::ecu::SysModeGetImpl>(sysmode_mgr_ptr);
        sysmode_mgr_ptr->AddProxy(mcu_proxy_ptr);
        sysModeGetImplPtr->initialize();
#endif

        stm::pm::CustomResetRequest custom_req;

        sysmode_mgr_ptr->addSysModeObserver(launcher);
        sysmode_mgr_ptr->addSysModeObserver(custom_req);
        sysmode_mgr_ptr->addSysModeObserver(app_state_collector);
        //vmstate.SetStartupPhaseNotifier(&asw_launcher);
        stm::ipc::RegisterMsgIds();
        stm::pm::ShutdownTrigger shutdown_trigger{power_mgr};

        stm::ipc::IPCMsgHandleCenter center{
            mcu_proxy_ptr,
            power_mgr,
            shutdown_trigger,
            heart_beat};
        center.RegisterIPCMsgHandler();

        stm::eh::InterfaceManager           ifm(pluginManager, ecucfg, persistency);

        heart_beat.Init();
        sysModeSetImplPtr->Init();
        sysModeGetImplPtr->Init();
        launcher.Init();
        power_mgr.Init();
        custom_req.Start();

        app_state_collector.Init();
        mcu_proxy_ptr->Init();
        sysmode_mgr_ptr->Start();

        power_mgr.AddObserver(&app_state_collector);
        power_mgr.AddObserver(&asw_launcher);
        //power_mgr.AddObserver(&vmstate);

        static_cast<void>(shutdown_trigger.Init());

        stm::ipc::MessageRouter* msgRouterPtr = stm::ipc::MessageRouter::getInstance();
        stm::ipc::EINCHandler eincHandler{*msgRouterPtr};
        eincHandler.AddObserver(mcu_proxy_ptr.get());
        eincHandler.AddObserver(&heart_beat);
        std::ignore = stm::ipc::MessageRouter::getInstance()->RegisterHandler(eincHandler);
        eincHandler.Init();

        // sigterm handler
        Executable::s_catch_signals();

        if (isEcuCfgLoaded)
        {
            ifm.runExternalInterfaces();
        }

        fg_mgr.Run();
        sm.Run();
        sysModeSetImplPtr->Start();
        sysModeGetImplPtr->Start();
        stm::ipc::MessageRouter::getInstance()->Run();
        app_state_collector.Run();
        update_request_skeleton.Start();
        supervision.Run();

        power_mgr.Run();
        asw_launcher.Run();
        if (isEcuCfgLoaded)
        {
            ara::exec::ExecutionClient client;
            auto                       rvRunning = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
            if (false == rvRunning.HasValue())
            {
                LOG_ERROR << argv[0] << ": ExecutionState::kRunning FAILED";
            }
            else
            {
                LOG_INFO << argv[0] << ": ExecutionState::kRunning successfully";
            }
        }
        else
        {
            LOG_ERROR << argv[0] << ": ExecutionState::kRunning not reported because config cannot be loaded";
        }
        se0StmMainPrototype0.ReportCheckpoint(Checkpoints::se0_stm_main_final);
        LOG_INFO << "Report Checkpoint Checkpoints::se0_stm_main_final";

        shutdown_trigger.Run();

        appm_if.Start();

        while (Executable::g_stop == false)
        {
            std::this_thread::sleep_for(Executable::g_mainLoopSleep);
        }
        sysmode_mgr_ptr->Stop();
        eincHandler.Stop();
        diag_req.Stop();
        fg_mgr.Stop();
        appm_if.Stop();
        sysModeSetImplPtr->Stop();
        sysModeGetImplPtr->Stop();
        custom_req.Stop();
        update_request_skeleton.Stop();
        supervision.Stop();
        heart_beat.Stop();
        app_state_collector.Stop();
        shutdown_trigger.Deinit();
        sysModeSetImplPtr->DeInit();
        sysModeGetImplPtr->DeInit();
        stm::ipc::MessageRouter::getInstance()->Stop();

        sysmode_mgr_ptr->Stop();
        launcher.Stop();
        supervision.DeInit();
        // Stop the external interfaces. The interface register themselves with ifm. ifm is
        // destroyed before plugin manager. This means that at some point the plugins shall hold
        // undefined references to ifm. Therefore, the de-registration of plugins with ifm are done before
        // ifm is destroyed.
        ifm.destroyExternalInterfaces();

        static_cast<void>(pluginManager.UnloadAll());   /*PRQA S 2991 EOF*/
    }  // End of scope. All the objects are destroyed and plugins are unloaded.

    if (EXIT_SUCCESS == returnCode)
    {
        LOG_INFO << argv[0] << " process terminate";
        returnCode = Executable::deinitialize_ara_core();   /*PRQA S 1050*/
    }

    LOG_DEBUG << "process terminate: successed"; /** \note Log used for QT */

    return returnCode;
}
