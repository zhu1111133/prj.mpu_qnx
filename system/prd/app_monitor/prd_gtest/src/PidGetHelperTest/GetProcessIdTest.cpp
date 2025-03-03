#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "get_pid/get_process_id.hpp"

namespace prd
{
namespace testing
{
TEST(GetProcessIdTest_UT, GetProcessIdTest)
{
    std::string non_existed_app_name = "non_existed_app";

    auto fullname_matcher = [] (const std::string& search_info, const std::string& process_info)
    {
        return process_info == search_info;
    };

    EXPECT_EQ(getPidFromProcSys(non_existed_app_name, true, fullname_matcher), -1);
    // empty name
    EXPECT_EQ(getPidFromProcSys("", true, fullname_matcher), -1);
}

}
}
