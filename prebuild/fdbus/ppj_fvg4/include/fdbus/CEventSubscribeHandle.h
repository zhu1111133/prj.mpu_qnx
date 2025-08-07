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

#ifndef __CEVENTSUBSCRIBEHANDLE_H__
#define __CEVENTSUBSCRIBEHANDLE_H__

#include <map>
#include <set>
#include <vector>
#include <string>
#include "common_defs.h"
#include <fdbus/CSOMEIPTypes.h>

namespace ipc {
namespace fdbus {
class CBaseConnection;
class CFdbMessage;

struct CSubscriptionInfo
{
    CBaseConnection *mConnection;
    FdbEndpointId_t mEpid;
    FdbObjectId_t mObjId;
    std::string mTopic;
};

typedef std::vector<CSubscriptionInfo> tFdbSubscripInfoTbl;
typedef std::map<FdbMsgCode_t, tFdbSubscripInfoTbl> tFdbSubscribeMsgTbl;
typedef std::set<CBaseConnection *> tSubscribedSessionSets;

class CEventSubscribeHandle
{
public:
    struct CSubscribeItem
    {
        uint32_t mFlag;
	uint64_t  mTTL;  //monotonic time, 0xFFFFFF considered valid until the next reboot
    };
    typedef std::map<std::string, CSubscribeItem> SubItemTable_t;
    typedef std::map<FdbObjectId_t, SubItemTable_t> ObjectTable_t;
    typedef std::map<FdbEndpointId_t, ObjectTable_t> EndpointTable_t;
    typedef std::map<CBaseConnection *, EndpointTable_t> ConnectionTable_t;
    typedef std::map<FdbMsgCode_t, ConnectionTable_t> SubscribeTable_t;

    void subscribe(CBaseConnection *connection, FdbMsgCode_t msg, FdbEndpointId_t epid,
                    FdbObjectId_t obj_id, const char *topic, int64_t ttl = SOMEIP_TTL_INFINATE);
    void unsubscribe(CBaseConnection *connection, FdbMsgCode_t msg, FdbEndpointId_t epid,
                    FdbObjectId_t obj_id, const char *topic);
    void unsubscribe(CBaseConnection *connection);
    void unsubscribe(FdbEndpointId_t epid, FdbObjectId_t obj_id);
    bool broadcast(CFdbMessage *msg, FdbMsgCode_t event);
    bool broadcast(CFdbMessage *msg, CBaseConnection *connection, FdbMsgCode_t event);
    void getSubscribeTable(ConnectionTable_t &sessions, tFdbSubscripInfoTbl &info_tbl);
    void getSubscribeTable(tFdbSubscribeMsgTbl &table);
    void getSubscribeTable(FdbMsgCode_t code, tFdbSubscripInfoTbl &info_tbl);
    void getSubscribeTable(FdbMsgCode_t code, CBaseConnection *connection,
                           tFdbSubscripInfoTbl &info_tbl);
    void getSubscribeTable(FdbMsgCode_t code, const char *topic,
                           tSubscribedSessionSets &session_tbl);
private:
    SubscribeTable_t mEventSubscribeTable;
    bool broadcastOneMsg(CBaseConnection *connection, CFdbMessage *msg);
};

}
}
#endif

