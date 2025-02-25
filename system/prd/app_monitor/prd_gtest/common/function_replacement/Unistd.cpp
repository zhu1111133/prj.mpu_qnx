#include "Unistd.hpp"
#include "FunctionReplacement.hpp"
#include <unistd.h>

namespace prd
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
    int getgrouplist(const char *user, gid_t group, gid_t *groups, int *ngroups)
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

void FailGetGroupsIn(int callCount) { getgroups_data.FailsIn(callCount); }
void FailGetGroupListIn(int callCount) { getgrouplist_data.FailsIn(callCount); }
void FailSetGroupsIn(int callCount) { setgroups_data.FailsIn(callCount); }

}
}