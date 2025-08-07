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

#ifndef _CBASEWATCHDOG_H_
#define _CBASEWATCHDOG_H_

#include "common_defs.h"

namespace ipc {
namespace fdbus {

class CBaseWatchdog
{
public:
    CBaseWatchdog(int32_t interval = FDB_WATCHDOG_INTERVAL, int32_t retry_count = FDB_WATCHDOG_RETRIES)
        : mConfigRetryCount(retry_count)
        , mConfigInterval(interval)
        , mRunningRetryCount(0)
        , mRunningInterval(0)
        , mOldSn(FDB_INVALID_SN)
        , mIsMaster(true)
    {}

    virtual void start(bool is_master, int32_t interval = 0, int32_t retry_count = 0)
    {
        if (running())
        {
            return;
        }
        mIsMaster = is_master;
        if (interval)
        {
            mConfigInterval = interval;
        }
        if (retry_count)
        {
            mConfigRetryCount = retry_count;
        }
        mOldSn = FDB_INVALID_SN;
        reset();
    }

    virtual void stop()
    {
        mRunningRetryCount = 0;
        mRunningInterval = 0;
    }

    void feed(FdbMsgSn_t new_sn)
    {
        if (running())
        {
            if (new_sn != FDB_INVALID_SN)
            {
                auto old_sn = mOldSn;
                mOldSn = new_sn;
                if (new_sn < old_sn)
                {   // client resets: detected by server
                    onBark();
                }
            }
            reset();
        }
    }

    void run(int32_t interval)
    {
        if (!running())
        {
            return;
        }
        mRunningInterval -= interval;
        if (mRunningInterval > 0)
        {
            return;
        }
        
        mRunningInterval = mConfigInterval;
        if (--mRunningRetryCount <= 0)
        {
            reset();
            onBark();   // server resets: detected by client
        }
        else
        {
            if (mIsMaster)
            {
                onKick();
            }
        }
    }

    virtual bool running()
    {
        return mRunningRetryCount > 0;
    }

protected:
    int32_t mConfigRetryCount;
    int32_t mConfigInterval;
    int32_t mRunningRetryCount;
    int32_t mRunningInterval;

    virtual void reset()
    {
        mRunningRetryCount = mConfigRetryCount;
        mRunningInterval = mConfigInterval;
    }

    virtual void onBark()
    {}
    virtual void onKick()
    {}

private:
    FdbMsgSn_t mOldSn;
    bool mIsMaster;
};

}
}
#endif

