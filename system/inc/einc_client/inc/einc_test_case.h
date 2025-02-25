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
#ifndef _EINC_TEST_CASE_H_
#define _EINC_TEST_CASE_H_ /*PRQA S 5003 ++*/
#include <map>
#include <functional>

#include "../../common/inc/einc_log.h"

namespace wave3 {
namespace einc {

using FuncTestCaseT = std::function<bool(void*)>;

class EincTestCase
{
public:
    static EincTestCase* getInstance()
    {
        return &_instance;
    }

    /* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
    bool doTest(int32_t tc_num)
    {
        if((_map_tc.find(tc_num) != _map_tc.end()) &&
            (_map_tc_name.find(tc_num) != _map_tc_name.end()))
        {
            C_LOG_INFO("========== Run TC[%d] %s ==========\n", tc_num, _map_tc_name[tc_num].c_str());
            bool ret = _map_tc[tc_num](nullptr);
            C_LOG_INFO("========== TC[%d] %s run result[%s] ==========\n", tc_num,  _map_tc_name[tc_num].c_str(), ret ? "OK" : "FAIL");
            return ret;
        }
        else
        {
            C_LOG_ERR("Invalid test case number %d\n", tc_num);
            return false;
        }
    }

    static bool tcCheckChannelExist(void* );
    static bool tcAsyncTransModeLoopMasterMcu(void* );
    static bool tcSyncTransModeLoopMasterMcu(void* );

private:
    EincTestCase() = default;
    ~EincTestCase() = default;

    EincTestCase(const EincTestCase&);
    EincTestCase& operator=(const EincTestCase&);
    
    static EincTestCase _instance;
    static std::map<int32_t, FuncTestCaseT>  _map_tc;
    static std::map<int32_t, std::string>  _map_tc_name;
};

}
}

#endif
