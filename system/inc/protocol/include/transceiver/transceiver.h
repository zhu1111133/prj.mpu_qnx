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

#ifndef INC_TRANSCEIVER_H_
#define INC_TRANSCEIVER_H_

#include <functional>
#include <mutex>
namespace platform {
namespace inc {

enum class INC_Type: uint8_t 
{
    INVALID = 0,
    UDP,
    IPC,
    TCP
};

// External function to convert enum class to string
inline std::string toString(INC_Type type)
{
    switch (type) 
    {
        case INC_Type::UDP:
        {
            return "UDP";
        }
        case INC_Type::IPC:
        {
            return "IPC";   
        }
        default:
        {
            return "INVALID";
        }
    }
}

enum class TransceiverType: uint8_t
{
    INVALID = 0,
    ASYNC,
    SYNC
};

// External function to convert enum class to string
inline std::string toString(TransceiverType type)
{
    switch (type)
    {
        case TransceiverType::ASYNC:
        {
            return "ASYNC";
        }
        case TransceiverType::SYNC:
        {
            return "SYNC";
        }
        default:
        {
            return "INVALID";
        }
    }
}

// uint8_t *data_buffer, uint32_t data_size, uint8_t& ch_id, uint8_t& msg_id
using TransRecvHandler = std::function<void (uint8_t, uint8_t*, uint32_t)>;

class IncTransceiver {
public:
    explicit IncTransceiver(uint8_t node_id, TransceiverType type, const std::string config, TransRecvHandler func = nullptr)
        :_id(node_id),
        _type(type),
        _config(config),
        _recv_handler(func),
        _mtx_send()
    {
    }
    virtual ~IncTransceiver() noexcept
    {
        _type = TransceiverType::INVALID;
        _config = std::move("");
        // _recv_handler need user manual free
    }
    virtual int32_t init() = 0;
    virtual void start() = 0;
    virtual int32_t parseConfigFile(const std::string configData) = 0;
    virtual int32_t sendData(uint8_t* data_buf, uint32_t data_size) = 0;
    virtual void recv() = 0;
    uint8_t _id;
    TransceiverType _type;
    std::string _config;
    TransRecvHandler _recv_handler;
    std::mutex _mtx_send;

private:
    IncTransceiver(const IncTransceiver&);
    IncTransceiver& operator=(const IncTransceiver&)&;
};

}
}

#endif
