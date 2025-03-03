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

#include <cstdlib>
#include <functional>

#include "../inc/einc_test_loopback_handler.h"
#include "../../common/inc/einc_log.h"
#include "../../common/inc/einc_config.h"
#include "error/error_code.h"
#include <numeric> // std::accumulate

using namespace wave3::einc;  /*PRQA S 2519*/

/**
 * @brief Construct a new Einc Client Handler:: Einc Client Handler object
 * 
 * @param inst_identifier 
 */
EincTestLoopbackHandler::EincTestLoopbackHandler(const ara::com::InstanceIdentifier& inst_identifier)
    : _einc_proxy(nullptr)
    , _inst_identifier(inst_identifier)
    , _test_num(0)
    , _send_count(0)
    , _send_payload_counter(0)
    , _recv_count(0)
    , _recv_payload_counter(0)
    , _payload_len(0)
    , _time_stamp_t1(0)
    , _time_stamp_t2(0)
{

}

EincTestLoopbackHandler::~EincTestLoopbackHandler() /*PRQA S 2635 ++*/
{

}

bool EincTestLoopbackHandler::findAndSubscribeEinc(int32_t test_num)
{
    bool ret = false;

    if (_einc_proxy == nullptr)
    {
        auto handle_ret = com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(_inst_identifier);

        if (handle_ret.HasValue())
        {
            C_LOG_INFO(" Doing find EINC service %s\n", _inst_identifier.ToString().data());
            auto service_handles = handle_ret.Value();
            if (0 != service_handles.size())
            {
                C_LOG_INFO(" Get einc service handle\n" );
                /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
                _einc_proxy = std::make_unique<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(service_handles[0U]);
                static_cast<void>(_einc_proxy->EventIncData.SetReceiveHandler( [=]() { EincTestLoopbackHandler::eventIncDataHandler(); })); /*PRQA S 3881 EOF*/
                static_cast<void>(_einc_proxy->EventIncData.Subscribe(5));

                ret = true;
            }
            else
            {
                ret = false;
                C_LOG_ERR("Failed to get EINC service handle\n" );
            }
        }
        else
        {
            C_LOG_ERR("Faild to find EINC service %s\n", _inst_identifier.ToString().data());
            ret = false;
        }
    }

    _test_num = test_num;

    return ret;
}

void EincTestLoopbackHandler::setCompareParam(int32_t payload_len)
{
    _payload_len = payload_len;
}

void EincTestLoopbackHandler::eventIncDataHandler()
{
    auto result = _einc_proxy->EventIncData.GetNewSamples(
                    [&](const ara::com::SamplePtr<const IncData> sample) /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
                    {                      
                        if(sample->channel == "LoopbackTest")
                        {
                            if((sample->msg_id == 0x1b) && (static_cast<int32_t>(sample->msg_data.size()) == (_payload_len - 1)) )
                            {
                                _recv_count ++;
                                struct timespec ts;
                                static_cast<void>(clock_gettime(CLOCK_REALTIME, &ts));
                                _time_stamp_t2 = static_cast<int64_t>((ts.tv_sec * 1000000) + (ts.tv_nsec / 1000));

                                int64_t loopback_delay = static_cast<int64_t>(_time_stamp_t2 - _time_stamp_t1);
                                delay_list.push_back(loopback_delay);
                            }
                        }                        
                    });

    if (!result.HasValue())
    {
        C_LOG_ERR("No EINC data samples received!\n");
    }
}

int32_t EincTestLoopbackHandler::sendEincData(uint8_t dest, uint8_t msg_id, std::vector<uint8_t>& msg_data)
{
    if (_einc_proxy != nullptr && msg_data.size() >= 4)
    {
        std::string channel = "LoopbackTest";
        ++ _send_payload_counter;
        /*PRQA S 3135 ++*/
        msg_data[0] = static_cast<uint8_t>(static_cast<uint32_t>(_send_payload_counter) & 0xff000000U >> 24);
        msg_data[1] = static_cast<uint8_t>(static_cast<uint32_t>(_send_payload_counter) & 0x00ff0000U >> 16);
        msg_data[2] = static_cast<uint8_t>(static_cast<uint32_t>(_send_payload_counter) & 0x0000ff00U >> 8);
        msg_data[3] = static_cast<uint8_t>(static_cast<uint32_t>(_send_payload_counter) & 0x000000ffU >> 0);

        _einc_proxy->MethodSendIncDataAsync(dest, channel, msg_id, msg_data);

        _send_count ++;
        struct timespec ts;
        static_cast<void>(clock_gettime(CLOCK_REALTIME, &ts));
        _time_stamp_t1 = static_cast<int64_t>((ts.tv_sec * 1000000) + (ts.tv_nsec / 1000));
        
        return 0;
    }
    else
    {
        C_LOG_ERR("Invalid _einc_proxy or wrong msg_data size %lu\n", msg_data.size());
        return -1;
    }
}

double calculate_average(const std::vector<int64_t>& vec) {
    if (vec.empty()) {
        return 0.0;
    }
    

    int64_t sum = std::accumulate(vec.begin(), vec.end(), int64_t(0));  // 确保总和为 int64_t 类型
    
    return static_cast<double>(sum) / vec.size();
}

bool EincTestLoopbackHandler::sendRecvEqual() const
{
    if((_send_count == _test_num) && (_send_count == _recv_count))
    {
        C_LOG_INFO("Succeeded in testing loopback EINC transmission with test_num %d\n", _test_num);
        double average = calculate_average(delay_list);
        C_LOG_INFO("average of delay %f usec\n", average);
        return true;
    }
    else
    {
        C_LOG_INFO("Failed in testing loopback EINC transmission with test_num %d, send_count %d, recv_count %d\n", 
                                                                                _test_num, _send_count, _recv_count);
        return false;                                                                                
    }
}
