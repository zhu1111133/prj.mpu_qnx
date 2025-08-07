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

#ifndef __CSOMEIPMESSAGE_H__
#define __CSOMEIPMESSAGE_H__

#include <vector>
#include "CProtoMessage.h"
#include "CSOMEIPTypes.h"

namespace ipc {
namespace fdbus {

class CFdbMessage;
class CBaseConnection;
class CGenericSession;
struct CRxParams;
class CSOMEIPBaseSubscriptionEntry;
class CBaseWorker;
class CBaseEndpoint;
class CFdbBaseContext;
class CSOMEIPSDMessage;
class CSOMEIPHeader;
class tFdbIpV4;

class CSOMEIPMessage : public CProtoMessage
{
public:
    static const uint32_t mSIPPrefixSize = SOMEIP_PREFIX_LENGTH;
    static const uint32_t mHeadSize = SOMEIP_FULL_HEAD_LENGTH - CSOMEIPMessage::mSIPPrefixSize;

    CSOMEIPMessage(CFdbMessage *msg);
    bool buildMessage(CFdbMessage *msg, CBaseConnection *connection);
    CBaseConnection *prepareSubscription(CFdbMessage *msg, CFdbBaseObject *object);

    static uint32_t getTotalLength(const uint8_t *buffer)
    {
        const uint8_t *length_pos = buffer + SOMEIP_POS_TOTAL_LENGTH;
        return SOMEIP_BYTES_TO_LONG(length_pos);
    }
    static void buildSubscriptionMessage(CBaseEndpoint *endpoint,
                                         std::vector<SipEventGroupId_t> &event_group_tbl,
                                         CSOMEIPSDMessage &sd_msg,
                                         bool do_subscribe);
    static bool buildSubscriptionMessage(CBaseEndpoint *endpoint, CFdbMessage *msg);
    static void sendSubscriptionMessage(std::vector<CBaseEndpoint *> &endpoint_tbl,
                                              CGenericSession *session, bool do_subscribe = true);
    static bool sendSubscriptionAck(CGenericSession *session, const CRxParams &rx_params,
                                    std::vector<const CSOMEIPBaseSubscriptionEntry *> ack_nack_tbl,
                                    bool do_ack);
    static bool findInterfaceIp(const tFdbIpV4 &remote_ip, tFdbIpV4 &local_ip);
    static bool sendErrorCode(CGenericSession *session, CSOMEIPHeader &rx_head, int8_t ret_code);

};

}
}
#endif

