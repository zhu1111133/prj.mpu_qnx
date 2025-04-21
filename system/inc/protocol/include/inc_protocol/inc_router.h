#ifndef INC_ROUTER_H
#define INC_ROUTER_H
#include <chrono>
#include <thread>
#include <vector>
#include <array>
#include <functional>
#include <mutex>
#include <memory>
#include <set>
#include <condition_variable>
#include <unordered_map>

#include "transceiver/transceiver.h"
#include "frame/inc_frame.h"
#include "inc_protocol/inc_receiver.h"
#include "heartbeat/inc_heartbeat.h"



namespace platform {
namespace inc {

enum class MultiFrameReceiveStatus : uint8_t
{
    INVALID     = 0,
    UNCOMPLETE  = 1,
    COMPLETE    = 2
};

/**
 * @brief data passage class
 * 
 * This class is used by class IncRouter for executing sending operation.
 * In class IncRouter, each EINC channel has a DataPassage Object.
 */
class DataPassage
{
public:
    explicit DataPassage(uint8_t chan_id);
    ~DataPassage();
    int32_t sendData(std::shared_ptr<IncTransceiver> trans_handle, std::shared_ptr<IncFrameBase> inc_frame);
    int32_t sendDataSync(std::shared_ptr<IncTransceiver> trans_handle, std::shared_ptr<IncFrameBase> inc_frame);
    void recvData(const uint8_t node_id, std::shared_ptr<IncFrameBase> inc_frame, int32_t data_Status);
    void handleMultiframePayload(const uint8_t node_id, std::shared_ptr<IncFrameBase> inc_frame, int32_t data_status);
    std::shared_ptr<E2eHandler> getE2EHandler(bool sync)
    {
        if (sync)
        {
            return _sync_E2E_Handler;
        }
        else
        {
            return _async_E2E_Handler;
        }
    }
    void recvSyncAck(uint8_t counter_h, uint8_t counter_l, uint8_t result);
    bool waitSyncAck();
    static void setIncReceiver(std::shared_ptr<inc_receiver> receiver);
    void MultiframeMonitor(const uint8_t node_id);

    static std::mutex _mtx;
    static std::shared_ptr<inc_receiver> _receiver;
private:
    DataPassage(const DataPassage&);
    DataPassage& operator=(const DataPassage&)&;

    std::mutex _mutex_sync;
    std::mutex _mutex_timeout;
    std::condition_variable _cond_sync;
    std::condition_variable _cond_timeout;
    uint8_t _channel_id;
    std::shared_ptr<IncFrameBase> _stored_incFrame;
    uint16_t _last_sync_data_counter;
    bool _recv_sync_ack;
    bool _recv_negtive_ack;
    std::shared_ptr<E2eHandler> _async_E2E_Handler;
    std::shared_ptr<E2eHandler> _sync_E2E_Handler;
    MultiFrameReceiveStatus _multiframe_receivestatus;
    int32_t _data_status;
};

using DataPassageMap = std::map<uint8_t, std::shared_ptr<DataPassage>>;

class IRouter
{
public:
    virtual ~IRouter() = default;
    virtual int32_t init(const std::string& config_file_path) = 0;
    virtual void deinit() = 0;
    virtual int32_t handleDownlinkMsg(const uint8_t node_id, bool sync, const uint8_t ch_id, const uint8_t* data_buffer, uint32_t data_size) = 0;
    virtual int32_t sendHeartbeat(const uint8_t node_id, uint32_t counter) = 0;
    #ifdef INJECT_FAULT
    virtual void faultInject(uint8_t node_id, uint8_t ch_id, bool trans_direction, bool sync_status, int32_t fault) = 0;
    #endif
    virtual std::set<uint8_t> getNodeSet() = 0;
    virtual bool isValidNode(uint8_t node_id) = 0;
};

struct Node
{
    uint8_t _id;
    std::string _name;
    INC_Type _type;
    DataPassageMap _map;
    std::string _config;
    HeartbeatUnit _heart_beat_unit;
    std::shared_ptr<IncTransceiver> _aa_trx; /**< Async transeiver instance*/
    std::shared_ptr<IncTransceiver> _ss_trx; /**< Sync transeiver instance*/

    /**< variables for EINC protocol decesion*/
    bool _recv_handshake;
    IncProtoVersion _protocol_version;
};



using FaultMap = std::unordered_map<uint8_t, std::unordered_map<uint8_t,   std::unordered_map<bool, std::unordered_map<bool, int32_t>>>>;

class IncRouter : public IRouter
{
public:
    virtual ~IncRouter() = default;
    static std::shared_ptr<IRouter> getInstance()
    {
        /*PRQA S 3801 EOF #The constructor is private, so std::make_shared cannot be used.*/
        static const std::shared_ptr<IRouter> instace = std::shared_ptr<IncRouter>(new IncRouter());
        return instace;
    }
    int32_t init(const std::string& config_file) override;
    void deinit() override;
    int32_t createTransceiver(std::map<uint8_t, Node>& map);

    // datahandler
    int32_t handleDownlinkMsg(const uint8_t node_id, bool sync, const uint8_t ch_id, const uint8_t* data_buffer, uint32_t data_size) override;
    void handleUplinkFrame(const uint8_t node_id, uint8_t *data_buffer, uint32_t data_size);
    void handleUplinkFrameSync(const uint8_t node_id, uint8_t *data_buffer, uint32_t data_size);

    #ifdef INJECT_FAULT
    void faultInject(uint8_t node_id, uint8_t ch_id, bool trans_direction, bool sync_status, int32_t fault);
    int32_t getFault(uint8_t node_id, uint8_t ch_id, bool trans_direction, bool sync_status);
    #endif

    // checkChannel
    bool checkChannel(uint8_t ch_id);

    // handshake
    int32_t handshake(const uint8_t node_id);
    void handleHandshake(const uint8_t node_id, uint8_t *frame, uint32_t frame_size);
    void recordIncProtocolVersion(const uint8_t node_id, uint8_t* version);
    void setHandshakeTimeout(const uint8_t node_id);

    // heartbeat
    int32_t sendHeartbeat(const uint8_t node_id, uint32_t counter);
    void replySyncAck(const uint8_t node_id, const uint8_t ch_id, const uint16_t counter, uint8_t result);

    void initChannelDataPassageMap(DataPassageMap& map);
    #ifdef INJECT_FAULT
    void initFaultMap(const uint8_t node_id);
    #endif

    // incFrame
    int32_t checkFrameValidation(bool sync, bool check_e2e, std::shared_ptr<IncFrameBase> frame, uint8_t& ch_id, uint8_t& msg_id);
    std::shared_ptr<IncFrameBase> createIncFrame(uint8_t node_id, uint8_t channel_id, bool sync);
    std::shared_ptr<IncFrameBase> createIncFrame(uint8_t node_id, uint8_t* data_buffer, uint32_t data_size, bool sync);
    std::shared_ptr<E2eHandler> getE2Ehandler(uint8_t node_id, uint8_t channel_id, bool sync);
    // std::shared_ptr<DataPassage> getDataPassage(uint8_t channel_id);
    std::set<uint8_t> getNodeSet() override;
    bool isValidNode(uint8_t node_id) override;

private:
    IncRouter();
    IncRouter(const IncRouter&);
    IncRouter& operator=(const IncRouter&)&;

    int32_t parseConfigFile(const std::string& config_file_path);

    /**< data passage map for all channels, used when sending over ethernet or broadcasting over ara::com*/
    std::map<uint8_t, Node> _node_map;
    std::string             _inc_user_name;
    #ifdef INJECT_FAULT
    FaultMap                _fault_map;
    #endif
    std::set<uint8_t>       _node_set;
};

}
}

#endif
