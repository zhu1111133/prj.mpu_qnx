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

/// @file       Unistd.hpp
/// @brief      Replacements for getgrouplist/getgroups/setgroups function
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Daniel Unger

#include "Unistd.hpp"
#include "FunctionReplacement.hpp"
#include <unistd.h>

namespace exm
{
namespace testing
{

extern "C"
{
    FunctionReplacement getgroups_data;
    int getgroups(int size, gid_t list[])
    {
        if (auto fn = getgroups_data.GetFn<decltype(getgroups)>("getgroups"))
        {
            return fn(size, list);
        }
        return -1;
    }

    FunctionReplacement getgrouplist_data;
    int getgrouplist(const char* user, gid_t group, gid_t* groups, int* ngroups)
    {
        if (auto fn = getgrouplist_data.GetFn<decltype(getgrouplist)>("getgrouplist"))
        {
            return fn(user, group, groups, ngroups);
        }
        return -1;
    }

    FunctionReplacement setgroups_data;
    int setgroups(int size, gid_t list[])
    {
        if (auto fn = setgroups_data.GetFn<decltype(setgroups)>("setgroups"))
        {
            return fn(size, list);
        }
        return -1;
    }
}

void FailGetGroupsIn(int callCount)
{
    getgroups_data.FailsIn(callCount);
}
void FailGetGroupListIn(int callCount)
{
    getgrouplist_data.FailsIn(callCount);
}
void FailSetGroupsIn(int callCount)
{
    setgroups_data.FailsIn(callCount);
}

} // namespace testing
} // namespace exm