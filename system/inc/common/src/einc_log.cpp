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

#include <memory>
#include "einc_log.h"

/*PRQA S 2635, 3840, 2519 EOF*/

namespace wave3 {
namespace einc {

/* PRQA S 2300 EOF #RB_DEVIATION_PJ-W3_qacpp_2300 */
/**
 * @brief Construct a new Einc Log Util:: Einc Log Util object
 * 
 */
/*PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212*/
void EincLogUtil::traceMsgData(const uint8_t* msg_buf, uint32_t msg_len)
{
    LOGD << "Trace msg buf";
    std::string recv_str;
    char byte_str[4] = {'\0'};
    for(ssize_t i = 0; i < msg_len; i ++)
    {
        /*PRQA S 3840 EOF #The size of the array is dynamic and cannot be determined in advance.*/
        std::ignore = sprintf(byte_str, "%02x ", msg_buf[i]);
        recv_str += byte_str;
    }
    LOGD << recv_str;
}

void EincLogUtil::traceMsgData(const std::vector<uint8_t>& msg_data)
{
    LOGD << "Trace msg data";
    std::string msg_str;
    char byte_str[4] = {'\0'};
    /* PRQA S 4687 EOF #RB_DEVIATION_PJ-W3_qacpp_4687 */
    for(size_t i = 0; i < msg_data.size(); i ++)
    {
        std::ignore = sprintf(byte_str, "%02x ", msg_data[i]);
        msg_str += byte_str;
    }
    LOGD << msg_str;
}

} // namespace einc
} // namespace wave3
