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
#ifndef __CSOMEIPSVCOFFER_H__
#define __CSOMEIPSVCOFFER_H__

#include "common_defs.h"

namespace ipc {
namespace fdbus {

class CFdbBaseContext;
class CBaseEndpoint;

/*
 * State machine runner implementing the following state machines for each server:
 *  [PRS_SOMEIPSD_00434] dSOME/IP Service State Machine Server is described as
 *      follows:
 *      ...
 */
#define FDB_OFFER_STATE_NOT_READY       0
#define FDB_OFFER_STATE_REPETITIONS     1
#define FDB_OFFER_STATE_MAIN            2

class CSOMEIPSvcOffer
{
public:
    CSOMEIPSvcOffer(CFdbBaseContext *context);
    static void startOffer(CBaseEndpoint *endpoint);
    void runState(int32_t interval);
    void stopOffer(CBaseEndpoint *endpoint);
    void stopAllServices();
protected:
    CFdbBaseContext *mContext;
private:
    static void doStopOffer(CBaseEndpoint *endpoint);
    bool isSOMEIPServer(CBaseEndpoint *endpoint);
};

}
}
#endif

