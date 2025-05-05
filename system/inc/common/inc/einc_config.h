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

#ifndef EINC_CONFIG_H_
#define EINC_CONFIG_H_ /*PRQA S 5003 ++*/

#include <string>
#include <map>
#include <vector>
#include <mutex>

#include <chrono>

#include "ara/com/types.h"
#include "ara/log/logger.h"

#include "einc_channel.h"

namespace wave3 {
namespace einc {

constexpr uint8_t CHAN_ID_INVALID      = 0x00;
constexpr uint8_t CHAN_ID_SYSTEM_STATE = 0x01;
constexpr uint8_t CHAN_ID_VEHICLE_DATA = 0x02;
constexpr uint8_t CHAN_ID_VEHICLE_SET  = 0x03;
constexpr uint8_t CHAN_ID_MCU_LOG      = 0x04;
constexpr uint8_t CHAN_ID_DIAGNOSTIC   = 0x05;
constexpr uint8_t CHAN_ID_FM           = 0x06;   //diag fault management
constexpr uint8_t CHAN_ID_SW_UPDATE    = 0x07;
constexpr uint8_t CHAN_ID_SAFETY       = 0x08;
constexpr uint8_t CHAN_ID_LIFE_CYCLE   = 0x09;
constexpr uint8_t CHAN_ID_THERMAL      = 0x0a;
constexpr uint8_t CHAN_ID_SYSTEM_INFO  = 0x0b;
constexpr uint8_t CHAN_ID_CAMERA_CTRL  = 0x0c;
constexpr uint8_t CHAN_ID_TIMING_SYNC  = 0x0d;
constexpr uint8_t CHAN_ID_Doip_Route_Can = 0x0e;
constexpr uint8_t CHAN_ID_FCT          = 0x22;
constexpr uint8_t CHAN_ID_MAP_LOC      = 0x23;
constexpr uint8_t CHAN_ID_PARKING_SIT  = 0x24;
constexpr uint8_t CHAN_ID_PLANNING     = 0x25;
constexpr uint8_t CHAN_ID_SHADOW       = 0x26;
constexpr uint8_t CHAN_ID_LIPER        = 0x27;
constexpr uint8_t CHAN_ID_RADAR        = 0x28;
constexpr uint8_t CHAN_ID_LOOPBACK_TEST= 0x51;
constexpr uint8_t CHAN_ID_EINC_INTERNAL= 0x52;
constexpr uint8_t TOTAL_CHANNEL_NUM    = (CHAN_ID_EINC_INTERNAL - CHAN_ID_INVALID);


constexpr uint8_t TARGET_NODE_INVALID    = 0;
constexpr uint8_t TARGET_NODE_MASTER_SOC = 1;
constexpr uint8_t TARGET_NODE_MASTER_MCU = 2;

constexpr uint8_t TARGET_NODE_NUM        = (TARGET_NODE_MASTER_MCU - TARGET_NODE_INVALID);

#ifndef _UT_
constexpr const char* MASTER_SOC_IP = "10.43.0.28";
constexpr const char* MASTER_MCU_IP = "10.43.0.147";
#else
constexpr const char* MASTER_SOC_IP = "127.0.0.1";
constexpr const char* MASTER_MCU_IP = "127.0.0.1";
#endif

#ifdef ZEEKR
constexpr uint8_t TARGET_NODE_TC377      = 3;
constexpr const char* TC377_IP = "10.43.0.148";
#endif


constexpr const char* UDP_LOOP_BACK_IP = "127.0.0.1";
constexpr uint16_t UDP_LOOP_BACK_PORT = 50007;

constexpr int32_t CH_ON = 1;
constexpr int32_t CH_OFF = 0;

constexpr uint8_t CH_DIRECTION_BOTH = 0;
constexpr uint8_t CH_DIRECTION_OUT = 1;
constexpr uint8_t CH_DIRECTION_IN = 2;

constexpr uint8_t CH_PRIORITY_0 = 0;
constexpr uint8_t CH_PRIORITY_1 = 1;
constexpr uint8_t CH_PRIORITY_2 = 2;

constexpr int32_t E2E_ON  = 1;
constexpr int32_t E2E_OFF = 0;

constexpr const char* EINC_DEFAULT_VER = "10";
const std::string EINC_VER_V00 = "00";
const std::string EINC_VER_V10 = "10";

constexpr uint16_t INVALID_PORT_NUM   = 0x0000;

constexpr int32_t MAX_CH_RESTORE_COUNT = 5;

struct BasicChannelSetT
{
    std::string ch_name;
    uint8_t     ch_id;
    std::string svc_identifier;
    bool        ch_on;
};

struct BasicNodeSetT
{
    std::string node_name;
    uint8_t     node_id;
    std::string ip;
    uint16_t    port1; /* UDP port */
    uint16_t    port2;
};

struct ChannelConfigT
{
    std::string       ch_name;
    std::string       service_identifier;
    uint8_t           ch_id;
    uint8_t           ch_priority; //not used
    uint8_t           ch_direction;
    uint8_t           support_e2e;
    bool              ch_onoff;
    int32_t               ch_status; //totoal
};

struct NodeConfigT
{
    std::string       node_name;
    std::string       node_ip;
    uint16_t          udp_aasync_srv_port;
    uint16_t          udp_sssync_srv_port;
};

/**
 * @brief Singleton class EincConfig
 * 
 * 
 */
class EincConfig {
public:
    static EincConfig* getInstance();
    bool init(const std::string& me);
    void deinit();
    
    /** configuration file parse */
    void parseBasicConfig();
    void parseEincChannels();
    void parseEincNodes();

    void setSelfNode(const std::string& me);
    
    /** Node operation 
     *  Node ID -- Node Name
    */
    std::string getSelfNode() const;
    uint8_t getSelfNodeId() const;
    uint8_t getNodeIdByName(const std::string& node_name);
    std::string getSelfNodeIp();
    uint16_t getSelfNodeUdpAsyncSrvPort();
    uint16_t getSelfNodeUdpSyncSrvPort();
    uint16_t getSelfNodeTcpServerPort();
    std::string getNodeIp(uint8_t node_id);
    uint16_t getNodeUdpAsyncPort(uint8_t node_id);
    uint16_t getNodeUdpSyncPort(uint8_t node_id);
    uint8_t getNodeId(const std::string& ip);
    
    /**
     *   Einc internally use Channel ID for uniquely identifying a channel 
     * 
     *   Mapping relationship:
     *   Channel ID -- Channel Config
     *   Channel ID -- Channel Name
     *   Channel ID -- Channel Instance Identifier_vec_service_identifier
     */
    void getChannelName(uint8_t ch_id, std::string& ch_name);
    void getChannelInstance(uint8_t ch_id, std::string& ch_instance);
    void getChannelIdSet(std::vector<uint8_t>& vec_ch_id) const;
    bool channelSupportE2E(uint8_t ch_id);
    uint8_t getChannelId(const std::string& ch_name);

    void setChannelStatus(uint8_t ch_id, int32_t status);
    int32_t getChannelStatus(uint8_t ch_id);
    bool isChannelOn(uint8_t ch_id);

    void restoreChannelStatus(uint8_t ch_id);

private:
    EincConfig() noexcept;
    ~EincConfig() noexcept;

    EincConfig(const EincConfig&);
    EincConfig& operator=(const EincConfig&)&;

    static EincConfig *_instance;
    static std::once_flag   _flag;

    static std::vector<BasicChannelSetT>  _vec_basic_channel_set;
    static std::vector<BasicNodeSetT>     _vec_basic_node_set;

    std::vector<uint8_t>                  _vec_ch_id;
    std::map<uint8_t, ChannelConfigT>     _map_ch_id_config;    //channel id map to channel config struct 
    std::map<uint8_t, std::string>        _map_ch_id_instance;
    std::map<std::string, uint8_t>        _map_ch_name_id;      //channel name map to id

    std::map<uint8_t, NodeConfigT>        _map_node_id_config;  //node id map to node config struct

    std::string _self_node;
    uint8_t     _self_node_id;

    std::mutex _mtx_ch_status;
};

}
}
#endif
