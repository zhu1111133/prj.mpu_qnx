#ifndef _VHM_ALM_FDB_CLIENT_H_
#define _VHM_ALM_FDB_CLIENT_H_

#include <cstdint>
#include "fdbus/fdbus.h"

#include "gmock/gmock.h"

using namespace fdbsomeip;
using namespace ipc::fdbus;

namespace ipc {

namespace fdbus {

class VHM_Alm_FdbClient
{
    // MOCK_METHOD(void, launch, ());
    // MOCK_METHOD(bool, FF_updateAlmDtc, (const IDT_UpdateAlmDtcRecord &UpdateAlmDtcRecord));
    void launch(){};
    bool FF_updateAlmDtc(const IDT_UpdateAlmDtcRecord &UpdateAlmDtcRecord){return false;};

};

}   // fdbus

}   // ipc


#endif  // _VHM_ALM_FDB_CLIENT_H_