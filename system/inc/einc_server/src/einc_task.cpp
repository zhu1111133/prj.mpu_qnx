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

#include <cstring>
#include <algorithm>
#include <pthread.h>
#include <functional>

#include "einc_task.h"
#include "einc_config.h"
#include "einc_log.h"
#include "error/error_code.h"

using namespace wave3::einc; /*PRQA S 2519 ++*/

EincTask* EincTask::_instance = nullptr;

std::once_flag EincTask::_flag;

EincTask::EincTask()
    : _do_loop(true)
    , _map_ch_id_skeleton{}
{

}

/* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
EincTask* EincTask::getInstance()
{
    if(_instance == nullptr)
    {
        std::call_once(_flag, []() {
            _instance = new EincTask(); 
        });
    }

    return _instance;
}

void EincTask::init()
{
    LOGI << "ENTER EincTask::init";

    std::vector<uint8_t> vec_ch_id;
    EincConfig::getInstance()->getChannelIdSet(vec_ch_id);

    ara::com::MethodCallProcessingMode proc_mode = ara::com::MethodCallProcessingMode::kEventSingleThread;
    //loop for each channel in configuration to offer service
#ifndef _UT_
    try
    {
#endif
        for(auto ch_id : vec_ch_id)
        {
            if(EincConfig::getInstance()->isChannelOn(ch_id))
            {
                LOGI << "Create skeleton service for channel " << ara::log::HexFormat(ch_id);
                std::string  ch_instance;
                EincConfig::getInstance()->getChannelInstance(ch_id, ch_instance);
                ara::com::InstanceIdentifier instance_id(ch_instance.c_str());
                /*PRQA S 4126 ++ #RB_DEVIATION_PJ-W3_qacpp_4126*/
                std::shared_ptr<EincSkeletonImpl> p_skeleton = std::make_shared<EincSkeletonImpl>(instance_id, proc_mode);
                _map_ch_id_skeleton[ch_id] = p_skeleton;
            }
        }
#ifndef _UT_
    }
    catch(const std::exception& e)
    {
        LOGE << "Catch exception" << e.what();
    }
#endif
}
/* PRQA S 4297 EOF #RB_DEVIATION_PJ-W3_qacpp_4297 */
void EincTask::start()
{
    LOGI << "ENTER EincTask::start";

    /*PRQA S 4687 EOF #RB_DEVIATION_PJ-W3_qacpp_4687*/
    for(auto iter = _map_ch_id_skeleton.begin(); iter != _map_ch_id_skeleton.end(); iter ++)
    {
        LOGI << "Offer service for channel " << ara::log::HexFormat(iter->first);
        static_cast<void>((iter->second)->OfferService());
    }

    std::thread th_main(taskLoop, this);
    th_main.detach();
}

void EincTask::stop()
{
    _do_loop = false;
    for(auto iter = _map_ch_id_skeleton.begin(); iter != _map_ch_id_skeleton.end(); iter ++)
    {
        (iter->second)->StopOfferService();
    }

    _map_ch_id_skeleton.clear();
    LOGI << "All ara::com service has stopped";
}

/* PRQA S 4741 EOF #RB_DEVIATION_PJ-W3_qacpp_4741 */
int32_t EincTask::taskLoop(void* arg)
{
    EincTask *self = reinterpret_cast<EincTask*>(arg);

    if(arg == nullptr)
    {
        LOGE << "taskLoop NULL input arg";
        return -1;
    }

    static_cast<void>(pthread_setname_np(pthread_self(), "EincTask::taskLoop"));

    LOGI << "start EincTask::taskLoop...";
    int32_t send_cnt = 0;
    while(self->_do_loop)
    {
        send_cnt ++;

        if(send_cnt >= TASK_LOOP_CNT)
        {
            for(auto iter = self->_map_ch_id_skeleton.begin(); iter != self->_map_ch_id_skeleton.end(); iter ++)
            {
                uint8_t ch_id = (iter->first);
                self->sendEventIncStatus(ch_id);
                self->sendEventIncStatusMasterMcuInd(ch_id);
            }

            send_cnt = 0;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    LOGI << "Exit EincTask::taskLoop";

    return 0;
}

/* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
int32_t EincTask::sendEventIncData(uint8_t ch_id, uint8_t origin, 
                                const ara::core::String& channel, 
                                uint8_t msg_id, const uint8_t* msg_data, uint32_t size, 
                                int32_t status)
{
    int32_t ret = platform::inc::ERR_NONE;

    if(_map_ch_id_skeleton.find(ch_id) != _map_ch_id_skeleton.end())
    {
        auto allocate_ret = _map_ch_id_skeleton[ch_id]->EventIncData.Allocate();
        auto inc_data = std::move(allocate_ret).Value();
        inc_data->origin = origin;
        inc_data->channel = channel;
        inc_data->msg_status = status;
        inc_data->msg_id = msg_id;
        inc_data->msg_data.assign(size, 0);
        /* PRQA S 3705 EOF #RB_DEVIATION_PJ-W3_qacpp_3705 */
        std::ignore = std::copy(msg_data, msg_data + size, inc_data->msg_data.begin()); //may slow, todo
        
        static_cast<void>(_map_ch_id_skeleton[ch_id]->EventIncData.Send(std::move(inc_data)));
    }
    else
    {
        LOGE << "sendEventIncData failed[invalid channel], inc_data[" << ara::log::HexFormat(msg_id) 
                    << "] from node[" << origin 
                    << "], channel[" << channel 
                    << "], ch_id[" << ara::log::HexFormat(ch_id)
                    << "], size[" << size
                    << "], status[" << status 
                    << "], msg_data=";

        EincLogUtil::getInstance().traceMsgData(msg_data, size);

        ret = platform::inc::ERR_CH_SKELETON_NOT_EXIST;
    }

    return ret;
}

void EincTask::sendEventIncStatus(uint8_t ch_id)
{
    if(_map_ch_id_skeleton.find(ch_id) != _map_ch_id_skeleton.end())
    {
        auto allocate_result = _map_ch_id_skeleton[ch_id]->EventIncStatus.Allocate();
        auto l_topic = std::move(allocate_result).Value();
        l_topic->inc_status = EincConfig::getInstance()->getChannelStatus(ch_id);
        LOGI << "send event for channel " << ara::log::HexFormat(ch_id)
             << "channel status [" << l_topic->inc_status << "]";
        static_cast<void>(_map_ch_id_skeleton[ch_id]->EventIncStatus.Send(std::move(l_topic)));
    }
    else
    {
        LOGE << "sendEventIncStatus failed[invalid channel], send event for ch_id[" << ch_id << "]";
    }
}

void EincTask::sendEventIncStatusMasterMcuInd(uint8_t ch_id)
{
    if(_map_ch_id_skeleton.find(ch_id) != _map_ch_id_skeleton.end())
    {
        auto allocate_result = _map_ch_id_skeleton[ch_id]->EventIncStatusMasterMcuInd.Allocate();
        auto l_topic = std::move(allocate_result).Value();
        l_topic->status = EincConfig::getInstance()->getChannelStatus(TARGET_NODE_MASTER_MCU, ch_id);
        LOGI << "Send event IncStatusMasterMcuInd on channel " << ara::log::HexFormat(ch_id)
             << "channel status [" << l_topic->status << "]";
        static_cast<void>(_map_ch_id_skeleton[ch_id]->EventIncStatusMasterMcuInd.Send(std::move(l_topic)));
    }
    else
    {
        LOGE << "sendEventIncStatusMasterMcuInd failed[invalid channel], ch_id[" << ch_id << "]";
    }
}
