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

#include <stddef.h>
#include "common_defs.h"

#ifndef __E2EPROTECTORBASE_H__
#define __E2EPROTECTORBASE_H__

namespace ipc {
namespace fdbus {

class CBaseEndpoint;

enum E2EResult : uint8_t
{
    E2E_OK,
    E2E_WRONG_CRC,
    E2E_ERROR
};

enum E2EMessageResult : uint8_t
{
    E2E_MSG_OK,
    E2E_MSG_ERROR,
    E2E_MSG_COUNTER_ERROR,
    E2E_MSG_LENGTH_ERROR,
    E2E_MSG_CRC_ERROR,
    E2E_MSG_COUNTER_DELTA_ERROR
};

class E2EProtectorBase
{
public:
    E2EProtectorBase()
        : mCounter(0)
        , mHasCounter(false)
    {}
    virtual ~E2EProtectorBase()
    {}
    virtual E2EResult check(const uint8_t *data, int32_t size, FdbMsgCode_t code, CBaseEndpoint *endpoint, E2EMessageResult &msgResult)
    {
        return E2E_OK;
    }
    virtual void protect(uint8_t *data, int32_t size, FdbMsgCode_t code, CBaseEndpoint *endpoint)
    {
    }
    virtual int32_t getHeadSize()
    {
        return 0;
    }
    virtual void configProtocol(int32_t offset, uint32_t base)
    {}

    virtual void increment_counter(void)
    {
        mCounter++;
    }

    virtual void reset(void) {
        mCounter = 0;
        mHasCounter = false;
    }

protected:
    uint32_t mCounter;
    bool mHasCounter;
};

}
}
#endif

