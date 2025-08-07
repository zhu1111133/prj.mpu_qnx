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

#ifndef __CAUTOSARE2EPROFILE1_H__
#define __CAUTOSARE2EPROFILE1_H__

#include "E2EProtectorBase.h"

namespace ipc {
namespace fdbus {

class e2e_buffer;

enum p01_data_id_mode
{
    E2E_P01_DATAID_BOTH,
    E2E_P01_DATAID_ALT,
    E2E_P01_DATAID_LOW,
    E2E_P01_DATAID_NIBBLE
};

struct profile1_config {
    profile1_config() = delete;

    profile1_config(uint16_t _data_id,
                   p01_data_id_mode _data_id_mode = E2E_P01_DATAID_BOTH,
                   uint16_t _data_length = 4 * 8,
                   uint16_t _crc_offset = 0,
                   uint16_t _counter_offset = 0x8,
                   uint16_t _data_id_nibble_offset = 12)

        : crc_offset_(_crc_offset), data_id_(_data_id),
          data_id_mode_(_data_id_mode), data_length_(_data_length),
          counter_offset_(_counter_offset),
          data_id_nibble_offset_(_data_id_nibble_offset),
          base_(0) {
    }
    profile1_config(const profile1_config &_config) = default;
    profile1_config &operator=(const profile1_config &_config) = default;

    // [SWS_E2E_00018]
    uint16_t crc_offset_;
    uint16_t data_id_;
    p01_data_id_mode data_id_mode_;
    uint16_t data_length_;
    uint16_t counter_offset_;
    uint16_t data_id_nibble_offset_;

    // SOME/IP base
    size_t base_;
};

class CAutoSARE2EProfile1 : public E2EProtectorBase
{
public:
    CAutoSARE2EProfile1(uint16_t data_id)
        : E2EProtectorBase()
        , mConfig(data_id)
    {}
    E2EResult check(const uint8_t *data, int32_t size, FdbMsgCode_t code,
                    CBaseEndpoint *endpoint, E2EMessageResult &msgResult);
    void protect(uint8_t *data, int32_t size, FdbMsgCode_t code, CBaseEndpoint *endpoint);
    int32_t getHeadSize();
    profile1_config &config()
    {
        return mConfig;
    }

private:
    profile1_config mConfig;

    uint8_t compute_crc(const e2e_buffer &_buffer);
    bool is_buffer_length_valid(const e2e_buffer &_buffer);
    void write_counter(e2e_buffer &_buffer);
    void write_data_id(e2e_buffer &_buffer);
    void write_crc(e2e_buffer &_buffer, uint8_t _computed_crc);
    void increment_counter(void);
};
}
}

#endif

