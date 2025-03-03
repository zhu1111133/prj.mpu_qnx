//=============================================================================
// C O P Y R I G H T

//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief     main function of the execution manager deamon
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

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
#ifdef __QNX__
#include <sys/procmgr.h>
#include <sys/types.h>
#include <process.h>
#endif

#if (EXM_AR_VERSION_R1911) || (EXM_AR_VERSION_R2011) || (EXM_AR_VERSION_R2111)
#include <iostream>
#include "ara/core/initialization.h"
#endif

namespace exm
{// Trace object first to track beginning of execution using TraceEvent in the constructor
trc::Trace trace;

/// TimeoutServer object
exm::utils::TimeoutServer<exm::em::ExecutionManagerBase::EXMD_MAXTIMEOUTS>
    toutserver(exm::em::ExecutionManagerBase::POLLING_TIME); // PRQA S 2300 # This object must be
                                                             // global because execManager depends
                                                             // on it, which must also be global

/// ExecutionManager object
exm::em::ExecutionManagerFull execManager(toutserver);  // PRQA S 2300 # No dynamic memory allocation allowed. This object would have to go
                                                        // onto the stack, but since the stack size is too small it needs to be global.

exm::log::Logger exmd_logger;
}
/// @brief Main function of the ExM
/// @param argc     Number of arguments passed to the ExM
/// @param **argv   Arguments passed to the ExM
/// @return EXIT_FAILURE, only returns on fatal error.
exm::Integer main(exm::Integer argc, char** argv)
{
#if (EXM_AR_VERSION_R1911) || (EXM_AR_VERSION_R2011) || (EXM_AR_VERSION_R2111)
    ara::core::Result<void> rt;

    /**
     * ara::core::Initialize() SHALL be called before all other ARA APIs,
     * according to the ADAPTIVE AUTOSAR specification.
     **/
    rt = ara::core::Initialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n"; //PRQA S 3803 #Function invocation involves an overloaded operator
        return EXIT_FAILURE;
    }
#endif

    exm::trace.mainEntrance();

    exm::log::ILog::SetLogger(exm::exmd_logger, exm::execManager.getILogStaticDataAccessor(), exm::execManager.getIFuncGroupUniqueIdTranslator());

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
#ifndef OLD_QTs
#define OLD_QTs 0
#endif
#ifndef QTs20
#define QTs20 0
#endif
#if (TESTING) || (BUILD_UT) || (BUILD_CT) || (OLD_QTs) || (QTs20)
#if 0
     // Run in backgound as daemon.
    if (procmgr_daemon(EXIT_SUCCESS, PROCMGR_DAEMON_NOCHDIR|PROCMGR_DAEMON_NOCLOSE |PROCMGR_DAEMON_NODEVNULL|PROCMGR_DAEMON_KEEPUMASK ) == -1)
    {
         exm::log::Log(exm::Severity::ERROR, "%s: Couldn't become daemon.\n", argv[0]);
    }
#endif
#endif
#endif

    // get a reference to realization of ILoaderControl interface
    exm::ldr::ILoaderControl& ldrctrl = exm::ldr::getLoaderControl();

    if (exm::execManager.ParseArguments(argc, argv) != exm::StdReturnType::OK)
    {
        return EXIT_FAILURE;
    }

    exm::log::ILog::SetLogLevel(exm::Severity::DEBUG);

    // Start the execution manager
    if (exm::execManager.start(ldrctrl) != exm::StdReturnType::OK) //Not covered: The qualification tests cover this.
    {
        exm::execManager.cancel();
    }

    exm::trace.emStarted();

    // Join, only returns on fatal error.
    exm::execManager.join();

#if (EXM_AR_VERSION_R1911) || (EXM_AR_VERSION_R2011) || (EXM_AR_VERSION_R2111)
    rt = ara::core::Deinitialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n"; //PRQA S 3803 #Function invocation involves an overloaded operator
        return EXIT_FAILURE;
    }
#endif

    return EXIT_FAILURE;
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
