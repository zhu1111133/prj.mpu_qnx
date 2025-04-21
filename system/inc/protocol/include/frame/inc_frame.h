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

#ifndef INC_FRAME_H
#define INC_FRAME_H

#include <chrono>
#include <thread>
#include <vector>
#include <array>
#include <functional>
#include <mutex>
#include <string>
#include <memory>
#include <cstring>
#include <map>

#include "error/error_code.h"
#include "log/logger.h"

///include e2e header
#include "E2E.h"
#include "E2E_P04.h"
#include "E2E_Prv_P04.h"

namespace platform {
namespace inc {

const std::string INC_FRAME_V00 = "00";
const std::string INC_FRAME_V10 = "10";

constexpr uint8_t E2E_PROFILE_P04 = 0x04;
constexpr uint8_t E2E_PROFILE_P07 = 0x07;

constexpr int32_t MAX_INC_FRAME_LEN = 4200;
constexpr int32_t MAX_INC_FRAME_V10_LEN = 1420;

/**
 * @brief Constants definition of INC Frame protocol version 00
 * 
 * V00 Frame format uses E2E profile 07
 */
constexpr uint32_t FRAME_LEN_MAX_PAYLOAD_V00 = 4096;

/// Length
constexpr uint32_t FRAME_LEN_E2E_CRC64_P07 = 8;
constexpr uint32_t FRAME_LEN_E2E_LEN_P07 = 4;
constexpr uint32_t FRAME_LEN_E2E_COUNTER_P07 = 4;
constexpr uint32_t FRAME_LEN_E2E_DATAID_P07 = 4;
constexpr uint32_t FRAME_LEN_E2E_HEAD_P07 = 20;
constexpr uint32_t FRAME_LEN_INC_TYPE_V00 = 1;
constexpr uint32_t FRAME_LEN_INC_CH_ID_V00 = 1;
constexpr uint32_t FRAME_LEN_INC_HEAD_V00  = (FRAME_LEN_INC_TYPE_V00 + FRAME_LEN_INC_CH_ID_V00);

//offset
constexpr uint32_t FRAME_OFFSET_E2E_CRC64_P07 = 0;
constexpr uint32_t FRAME_OFFSET_E2E_LEN_P07 = (FRAME_LEN_E2E_CRC64_P07);
constexpr uint32_t FRAME_OFFSET_E2E_COUNTER_P07 = (FRAME_OFFSET_E2E_LEN_P07 + FRAME_LEN_E2E_LEN_P07);
constexpr uint32_t FRAME_OFFSET_E2E_DATAID_P07 = (FRAME_OFFSET_E2E_COUNTER_P07 + FRAME_LEN_E2E_COUNTER_P07);
constexpr uint32_t FRAME_OFFSET_INC_TYPE_V00 = (FRAME_OFFSET_E2E_DATAID_P07 + FRAME_LEN_E2E_DATAID_P07);
constexpr uint32_t FRAME_OFFSET_INC_CH_ID_V00 = (FRAME_OFFSET_INC_TYPE_V00 + FRAME_LEN_INC_TYPE_V00);
constexpr uint32_t FRAME_OFFSET_PAYLOAD_V00 = (FRAME_OFFSET_INC_CH_ID_V00 + FRAME_LEN_INC_CH_ID_V00);

/**
 * @brief Constants definition of INC Frame protocol version 10
 * 
 * V10 Frame format uses E2E profile 04
 */
constexpr uint32_t FRAME_LEN_MAX_PAYLOAD = 1400;
constexpr uint32_t FRAME_LEN_MULTI_MAX_PAYLOAD_V10 = 4096; //suport max payload of 4K
constexpr uint32_t FRAME_LEN_MAX_SIZE_V10 = 1420;

//length
constexpr uint32_t FRAME_LEN_E2E_LEN_P04  = 2;
constexpr uint32_t FRAME_LEN_E2E_COUNTER_P04 = 2;
constexpr uint32_t FRAME_LEN_E2E_DATAID_P04 = 4;
constexpr uint32_t FRAME_LEN_E2E_CRC32_P04 = 4;

constexpr uint32_t FRAME_LEN_E2E_HEAD_P04 = 12;

constexpr uint32_t FRAME_LEN_INC_TYPE = 1;
constexpr uint32_t FRAME_LEN_INC_CH_ID = 1;
constexpr uint32_t FRAME_LEN_MULTI_FIELD = 3;
constexpr uint32_t FRAME_LEN_RESERVE = 3;
constexpr uint32_t FRAME_LEN_INC_HEAD = (FRAME_LEN_INC_TYPE + FRAME_LEN_INC_CH_ID + FRAME_LEN_MULTI_FIELD + FRAME_LEN_RESERVE);

//offset
constexpr uint32_t FRAME_OFFSET_E2E_LEN_P04 = (0);
constexpr uint32_t FRAME_OFFSET_E2E_LEN_HIGH_BYTE_P04 = FRAME_OFFSET_E2E_LEN_P04;
constexpr uint32_t FRAME_OFFSET_E2E_LEN_LOW_BYTE_P04 = FRAME_OFFSET_E2E_LEN_P04 + 1;
constexpr uint32_t FRAME_OFFSET_E2E_COUNTER_P04 = (FRAME_LEN_E2E_LEN_P04);
constexpr uint32_t FRAME_OFFSET_E2E_DATAID_P04 = (FRAME_OFFSET_E2E_COUNTER_P04 + FRAME_LEN_E2E_COUNTER_P04);
constexpr uint32_t FRAME_OFFSET_E2E_CRC32_P04  = (FRAME_OFFSET_E2E_DATAID_P04 + FRAME_LEN_E2E_DATAID_P04);

constexpr uint32_t FRAME_OFFSET_INC_TYPE = (FRAME_OFFSET_E2E_CRC32_P04 + FRAME_LEN_E2E_CRC32_P04);
constexpr uint32_t FRAME_OFFSET_INC_CH_ID = (FRAME_OFFSET_INC_TYPE + FRAME_LEN_INC_TYPE);

constexpr uint32_t FRAME_OFFSET_MULTI_TOTAL_NUM = (FRAME_OFFSET_INC_CH_ID + FRAME_LEN_INC_CH_ID);
constexpr uint32_t FRAME_OFFSET_MULTI_SUB_NUM = (FRAME_OFFSET_MULTI_TOTAL_NUM + 1);
constexpr uint32_t FRAME_OFFSET_MULTI_SIGN = (FRAME_OFFSET_MULTI_TOTAL_NUM + 2);
constexpr uint32_t FRAME_OFFSET_RESERVE = (FRAME_OFFSET_MULTI_TOTAL_NUM + FRAME_LEN_MULTI_FIELD);
constexpr uint32_t FRAME_OFFSET_PAYLOAD = (FRAME_OFFSET_RESERVE + FRAME_LEN_RESERVE);

// ACK
constexpr uint32_t PAYLOAD_LEN_ACK_FRAME = 3;
constexpr uint8_t  FRAME_V10_ACK_Length_HIGH_BYTE = 0x00;
constexpr uint8_t  FRAME_V10_ACK_Length_LOW_BYTE  = 0x17;

/**< Currently, multi-frame support up to 3 sub-frames, which sub-frame has a maximum length 1400*/
constexpr uint32_t FRAME_MULTI_NUM_LIMIT = 3;
constexpr int32_t SAME_FRAME = 0;
constexpr int32_t REPEAT_FRAME = -1;
constexpr int32_t INVALID_FRAME = -2;
constexpr int32_t DIFF_FRAME = 1;



// INC_FRAME_ERR
constexpr int32_t PAYLOAD_OVERFLOW = -1;
constexpr int32_t NO_FRAME_DATA = -2;

// INC_FRAME_V10_HANDSHAKE
constexpr uint32_t FRAME_V10_HANDSHAKE_SIZE = 27;
constexpr uint8_t  FRAME_V10_HANDSHAKE_Length_HIGH_BYTE = 0x00;
constexpr uint8_t  FRAME_V10_HANDSHAKE_Length_LOW_BYTE  = 0x1b;
constexpr uint8_t  FRAME_V10_HANDSHAKE_PAYLOAD[] = {"EINCV10"};
constexpr uint8_t  FRAME_V10_HANDSHAKE_PAYLOAD_SIZE = 7;

// INC_FRAME_V10_HEARTBEAT
constexpr uint32_t FRAME_V10_HEARTBEAT_SIZE = 4;

// INC_MULTI_TIMEOUT        unit:ms
constexpr uint32_t INC_MULTI_TIMEOUT = 200;

// E2eHandler Data id
constexpr uint32_t E2E_ASYNC_DATA_ID = 0xAA55AA55U;
constexpr uint32_t E2E_SYNC_DATA_ID  = 0xBB55BB55U;

// IncProtoVersion
enum class IncProtoVersion : int32_t{
    V_UNKNOWN,
    V00,
    V10,
};
/**
 * @brief Constant definition of INC Frame Type
 * 
 */
enum class IncFrameTypeT : uint8_t {
    FRAME_TYPE_UNKNOW = 0,
    FRAME_TYPE_HANDSHAKE,
    FRAME_TYPE_HEART_BEAT,
    FRAME_TYPE_LOOPBACK,
    FRAME_TYPE_SINGLE_DATA,
    FRAME_TYPE_MULTI_DATA,
    FRAME_TYPE_ACK,
    FRAME_TYPE_FLOW_CTRL,
};

/**
 * @brief Handler of E2E protection and checking
 * 
 * This class is used for
 * 1. Generating E2E head for INC frame to be sent, i.e. E2E protection
 * 2. Resolving E2E head for INC frame received, i.e. E2E checking
 * 
 * This class is used in class IncDataHandler as member object.
 * Each INC Channel has a correspoinding E2eHandler object.
 * Synchronization and Asynchronization services use their respective E2eHandler for one INC channel.
 */
class E2eHandler 
{
public:
    explicit E2eHandler(uint8_t chan_id, uint32_t data_id, bool need_crc = true);
    ~E2eHandler()=default;
    /**
     * @brief Change E2E check error to INC internal error
     * 
     * @param e2e_profile 0x04 - E2E profile 04  other - E2E profile 07
     * @param status E2E check error
     * @return int32_t INC internal error
     */
    int32_t e2eCheckErrToIntl(uint8_t e2e_profile, uint8_t status);
    int32_t generateE2EField(uint8_t *inc_frame, uint32_t frame_size, uint8_t e2e_profile);
    int32_t resolveE2EField(uint8_t *inc_frame, uint32_t frame_size, uint8_t e2e_profile);
    #ifdef INJECT_FAULT
    void    injectFault(bool trans_dir);
    #endif
    uint8_t getMultiFrameSign()
    {
        return _multi_frame_sign++;
    }
private:
    E2eHandler(const E2eHandler&);
    E2eHandler& operator=(const E2eHandler&)&;

    uint8_t _channel_id;
    E2E_P04ProtectStateType  _e2e_p04_protect_state;
    E2E_P04CheckStateType    _e2e_p04_check_state;
    E2E_P04ConfigType _e2e_p04_config;
    bool _crc;
    uint8_t _multi_frame_sign;
    bool _first_uplink_frame;
};

using GetE2EFunc = std::function<std::shared_ptr<E2eHandler>(uint8_t)>;

class IncFrameBase {
public:
    IncFrameBase(std::shared_ptr<E2eHandler> e2e_handler)
        : _payload_offset(0)
        , _E2E_Handler(e2e_handler)
        , _frame_data()
        , _payload_data()
    {
    }

    IncFrameBase(const uint8_t *msg_data, uint32_t msg_size, GetE2EFunc getE2EHandler)
        : _payload_offset(0)
        , _E2E_Handler(nullptr)
        , _frame_data()
        , _payload_data()
    {
        std::vector<uint8_t> INC_frame_data(msg_size, 0);
        std::copy(msg_data, msg_data + msg_size, INC_frame_data.begin());
        _frame_data.emplace_back(INC_frame_data);
        std::ignore = getE2EHandler(0);
    }

    virtual ~IncFrameBase() = default;

    // For fill payload
    virtual int32_t fillPayload(uint8_t ch_id, const uint8_t *msg_data, uint32_t msg_size, IncFrameTypeT type = platform::inc::IncFrameTypeT::FRAME_TYPE_UNKNOW) = 0;
    virtual int32_t fillPayload(const uint8_t *msg_data, uint32_t msg_size) = 0;

    // For get frame data
    virtual uint8_t getIncType() = 0;
    virtual uint8_t getChannelId() = 0;
    virtual uint8_t getMultiTotalNum() = 0;
    virtual uint8_t getMultiSubNum(size_t frame_idx = 0) = 0;
    virtual uint8_t getMultiSign(size_t frame_idx = 0) = 0;
    virtual uint8_t getPayloadByte(size_t payload_idx, size_t frame_idx = 0) = 0;
    // For Check uplink data's E2E Head
    virtual int32_t checkE2eHead() = 0;
    // For check uplink data's size, the goal is to reduce CPU resource consumption.
    virtual bool checkFrameData() = 0;
    // For check ACK message.
    virtual uint16_t getE2eCounter() = 0;
    // For send data to transceiver
    inline uint32_t getFrameSize() const
    {
        uint32_t frameSize = 0;
        for (const auto& i : _frame_data)
        {
            frameSize += static_cast<uint32_t>(i.size());
        }
        return frameSize;
    }

    static uint32_t getPayLoadOffset(IncProtoVersion version)
    {
        uint32_t payloadOffset = 0;
        switch (version)
        {
            case IncProtoVersion::V10 :
            {
                payloadOffset = FRAME_OFFSET_PAYLOAD;
                break;
            }
   
            default:
            {
                break;
            }
                
        }
        return payloadOffset;
    }

    virtual bool isFrameDataComplete() = 0;

    // For send data to transceiver
    inline const std::vector<std::vector<uint8_t>>& getFrameData() &
    {
        return _frame_data;
    }

    virtual uint8_t* getPayloadData() = 0;
    virtual uint32_t getPayloadSize() = 0;

    virtual int32_t checkSameFrame(std::shared_ptr<IncFrameBase>& ptr) = 0;
    virtual void mergeFrameData(std::shared_ptr<IncFrameBase>& ptr) = 0;
    virtual void printFrameData() = 0;
    #ifdef INJECT_FAULT
    virtual void injectFault(const int32_t fault) = 0;
    #endif

    size_t  _payload_offset;
    /*PRQA S 5003 EOF #The is false positive certcppcm-3.2.0:5003.*/
    std::shared_ptr<E2eHandler> _E2E_Handler;
    std::vector<std::vector<uint8_t>>  _frame_data;
    std::vector<uint8_t>  _payload_data;

private:
    IncFrameBase(const IncFrameBase&);
    IncFrameBase& operator=(const IncFrameBase&)&;
};

/**
 * @brief INC Frame V10
 * 
 * This class is used for constructing a INC V10 Frame data.
 * 
 * E2E Head Length: 12 Bytes
 * Frame Head: 5 Bytes
 * 
 * Format of INC Frame V10:
 * |  -------------- E2E Head -----------------   |   ------------  Frame Head -----------   | 
 * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
 * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
 * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
 */
class IncFrameV10 : public IncFrameBase {
public:
    IncFrameV10(std::shared_ptr<E2eHandler> e2e_handler);
    IncFrameV10(const uint8_t *msg_data, uint32_t msg_size, GetE2EFunc getE2EHandler);
    ~IncFrameV10() override = default;

    //downlink data
    int32_t fillPayload(uint8_t ch_id, const uint8_t *msg_data, uint32_t msg_size, IncFrameTypeT type = platform::inc::IncFrameTypeT::FRAME_TYPE_UNKNOW) override;
    /*
        This Interface use by handle uplink data.
        0 < msg_size < FRAME_LEN_MAX_PAYLOAD
    */
    int32_t fillPayload(const uint8_t *msg_data, uint32_t msg_size) override;

    //uplink data
    uint8_t getChannelId() override;
    uint8_t getIncType() override;
    uint8_t getMultiTotalNum() override;
    uint8_t getMultiSubNum(size_t frame_idx = 0) override;
    uint8_t getMultiSign(size_t frame_idx = 0) override;
    uint8_t getPayloadByte(size_t payload_idx, size_t frame_idx = 0) override;
    int32_t checkE2eHead() override;
    bool checkFrameData() override;
    uint16_t getE2eCounter() override;

    void printFrameData() override;
    int32_t checkSameFrame(std::shared_ptr<IncFrameBase>& ptr) override;
    void mergeFrameData(std::shared_ptr<IncFrameBase>& ptr) override;
    bool isFrameDataComplete() override;
    uint8_t* getPayloadData() override;
    uint32_t getPayloadSize() override;
    #ifdef INJECT_FAULT
    void injectFault(const int32_t fault) override;
    #endif

private:
    IncFrameV10(const IncFrameV10&);
    IncFrameV10& operator=(const IncFrameV10&)&;
};

}
}

#endif
