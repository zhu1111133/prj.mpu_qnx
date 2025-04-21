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
#include <vector>
#include <set>

#include "config/inc_config.h"
#include "frame/inc_frame.h"
#include "log/logger.h"


namespace platform 
{
namespace inc
{

//Definition of class E2eHandler
E2eHandler::E2eHandler(uint8_t chan_id , uint32_t data_id, bool need_crc)
    : _channel_id(chan_id)
    , _e2e_p04_protect_state{0}
    , _e2e_p04_check_state{platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_OK, 0}
    , _e2e_p04_config{}
    , _crc(need_crc)
    , _multi_frame_sign(0)
    , _first_uplink_frame(true)
{
    //profile 04 E2E
    _e2e_p04_config.DataID = data_id;
    _e2e_p04_config.Offset = 0 * 8;
    _e2e_p04_config.MinDataLength = (FRAME_LEN_E2E_HEAD_P04 + FRAME_LEN_INC_HEAD) * 8;
    _e2e_p04_config.MaxDataLength = (FRAME_LEN_E2E_HEAD_P04 + FRAME_LEN_INC_HEAD + FRAME_LEN_MAX_PAYLOAD) * 8;
    _e2e_p04_config.MaxDeltaCounter = 2;

    static_cast<void>(E2E_P04ProtectInit(&_e2e_p04_protect_state));
    static_cast<void>(E2E_P04CheckInit(&_e2e_p04_check_state));
}

/*PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212*/
int32_t E2eHandler::e2eCheckErrToIntl(uint8_t e2e_profile, uint8_t status)
{
    int32_t intl_err = ERR_NONE;

    if(e2e_profile == E2E_PROFILE_P04)
    {
        switch(static_cast<platform::inc::E2E_P04CheckStatusType>(status))
        {
        case platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_ERROR:
        {
            INC_LOGE << "E2E check Wrong crc, data id or length, status =" << static_cast<int32_t>(status);
            intl_err = ERR_E2E_CHECK_CRC;
            break;
        }
            
        case platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_REPEATED:
        case platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_OKSOMELOST:
        case platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_WRONGSEQUENCE:
        {
            INC_LOGE << "E2E check Wrong counter, status =" << static_cast<int32_t>(status);
            intl_err = ERR_E2E_CHECK_COUNTER;
            break;
        }

        case platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_NONEWDATA:
        {
            INC_LOGE << "E2E check null data ptr, which shall not happen, status =" << static_cast<int32_t>(status);
            intl_err = ERR_E2E_CHECK;
            break;
        }
        default:
        {
            break;
        }
        }
    }

    return intl_err;
}

int32_t E2eHandler::generateE2EField(uint8_t *inc_frame, uint32_t frame_size, uint8_t e2e_profile)
{
    int32_t ret = ERR_NONE;

    if(e2e_profile == E2E_PROFILE_P04)
    {
        if(_crc)
        {
            ret = E2E_P04Protect(&_e2e_p04_config, &_e2e_p04_protect_state, inc_frame, static_cast<uint16_t>(frame_size));
        }
        else
        {
            ret = E2E_P04ProtectNoCRC(&_e2e_p04_config, &_e2e_p04_protect_state, inc_frame, static_cast<uint16_t>(frame_size));
        }
    }
    else
    {
        INC_LOGE << "generateE2EField Not supported E2E profile" << static_cast<int32_t>(e2e_profile);
        ret = ERR_INVALID_PARAM;
    }

    if(ret != static_cast<int32_t>(E2E_E_OK))
    {
        INC_LOGE << "E2E_Protect failed, ret type = " << ret;
    }

    return ret;
}

int32_t E2eHandler::resolveE2EField(uint8_t *inc_frame, uint32_t frame_size, uint8_t e2e_profile)
{
    int32_t ret = ERR_NONE;
    uint8_t check_status = static_cast<uint8_t>(platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_OK);

    if(e2e_profile == E2E_PROFILE_P04)
    {
        if(_crc)
        {
            ret = E2E_P04Check(&_e2e_p04_config, &_e2e_p04_check_state, inc_frame, static_cast<uint16_t>(frame_size));
            check_status = static_cast<uint8_t>(_e2e_p04_check_state.Status);
        }
        else
        {
            ret = E2E_P04CheckNoCRC(&_e2e_p04_config, &_e2e_p04_check_state, inc_frame, static_cast<uint16_t>(frame_size));
            check_status = static_cast<uint8_t>(_e2e_p04_check_state.Status);
        }
    }
    else
    {
        INC_LOGE << "resolveE2EField, Not supported profile =" << static_cast<int32_t>(e2e_profile);
        ret = ERR_INVALID_PARAM;
    }

    if(ret != static_cast<int32_t>(E2E_E_OK) || check_status != static_cast<uint8_t>(platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_OK))
    {
        INC_LOGE << "E2E_Check failed, ret type = " << ret << " check_status : " << static_cast<int32_t>(check_status);
        if (static_cast<platform::inc::E2E_P04CheckStatusType>(check_status) != platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_OK)
        {
            ret = e2eCheckErrToIntl(e2e_profile, check_status);
            if ((ret == ERR_E2E_CHECK_COUNTER) && _first_uplink_frame)
            {
                _first_uplink_frame = false;
                INC_LOGI << "This is the first uplink frame of channel " << HexFormat(_channel_id)
                    << " ignore this e2e counter error";
                ret = ERR_NONE;
            }
        }
    }

    return ret;
}

#ifdef INJECT_FAULT
void E2eHandler::injectFault(bool trans_dir)
{
    if(trans_dir == INC_DOWN)
    {
        // INC_DOWN
        _e2e_p04_protect_state.Counter ++;
    }
    else
    {
        // INC_UP
        _e2e_p04_check_state.Counter ++;
    }
}
#endif


//Definition of IncFrameV10
IncFrameV10::IncFrameV10(std::shared_ptr<E2eHandler> e2e_handler)
    : IncFrameBase(e2e_handler)
{
    _payload_offset = FRAME_OFFSET_PAYLOAD;
}

IncFrameV10::IncFrameV10(const uint8_t *msg_data, uint32_t msg_size, GetE2EFunc getE2EHandler)
    : IncFrameBase(msg_data, msg_size, getE2EHandler)
{
    _payload_offset = FRAME_OFFSET_PAYLOAD;
    _E2E_Handler = getE2EHandler(IncFrameV10::getChannelId());
}

int32_t IncFrameV10::fillPayload(uint8_t ch_id, const uint8_t *msg_data, uint32_t msg_size, IncFrameTypeT type)
{
    int32_t ret = ERR_NONE;
    if (type == platform::inc::IncFrameTypeT::FRAME_TYPE_UNKNOW)
    {
        if (msg_size > FRAME_LEN_MAX_PAYLOAD)
        {
            type = platform::inc::IncFrameTypeT::FRAME_TYPE_MULTI_DATA;
        }
        else
        {
            type = platform::inc::IncFrameTypeT::FRAME_TYPE_SINGLE_DATA;
        }

    }
    switch (type)
    {
    case platform::inc::IncFrameTypeT::FRAME_TYPE_SINGLE_DATA:
    {
        if (msg_size > FRAME_LEN_MAX_PAYLOAD)
        {
            ret = ERR_MSG_OVERSIZE;
            break;
        }

        std::vector<uint8_t> INC_frame_data(_payload_offset + msg_size, 0);
        /*
            * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
            * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
            * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
            * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
            *                                                                                                              *
        */
        std::copy(msg_data, msg_data + msg_size, INC_frame_data.begin() + _payload_offset);

        /*
            * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
            * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
            * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
            * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
            *                                                    *       *       *         *        *         *
        */
        INC_frame_data[FRAME_OFFSET_INC_TYPE]  = static_cast<uint8_t>(type);
        INC_frame_data[FRAME_OFFSET_INC_CH_ID] = ch_id;
        INC_frame_data[FRAME_OFFSET_MULTI_TOTAL_NUM] = 1;
        INC_frame_data[FRAME_OFFSET_MULTI_SUB_NUM] = 0;


        /*
        * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
        * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
        * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
        * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
        *       *          *           *            *
        */
        /*PRQA S 4117 EOF #The is false positive.*/
        uint8_t* dataPtr = INC_frame_data.data();
        ret = _E2E_Handler->generateE2EField(dataPtr, static_cast<uint32_t>(INC_frame_data.size()), E2E_PROFILE_P04);
        _frame_data.emplace_back(INC_frame_data);
        break;
    }
    case platform::inc::IncFrameTypeT::FRAME_TYPE_MULTI_DATA:
    {
        if (msg_size > FRAME_LEN_MULTI_MAX_PAYLOAD_V10)
        {
            ret = ERR_MSG_OVERSIZE;
            break;
        }
        const uint8_t num_Packages = static_cast<uint8_t>((msg_size + FRAME_LEN_MAX_PAYLOAD - 1) / FRAME_LEN_MAX_PAYLOAD);
        // INC_LOGD << "FRAME_TYPE_MULTI_DATA msg_size : " << msg_size << " num_Packages : " << num_Packages;
        const uint8_t frameSign = _E2E_Handler->getMultiFrameSign();
        for (uint8_t i = 0; i < num_Packages; i++)
        {
            size_t payload_size = 0;
            uint32_t offset = 0;
            if (i < (num_Packages - 1))
            {
                payload_size = FRAME_LEN_MAX_PAYLOAD;
            }
            else
            {
                payload_size = msg_size - (i * FRAME_LEN_MAX_PAYLOAD);
            }
            std::vector<uint8_t> INC_frame_data(_payload_offset + payload_size, 0);
            offset = i * FRAME_LEN_MAX_PAYLOAD;
            /*
            * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
            * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
            * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
            * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
            *                                                                                                              *
            */
            std::copy(msg_data + offset, msg_data + offset + payload_size, INC_frame_data.begin() + _payload_offset);
            /*
            * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
            * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
            * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
            * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
            *                                                    *       *       *         *        *         *
            */
            INC_frame_data[FRAME_OFFSET_INC_TYPE]  = static_cast<uint8_t>(type);
            INC_frame_data[FRAME_OFFSET_INC_CH_ID] = ch_id;
            INC_frame_data[FRAME_OFFSET_MULTI_TOTAL_NUM] = num_Packages;
            INC_frame_data[FRAME_OFFSET_MULTI_SUB_NUM] = i;
            // The 'Sign' should ideally correspond one-to-one with the 'Channel'.
            INC_frame_data[FRAME_OFFSET_MULTI_SIGN] = frameSign;
            /*
            * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
            * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
            * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
            * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
            *       *          *           *            *
            */
            
            uint8_t* dataPtr = INC_frame_data.data();
            ret = _E2E_Handler->generateE2EField(dataPtr, static_cast<uint32_t>(INC_frame_data.size()), E2E_PROFILE_P04);
            if(ret != ERR_NONE)
            {
                break;
            }
            else
            {
                _frame_data.emplace_back(INC_frame_data);
            }
        }
        break;
    }
    case platform::inc::IncFrameTypeT::FRAME_TYPE_HANDSHAKE:
    {
        std::vector<uint8_t> INC_frame_data(FRAME_V10_HANDSHAKE_SIZE, 0);
        /*
            * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
            * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
            * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
            * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
            *                                                                                                              *
        */
        /*PRQA S 3840 EOF #The is Risk-Free.*/
        std::copy(FRAME_V10_HANDSHAKE_PAYLOAD, FRAME_V10_HANDSHAKE_PAYLOAD + FRAME_V10_HANDSHAKE_PAYLOAD_SIZE, INC_frame_data.begin() + _payload_offset);

        /*
            * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
            * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
            * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
            * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
            *                                                    *       *       *         *        *         *
        */
        INC_frame_data[FRAME_OFFSET_INC_TYPE]  = static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_HANDSHAKE);
        INC_frame_data[FRAME_OFFSET_INC_CH_ID] = CHAN_ID_INC_INTERNAL;
        INC_frame_data[FRAME_OFFSET_MULTI_TOTAL_NUM] = 1;
        INC_frame_data[FRAME_OFFSET_MULTI_SUB_NUM] = 0;

        // For handshake only fill E2E Length.
        /*
        * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
        * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
        * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
        * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
        *       *
        */
        INC_frame_data[FRAME_OFFSET_E2E_LEN_HIGH_BYTE_P04] = FRAME_V10_HANDSHAKE_Length_HIGH_BYTE;
        INC_frame_data[FRAME_OFFSET_E2E_LEN_LOW_BYTE_P04] = FRAME_V10_HANDSHAKE_Length_LOW_BYTE;
        _frame_data.emplace_back(INC_frame_data);
        break;
    }
    case platform::inc::IncFrameTypeT::FRAME_TYPE_HEART_BEAT:
    {
        std::vector<uint8_t> INC_frame_data(_payload_offset + FRAME_V10_HEARTBEAT_SIZE, 0);
        /*
            * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
            * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
            * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
            * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
            *                                                                                                              *
        */
        std::copy(msg_data, msg_data + msg_size, INC_frame_data.begin() + _payload_offset);

        /*
            * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
            * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
            * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
            * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
            *                                                    *       *       *         *        *         *
        */
        INC_frame_data[FRAME_OFFSET_INC_TYPE]  = static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_HEART_BEAT);
        INC_frame_data[FRAME_OFFSET_INC_CH_ID] = ch_id;
        INC_frame_data[FRAME_OFFSET_MULTI_TOTAL_NUM] = 1;
        INC_frame_data[FRAME_OFFSET_MULTI_SUB_NUM] = 0;

        /*
        * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
        * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
        * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
        * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
        *       *          *           *            *
        */
        uint8_t* dataPtr = INC_frame_data.data();
        ret = _E2E_Handler->generateE2EField(dataPtr, static_cast<uint32_t>(INC_frame_data.size()), E2E_PROFILE_P04);
        _frame_data.emplace_back(INC_frame_data);
        break;
    }
    case platform::inc::IncFrameTypeT::FRAME_TYPE_ACK:
    {
        std::vector<uint8_t> INC_frame_data(_payload_offset + PAYLOAD_LEN_ACK_FRAME, 0);
        /*

            * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
            * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
            * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
            * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
            *                                                                                                              *
        */
        std::copy(msg_data, msg_data + msg_size, INC_frame_data.begin() + _payload_offset);

        /*
            * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
            * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
            * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
            * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
            *                                                    *       *       *         *        *         *
        */
        INC_frame_data[FRAME_OFFSET_INC_TYPE]  = static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_ACK);
        INC_frame_data[FRAME_OFFSET_INC_CH_ID] = ch_id;
        INC_frame_data[FRAME_OFFSET_MULTI_TOTAL_NUM] = 1;
        INC_frame_data[FRAME_OFFSET_MULTI_SUB_NUM] = 0;

        // For FRAME_TYPE_ACK only fill E2E Length field.
        /*
        * |  -------------- E2E Head -----------------   |   -------------- INC Head -----------------------   |    Payload       |
        * |E2E Length|E2E Counter| E2E Data ID| E2E CRC  | Type |Channel|  Total  |  Sub    | Sign  | Reserved |    Payload       |
        * |          |           |            |          |      |   ID  |Frame Num|Frame Num|       |
        * |--- 2B ---|--- 2B --- | --- 4B --- | -- 4B -- |- 1B -| - 1B -| - 1B -  |  - 1B - | - 1B -| -- 3B -- | -- 0B ~ 1400B -- |
        *       *
        */
        INC_frame_data[FRAME_OFFSET_E2E_LEN_HIGH_BYTE_P04] = FRAME_V10_ACK_Length_HIGH_BYTE;
        INC_frame_data[FRAME_OFFSET_E2E_LEN_LOW_BYTE_P04] =  FRAME_V10_ACK_Length_LOW_BYTE;
        _frame_data.emplace_back(INC_frame_data);
        break;
    }
    default:
    {
        ret = ERR_INVALID_PARAM;
        INC_LOGE << "Unsupported Frame type : " << static_cast<int32_t>(type);
        break;
    }

    }
    return ret;
}

int32_t IncFrameV10::fillPayload(const uint8_t *msg_data, uint32_t msg_size)
{
    int32_t ret = ERR_NONE;
    if (msg_size > FRAME_LEN_MAX_PAYLOAD)
    {
        ret = ERR_MSG_OVERSIZE;
    }
    else
    {
        std::vector<uint8_t> INC_frame_data(msg_size, 0);
        std::copy(msg_data, msg_data + msg_size, INC_frame_data.begin());
        _frame_data.emplace_back(INC_frame_data);
    }
    return ret;
}

uint8_t IncFrameV10::getChannelId()
{
    return _frame_data[0][FRAME_OFFSET_INC_CH_ID];
    // err = ERR_NONE;
    // if (_frame_data.size() > 0)
    // {
    //     return _frame_data[0][FRAME_OFFSET_INC_CH_ID];
    // }
    // else
    // {
    //     INC_LOGE << "getChannelId failed, ret type = " << err << ", plz fillPayload data before call this Func";
    //     err = NO_FRAME_DATA;
    //     return 0;
    // }
}

uint8_t IncFrameV10::getIncType()
{
    if (_frame_data.size() > 0)
    {
        return _frame_data[0][FRAME_OFFSET_INC_TYPE];
    }
    else
    {
        INC_LOGE << "getIncType failed, plz fillPayload data before call this Func";
        return static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_UNKNOW);
    }
}

uint8_t IncFrameV10::getMultiTotalNum()
{
    return _frame_data[0][FRAME_OFFSET_MULTI_TOTAL_NUM];
    // err = ERR_NONE;
    // if (_frame_data.size() > 0)
    // {
    //     return _frame_data[0][FRAME_OFFSET_MULTI_TOTAL_NUM];
    // }
    // else
    // {
    //     INC_LOGE << "getMultiTotalNum failed, ret type = " << err << ", plz fillPayload data before call this Func";
    //     err = NO_FRAME_DATA;
    //     return 0;
    // }

}

uint8_t IncFrameV10::getMultiSubNum(size_t frame_idx)
{
    return _frame_data[frame_idx][FRAME_OFFSET_MULTI_SUB_NUM];
    // err = ERR_NONE;
    // if ((_frame_data.size() > 0) && (_frame_data.size() > frame_idx))
    // {
    //     return _frame_data[frame_idx][FRAME_OFFSET_MULTI_SUB_NUM];
    // }
    // else
    // {
    //     INC_LOGE << "getMultiSubNum failed, ret type = " << err << ", plz fillPayload data before call this Func";
    //     err = NO_FRAME_DATA;
    //     return 0;
    // }
}

uint8_t IncFrameV10::getMultiSign(size_t frame_idx)
{
    return _frame_data[frame_idx][FRAME_OFFSET_MULTI_SIGN];
    // err = ERR_NONE;
    // if ((_frame_data.size() > 0) && (_frame_data.size() > frame_idx))
    // {
    //     return _frame_data[frame_idx][FRAME_OFFSET_MULTI_SIGN];
    // }
    // else
    // {
    //     INC_LOGE << "getMultiSign failed, ret type = " << err << ", plz fillPayload data before call this Func";
    //     err = NO_FRAME_DATA;
    //     return 0;
    // }
}

uint8_t IncFrameV10::getPayloadByte(size_t payload_idx, size_t frame_idx)
{
    return _frame_data[frame_idx][_payload_offset + payload_idx];

    // err = ERR_NONE;
    // size_t frame_size = getFrameSize();
    // if (payload_idx < frame_size)
    // {
    //     size_t frame_idx = (payload_idx + FRAME_LEN_MAX_PAYLOAD - 1) / FRAME_LEN_MAX_PAYLOAD;
    //     return _frame_data[frame_idx][payload_idx - (frame_idx*FRAME_LEN_MAX_PAYLOAD)];
    // }
    // else
    // {
    //     err = NO_FRAME_DATA;
    //     INC_LOGE << "getMultiSign failed, ret type = " << err << ", plz fillPayload data before call this Func";
    //     return 0;
    // }
}

int32_t IncFrameV10::checkE2eHead()
{
    int32_t ret = ERR_NONE;
    if (nullptr != _E2E_Handler)
    {
        ret = _E2E_Handler->resolveE2EField(_frame_data[0].data(), static_cast<uint32_t>(_frame_data[0].size()), E2E_PROFILE_P04);
    }
    else
    {
        ret = ERR_INVALID_HANDLE;
        INC_LOGE << "_E2E_Handler is nullptr";
    }
    return ret;
}

bool IncFrameV10::checkFrameData()
{
    /*PRQA S 3135 EOF #This is Risk-free.*/
    uint32_t total_len = static_cast<uint32_t> ( ((_frame_data[0][FRAME_OFFSET_E2E_LEN_P04] << 8)   & 0xff00) |
                                                ((_frame_data[0][FRAME_OFFSET_E2E_LEN_P04 + 1] << 0) & 0x00ff));

    if(total_len != getFrameSize())
    {
        INC_LOGE << "Recv EINC frame with wrong len field with value " << total_len
                                 << ", while bytes recved is " << getFrameSize();
        return false;
    }
    else
    {
        return true;
    }
}

uint16_t IncFrameV10::getE2eCounter()
{
    return static_cast<uint16_t>((_frame_data[0][FRAME_OFFSET_E2E_COUNTER_P04] << 8 & 0xff00) | _frame_data[0][FRAME_OFFSET_E2E_COUNTER_P04 + 1]);
}

void IncFrameV10::printFrameData()
{
    INC_LOGD << "IncFrameV10 frame size = " << getFrameSize();
    for(auto frame : _frame_data)
    {
        std::string data_str;
        char byte_str[4] = {'\0'};
        for(size_t i = 0; i < frame.size(); i ++)
        {
            /*PRQA S 3840 EOF #The is Risk-Free.*/
            static_cast<void>(sprintf(byte_str, "%02x ", frame[i]));
            data_str += byte_str;
        }
        INC_LOGD << "Frame size = " << frame.size() << "fame_data = " << data_str;
    }
}

int32_t IncFrameV10::checkSameFrame(std::shared_ptr<IncFrameBase>& ptr)
{
    int32_t ret = DIFF_FRAME;
    if ((ptr->getMultiTotalNum() == getMultiTotalNum()) && (ptr->getMultiSign() == getMultiSign()))
    {
        std::set<uint8_t> subNumSet;
        for (size_t i = 0; i < _frame_data.size(); i++)
        {
            const uint8_t subNum = getMultiSubNum(i);
            subNumSet.insert(subNum);
        }

        if (subNumSet.find(ptr->getMultiSubNum()) != subNumSet.end())
        {
            ret = REPEAT_FRAME;
        }
        else
        {
            ret = SAME_FRAME;
        }

    }
    else
    {
        ret = DIFF_FRAME;
    }
    return ret;
}

void IncFrameV10::mergeFrameData(std::shared_ptr<IncFrameBase>& ptr)
{
    for (auto frame : ptr->_frame_data)
    {
        _frame_data.emplace_back(frame);
    }
}

bool IncFrameV10::isFrameDataComplete()
{
    if (_frame_data.size() == getMultiTotalNum())
    {
        return true;
    }
    else
    {
        return false;
    }
}

uint8_t* IncFrameV10::getPayloadData()
{
    _payload_data.resize(getPayloadSize());
    for(auto frame : _frame_data)
    {
        std::copy(frame.begin() + FRAME_OFFSET_PAYLOAD, frame.end() , _payload_data.begin() + (frame[FRAME_OFFSET_MULTI_SUB_NUM] * FRAME_LEN_MAX_PAYLOAD));
    }

    return _payload_data.data();
}

uint32_t IncFrameV10::getPayloadSize()
{
    return getFrameSize() - (static_cast<uint32_t>(_frame_data.size()) * FRAME_OFFSET_PAYLOAD);
}

#ifdef INJECT_FAULT
void IncFrameV10::injectFault(const int32_t fault)
{
    if(INC_EXT_ERR_E2E_CRC == fault)
    {
        _frame_data[0][FRAME_OFFSET_E2E_CRC32_P04] ++;
    }
    else
    {
        INC_LOGE << " UnSupport fault, fault id : " << fault;
    }

}
#endif


}
}
