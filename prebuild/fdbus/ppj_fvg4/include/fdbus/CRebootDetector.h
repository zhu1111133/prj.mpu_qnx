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

#ifndef __CREBOOTDETECTOR_H__
#define __CREBOOTDETECTOR_H__

#include <fdbus/common_defs.h>

namespace ipc {
namespace fdbus {

class CRebootDetector
{
public:
    CRebootDetector()
        : mMsgSn(FDB_INVALID_SN)
        , mOldMsgSn(FDB_INVALID_SN)
        , mRebootFlag(true)
        , mOldRebootFlag(true)
    {}

    // only used at client side
    bool checkReboot(uint32_t new_msg_sn, bool new_reboot_flag)
    {
        if (!new_msg_sn)
        {
            return false;
        }

        uint32_t saved_msg_sn = mOldMsgSn;
        mOldMsgSn = new_msg_sn;
        bool saved_reboot_flag = mOldRebootFlag;
        mOldRebootFlag = new_reboot_flag;

        // [PRS_SOMEIPSD_00258]
        // if old.reboot==0 and new.reboot==1 then Reboot detected
        // OR
        // if old.reboot==1 and new.reboot==1 and old.session_id>=new.session_id then Reboot
        // detectedc (RS_SOMEIPSD_00006)
        if (!saved_reboot_flag && new_reboot_flag)
        {
            //printf("case 1 old reboot: %d, new reboot: %d\n", saved_reboot_flag, new_reboot_flag);
            return true;
        }
        if (saved_reboot_flag && new_reboot_flag && (saved_msg_sn >= new_msg_sn))
        {
            //printf("case 2 old reboot: %d, new reboot: %d, old sn: %d, new sn: %d\n",
            //    saved_reboot_flag, new_reboot_flag, saved_msg_sn, new_msg_sn);
            return true;
        }
        return false;
    }

    // only used at server side
    bool updateRebootFlag(uint32_t new_msg_sn)
    {
        if (!new_msg_sn)
        {
            return false;
        }

        uint32_t saved_msg_sn = mOldMsgSn;
        mOldMsgSn = new_msg_sn;

        // [PRS_SOMEIPSD_00255] dThe Reboot Flag of the SOME/IP-SD Header shall be set
        // to one for all messages after reboot until the Session-ID in the SOME/IP-Header wraps
        // around and thus starts with 1 again. After this wrap around the Reboot Flag is set to
        // 0.c(RS_SOMEIPSD_00006)
        if (new_msg_sn <= saved_msg_sn)
        {
            mRebootFlag = false;
        }
        return mRebootFlag;
    }

    // only used at server side
    uint32_t allocateMsgSn32()
    {
        auto sn = ++mMsgSn;
        if (sn == FDB_INVALID_SN)
        {
            sn = ++mMsgSn;
        }
        updateRebootFlag(sn);

        return sn;
    }

    uint16_t allocateMsgSn16()
    {
        auto sn = ++mMsgSn & 0xFFFF;
        if (sn == FDB_INVALID_SN)
        {
            sn = ++mMsgSn;
        }
        updateRebootFlag(sn);

        return (uint16_t)sn;
    }

    bool getRebootFlag() const
    {
        return mRebootFlag;
    }

private:
    uint32_t mMsgSn;
    uint32_t mOldMsgSn;
    bool mRebootFlag;
    bool mOldRebootFlag;
};

}
}
#endif

