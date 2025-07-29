//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file        ResourceGroupMgmt.cpp
/// @brief       Resouce group management class for QNX.
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Yohan Pistor

#include <sys/neutrino.h>
//#include <sys/sched_aps.h>

#include "utils/c/errno.hpp" //wrapper to prevent direct inclusion of libc headers

#include "log/Debug.hpp"
#include "prd/ResourceGroupMgmt.hpp"
#include "ara/core/string.h"
#include "log/ILog.hpp"

namespace exm
{
namespace prd
{

ResourceGroupMgmt::ResourceGroupMgmt() : IResourceGroupMgmt(), aps_operational(false) {}

StdReturnType ResourceGroupMgmt::createResourceGroup(ResourceGroupDyn& rgroup)
{
    if (aps_operational)
    {
#if 1 //SEM
    (void)rgroup;
#else   		
        // create adaptive partition
        sched_aps_create_parms creation_data;

        // init all reserved fields to zero
        static_cast<void>(APS_INIT_DATA(&creation_data));

        creation_data.budget_percent = rgroup.getMinguarantee();
        creation_data.max_budget_percent = rgroup.getMaxbudget();
        /* RULECHECKER_comment(1, 1, check_pointer_qualifier_cast_const, "Remove const for standard library with char type arguments.",
         * true); */
        creation_data.name = const_cast<char*>(rgroup.getResGrpName().AsStr()); // PRQA S 3066 # API from QNX requires to strip const away

        if (SchedCtl(SCHED_APS_CREATE_PARTITION, &creation_data, sizeof(creation_data)) == 0)
        {
// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover false state as creation_data.id cannot be forced to set INVALID. Uncovered route is reviewed to match the method design.>
            #    pragma CTC SKIP
            #endif
            if (static_cast<int16_t>(ResourceGroupDynId::INVALID) != creation_data.id)
            {
                rgroup.SetRuntimeId(static_cast<ResourceGroupDynId>(
                        creation_data.id)); // PRQA S 3013
                                            // #  The enum is used as a type safe integer. We evaluated
                                            // different options, such as storing the integer in a class. However we
                                            // would need the class to be fully constexpr compatible, as we need the
                                            // associated constants such as INVALID and co. to be compile time
                                            // evaluated, as otherwise we have a race between the global constructors at
                                            // runtime. However making the class fully constexpr compatible makes gcc
                                            // consider the class to be an aggregate type. There however is an arcane
                                            // flag in gcc called -Waggregate-return which was meant to forbid returning
                                            // structs from functions in legacy C. gcc however marks modern C++
                                            // aggregates the exact same way and thus if you have that flag set, it
                                            // accidentally fires. Therefore the best solution for now is to simply keep
                                            // the enum.
            }
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on            
        }
        else
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "createResourceGroup: Couldn't create partition \"%s\": %s (%d).\n", creation_data.name, strerror(errno), errno));

            log::Log(Severity::ERROR, log_message.AsStr());
            return StdReturnType::FATAL_ERROR;
        }
 #endif // 0 //SEM
	}

    return StdReturnType::OK;
}

StdReturnType ResourceGroupMgmt::modifyResourceGroup(const ResourceGroupDyn& rgroup)
{
    if (aps_operational)
    {
#if 1 //SEM
    (void)rgroup;
#else 
        // modify adaptive partition params
        sched_aps_modify_parms modify_parms;

        // init all reserved fields to zero
        static_cast<void>(APS_INIT_DATA(&modify_parms));

        // Setting new budgets for the ID
        modify_parms.id = static_cast<int16_t>(rgroup.GetRuntimeId());
        modify_parms.new_budget_percent = static_cast<int16_t>(rgroup.getMinguarantee());
        modify_parms.new_max_budget_percent = static_cast<int16_t>(rgroup.getMaxbudget());
        modify_parms.new_critical_budget_ms = -1;
        modify_parms.new_critical_priority = -1;
        modify_parms.budget_percent_scale = 0U;

        if (SchedCtl(SCHED_APS_MODIFY_PARTITION, &modify_parms, sizeof(modify_parms)) != 0)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "modifyResourceGroup: Failed to modify partition information %s (%d).", strerror(errno), errno));

            log::Log(Severity::ERROR, log_message.AsStr());
            return StdReturnType::FATAL_ERROR;
        }
#endif // 0 //SEM  
  }

    return StdReturnType::OK;
}

StdReturnType ResourceGroupMgmt::initApsService(const int16_t window_size)
{
	#if 1 //SEM
    (void)window_size;
#else 
    sched_aps_info aps_info;
    static_cast<void>(APS_INIT_DATA(&aps_info));

    if (SchedCtl(SCHED_APS_QUERY_PARMS, &aps_info, sizeof(aps_info)) != 0)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "initApsService: Failed to query parameters of APS - '%s' (%d).", strerror(errno), errno));

        log::Log(Severity::WARN, log_message.AsStr());
        return StdReturnType::FATAL_ERROR;
    }

    sched_aps_parms aps_params;
    static_cast<void>(APS_INIT_DATA(&aps_params));

    aps_params.windowsize_ms = window_size;
    uint32_t scheduling_flags = (aps_info.scheduling_policy_flags | static_cast<uint32_t>(SCHED_APS_SCHEDPOL_LIMIT_CPU_USAGE));
    aps_params.scheduling_policy_flagsp = &scheduling_flags;
    aps_params.bankruptcy_policyp = nullptr;

    if (SchedCtl(SCHED_APS_SET_PARMS, &aps_params, sizeof(aps_params)) != 0)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "initApsService: Failed to set parameters for APS %s (%d).", strerror(errno), errno));

        log::Log(Severity::ERROR, log_message.AsStr());
        return StdReturnType::FATAL_ERROR;
    }

    aps_operational = true;
#endif // 0 //SEM
    return StdReturnType::OK;
}

bool ResourceGroupMgmt::ResourceGroupExists(const ResourceGroupDyn& rgroup)
{
    return !(ResourceGroupDynId::INVALID == rgroup.GetRuntimeId());
}

StdReturnType ResourceGroupMgmt::assignProcessToResourceGroup(pid_t pid, const ResourceGroupDyn& rgroup)
{
    if (aps_operational)
    {
#if 1 //SEM
    (void)pid;
    (void)rgroup;
#else 
        sched_aps_join_parms join_data;
        static_cast<void>(APS_INIT_DATA(&join_data));

        join_data.id = static_cast<int16_t>(rgroup.GetRuntimeId());
        join_data.pid = pid; // 0 means self
        join_data.tid = -2;  // 0 means self, -1 means 'join process, but not threads', -2 means join  process and all it's threads
        join_data.aid = 0;

        if (SchedCtl(SCHED_APS_JOIN_PARTITION, &join_data, sizeof(join_data)) != 0)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "attachProcessToResourceGroup: Couldn't join process to  partition Id %d: %s (%d).",
                    join_data.id,
                    strerror(errno),
                    errno));

            log::Log(Severity::ERROR, log_message.AsStr());
            return StdReturnType::FATAL_ERROR;
        }
        else
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Process is attached to partition %d.\n", join_data.id));

            DEBUG_INFO_F(log_message.AsStr());
        }
#endif // 0 //SEM   
   }

    return StdReturnType::OK;
}
} // namespace prd
} // namespace exm
