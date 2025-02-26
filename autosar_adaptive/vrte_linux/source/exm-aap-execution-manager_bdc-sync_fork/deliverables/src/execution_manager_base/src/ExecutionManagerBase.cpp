//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ExecutionManagerBase.cpp
/// @brief     Declaration/Definition of ExecutionManagerBase
/// @author    Bastian Baetz
//=============================================================================

#include "em_base/ExecutionManagerBase.hpp"

namespace exm
{

namespace em
{

const char* ExecutionManagerBase::helpMessage
    = "\n\n VRTE Execution Manager \n"
      "Usage: \n"
      "   -h          Print this help message. \n";

ExecutionManagerBase::ExecutionManagerBase(utils::ITimeoutServer& timeoutServer)
    : toutserver(timeoutServer)

    , fdsObject()
    , mfeObject(fdsObject.getServerGuard())
    , repObject(mfeObject, fdsObject.getServerGuard())
    , prdObject(repObject, fdsObject, fdsObject, mfeObject, mfeObject)
    , aplObject(mfeObject, prdObject, repObject, repObject, toutserver)
    , apwObject(                                                       
          aplObject,
          repObject)

{
    static_cast<void>(fdsObject);
    static_cast<void>(fdsObject);
    static_cast<void>(repObject);
    static_cast<void>(prdObject);
}

ExecutionManagerBase::~ExecutionManagerBase() {} // Not covered: Deleting destructors of pure virtual base classes can not be called.

StdReturnType ExecutionManagerBase::start(ldr::ILoaderControl& ldrctrl)
{
    utils::Pipe ApwInternalPipe;

    // It is crucial, that the default exm scheduling is already set before the process installation!
    if (em_scheduling(ldrctrl) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "Scheduling parameters for exmd not correct");
        return StdReturnType::GENERAL_ERROR;
    }

    if (toutserver.Start() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "timeout server start failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (ldrctrl.start(mfeObject) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "failed to initialize mfe");
        return StdReturnType::FATAL_ERROR;
    }
    if (prdObject.start(&aplObject, ldrctrl.getISecurityPolicy()) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "prd start failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (fdsObject.GetNewPipe(ApwInternalPipe) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "creating pipe failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (apwObject.Start(ApwInternalPipe) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "apw start failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (StartEMUserMode() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "EM user specialization start failed.");
        return StdReturnType::FATAL_ERROR;
    }

    return StdReturnType::OK;
}

void ExecutionManagerBase::cancel()
{

    // TODO: ldrctrl cancel and join not called. No issue, as no thread is spawned.
    if (CancelEMUserMode() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "specialEM cancel failed");
    }
    if (apwObject.Cancel() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "apw cancel failed");
    }

    if (prdObject.cancel() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "prd cancel tracking failed");
    }

    if (toutserver.cancel() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "toutserver cancel failed");
    }
}

void ExecutionManagerBase::join()
{
    if (JoinEMUserMode() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "specialEM join failed");
    }

    if (apwObject.Join() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "apw join failed");
    }

    if (prdObject.join() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "prd join tracking failed");
    }

    if (toutserver.Join() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "toutserver join failed");
    }
}

StdReturnType ExecutionManagerBase::ParseArguments(const Integer argc, char* const argv[])
{
    OptString opt_string;

    const char* const opt_str = "h";
    TRY(opt_string.TrySetStr(opt_str));

    // Extend options depending on subclass
    TRY(ExtendOptString(opt_string));

    StdReturnType retVal = StdReturnType::OK; //PRQA S 2981 #Removing this initialization will result in level 8 warning ID 4101
    bool stop_loop = false;

    // Read in the input arguments for emxd
    while (!stop_loop)
    {
        Integer const selection = getopt(argc, argv, opt_string.AsStr());

        switch (selection)
        {
            // -h: Help message
            case static_cast<Integer>('h'):
            {
                retVal = StdReturnType::INVALID_ARGUMENTS;
                break;
            }
            // Let subclass check if -1 is ok or not.
            case -1:
            // Let subclass check if it knows the argument.
            default:
            {
                retVal = ParseMoreArguments(selection);
                break;
            }
        }

        if ((selection == -1) || (StdReturnType::OK != retVal))
        {
            stop_loop = true;
        }
    }

    if (retVal != StdReturnType::OK)
    {
        // For some reason, parsing did not work, or help message was requested
        const char* const extension = GetSubclassHelpMessage();
        if (extension != nullptr)
        {
            // Display the help message
            const char* const format = "%s\n%s";
            (void)printf(format, helpMessage, extension); // PRQA S 5127 # yes, but needed here, as we want to print help for the user
        }
        else
        {
            const char* const format = "%s";
            (void)printf(format, helpMessage); // PRQA S 5127 # yes, but needed here, as we want to print help for the user
        }
    }
    return retVal;
}

StdReturnType ExecutionManagerBase::em_scheduling(ldr::ILoaderControl& ldrctrl)
{
    sched_param sch_param;
    sch_param.sched_priority = 0;
    Integer sch_policy = 0;
    // Get the scheduling priority and policy from the ExMConfig
    StdReturnType retVal = ldrctrl.get_em_sched(sch_policy, sch_param);

    if (retVal == StdReturnType::OK)
    {
        // Check that the given parameters for EM are correct
        if (((sch_policy == SCHED_FIFO) || (sch_policy == SCHED_RR) || (sch_policy == SCHED_OTHER))
            && ((sch_param.sched_priority >= utils::SchedulingParameters::GetPriorityMin(sch_policy))
                && (sch_param.sched_priority <= utils::SchedulingParameters::GetPriorityMax(sch_policy))))
        {
            // Set the scheduling priority and policy
            if (0 != sched_setscheduler(0, sch_policy, &sch_param))
            {
                // An error occurred
                log::Log(Severity::ERROR, 
                    "ERROR: SetScheduler failed with policy %d and priority %d and Poxix Errno %d",
                    sch_policy,
                    sch_param.sched_priority,
                    errno);
                retVal = StdReturnType::FATAL_ERROR;
            }
        }
        else
        {
            // The given parameters were not in a correct format
            log::Log(Severity::ERROR, 
                "ERROR: Invalid scheduling parameters (policy %d and priority %d)",
                sch_policy,
                sch_param.sched_priority);
            retVal = StdReturnType::FATAL_ERROR;
        }
    }
    else if (retVal == StdReturnType::NOT_APPLICABLE)
    {
        DEBUG_INFO("Scheduling of EM not to be changed");
        // if the return type is NOT_APPLICABLE, we do nothing
        retVal = StdReturnType::OK;
    }
    else
    {
        // An error has occured
        log::Log(Severity::ERROR, "ERROR: Getting the schedule parameters from ExMConfig failed");
        retVal = StdReturnType::FATAL_ERROR;
    }

    return retVal;
}

} // namespace em
} // namespace exm
