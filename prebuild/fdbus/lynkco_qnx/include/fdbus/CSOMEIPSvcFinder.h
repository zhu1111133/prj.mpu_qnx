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
#ifndef __CSOMEIPSVCFINDER_H__
#define __CSOMEIPSVCFINDER_H__

#include "common_defs.h"

namespace ipc {
namespace fdbus {

class CFdbBaseContext;
class CBaseEndpoint;

/*
 * State machine runner implementing the following state machines for each client:
 *  [PRS_SOMEIPSD_00435] dSOME/IP Service State Machine Client is described as
 *      follows:
 *      ...
 */
#define FDB_FINDER_STATE_NOT_REQUESTED  0
#define FDB_FINDER_STATE_SEARCHING      1
#define FDB_FINDER_STATE_REQUESTED      2
#define FDB_FINDER_STATE_MAIN           3

class CSOMEIPSvcFinder
{
public:
    CSOMEIPSvcFinder(CFdbBaseContext *context);
    void runState(int32_t interval);
    static void startFinder(CBaseEndpoint *endpoint);
    static void onSvcOfferred(CBaseEndpoint *endpoint, int32_t ttl);
    void stopFinder(CBaseEndpoint *endpoint);
    void stopAllServices();
    
protected:
    CFdbBaseContext *mContext;

    static void doStopFinder(CBaseEndpoint *endpoint);
    bool isSOMEIPClient(CBaseEndpoint *endpoint);
};

}
}
#endif


