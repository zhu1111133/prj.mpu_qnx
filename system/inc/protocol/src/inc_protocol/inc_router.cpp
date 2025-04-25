#include <cstdlib>
#include <vector>
#include <string>
#include <set>
#include <fstream>
#include "nlohmann/json.hpp"

#include "inc_protocol/inc_router.h"
#include "transceiver/udp_transceiver.h"
#include "frame/inc_frame.h"
#include "error/error_code.h"
#include "config/inc_config.h"
#include "monitor/inc_monitor.h"

const std::string INC_TYPE = "INC_TYPE";
const std::string INVALID_INC_TYPE = "INVALID_INC_TYPE";
const std::string INC_USERNAME = "UserName";
const std::string INVALID_INC_USERNAME = "INVALID_USERNAME";

using json = nlohmann::json;

namespace platform {
namespace inc {

std::mutex platform::inc::DataPassage::_mtx;

static std::set<uint8_t> INC_Supported_Channels =
{
    CHAN_ID_SYSTEM_STATE,
    CHAN_ID_VEHICLE_DATA,
    CHAN_ID_VEHICLE_SET,
    CHAN_ID_MCU_LOG,
    CHAN_ID_DIAGNOSTIC,
    CHAN_ID_FM,
    CHAN_ID_SW_UPDATE,
    CHAN_ID_SAFETY,
    CHAN_ID_LIFE_CYCLE,
    CHAN_ID_THERMAL,
    CHAN_ID_SYSTEM_INFO,
    CHAN_ID_CAMERA_CTRL,
    CHAN_ID_TIMING_SYNC,
    CHAN_NAME_Doip_Route_Can,
    CHAN_ID_AVM,
    CHAN_ID_DADDY,
    CHAN_ID_CAN,
    CHAN_ID_VFC,
    CHAN_ID_PDC,
    CHAN_ID_LOOPBACK_TEST,
    CHAN_ID_INC_INTERNAL,
};

std::shared_ptr<inc_receiver> DataPassage::_receiver = nullptr;

DataPassage::DataPassage(uint8_t chan_id)
    : _mutex_sync{}
    , _mutex_timeout{}
    , _cond_sync{}
    , _cond_timeout{}
    , _channel_id(chan_id)
    , _stored_incFrame(nullptr)
    , _last_sync_data_counter(0)
    , _recv_sync_ack(false)
    , _recv_negtive_ack(false)
    , _async_E2E_Handler(nullptr)
    , _sync_E2E_Handler(nullptr)
    , _multiframe_receivestatus(MultiFrameReceiveStatus::INVALID)
    , _data_status(0)
{
    _async_E2E_Handler = std::make_shared<E2eHandler>(_channel_id, E2E_ASYNC_DATA_ID);
    _sync_E2E_Handler  = std::make_shared<E2eHandler>(_channel_id, E2E_SYNC_DATA_ID);
}

DataPassage::~DataPassage() /*PRQA S 2635 ++*/
{
}

void DataPassage::setIncReceiver(std::shared_ptr<inc_receiver> receiver)
{
    _receiver = receiver;
}

int32_t DataPassage::sendData(std::shared_ptr<IncTransceiver> trans_handle, std::shared_ptr<IncFrameBase> inc_frame)
{
    int32_t ret = ERR_NONE;
    if ((nullptr != trans_handle) && (nullptr != inc_frame))
    {
        std::vector<std::vector<uint8_t>> frameData = inc_frame->getFrameData();
        int32_t send_num = 0;
        for (auto& frame_item : frameData)
        {
            ret = trans_handle->sendData(frame_item.data(), static_cast<uint32_t>(frame_item.size()));
            if (ret < 0)
            {
                break;
            }
            else
            {
                send_num += ret;
            }
        }
        ret = send_num;
    }
    else
    {
        INC_LOGE << "Invalid transceive handler or incframe";
        ret = ERR_INVALID_HANDLE;
    }

    return ret;
}

int32_t DataPassage::sendDataSync(std::shared_ptr<IncTransceiver> trans_handle, std::shared_ptr<IncFrameBase> inc_frame)
{
    int32_t ret = ERR_NONE;
    if ((nullptr != trans_handle) && (nullptr != inc_frame))
    {
        //currently, SYNC inc only support transmit  FRAME_TYPE_SINGLE_DATA cause MCU buffer limit
        if (inc_frame->getIncType() != static_cast<uint8_t>(IncFrameTypeT::FRAME_TYPE_SINGLE_DATA))
        {
            ret = ERR_INVALID_FRAME_TYPE;
        }
        else
        {
            _last_sync_data_counter = inc_frame->getE2eCounter();
            _recv_sync_ack = false; //note
            _recv_negtive_ack = false;
            std::vector<std::vector<uint8_t>> frameData = inc_frame->getFrameData();

            ret = trans_handle->sendData(frameData[0].data(), static_cast<uint32_t>(frameData[0].size()));
            if(ret != static_cast<int32_t>(inc_frame->getFrameSize()))
            {
                INC_LOGE << "sendDataSync, Failed to send expected length, expected length =" << inc_frame->getFrameSize() << "real send len =" << ret;
                ret = ERR_SEND_FAIL;
            }
            else
            {
                if(!waitSyncAck())
                {
                    ret = ERR_SEND_FAIL_NO_ACK;
                }
            }
        }
    }
    else
    {
        INC_LOGE << "Invalid transceive handler or incframe";
        ret = ERR_INVALID_HANDLE;
    }

    return ret;
}


void DataPassage::recvSyncAck(uint8_t counter_h, uint8_t counter_l, uint8_t result)
{
    uint16_t counter = static_cast<uint16_t>(((counter_h << 8) & 0xff00) | counter_l); /*PRQA S 3135 ++*/
    if(counter == _last_sync_data_counter)
    {
        INC_LOGI << "SYNC INC GOT ACK with counter" << counter << "wit result" << static_cast<int32_t>(result);
        _recv_sync_ack = true;
        if(result != 0)
        {
            INC_LOGI << "SYNC got ACK with fail result";
            _recv_negtive_ack = true;
        }

        _cond_sync.notify_one();
    }
    else
    {
        INC_LOGE << "Channel " << HexFormat(_channel_id) 
                            << "recv SYNC ACK with wrong counter " << counter 
                            <<" ,but the right is " << _last_sync_data_counter;
    }
}


bool DataPassage::waitSyncAck()
{
    bool ret = true;

    INC_LOGI << "Enter waitSyncAck";

    std::unique_lock <std::mutex> lk(_mutex_sync);

    while(!_recv_sync_ack)
    {
        INC_LOGI << "In channel ID = " << HexFormat(_channel_id) << " WAIT SYNC ACT";
        if(_cond_sync.wait_for(lk, std::chrono::milliseconds(50)) == std::cv_status::timeout) 
        {
            INC_LOGE << "TIMEOUT for waiting SYNC ACK!";
            
            ret = false;

            break; //necessary
        }

        if(_recv_negtive_ack)
        {
            INC_LOGE << "Recv Negtive SYNC ACK!";
            ret = false;
            _recv_negtive_ack = false;
        }
    }

    return ret;
}

void DataPassage::recvData(const uint8_t node_id, std::shared_ptr<IncFrameBase> inc_frame, int32_t data_Status)
{
    if ((nullptr != inc_frame) && (_receiver != nullptr))
    {
        const std::lock_guard<std::mutex> lock(_mtx);
        _receiver->onReceive(node_id, inc_frame->getChannelId(), data_Status, inc_frame->getPayloadData(), inc_frame->getPayloadSize());
    }
}

void DataPassage::MultiframeMonitor(const uint8_t node_id)
{
    std::unique_lock<std::mutex> lck(_mutex_timeout);

    if (_cond_timeout.wait_for(lck, std::chrono::milliseconds(INC_MULTI_TIMEOUT), [this] () -> bool { return !(_multiframe_receivestatus == MultiFrameReceiveStatus::INVALID);})) {
        if (_multiframe_receivestatus == MultiFrameReceiveStatus::UNCOMPLETE)
        {
            INC_LOGE << "Cached frame will be upload because next frame has received. "
                << "Details of the Cached data : "
                << "ch_id["
                << HexFormat(_stored_incFrame->getChannelId()) << "], "
                << "discarded sub frame, size["
                << _stored_incFrame->getFrameSize() << "], "
                << "sign["
                << static_cast<int32_t>(_stored_incFrame->getMultiSign()) << "]";
            _data_status = INC_EXT_ERR_E2E_CRC;
        }
    } else {
        INC_LOGE << "Cached frame will be upload because timeout " << INC_MULTI_TIMEOUT << " ms"
                << "Details of the Cached data : "
                << "ch_id["
                << HexFormat(_stored_incFrame->getChannelId()) << "], "
                << "discarded sub frame, size["
                << _stored_incFrame->getFrameSize() << "], "
                << "sign["
                << static_cast<int32_t>(_stored_incFrame->getMultiSign()) << "]";
        _data_status = INC_EXT_ERR_E2E_CRC; 
    }

    _receiver->onReceive(node_id
                    , _stored_incFrame->getChannelId()
                    , _data_status
                    , _stored_incFrame->getPayloadData()
                    , _stored_incFrame->getPayloadSize());
    _data_status = INC_EXT_ERR_NONE;
    _multiframe_receivestatus = MultiFrameReceiveStatus::INVALID;
    _stored_incFrame = nullptr;
}

void DataPassage::handleMultiframePayload(const uint8_t node_id, std::shared_ptr<IncFrameBase> inc_frame, int32_t data_status)
{
    std::unique_lock<std::mutex> lck(_mutex_timeout);
    INC_LOGD << "start process Multiframe";
    _data_status = data_status < _data_status ? data_status : _data_status;
    if (nullptr == _stored_incFrame)
    {
        // receive new frame, start timer
        INC_LOGD << "_stored_incFrame not exist";
        _stored_incFrame = inc_frame;
        auto boundFunction = std::bind(&DataPassage::MultiframeMonitor, this, node_id);
        std::thread monitor_thread(boundFunction);
        monitor_thread.detach();
    }
    else
    {
        INC_LOGD << "_stored_incFrame exist";
        const int32_t ret = _stored_incFrame->checkSameFrame(inc_frame);
        if (ret == SAME_FRAME)
        {
            INC_LOGD << "This data package and the cached data belong to the same data package";
            // merge data
            _stored_incFrame->mergeFrameData(inc_frame);
            if (_stored_incFrame->isFrameDataComplete())
            {
                _multiframe_receivestatus = MultiFrameReceiveStatus::COMPLETE;
                _cond_timeout.notify_one();
                lck.unlock();
                // The main thread briefly sleeps to allow the monitoring thread to acquire the lock
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
                lck.lock();
                while (_stored_incFrame != nullptr)
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(2));
                }
            }
        }
        else if (ret < SAME_FRAME)
        {
            // REPEAT_FRAME or INVALID_FRAME
            INC_LOGE << "ch_id["
                << HexFormat(inc_frame->getChannelId()) << "], "
                << "ignore input sub frame, size["
                << inc_frame->getFrameSize() << "], total_num["
                << static_cast<int32_t>(inc_frame->getMultiTotalNum()) << "],sub_num["
                << static_cast<int32_t>(inc_frame->getMultiSubNum()) << "], sign["
                << static_cast<int32_t>(inc_frame->getMultiSign()) << "]";
        }
        else
        {
            // different frame
            _multiframe_receivestatus = MultiFrameReceiveStatus::UNCOMPLETE;
            _cond_timeout.notify_one();
            lck.unlock();
            // The main thread briefly sleeps to allow the monitoring thread to acquire the lock
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            lck.lock();
            while (_stored_incFrame != nullptr)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
            }

            _stored_incFrame = inc_frame;
            auto boundFunction = std::bind(&DataPassage::MultiframeMonitor, this, node_id);
            std::thread monitor_thread(boundFunction);
            monitor_thread.detach();
        }
    }
}

IncRouter::IncRouter()
        : _node_map{}
        , _inc_user_name("")
        #ifdef INJECT_FAULT
        ,_fault_map{}
        #endif
        ,_node_set{}
{
}

int32_t IncRouter::init(const std::string& config_file_path)
{
    INC_LOGI << "Enter IncRouter::init";

    int32_t ret = ERR_NONE;
    // 1. parseConfigFile
    ret = parseConfigFile(config_file_path);
    if (ret != ERR_NONE)
    {
       return  ret;
    }

    // 2. createTransceiver
    ret = createTransceiver(_node_map);
    if (ERR_NONE == ret)
    {
        IncMonitor::getInstance()->init(_inc_user_name);
        for(auto& pair : _node_map)
        {
            ret = handshake(pair.first);
            if (ERR_NONE == ret)
            {
                INC_LOGI << "handshake success Node id : " << static_cast<int32_t>(pair.first);
                pair.second._heart_beat_unit.setRouter(IncRouter::getInstance());
                pair.second._heart_beat_unit.setNodeId(pair.first);
                pair.second._heart_beat_unit.start();
            }
            else
            {
                INC_LOGI << "Node id : " << pair.first << " IncRouter::handshake ret : " << ret;
            }
            
        }
        IncMonitor::getInstance()->start();
        
    }
    return ret;
}

void IncRouter::deinit()
{
    INC_LOGI << "Enter IncRouter::deinit";

    IncMonitor::getInstance()->stop();
    for(auto& pair : _node_map)
    {
        pair.second._recv_handshake = false;
        pair.second._protocol_version = IncProtoVersion::V_UNKNOWN;

        pair.second._heart_beat_unit.stop();
        if(pair.second._aa_trx)
        {
            pair.second._aa_trx.reset();
            pair.second._aa_trx = nullptr;
        }

        if(pair.second._ss_trx)
        {
            pair.second._ss_trx.reset();
            pair.second._ss_trx = nullptr;
        }
    }
}

// The implementation of the parseConfigFile function
int32_t IncRouter::parseConfigFile(const std::string& config_file_path)
{
    INC_LOGI << "IncRouter::parseConfigFile";
    // Open the file
    std::ifstream file(config_file_path);
    if (!file.is_open()) {
        INC_LOGE << "Failed to open file : " << config_file_path;
        return ERR_FILE_CAN_NOT_OPEN; // Return error code if file cannot be opened
    }

    // Parse the JSON file into a json object
    json config;
    try {
        config = json::parse(file);
        // file >> config;
    } catch (const json::exception& e) {
        INC_LOGE << "Parse config file failed : " << e.what();
        return ERR_FILE_CFG_INVALIDATE; // Return error code if JSON parsing fails
    }

    // Parse the "UserName" field
    _inc_user_name = config["UserName"];
    INC_LOGI << "Config File UserName : " << _inc_user_name;

    // Parse the "Nodes" array
    for (const auto& node_data : config["Nodes"]) {
        // Fill in the basic details
        const uint8_t id = static_cast<uint8_t>(node_data["Node_id"]);

        _node_map[id]._id = id;
        _node_map[id]._name = node_data["TargetNode"];

        // Parse INC_TYPE and set the correct enum value
        std::string inc_type = node_data["INC_TYPE"];
        if (inc_type == "UDP") {
            _node_map[id]._type = INC_Type::UDP;
        } else if (inc_type == "TCP") {
            _node_map[id]._type = INC_Type::TCP;
        } else {
            INC_LOGE << "Unknown INC_TYPE : " << inc_type;
            return ERR_INVALID_INC_TYPE; // Return error code if INC_TYPE is unknown
        }

        // Serialize the entire "Config" field as a string and store it in the _config field
        _node_map[id]._config = node_data["Config"].dump(); // Serialize the Config JSON to a string


        _node_map[id]._recv_handshake = false;
        _node_map[id]._protocol_version = IncProtoVersion::V_UNKNOWN;


        initChannelDataPassageMap(_node_map[id]._map);
        #ifdef INJECT_FAULT
        initFaultMap(id);
        #endif
        _node_set.insert(id);
    }

    return ERR_NONE; // Success
}

int32_t IncRouter::createTransceiver(std::map<uint8_t, Node>& map)
{
    INC_LOGI << "Enter IncRouter::createTransceiver";
    int32_t ret = ERR_NONE;

    for (auto& pair : map)
    {
        INC_LOGI << "Node : " << static_cast<int32_t>(pair.first) << " NodeNmae : " << pair.second._name << " createTransceiver";
        pair.second._aa_trx = nullptr;
        uint8_t node_id = pair.first;
        if (pair.second._type == INC_Type::UDP)
        {
            pair.second._aa_trx = std::make_shared<UdpTransceiver>(node_id, TransceiverType::ASYNC, pair.second._config,
                                        std::bind(&IncRouter::handleUplinkFrame,
                                        this,
                                        std::placeholders::_1,
                                        std::placeholders::_2,
                                        std::placeholders::_3));
            ret = pair.second._aa_trx->init();
            if(ERR_NONE != ret)
            {
                pair.second._aa_trx = nullptr;
                return ret;
            }
            else
            {
                pair.second._aa_trx->start();
            }
            pair.second._ss_trx = std::make_shared<UdpTransceiver>(node_id, TransceiverType::SYNC, pair.second._config,
                                        std::bind(&IncRouter::handleUplinkFrameSync,
                                        this,
                                        std::placeholders::_1,
                                        std::placeholders::_2,
                                        std::placeholders::_3));
            ret = pair.second._ss_trx->init();
            if(ERR_NONE != ret)
            {
                pair.second._ss_trx = nullptr;
                return ret;
            }
            else
            {
                pair.second._ss_trx->start();
            }
        }
        else
        {
            INC_LOGI << "Unsupport INC_type";
        }
        
    }
    return ret;
}

int32_t IncRouter::handshake(const uint8_t node_id)
{
    INC_LOGI << "Enter IncRouter::handshake";
    int32_t ret = ERR_NONE;
    const std::shared_ptr<DataPassage> dataPassage = _node_map[node_id]._map[CHAN_ID_INC_INTERNAL];
    const std::shared_ptr<IncFrameBase> handshakeFrame = std::make_shared<IncFrameV10>(dataPassage->getE2EHandler(false));
    static_cast<void>(handshakeFrame->fillPayload(CHAN_ID_INC_INTERNAL, nullptr, 0, IncFrameTypeT::FRAME_TYPE_HANDSHAKE));
    int32_t count = 0;
    while(count < 5)
    {
        if (_node_map[node_id]._recv_handshake)
        {
            // already receive Handshake from MCU
            // Target : to stop INC of MCU  send handshake data
            INC_LOGI << "already receive Handshake from MCU, send at least 1 Handshake to MCU";
            // send the version info which recevied
            ret = dataPassage->sendData(_node_map[node_id]._aa_trx, handshakeFrame);
            if (ret != static_cast<int32_t>(handshakeFrame->getFrameSize()))
            {
                ret = ERR_SEND_FAIL;
                break;
            }
            else
            {
                ret = ERR_NONE;
                INC_LOGI << "already recv handshake from MCU";
            }
            break;
        }
        else
        {
            ret = dataPassage->sendData(_node_map[node_id]._aa_trx, handshakeFrame);
            if (ret != static_cast<int32_t>(handshakeFrame->getFrameSize()))
            {
                INC_LOGI << "send Handshake to MCU failed, buffer_send_size : " << ret;
                ret = ERR_SEND_FAIL;
                break;
            }
            else
            {
                INC_LOGI << "send Handshake to MCU successful";
                ret = ERR_NONE;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        count ++;
    }

    if ((count == 5)  && (ERR_NONE == ret))
    {
        //after sending 5 times handshake, check recv handshake status
        INC_LOGW << "TIMEOUT for recv handshake, But send handshake successful";
        setHandshakeTimeout(node_id);
    }

    return ret;
}

int32_t IncRouter::sendHeartbeat(const uint8_t node_id, uint32_t counter)
{
    int32_t ret = ERR_NONE;
    const std::shared_ptr<IncFrameBase> heartbeat_frame = createIncFrame(node_id, CHAN_ID_INC_INTERNAL, false);
    if (nullptr == heartbeat_frame)
    {
        ret = ERR_CREATE_FRAME_FAILED;
    }
    else
    {
        uint8_t payload[4] = {0};
        payload[0] = static_cast<uint8_t>((counter & 0xff000000U) >> 24);
        payload[1] = static_cast<uint8_t>((counter & 0x00ff0000U) >> 16); 
        payload[2] = static_cast<uint8_t>((counter & 0x0000ff00U) >> 8); 
        payload[3] = static_cast<uint8_t>((counter & 0x000000ffU) >> 0);

        /* PRQA S 3840 EOF #The size of the array is dynamic and cannot be determined in advance.*/
        ret = heartbeat_frame->fillPayload(CHAN_ID_INC_INTERNAL, payload, 4, IncFrameTypeT::FRAME_TYPE_HEART_BEAT);
        if (ret == ERR_NONE)
        {
            #ifdef INJECT_FAULT
            int32_t fault = 0;
            fault = getFault(node_id, CHAN_ID_INC_INTERNAL, INC_DOWN, INC_ASYNC);
            if (fault == INC_EXT_ERR_LINK)
            {
                ret = ERR_SEND_FAIL;
            }
            else
            {
            #endif
                const std::shared_ptr<DataPassage> dataPassage = _node_map[node_id]._map[CHAN_ID_INC_INTERNAL];
                ret = dataPassage->sendData(_node_map[node_id]._aa_trx, heartbeat_frame);

                INC_LOGI << "sendHeartbeat Node : " << static_cast<int32_t>(node_id) << " error_code : " << ret;
            #ifdef INJECT_FAULT
            }
            #endif

            
            if (ret < 0)
            {
                INC_LOGE << "failed to send heartbeat frame " << "error_code : " << ret;
                heartbeat_frame->printFrameData();
            }
            else if (ret != static_cast<int32_t>(heartbeat_frame->getFrameSize()))
            {
                INC_LOGE << "Sent length of heartbeat frame is not same as expected, "
                      << "size of the data sent " << ret
                      << "expect frame size" << static_cast<int32_t>(heartbeat_frame->getFrameSize());
                ret = ERR_SEND_NOT_COMPLETE;
            }
            else
            {
                ret = ERR_NONE;
            }
        }
    }
    return ret;
}

void IncRouter::setHandshakeTimeout(const uint8_t node_id)
{
    _node_map[node_id]._protocol_version = IncProtoVersion::V10;
    INC_LOGI << "#### TIMEOUT, use default INC protocol version " << static_cast<int32_t>(_node_map[node_id]._protocol_version);
}

std::shared_ptr<IncFrameBase> IncRouter::createIncFrame(uint8_t node_id, uint8_t channel_id, bool sync)
{
    if(_node_map.find(node_id) == _node_map.end())
    {
        return nullptr;
    }
    const std::shared_ptr<DataPassage> dataPassage = _node_map[node_id]._map[channel_id];
    if (_node_map[node_id]._protocol_version == IncProtoVersion::V10)
    {
        return std::make_shared<IncFrameV10>(dataPassage->getE2EHandler(sync));
    }
    else
    {
        INC_LOGI << "#### _protocol_version wrong #### version : " << static_cast<int32_t>(_node_map[node_id]._protocol_version);
        return nullptr;
    }
}

std::shared_ptr<IncFrameBase> IncRouter::createIncFrame(uint8_t node_id, uint8_t* data_buffer, uint32_t data_size, bool sync)
{
    std::shared_ptr<IncFrameBase> ptr = nullptr;
    if (data_size > IncFrameBase::getPayLoadOffset(_node_map[node_id]._protocol_version))
    {
        switch (_node_map[node_id]._protocol_version)
        {
            case IncProtoVersion::V10:
            {
                ptr = std::make_shared<IncFrameV10>(data_buffer, data_size, std::bind(&IncRouter::getE2Ehandler, this, node_id, std::placeholders::_1, sync));
                break;
            }
            default:
            {
                break;
            }
                
        }
    }
    return ptr;
}


// std::shared_ptr<DataPassage> IncRouter::getDataPassage(uint8_t channel_id)
// {
//     if (INC_Supported_Channels.count(channel_id) > 0)
//     {
//         if (_map_data_passage.find(channel_id) != _map_data_passage.end())
//         {
//             return _map_data_passage[channel_id];
//         }
//         else
//         {
//             std::shared_ptr<DataPassage> dataPassage = std::make_shared<DataPassage>(channel_id);
//             _map_data_passage[channel_id] = dataPassage;
//             // _map_data_passage.insert(std::make_pair<uint8_t, std::shared_ptr<DataPassage>>(5, dataPassage));
//             return dataPassage;
//         }
//     }
//     else
//     {
//         INC_LOGE << "Unsupported channel : " << HexFormat(channel_id);
//         return nullptr;
//     }
// }

void IncRouter::handleHandshake(const uint8_t node_id, uint8_t *frame, uint32_t frame_size)
{
    if (frame_size == 27)
    {
        const uint8_t type = *(frame + FRAME_OFFSET_INC_TYPE);
        const uint8_t ch_id = *(frame + FRAME_OFFSET_INC_CH_ID);
        if ((ch_id == CHAN_ID_INC_INTERNAL) && (type == static_cast<uint8_t>(IncFrameTypeT::FRAME_TYPE_HANDSHAKE)))
        {
            INC_LOGI << "Recv handshake " << "payload[0] = " << *(frame + FRAME_OFFSET_PAYLOAD);
            _node_map[node_id]._recv_handshake = true;
            recordIncProtocolVersion(node_id, frame + FRAME_OFFSET_PAYLOAD);
        }
        else
        {
            INC_LOGE << "The protocol has not been decided yet, the data will be discarded, recv frame size " << frame_size
                << " type = " << HexFormat(type)
                << " ch id = " << HexFormat(ch_id);
        }
    }
    else
    {
        INC_LOGE << "The protocol has not been decided yet, the data will be discarded, recv frame size " << frame_size;
    }
}


void IncRouter::recordIncProtocolVersion(const uint8_t node_id, uint8_t* version)
{
    if(memcmp(version, "EINCV10", 7) == 0)
    {
        INC_LOGI << "recordEincProtocolVersion, incoming ver " << reinterpret_cast<char*>(version);
        _node_map[node_id]._protocol_version = IncProtoVersion::V10;
    }
    else
    {
        _node_map[node_id]._protocol_version = IncProtoVersion::V_UNKNOWN;
    }
}

bool IncRouter::checkChannel(uint8_t ch_id)
{
    if (INC_Supported_Channels.count(ch_id) > 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

std::shared_ptr<E2eHandler> IncRouter::getE2Ehandler(uint8_t node_id, uint8_t channel_id, bool sync)
{
    if (checkChannel(channel_id))
    {
        return _node_map[node_id]._map[channel_id]->getE2EHandler(sync);
    }
    else
    {
        return nullptr;
    }
}

int32_t IncRouter::checkFrameValidation(bool sync, bool check_e2e, std::shared_ptr<IncFrameBase> frame, uint8_t& ch_id, uint8_t& msg_id)
{
    int32_t checkret = ERR_NONE;
    ch_id = frame->getChannelId();
    msg_id = frame->getPayloadByte(0);
    while(true)
    {
        if(!checkChannel(ch_id))
        {
            INC_LOGE << "checkChannel failed! transmission mode is " << static_cast<int32_t>(sync) 
                 << ", ch_id " << HexFormat(ch_id)
                 << ", frame_type " << frame->getIncType();
            checkret = ERR_INVALID_CH_ID;
            break;
        }

        if (!frame->checkFrameData())
        {
            INC_LOGE << "checkFrameData failed!"
                 << "frame_type : " << static_cast<int32_t>(frame->getIncType());
            checkret = ERR_FRAME_LEN;
            break;
        }

        if(check_e2e)
        {
            checkret = frame->checkE2eHead();

            if(checkret != ERR_NONE)
            {
                INC_LOGE << "checkE2eHead failed, transmission mode is" <<  static_cast<int32_t>(sync)
                     << ", ch_id " << HexFormat(ch_id)
                     << ", msg_id " << HexFormat(msg_id)
                     << " frame_type " << static_cast<int32_t>(frame->getIncType())
                     << " checkret " << HexFormat(checkret);
            }
            break;
        }
        break;
    }
    return checkret;
}

void IncRouter::handleUplinkFrame(const uint8_t node_id, uint8_t *data_buffer, uint32_t data_size)
{
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0;
    int32_t ret = ERR_NONE;
    if (_node_map[node_id]._protocol_version == IncProtoVersion::V_UNKNOWN)
    {
        INC_LOGW << "INC handshaking, no protocol decided!  NODE : " << static_cast<int32_t>(node_id);
        //If protocol not decided, consider this frame as Handshake Frame.
        //If this is not Handshake frame, print out frame data.
        handleHandshake(node_id, data_buffer, data_size);

        //Before protocol decided, V10 protocol is assumed to be used to fetch msg_id and ch_id. 
        if (_node_map[node_id]._protocol_version != IncProtoVersion::V_UNKNOWN)
        {
            ret = ERR_NONE;
        }
        else
        {
            ret = ERR_LINK_NOT_SETUP;
            INC_LOGE << "The protocol version has not been decided yet, discard this package data";
        }
    }
    else
    {
        const std::shared_ptr<IncFrameBase> inc_frame = createIncFrame(node_id, data_buffer, data_size, false);
        if (nullptr == inc_frame)
        {
            ret = ERR_PROTOCOL_VERSION;
        }
        else
        {
            #ifdef INJECT_FAULT
            int32_t fault = 0;
            fault = getFault(node_id, inc_frame->getChannelId(), INC_UP, INC_ASYNC);
            if (fault == INC_EXT_ERR_E2E_COUNTER)
            {
                const std::shared_ptr<E2eHandler> inject_E2E = getE2Ehandler(node_id, inc_frame->getChannelId(), INC_ASYNC);
                inject_E2E->injectFault(INC_UP);
            }

            if (fault == INC_EXT_ERR_E2E_CRC)
            {
                inc_frame->injectFault(fault);
            }

            #endif

            const IncFrameTypeT inc_frame_type = static_cast<IncFrameTypeT>(inc_frame->getIncType());
            switch (inc_frame_type)
            {
                case IncFrameTypeT::FRAME_TYPE_SINGLE_DATA:
                {
                    ret = checkFrameValidation(false, true, inc_frame, ch_id, msg_id);
                    if (ch_id == CHAN_ID_LOOPBACK_TEST)
                    {
                        INC_LOGI << "Get loopbacktest data";
                        if (IncMonitor::getInstance()->inDelayTest(node_id) && (inc_frame->getPayloadByte(0) == 0xaa))
                        {
                            // inner delay test and monitor, do not broadcast to APP
                            IncMonitor::getInstance()->endDelayTest(node_id);
                        }
                        else
                        {
                            _node_map[node_id]._map[ch_id]->recvData(node_id, inc_frame ,ret);
                        }
                    }
                    else if (ret != ERR_INVALID_CH_ID)
                    {
                        if (ch_id != CHAN_ID_INC_INTERNAL)
                        {
                            _node_map[node_id]._map[ch_id]->recvData(node_id, inc_frame ,ret);
                        }
                        else
                        {
                            //single data frame from EINC_INTERNAL channel, no need to broadcast
                            IncMonitor::getInstance()->recordEincLog(TARGET_NODE_MASTER_MCU,
                                                                inc_frame->getPayloadData(),
                                                                inc_frame->getPayloadSize());
                        }
                    }
                    else
                    {
                        INC_LOGE << "INVALID INC FRAME, reason : ERR_INVALID_CH_ID  FRAME_TYPE_SINGLE_DATA";
                    }
                    break;
                }
                case IncFrameTypeT::FRAME_TYPE_MULTI_DATA:
                {
                    ret = checkFrameValidation(false, true, inc_frame, ch_id, msg_id);
                    INC_LOGD << "FRAME_TYPE_MULTI_DATA checkFrameValidation : " << HexFormat(ret);
                    if(ret != ERR_INVALID_CH_ID)
                    {
                        //if handleMultiframePayload ok, return handle_ret. else use handle_multi_ret as return value
                        _node_map[node_id]._map[ch_id]->handleMultiframePayload(node_id, inc_frame, ret);
                    }
                    else
                    {
                        INC_LOGE << "INVALID INC FRAME, reason : ERR_INVALID_CH_ID FRAME_TYPE_MULTI_DATA";
                    }
                    break;
                }
                case IncFrameTypeT::FRAME_TYPE_HEART_BEAT:
                {
                    
                    ret = checkFrameValidation(false, false, inc_frame, ch_id, msg_id);
                    #ifdef INJECT_FAULT
                    if (fault == INC_EXT_ERR_LINK)
                    {
                        INC_LOGE << "Inject fault : " << INC_EXT_ERR_LINK << " Do not handle heartbeat";
                    }
                    else
                    {
                    #endif
                        _node_map[node_id]._heart_beat_unit.handleHeartbeatFrameData();
                    #ifdef INJECT_FAULT
                    }
                    #endif
                    
                    break;
                }
                default:
                {
                    INC_LOGE << "Async handleUplinkData, Invalid INC frame type = " << inc_frame->getIncType();
                    ret = ERR_INVALID_FRAME_TYPE;
                    break;
                }
            }
        }
    }
    
    if (ret != ERR_NONE)
    {
        INC_LOGE << "!!!Handle failed for received INC frame";
        IncLogUtil::getInstance().traceMsgData(data_buffer, data_size);

        IncMonitor::getInstance()->raiseError(node_id, msg_id, ch_id, ret);
        //count error uplink msg
        IncMonitor::getInstance()->countUpErrMsg(msg_id, node_id, ch_id);
    }
    else
    {
        IncMonitor::getInstance()->countUpMsg(msg_id, node_id, ch_id);
    }
}

void IncRouter::handleUplinkFrameSync(const uint8_t node_id, uint8_t *data_buffer, uint32_t data_size)
{
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0;
    int32_t ret = ERR_NONE;
    INC_LOGI << "Enter IncDataHandler::handleUplinkFrameSync";
    if (_node_map[node_id]._protocol_version == IncProtoVersion::V_UNKNOWN)
    {
        ret = ERR_LINK_NOT_SETUP;
    }
    else
    {
        const std::shared_ptr<IncFrameBase> inc_frame = createIncFrame(node_id, data_buffer, data_size, true);

        if (nullptr == inc_frame)
        {
            ret = ERR_PROTOCOL_VERSION;
        }
        else
        {
            const IncFrameTypeT inc_frame_type = static_cast<IncFrameTypeT>(inc_frame->getIncType());
            #ifdef INJECT_FAULT
            int32_t fault = 0;
            fault = getFault(node_id, inc_frame->getChannelId(), INC_UP, INC_SYNC);

            if (fault == INC_EXT_ERR_E2E_COUNTER)
            {
                const std::shared_ptr<E2eHandler> inject_E2E = getE2Ehandler(node_id, inc_frame->getChannelId(), INC_SYNC);
                inject_E2E->injectFault(INC_UP);
            }

            if (fault == INC_EXT_ERR_E2E_CRC)
            {
                inc_frame->injectFault(fault);
            }
            #endif

            switch (inc_frame_type)
            {
                case IncFrameTypeT::FRAME_TYPE_SINGLE_DATA:
                {
                    ret = checkFrameValidation(true, true, inc_frame, ch_id, msg_id);

                    if(ret != ERR_INVALID_CH_ID)
                    {
                        if (ch_id == CHAN_ID_LOOPBACK_TEST)
                        {
                            INC_LOGI << "Get loopbacktest data";
                            //In sync trans mode, there's no cyclic loopback test. The loopback msg can only be triggered by einctest.
                        }

                        //ignore frame with invalid channle ID
                        const uint8_t ack_result = IncErrorUtil::getInstance().intlToAckResult(ret);
                        replySyncAck(node_id, ch_id, inc_frame->getE2eCounter(), ack_result);

                        if(ch_id != CHAN_ID_INC_INTERNAL)
                        {
                            
                            _node_map[node_id]._map[ch_id]->recvData(node_id, inc_frame, ret);
                        }
                    }
                    break;
                }
                case IncFrameTypeT::FRAME_TYPE_ACK:
                {
                    ret = checkFrameValidation(true, false, inc_frame, ch_id, msg_id);
                    if (ERR_NONE == ret)
                    {
                        if (PAYLOAD_LEN_ACK_FRAME == inc_frame->getPayloadSize())
                        {
                            _node_map[node_id]._map[ch_id]->recvSyncAck(inc_frame->getPayloadByte(0), inc_frame->getPayloadByte(1), inc_frame->getPayloadByte(2));
                        }
                        else
                        {
                            INC_LOGE << "recv ACK with wrong payload length" << inc_frame->getPayloadSize();
                            ret = ERR_FRAME_LEN;
                        }
                    }
                    break;
                }
                default:
                {
                    INC_LOGE << "SYNC handleUplinkFrame, Invalid INC frame type = " << static_cast<int32_t>(inc_frame->getIncType());
                    ret = ERR_INVALID_FRAME_TYPE;
                    break;
                }
            }
        }
    }

    if (ret != ERR_NONE)
    {
        INC_LOGE << "!!!Handle failed for received INC frame SYNC";
        IncLogUtil::getInstance().traceMsgData(data_buffer, data_size);
        IncMonitor::getInstance()->raiseError(node_id, msg_id, ch_id, ret);
        //count error uplink msg
        IncMonitor::getInstance()->countUpErrMsg(msg_id, node_id, ch_id);
    }
    else
    {
        IncMonitor::getInstance()->countUpMsg(msg_id, node_id, ch_id);
    }
}

void IncRouter::replySyncAck(const uint8_t node_id, const uint8_t ch_id, const uint16_t counter, uint8_t result)
{
    const std::shared_ptr<IncFrameBase> inc_ack_frame = createIncFrame(node_id, ch_id, true);
    if (nullptr != inc_ack_frame)
    {
        const uint8_t payload[] = {static_cast<uint8_t>((counter & 0xff00) >> 8), static_cast<uint8_t>(counter & 0x00ff), result};
        INC_LOGD << "IncRouter::replySyncAck, ch_id : " << HexFormat(ch_id) << " counter = " << counter 
         << " payload : " << static_cast<int32_t>(payload[0]) << static_cast<int32_t>(payload[1]) << static_cast<int32_t>(payload[2]);

        /*PRQA S 3840 EOF #The size of the array is dynamic for this api and cannot be determined in advance.*/
        static_cast<void>(inc_ack_frame->fillPayload(ch_id, payload, 3, platform::inc::IncFrameTypeT::FRAME_TYPE_ACK));
        inc_ack_frame->printFrameData();
        const int32_t ret = _node_map[node_id]._map[ch_id]->sendData(_node_map[node_id]._ss_trx, inc_ack_frame);
        if (ret < 0)
        {
            INC_LOGE << "failed to send inc ACK frame " 
                                << "on channel " << HexFormat(ch_id);
        }
        else if(ret != static_cast<int32_t>(inc_ack_frame->getFrameSize()))
        {
            INC_LOGE << "Send ACK frame length is not expected "
                                << "on channel " << HexFormat(ch_id);
        }
        else
        {
            INC_LOGD << "Send ACK frame successful " 
                                << "on channel " << HexFormat(ch_id);
        }
    }
    else
    {
        INC_LOGE << "Create ACK frame failed on channel " << HexFormat(ch_id);
    }
}

int32_t IncRouter::handleDownlinkMsg(const uint8_t node_id, bool sync, const uint8_t ch_id, const uint8_t* data_buffer, uint32_t data_size)
{
    if (_node_map.find(node_id) == (_node_map.end())) {
        INC_LOGE << "handleDownlinkMsg invalid node id";
        return ERR_INVALID_NODE;
    }

    int32_t ret = ERR_NONE;
    if (_node_map[node_id]._protocol_version == IncProtoVersion::V_UNKNOWN)
    {
        INC_LOGE << "connection not setup, reject downlink data";
        ret = ERR_LINK_NOT_SETUP;
    }
    else
    {
        if(!checkChannel(ch_id))
        {
            INC_LOGE << "checkChannel failed, ch_id =" << HexFormat(ch_id);
            IncLogUtil::getInstance().traceMsgData(data_buffer, data_size);
            ret = ERR_INVALID_CH_ID;
        }
        else
        {
            const std::shared_ptr<IncFrameBase> incFrame = createIncFrame(node_id, ch_id, sync);
            if (nullptr == incFrame)
            {
                ret = ERR_CREATE_FRAME_FAILED;
            }
            else
            {
                #ifdef INJECT_FAULT
                int32_t fault = 0;
                fault = getFault(node_id, ch_id, INC_DOWN, sync);
                if (fault == INC_EXT_ERR_E2E_COUNTER)
                {
                    const std::shared_ptr<E2eHandler> inject_E2E = getE2Ehandler(node_id, ch_id, sync);
                    inject_E2E->injectFault(INC_DOWN);
                }
                #endif

                ret = incFrame->fillPayload(ch_id, data_buffer, data_size);

                if (ERR_NONE == ret)
                {
                    const std::shared_ptr<DataPassage> dataPassage = _node_map[node_id]._map[ch_id];
                    #ifdef INJECT_FAULT
                    if (fault == INC_EXT_ERR_E2E_CRC)
                    {
                        incFrame->injectFault(fault);
                    }
                    

                    if (fault == INC_EXT_ERR_TRX)
                    {
                        ret = ERR_SEND_FAIL;
                    }
                    else
                    #endif
                    {
                        if(sync)
                        {
                            ret = dataPassage->sendDataSync(_node_map[node_id]._ss_trx, incFrame);
                        }
                        else
                        {
                            ret = dataPassage->sendData(_node_map[node_id]._aa_trx, incFrame);
                        }
                    }

                    if (ret == static_cast<int32_t>(incFrame->getFrameSize()))
                    {
                        ret = data_size;
                    }
                    else if (ret < 0)
                    {
                        INC_LOGE << "failed to send inc frame on channel " << HexFormat(ch_id);
                        ret = ERR_SEND_FAIL;
                    }
                    else
                    {
                        INC_LOGE << "Sent length is not same as expected,"
                             << " on channel" << HexFormat(ch_id)
                             << ", size of the data sent" << ret
                             << ", expect length" << incFrame->getFrameSize();
                        ret = ERR_SEND_NOT_COMPLETE;
                    }
                }
                else
                {
                    ret = ERR_FILL_FRAME_FAILED;
                }
            }
        }
    }
    if (ret == static_cast<int32_t>(data_size))
    {
        IncMonitor::getInstance()->countDownMsg(data_buffer[0], node_id, ch_id);
    }
    else
    {
        IncMonitor::getInstance()->countDownErrMsg(data_buffer[0], node_id, ch_id);
        IncMonitor::getInstance()->raiseError(node_id, data_buffer[0], ch_id, ret);
    }

    return ret;
}

void IncRouter::initChannelDataPassageMap(DataPassageMap& map)
{
    for (auto& channel_id : INC_Supported_Channels)
    {
        const std::shared_ptr<DataPassage> dataPassage = std::make_shared<DataPassage>(channel_id);
        map[channel_id] = dataPassage;
    }
}

#ifdef INJECT_FAULT

void IncRouter::initFaultMap(const uint8_t node_id)
{
    for (auto& channel_id : INC_Supported_Channels)
    {
        // Down && Sync
        _fault_map[node_id][channel_id][INC_DOWN][INC_SYNC]   = 0;
        // Down && Async
        _fault_map[node_id][channel_id][INC_DOWN][INC_ASYNC]  = 0;
        // Up && Sync
        _fault_map[node_id][channel_id][INC_UP][INC_SYNC]     = 0;
        // Up && Async
        _fault_map[node_id][channel_id][INC_UP][INC_ASYNC]    = 0;
    }
}

void IncRouter::faultInject(uint8_t node_id, uint8_t ch_id, bool trans_direction, bool sync_status, int32_t fault)
{
    _fault_map[node_id][ch_id][trans_direction][sync_status] = fault;
}


int32_t IncRouter::getFault(uint8_t node_id, uint8_t ch_id, bool trans_direction, bool sync_status)
{
    int32_t fault = 0;
    fault = _fault_map[node_id][ch_id][trans_direction][sync_status];
    _fault_map[node_id][ch_id][trans_direction][sync_status] = 0;

    return -fault;
}

#endif

std::set<uint8_t> IncRouter::getNodeSet()
{
    return _node_set;
}

bool IncRouter::isValidNode(uint8_t node_id)
{
    if(_node_set.find(node_id) != _node_set.end())
    {
        return true;
    }
    else
    {
        return false;
    }
}

}
}
