#include "fdbus.h"

namespace ipc {

namespace fdbus {

CBaseWorker* CBaseWorker::mpInstance = nullptr;
std::mutex CBaseWorker::mMtx;

CBaseWorker* CBaseWorker::create()
{
    if(nullptr == mpInstance)
    {
        std::cout << "CBaseWorker :: enter lock 1" << std::endl;
        std::unique_lock<std::mutex> lock(mMtx);
        if(nullptr == mpInstance)
        {
            mpInstance = new CBaseWorker();
        }
        std::cout << "CBaseWorker :: exit lock 1" << std::endl;
    }
    return mpInstance;
}

uint8_t CBaseWorker::destroy()
{
    if(mpInstance)
    {
        std::cout << "CBaseWorker :: enter lock 2" << std::endl;
        std::unique_lock<std::mutex> lock(mMtx);
        if(mpInstance)
        {
            delete mpInstance;
            mpInstance = nullptr;
        }
        std::cout << "CBaseWorker :: exit lock 2" << std::endl;
    }
    return 0;
}

}   // fdbus
}   // ipc