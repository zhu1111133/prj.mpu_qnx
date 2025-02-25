#ifndef _FDBUS_H_
#define _FDBUS_H_

#include <chrono>
#include <memory>
#include <mutex>
#include <thread>

#include "fdbusSomeIp.h"

#define FDB_CONTEXT ::ipc::fdbus::CBaseWorker::create()
const uint8_t FDB_WORKER_EXE_IN_PLACE = 0;
namespace ipc {

namespace fdbus{


class CBaseWorker
{
public:
    static CBaseWorker* create();
    static uint8_t destroy();

    uint8_t start(){return 0;}
    void start(uint8_t mode){
        // std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    }


private:
    static std::mutex mMtx;
    static CBaseWorker* mpInstance;
};

class CBaseLoopTimer
{
public:
    CBaseLoopTimer(uint32_t interval, bool once){};
    uint8_t attach(CBaseWorker* worker, bool attach){return 0;};
};

}   // fdbus
}   // ipc

#endif // _FDBUS_H_