/*
 * Copyright (C) 2015   Jeremy Chen jeremyczhen@163.com
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __CAUTOSARE2EPROFILE4_H__
#define __CAUTOSARE2EPROFILE4_H__

#include "E2EProtectorBase.h"

namespace ipc {
namespace fdbus {

class e2e_buffer;

#define SOMEIP_E2E_PROFILE04_MAX_INSTANCE 0xffff

struct profile4_config {
    profile4_config() = delete;

    profile4_config(uint32_t _data_id, size_t _offset = 0,
            size_t _min_data_length = 1, size_t _max_data_length = 4084,
            uint16_t _max_delta_counter = 1)
        : data_id_(_data_id), offset_(_offset),
          min_data_length_(_min_data_length), max_data_length_(_max_data_length),
          max_delta_counter_(_max_delta_counter),
          base_(0) {
    }
    profile4_config(const profile4_config &_config) = default;
    profile4_config &operator=(const profile4_config &_config) = default;

    // [SWS_E2E_00334]
    uint32_t data_id_;
    size_t offset_; // This must be configured in bit but as a multiple of 8.
                    // As we must use it as an index, we do the math once at
                    // configuration time and use the correct data type here.
                    // Thus, this value is always the byte where the CRC starts.
    size_t min_data_length_;
    size_t max_data_length_;
    uint16_t max_delta_counter_;

    // SOME/IP base
    size_t base_;
};

class CAutoSARE2EProfile4 : public E2EProtectorBase
{
public:
    CAutoSARE2EProfile4() = delete;
    CAutoSARE2EProfile4(const CAutoSARE2EProfile4 &) = delete;
    CAutoSARE2EProfile4 &operator=(const CAutoSARE2EProfile4 &) = delete;
    CAutoSARE2EProfile4(uint32_t data_id);

    E2EResult check(const uint8_t *data, int32_t size, FdbMsgCode_t code,
                    CBaseEndpoint *endpoint, E2EMessageResult &msgResult);
    void protect(uint8_t *data, int32_t size, FdbMsgCode_t code, CBaseEndpoint *endpoint);
    int32_t getHeadSize();

    void configProtocol(int32_t offset, uint32_t base);
    virtual void reset(void);

private:
    uint32_t compute_crc(const e2e_buffer &_buffer);
    bool verify_input(const e2e_buffer &_buffer) const;
    bool verify_counter(uint16_t _received_counter, E2EMessageResult &msgResult);
    bool read_16(const e2e_buffer &_buffer, uint16_t &_data, size_t _index) const;
    bool read_32(const e2e_buffer &_buffer, uint32_t &_data, size_t _index) const;
    void write_16(e2e_buffer &_buffer, uint16_t _data, size_t _index);
    void write_32(e2e_buffer &_buffer, uint32_t _data, size_t _index);
    bool checkState(bool isOk);

protected:
    enum E2EState : uint8_t
    {
        E2E_STATE_NODATA = 0,
        E2E_STATE_INIT,
        E2E_STATE_VALID,
        E2E_STATE_INVALID,
        E2E_STATE_UNKNOWN
    };
    
    profile4_config mConfig;
    E2EState mState;
    uint8_t mStateValue;
    uint32_t mWindowSize;
};
}
}

#endif

