//====================================================================================
// C O P Y R I G H T

//-----------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      main.cpp
/// @brief     main function of the execution manager deamon
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Daniel Unger
//====================================================================================

#include "Trace.hpp"
#include "em/ExecutionManagerFull.hpp"
#include "ldr/Loader.hpp"
#include "log/Log.hpp"
#include "log/Logger.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/TimeoutServer.hpp"
#include "utils/Types.hpp"
#include "PrintVariant.hpp"
#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers
#include "utils/PmrTypes.hpp"
#include "utils/DaemonMemoryPool.hpp"
#include "exm/psc/common.hpp"
#ifdef __QNX__
#include <sys/procmgr.h>
#include <sys/types.h>
#include <process.h>
#endif

#include <iostream>
#include "ara/core/initialization.h"
#include <memory>

/// @brief Main function of the ExM
/// @param argc     Number of arguments passed to the ExM
/// @param **argv   Arguments passed to the ExM
/// @return EXIT_FAILURE, only returns on fatal error.
exm::Integer main(exm::Integer argc, char** argv)
try
{
    ara::core::Result<void> rt;
    /**
     * ara::core::Initialize() SHALL be called before all other ARA APIs,
     * according to the ADAPTIVE AUTOSAR specification.
     **/
    rt = ara::core::Initialize();

    exm::utils::InitDaemonMemoryPool();

    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData()
                  << "]\n"; // PRQA S 3803 #Function invocation involves an overloaded operator
        return EXIT_FAILURE;
    }

    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{
            pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    auto connect_res = unrecoverableStateHolder.create(0640U); // 0640 -> read-write permissions for owner, read only permission for group
    if (connect_res != pipc_sa::ReturnCode::kOk)
    {
        std::cout << "exm-daemon error: Failed to open the unrecoverable state holder because of the pipc error:"
                             + std::to_string(static_cast<int>(connect_res))
                  << std::endl;
    }

#ifdef __QNX__
    // Trace object first to track beginning of execution using TraceEvent in the constructor
    exm::trc::Trace trace;
#endif

    exm::Integer ret = EXIT_SUCCESS;

    exm::log::Logger exmd_logger;

    /* RULECHECKER_comment(3, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the
     * order in which constructors and initializers are called.", true); */
    /// TimeoutServer object
    static exm::utils::TimeoutServer<exm::em::ExecutionManagerBase::EXMD_MAXTIMEOUTS> toutserver(
            exm::em::ExecutionManagerBase::POLLING_TIME); // PRQA S 2300 # This object must be
                                                          // global because execManager depends
                                                          // on it, which must also be global

    /* RULECHECKER_comment(4, 2, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the
     * order in which constructors and initializers are called.", true); */
    /// ExecutionManager object
    // This heap allocation is before starting exm-daemon, thus it is acceptable.
    std::unique_ptr<exm::em::ExecutionManagerFull> execManager = std::make_unique<exm::em::ExecutionManagerFull>(
            toutserver); // PRQA S 2300 # No dynamic memory allocation allowed. This object would have to go
                         // onto the stack, but since the stack size is too small it needs to be global.

#ifdef __QNX__
    trace.mainEntrance();
#endif

    exm::log::ILog::SetLogger(
            exmd_logger, execManager.get()->getILogStaticDataAccessor(), execManager.get()->getIFuncGroupUniqueIdTranslator());

    exm::log::Log(exm::Severity::INFO, "Logger is ready / Continue with initialization");

    exm::PrintVariant();

#ifdef __QNX__
// Remove compiler warnings in case the defines are not found
#ifndef TESTING
#define TESTING 0
#endif
#ifndef BUILD_UT
#define BUILD_UT 0
#endif
#ifndef BUILD_CT
#define BUILD_CT 0
#endif
#ifndef BUILD_BT
#define BUILD_BT 0
#endif
#if (TESTING) || (BUILD_UT) || (BUILD_CT) || (BUILD_BT)
#if 0
     // Run in backgound as daemon.
    if (procmgr_daemon(EXIT_SUCCESS, PROCMGR_DAEMON_NOCHDIR|PROCMGR_DAEMON_NOCLOSE |PROCMGR_DAEMON_NODEVNULL|PROCMGR_DAEMON_KEEPUMASK ) == -1)
    {
         exm::const ara::core::String log_message = "" + ara::core::to_string(argv[0]) + ": Couldn't become daemon.\n";
log::Log(exm::Severity::ERROR, log_message.c_str());
    }
#endif
#endif
#endif

    // get a reference to realization of ILoaderControl interface
    exm::ldr::ILoaderControl& ldrctrl = exm::ldr::getLoaderControl();

    if (execManager.get()->ParseArguments(argc, argv) != exm::StdReturnType::OK)
    {
        return EXIT_FAILURE;
    }

    exm::log::ILog::SetLogLevel(exm::Severity::DEBUG);

    // Start the execution manager
    if (execManager.get()->start(ldrctrl) != exm::StdReturnType::OK) // Not covered: The qualification tests cover this.
    {
        execManager.get()->cancel();
        ret = EXIT_FAILURE;
    }

#ifdef __QNX__
    trace.emStarted();
#endif

    // Join, only returns on fatal error.
    execManager.get()->join();

    exm::log::Log(exm::Severity::INFO, "Execution Management daemon has been terminated");
    const ara::core::String log_message = "Exit status: " + ara::core::to_string(ret);
    exm::log::Log(exm::Severity::INFO, log_message.c_str());

    // ensure that the static attributes
    // no longer contains references to mfeObject before destroying execManager
    exm::log::ILog::ClearLogger();

    execManager.get()->preCleanup(); // calls delete on the unique_ptr for FlatBufferParser, before call to dtor.
                                     // it has to be done before call to DeInitDaemonMemoryPool();
    execManager.reset(nullptr);
    exm::utils::DeInitDaemonMemoryPool();
    rt = ara::core::Deinitialize();

    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData()
                  << "]\n"; // PRQA S 3803 #Function invocation involves an overloaded operator
        return EXIT_FAILURE;
    }

    return ret;
}
catch (std::exception& ex)
{
    std::cerr << "std::exception caught: " << ex.what() << std::endl;
    // improve exception handling
}
catch (...)
{
    std::cerr << "caught an unknown " << std::endl;
    // improve exception handling
}
#if 0 // Defect 404312: re-enable when aralog removes its dependency to libstdc++

// __cxa_pure_virtual() is an hard error handler of the vtable.
// operator delete(void *) is the delete operator. We don't use it as we never call new/delete (no dynamic memory allocation).
// Both of them are usually provided by the libc++, but we can't use it for safety reason.
// If they are called, we would exit the process ASAP.

extern "C" void __cxa_pure_virtual() //Not covered: We cant invoke this from a test. Tests would have their own handlers.
{
    // Failure in the exmd --> terminate emxd immediately
    // The "exit()" call calls all functions registered by "atexit()". If one of these functions fails to return, the "exit()" processing will not continue
    // The "_exit()" function does not call these registered functions
    // Hence, the "_exit()" function call is used to reduce the risk of getting into a situation where the emxd will not be terminated
    _exit( EXIT_FAILURE ); //Not covered: We cant invoke this from a test. Tests would have their own handlers
}

void operator delete(void *) //PRQA S 5118 #delete operator must be implemented, as we don't use the libc++ (for safety reason). As it shall also not be used, exit function call is used to terminate
{
    // Failure in the exmd --> terminate emxd immediately
    // The "exit()" call calls all functions registered by "atexit()". If one of these functions fails to return, the "exit()" processing will not continue
    // The "_exit()" function does not call these registered functions
    // Hence, the "_exit()" function call is used to reduce the risk of getting into a situation where the emxd will not be terminated
    _exit( EXIT_FAILURE ); //Not covered: We do not use the heap
}

#endif
