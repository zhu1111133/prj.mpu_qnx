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
#include "../inc/einc_test_case.h"
#include "../inc/einc_client_handler.h"
#include "einc_config.h"

#include "ara/com/types.h"

#include "com/bosch/wave3/einc/eincinterface_proxy.h"
#include "com/bosch/wave3/einc/eincinterface_common.h"

using namespace wave3::einc; /*PRQA S 2635, 2519*/

std::map<int32_t, FuncTestCaseT>  EincTestCase::_map_tc = {
    {1, tcCheckChannelExist},
    {2, tcAsyncTransModeLoopMasterMcu},
    {3, tcSyncTransModeLoopMasterMcu},
};

std::map<int32_t, std::string>  EincTestCase::_map_tc_name = {
    {1, "tcCheckChannelExist"},
    {2, "tcAsyncTransModeLoopMasterMcu"},
    {3, "tcSyncTransModeLoopMasterMcu"},
};

bool EincTestCase::tcCheckChannelExist(void* arg)
{
    static_cast<void>(arg);

    bool ret = true;
    
    uint8_t ch_id = static_cast<uint8_t>(CHAN_ID_INVALID + 1);

    std::vector<uint8_t> vec_ch_id;
    EincConfig::getInstance()->getChannelIdSet(vec_ch_id);
    for (auto ch_id : vec_ch_id)
    {
        if(EincConfig::getInstance()->isChannelOn(ch_id))
        {
            std::string ch_name;
            EincConfig::getInstance()->getChannelName(ch_id, ch_name);
            C_LOG_INFO("Channel %s is configured ON\n", ch_name.c_str());
            
            std::string str_inst_id;
            EincConfig::getInstance()->getChannelInstance(ch_id, str_inst_id);

            ara::com::InstanceIdentifier inst_identifier(str_inst_id.c_str());
            //std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy> einc_proxy;

            auto handle_ret = com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(inst_identifier);
            if (handle_ret.HasValue())
            {
                auto service_handles = handle_ret.Value();
                if (0 != service_handles.size())
                {
                    C_LOG_INFO("Channel %s aracom service[%s] exists\n\n", ch_name.c_str(), inst_identifier.ToString().data());
                                                                         
                    // _einc_proxy = std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(
                    //                 new com::bosch::wave3::einc::proxy::EincInterfaceProxy(service_handles[0U]));
                }
                else
                {
                    ret = false;
                    C_LOG_ERR("Channel %s aracom service has problem\n\n", ch_name.c_str());
                }
            }
            else
            {
                ret = false;
                C_LOG_ERR("Channel %s aracom service NOT found\n\n", ch_name.c_str());
            }
        }
    }
   
    return ret;
}

bool EincTestCase::tcAsyncTransModeLoopMasterMcu(void* arg)
{
    static_cast<void>(arg);

    bool ret = true;

    std::string str_inst_id;
    uint8_t ch_id = EincConfig::getInstance()->getChannelId("LoopbackTest");
    EincConfig::getInstance()->getChannelInstance(ch_id, str_inst_id);
    
    if(str_inst_id.empty())
    {
        C_LOG_ERR("Empty channel instance string, channel id = %d\n", ch_id);
        return false;
    }

    ara::com::InstanceIdentifier inst_identifier(str_inst_id.c_str());
    EincClientHandler *einc_client_handler = new EincClientHandler(inst_identifier);

    if(!einc_client_handler->findAndSubscribeEinc(true))
    {
        C_LOG_ERR("findAndSubscribeEinc failed, instance identifier = %s\n", str_inst_id.c_str());
        return false; 
    }

    uint8_t msg_id  = 0x0a;
    std::vector<uint8_t> msg_data = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0xc, 0x0d, 0x0e, 0x0f};

    C_LOG_INFO("send ASYNC loopback msg to MasterMcu\n");
    einc_client_handler->setLoopback();
    static_cast<void>(einc_client_handler->sendEincData(false, TARGET_NODE_MASTER_MCU, "LoopbackTest", msg_id, msg_data));
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    ret = einc_client_handler->cmpLoopback(msg_id, msg_data);
    einc_client_handler->clearLoopback();

    return ret;
}

bool EincTestCase::tcSyncTransModeLoopMasterMcu(void* arg)
{
    static_cast<void>(arg);

    bool ret = true;
    int32_t s_len = 0;

    std::string str_inst_id;
    uint8_t ch_id = EincConfig::getInstance()->getChannelId("LoopbackTest");
    EincConfig::getInstance()->getChannelInstance(ch_id, str_inst_id);
    
    if(str_inst_id.empty())
    {
        C_LOG_ERR("Empty channel instance string, channel id = %d\n", ch_id);
        return false;
    }

    ara::com::InstanceIdentifier inst_identifier(str_inst_id.c_str());
    EincClientHandler *einc_client_handler = new EincClientHandler(inst_identifier);

    if(!einc_client_handler->findAndSubscribeEinc(true))
    {
        C_LOG_ERR("findAndSubscribeEinc failed, instance identifier = %s\n", str_inst_id.c_str());
        return false; 
    }

    uint8_t msg_id  = 0x0a;
    std::vector<uint8_t> msg_data = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0xc, 0x0d, 0x0e, 0x0f};

    C_LOG_INFO("send SYNC loopback msg to MasterMcu\n");
    einc_client_handler->setLoopback();
    s_len = einc_client_handler->sendEincData(true, TARGET_NODE_MASTER_MCU, "LoopbackTest", msg_id, msg_data);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    ret = einc_client_handler->cmpLoopback(msg_id, msg_data);
    einc_client_handler->clearLoopback();

    return  (ret && (s_len == static_cast<int32_t>(msg_data.size() + 1))); /*PRQA S 3135 EOF*/
}
