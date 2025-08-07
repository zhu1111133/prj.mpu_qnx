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

#ifndef __CFDBUSMESSAGE_H__
#define __CFDBUSMESSAGE_H__

#include "CProtoMessage.h"

namespace ipc {
namespace fdbus {

class CFdbMessage;
class CBaseConnection;
class CBaseEndpoint;

struct CFdbMsgPrefix
{
    CFdbMsgPrefix()
        : mTotalLength(0)
        , mHeadLength(0)
    {
    }

    CFdbMsgPrefix(uint32_t payload_length, uint32_t head_length)
        : mTotalLength(payload_length)
        , mHeadLength(head_length)
    {
    }

    void deserialize(const uint8_t *buffer)
    {
        mTotalLength = (buffer[0] << 0)  |
                       (buffer[1] << 8)  |
                       (buffer[2] << 16) |
                       (buffer[3] << 24);

        mHeadLength = (buffer[4] << 0)  |
                      (buffer[5] << 8)  |
                      (buffer[6] << 16) |
                      (buffer[7] << 24);
    }

    CFdbMsgPrefix(const uint8_t *buffer)
    {
        deserialize(buffer);
    }

    void serialize(uint8_t *buffer)
    {
        buffer[0] = (uint8_t)((mTotalLength >> 0) & 0xff);
        buffer[1] = (uint8_t)((mTotalLength >> 8) & 0xff);
        buffer[2] = (uint8_t)((mTotalLength >> 16) & 0xff);
        buffer[3] = (uint8_t)((mTotalLength >> 24) & 0xff);

        buffer[4] = (uint8_t)((mHeadLength >> 0) & 0xff);
        buffer[5] = (uint8_t)((mHeadLength >> 8) & 0xff);
        buffer[6] = (uint8_t)((mHeadLength >> 16) & 0xff);
        buffer[7] = (uint8_t)((mHeadLength >> 24) & 0xff);
    }
    uint32_t mTotalLength;
    uint32_t mHeadLength;
};

class CFDBusMessage : public CProtoMessage
{
public:
    static const int32_t mFdbPrefixSize = sizeof(CFdbMsgPrefix);

    CFDBusMessage(CFdbMessage *msg);
    bool buildMessage(CFdbMessage *msg, CBaseConnection *connection);
    CBaseConnection *prepareSubscription(CFdbMessage *msg, CFdbBaseObject *object);
private:
    bool serializeEventTbl(CFdbBaseObject *object, CFdbMessage *msg);
};

}
}
#endif
