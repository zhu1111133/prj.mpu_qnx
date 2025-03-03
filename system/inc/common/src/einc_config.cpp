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

#include <fstream>
#include <iostream>

#include "einc_config.h"
#include "error/error_code.h"
#include "einc_log.h"

using namespace wave3::einc; /*PRQA S 2519, 4070 ++*/


EincConfig* EincConfig::_instance = nullptr;

std::once_flag EincConfig::_flag;

/**
 * @brief Basic channel configuration set, simulating configuration file.
 *        EincConfig gets all channels' configuration from this static object.
 */
std::vector<BasicChannelSetT> EincConfig::_vec_basic_channel_set = {
    /** channel_name,          channle_ID,            service_identifier,            is_on*/
    {CHAN_NAME_SYSTEM_STATE,   CHAN_ID_SYSTEM_STATE,  INST_IDENTIFIER_SYSTEM_STATE,  true},
    {CHAN_NAME_VEHICLE_DATA,   CHAN_ID_VEHICLE_DATA,  INST_IDENTIFIER_VEHICLE_DATA,  true},
    {CHAN_NAME_VEHICLE_SET,    CHAN_ID_VEHICLE_SET,   INST_IDENTIFIER_VEHICLE_SET,   false},
    {CHAN_NAME_MCU_LOG,        CHAN_ID_MCU_LOG,       INST_IDENTIFIER_MCU_LOG,       true},
    {CHAN_NAME_DIAGNOSTIC,     CHAN_ID_DIAGNOSTIC,    INST_IDENTIFIER_DIAGNOSTIC,    true},
    {CHAN_NAME_FM,             CHAN_ID_FM,            INST_IDENTIFIER_FM,            true},
    {CHAN_NAME_SW_UPDATE,      CHAN_ID_SW_UPDATE,     INST_IDENTIFIER_SW_UPDATE,     true},
    {CHAN_NAME_SAFETY,         CHAN_ID_SAFETY,        INST_IDENTIFIER_SAFETY,        false},
    {CHAN_NAME_LIFE_CYCLE,     CHAN_ID_LIFE_CYCLE,    INST_IDENTIFIER_LIFE_CYCLE,    true},
    {CHAN_NAME_THERMAL,        CHAN_ID_THERMAL,       INST_IDENTIFIER_THERMAL,       true},
    {CHAN_NAME_SYSTEM_INFO,    CHAN_ID_SYSTEM_INFO,   INST_IDENTIFIER_SYSTEM_INFO,   true},
    {CHAN_NAME_CAMERA_CTRL,    CHAN_ID_CAMERA_CTRL,   INST_IDENTIFIER_CAMERA_CTRL,   true},
    {CHAN_NAME_TIMING_SYNC,    CHAN_ID_TIMING_SYNC,   INST_IDENTIFIER_TIMING_SYNC,   true},
    {CHAN_NAME_LOOPBACK_TEST,  CHAN_ID_LOOPBACK_TEST, INST_IDENTIFIER_LOOPBACK_TEST, true},
    {CHAN_NAME_EINC_INTERNAL,  CHAN_ID_EINC_INTERNAL, INST_IDENTIFIER_EINC_INTERNAL, true},
};

/**
 * @brief Basic channel configuration set, simulation configuration file.
 *        EincConfig gets all nodes' configuration from this static object.
 */
std::vector<BasicNodeSetT> EincConfig::_vec_basic_node_set = {
    {"MasterSoc", TARGET_NODE_MASTER_SOC, MASTER_SOC_IP,  34501, 34503},
    {"MasterMcu", TARGET_NODE_MASTER_MCU, MASTER_MCU_IP, 34502, 34504}
};

EincConfig* EincConfig::getInstance()
{
    if(_instance == nullptr)
    {
        // try
        // {
        /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */ 
        std::call_once(_flag, []() {
            _instance = new EincConfig(); //new(std::nothrow)
            // if(_instance == NULL)
            // {
            //     //
            // }
        });

        // }
    }

    return _instance;
}

EincConfig::EincConfig()
    : _vec_ch_id{}
    , _map_ch_id_config{}
    , _map_ch_id_instance{}
    , _map_ch_name_id{}
    , _map_node_id_config{}
    , _self_node("MasterSoc")
    , _self_node_id(TARGET_NODE_MASTER_SOC)
    , _mtx_ch_status{}
{

}
#ifndef _UT_LINUX_
EincConfig::~EincConfig()
{
    deinit();
}
#endif

bool EincConfig::init(const std::string& me)
{
    parseBasicConfig();

    setSelfNode(me);

    LOGI << "Print _map_channel==============>";
    /* PRQA S 4687 EOF #RB_DEVIATION_PJ-W3_qacpp_4687 */
    for(auto iter = _map_ch_id_config.begin(); iter != _map_ch_id_config.end(); iter ++)  /* PRQA S 4297 #RB_DEVIATION_PJ-W3_qacpp_4297 */
    {
        LOGI << "ch_id[" << ara::log::HexFormat(iter->first)
                          << "], ch_name[" << (static_cast<ChannelConfigT>(iter->second)).ch_name
                          << "], ch_prio[" << (static_cast<ChannelConfigT>(iter->second)).ch_priority
                          << "], ch_direct[" << (static_cast<ChannelConfigT>(iter->second)).ch_direction
                          << "], identifier[" << (static_cast<ChannelConfigT>(iter->second)).service_identifier
                          << "]";
    }

    LOGI << "Print _map_node==============>\n";
    for(auto iter = _map_node_id_config.begin(); iter != _map_node_id_config.end(); iter ++)  /* PRQA S 4297 #RB_DEVIATION_PJ-W3_qacpp_4297 */
    {
        LOGI << "node_id[" << static_cast<int32_t>(iter->first)
            << "], name[" << (static_cast<NodeConfigT>(iter->second)).node_name
            << "], ip[" << (static_cast<NodeConfigT>(iter->second)).node_ip
            << "], udp_async_srv_port[" << (static_cast<NodeConfigT>(iter->second)).udp_aasync_srv_port
            << "], udp_sync_srv_port[" << (static_cast<NodeConfigT>(iter->second)).udp_sssync_srv_port
            << "]";
     }

    return true;

}

void EincConfig::deinit()
{
    _vec_ch_id.clear();
    _map_ch_id_config.clear();
    _map_ch_id_instance.clear();
    _map_ch_name_id.clear();

    _map_node_id_config.clear();

    _self_node = "MasterSoc";
    _self_node_id = TARGET_NODE_MASTER_SOC;
}

void EincConfig::parseBasicConfig()
{
    LOGI << "ENTER EincConfig::parseBasicConfig";

    parseEincChannels();
    parseEincNodes();
}

void EincConfig::parseEincChannels()
{
    LOGI << "Enter EincConfig::parseEincChannels";

    for(const auto& channel: _vec_basic_channel_set)
    {
        ChannelConfigT channel_config;

        channel_config.ch_name = channel.ch_name;
        channel_config.service_identifier = channel.svc_identifier;
        channel_config.ch_id = channel.ch_id;
        channel_config.ch_priority = 0;
        channel_config.ch_direction = CH_DIRECTION_BOTH;
        channel_config.support_e2e = 1;
        channel_config.ch_onoff = channel.ch_on;
        channel_config.ch_status = platform::inc::INC_EXT_ERR_NONE;
        channel_config.ch_status_master_mcu = platform::inc::INC_EXT_ERR_NONE;
        channel_config.ch_restore_cnt_master_mcu = platform::inc::INC_EXT_ERR_NONE;

        _vec_ch_id.emplace_back(channel_config.ch_id);
        
        std::ignore = _map_ch_id_config.insert(std::pair<uint8_t, ChannelConfigT>(channel_config.ch_id, channel_config));  

        std::ignore = _map_ch_id_instance.insert(std::pair<uint8_t, std::string>(channel_config.ch_id, channel_config.service_identifier));  
    
        std::ignore = _map_ch_name_id.insert(std::pair<std::string, uint8_t>(channel_config.ch_name, channel_config.ch_id));
    }
}

void EincConfig::parseEincNodes()
{
    LOGI << "Enter EincConfig::parseEincNodes";

    for(const auto& node: _vec_basic_node_set)
    {
        NodeConfigT node_config;

        node_config.node_name = node.node_name;
        node_config.node_ip = node.ip;
        node_config.udp_aasync_srv_port = node.port1;
        node_config.udp_sssync_srv_port = node.port2;

        std::ignore = _map_node_id_config.insert(std::pair<uint8_t, NodeConfigT>(node.node_id, node_config));
    }
}

void EincConfig::setSelfNode(const std::string& me)
{
    _self_node = me;

    _self_node_id = TARGET_NODE_MASTER_SOC;
}

std::string EincConfig::getSelfNode() const
{
    return _self_node;
}

uint8_t EincConfig::getSelfNodeId() const
{
    return _self_node_id;
}

uint8_t EincConfig::getNodeIdByName(const std::string& node_name)
{
    uint8_t node_id = TARGET_NODE_INVALID;
    
    for(auto &node : _map_node_id_config)
    {
        if(node.second.node_name == node_name)
        {
            node_id = node.first;
            break;
        }
    }

    return node_id;
}

std::string EincConfig::getSelfNodeIp()
{
    if(_map_node_id_config.find(_self_node_id) != _map_node_id_config.end())
    {
        return _map_node_id_config[_self_node_id].node_ip;
    }
    else
    {
        LOGE << "getSelfNodeIp No node info corresponding to self node:" << _self_node;
        return "";
    }
}

uint16_t EincConfig::getSelfNodeUdpAsyncSrvPort()
{
    if(_map_node_id_config.find(_self_node_id) != _map_node_id_config.end())
    {
        return _map_node_id_config[_self_node_id].udp_aasync_srv_port;
    }
    else
    {
        LOGE << "getSelfNodeUdpAsyncSrvPort No node info corresponding to self node:" << _self_node;
        return 0;
    }
}

uint16_t EincConfig::getSelfNodeUdpSyncSrvPort()
{
    if(_map_node_id_config.find(_self_node_id) != _map_node_id_config.end())
    {
        return _map_node_id_config[_self_node_id].udp_sssync_srv_port;
    }
    else
    {
        LOGE << "getSelfNodeUdpSyncSrvPort No node info corresponding to self node:" << _self_node;
        return 0;
    }
}

std::string EincConfig::getNodeIp(uint8_t node_id)
{
    if(_map_node_id_config.find(node_id) != _map_node_id_config.end())
    {
        return _map_node_id_config[node_id].node_ip;
    }
    else
    {
        LOGE << "getNodeIp No node info corresponding to node:" << static_cast<int32_t>(node_id);
        return "";
    }
}

uint16_t EincConfig::getNodeUdpAsyncPort(uint8_t node_id)
{
    if(_map_node_id_config.find(node_id) != _map_node_id_config.end())
    {
        return _map_node_id_config[node_id].udp_aasync_srv_port;
    }
    else
    {
        LOGE << "getNodeAsyncPort No node info corresponding to node:" << static_cast<int32_t>(node_id);
        return 0;
    }
}

uint16_t EincConfig::getNodeUdpSyncPort(uint8_t node_id)
{
    if(_map_node_id_config.find(node_id) != _map_node_id_config.end())
    {
        return _map_node_id_config[node_id].udp_sssync_srv_port;
    }
    else
    {
        LOGE << "getNodeSyncPort No node info corresponding to node:" << static_cast<int32_t>(node_id);
        return 0;
    }
}

uint8_t EincConfig::getNodeId(const std::string& ip)
{
    //to do need optimize
    uint8_t node_id = TARGET_NODE_INVALID;
    std::string node_name;

    for(auto iter = _map_node_id_config.begin(); iter != _map_node_id_config.end(); iter ++)  /* PRQA S 4297 #RB_DEVIATION_PJ-W3_qacpp_4297 */
    {
        if((static_cast<NodeConfigT>(iter->second)).node_ip == ip)
        {
            // if id repeation, may error, to do
            node_id = iter->first;
            break;
        }
    }

    return node_id;
}

void EincConfig::getChannelName(uint8_t ch_id, std::string& ch_name)
{
    if(_map_ch_id_config.find(ch_id) != _map_ch_id_config.end())
    {
        ch_name = _map_ch_id_config[ch_id].ch_name;
    }
    else
    {
        LOGE << "No channel name corresponding to id:" << ara::log::HexFormat(ch_id);
    }
}

void EincConfig::getChannelInstance(uint8_t ch_id, std::string& ch_instance)
{
    if(_map_ch_id_config.find(ch_id) != _map_ch_id_config.end())
    {
        ch_instance = _map_ch_id_config[ch_id].service_identifier;
    }
    else
    {
        LOGE << "No channel instance corresponding to id:" << ara::log::HexFormat(ch_id);
    }
}

void EincConfig::getChannelIdSet(std::vector<uint8_t>& vec_ch_id) const
{
    vec_ch_id = _vec_ch_id;
}

bool EincConfig::channelSupportE2E(uint8_t ch_id)
{
    if(_map_ch_id_config.find(ch_id) != _map_ch_id_config.end())
    {
        return (_map_ch_id_config[ch_id].support_e2e == 1 ? true : false);
    }
    else
    {
        LOGE << "Can not get channel E2E info for channel id" << ara::log::HexFormat(ch_id);
        return false;
    }
}

uint8_t EincConfig::getChannelId(const std::string& ch_name)
{
    if(_map_ch_name_id.find(ch_name) != _map_ch_name_id.end())
    {
        return _map_ch_name_id[ch_name];
    }
    else
    {
        LOGE << "Can not get channel id for channel name" << ch_name;
        return CHAN_ID_INVALID;
    }
}

void EincConfig::setChannelStatus(uint8_t node_id, uint8_t ch_id, int32_t status)
{
    if(_map_ch_id_config.find(ch_id) != _map_ch_id_config.end())
    {
        std::lock_guard<std::mutex> lck (_mtx_ch_status);
        _map_ch_id_config[ch_id].ch_status = status;
        if(node_id == TARGET_NODE_MASTER_MCU)
        {
            _map_ch_id_config[ch_id].ch_status_master_mcu = status;

            if(status != 0)
            {
                _map_ch_id_config[ch_id].ch_restore_cnt_master_mcu = MAX_CH_RESTORE_COUNT;
            }
        }
        else
        {
            LOGE << "set channelstatus for invalide node" << static_cast<int32_t>(node_id);    
        }
    }
    else
    {
        LOGE << "Can not set channel status for channel id" << ara::log::HexFormat(ch_id);
    }
}

int32_t EincConfig::getChannelStatus(uint8_t ch_id)
{
    if(_map_ch_id_config.find(ch_id) != _map_ch_id_config.end())
    {
        return _map_ch_id_config[ch_id].ch_status;
    }
    else
    {
        LOGE << "Can not get channel status for channel id" << ara::log::HexFormat(ch_id);
        return platform::inc::INC_EXT_ERR_NONE;
    }
}

int32_t EincConfig::getChannelStatus(uint8_t node_id, uint8_t ch_id)
{
    if(_map_ch_id_config.find(ch_id) != _map_ch_id_config.end())
    {
        if(node_id == TARGET_NODE_MASTER_MCU)
        {
            return _map_ch_id_config[ch_id].ch_status_master_mcu;
        }
        else
        {
            LOGE << "getChannelStatus, invalid node" << static_cast<int32_t>(node_id);
            return platform::inc::INC_EXT_ERR_NONE;
        }        
    }
    else
    {
        LOGE << "Can not get channel status for channel id" << ara::log::HexFormat(ch_id);
        return platform::inc::INC_EXT_ERR_NONE;
    }
}

bool EincConfig::isChannelOn(uint8_t ch_id)
{
    if(_map_ch_id_config.find(ch_id) != _map_ch_id_config.end())
    {
        return (_map_ch_id_config[ch_id].ch_onoff);
    }
    else
    {
        LOGW << "Channel" << ara::log::HexFormat(ch_id) << "not on";
        return false;
    }
}

void EincConfig::restoreChannelStatus(uint8_t node_id, uint8_t ch_id)
{
    if((_map_ch_id_config[ch_id].ch_status_master_mcu != 0) && (node_id == TARGET_NODE_MASTER_MCU)) 
    {
        std::lock_guard<std::mutex> lck (_mtx_ch_status);
        -- _map_ch_id_config[ch_id].ch_restore_cnt_master_mcu;
        if(_map_ch_id_config[ch_id].ch_restore_cnt_master_mcu <= 0)
        {
            LOGI << "node" << node_id << "channel" << ch_id << "status restored to 0 !";
            _map_ch_id_config[ch_id].ch_status_master_mcu = 0;
            _map_ch_id_config[ch_id].ch_restore_cnt_master_mcu = 0;
            if(_map_ch_id_config[ch_id].ch_status_slave_mcu == 0)
            {
                _map_ch_id_config[ch_id].ch_status = 0;
            }
        }
    }
}

