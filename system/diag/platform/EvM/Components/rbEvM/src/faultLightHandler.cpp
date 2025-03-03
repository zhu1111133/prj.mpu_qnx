#include "faultLightHandler.h"
#include "evmDispacther.h"
#include "DiagUtilities.h"
#include "ADCC_SensorInfo_FdbServer.h"
#include "DiagLog.h"

using Diag::EvM::faultLightHandler;
using Diag::EvM::VectorUint8;

namespace Diag
{
namespace EvM
{
static ADCC_SensorInfo_FdbServer adcc_server;

class CTaskTimer : public CBaseLoopTimer
{
public:
    CTaskTimer()
        : CBaseLoopTimer(200, true)
    {
    }

protected:
#ifndef UNIT_TEST
    void sendLightData(std::vector<uint8_t>& data)
    {
        IDT_ADAS_strt_SensorSt adccdata;
        adccdata.DTE_ADASSysSts = data[0];
        adccdata.DTE_FLCameraSysSts = data[1];
        adccdata.DTE_FLCameraCalSts = data[2];
        adccdata.DTE_FRCameraSysSts = data[3];
        adccdata.DTE_FRCameraCalSts = data[4];
        adccdata.DTE_RLCameraSysSts = data[5];
        adccdata.DTE_RLCameraCalSts = data[6];
        adccdata.DTE_RRCameraSysSts = data[7];
        adccdata.DTE_RRCameraCalSts = data[8];
        adccdata.DTE_RearCameraSysSts = data[9];
        adccdata.DTE_RearCameraCalSts = data[10];
        adccdata.DTE_FrontFarCameraSysSts = data[11];
        adccdata.DTE_FrontFarCameraCalSts = data[12];
        adccdata.DTE_FrontNearCameraSysSts = data[13];
        adccdata.DTE_FrontNearCameraCalSts = data[14];
        adccdata.DTE_MainLidarSysSts = data[15];
        adccdata.DTE_MainLidarCalSts = data[16];
        adccdata.DTE_FLLidarSysSts = data[17];
        adccdata.DTE_FLLidarCalSts = data[18];
        adccdata.DTE_FRLidarSysSts = data[19];
        adccdata.DTE_FRLidarCalSts = data[20];
        adccdata.DTE_SVSFrontCameraSysSts = data[21];
        adccdata.DTE_SVSLeftCameraSysSts = data[22];
        adccdata.DTE_SVSRightCameraSysSts = data[23];
        adccdata.DTE_SVSRearCameraSysSts = data[24];
        adccdata.DTE_SVSFrontCameraCalSts = data[25];
        adccdata.DTE_SVSLeftCameraCalSts = data[26];
        adccdata.DTE_SVSRightCameraCalSts = data[27];
        adccdata.DTE_SVSRearCameraCalSts = data[28];
        std::ignore = adcc_server.NtfSensorSt(adccdata);
    }

    void run()
    {
        static std::vector<uint8_t> dt_default(29,0x03);
        static uint8_t counter = 15u;

        if(faultLightHandler::getInstance().get() != dt_default)
        {
            sendLightData(faultLightHandler::getInstance().get());
            --counter;
            if(0 == counter)
            {
                faultLightHandler::getInstance().clear();
            }
        }
        else
        {
            counter = 15u;
            sendLightData(dt_default);
        }
    }
#endif
};

}   // end of namespace EvM
}   // end of namespace Diag

faultLightHandler::faultLightHandler()
: m_lightdata(29,0x03)
, mpThread(nullptr)
, mbStop(false)
{
    std::ignore = evmDispacther::getInstance().registCallback(MASTER_MCU, FAULT_LIGHT_STATUS_REPORT,
        [this](const std::vector<uint8_t>& data, int32_t msg_status){      /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
            this->receiveMsg(data, msg_status);
        }
    );
}

void faultLightHandler::run() const
{
    auto worker = CBaseWorker::create();
    adcc_server.launch();
    CTaskTimer publish_timer;
    std::ignore = publish_timer.attach(worker, true);
    std::ignore = worker->start();
    // CBaseWorker background_worker;
	// background_worker.start(FDB_WORKER_EXE_IN_PLACE);
    while(!mbStop)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    DIAG_LOG_D << "worker->start()";
}

faultLightHandler& faultLightHandler::getInstance()
{
    static faultLightHandler sInstance = faultLightHandler();
    return sInstance;
}

void faultLightHandler::receiveMsg(std::vector<uint8_t> data, int32_t msg_status)
{
    DIAG_LOG_D << "msg status" << msg_status;

    if(data.size() >= 29)
    {
        m_lightdata.assign(data.begin(),data.end());
    }
    else
    {
        DIAG_LOG_E << "data Error size is"<< data.size();
    }

}

VectorUint8& faultLightHandler::get()
{
    return m_lightdata;
}

void faultLightHandler::start()
{
    DIAG_LOG_D << "faultLightHandler start()";
    std::ignore = FDB_CONTEXT->start();
    if(nullptr == mpThread)
    {
        auto Runable = [this]()
        {
            std::ignore = pthread_setname_np(pthread_self(), "faultLightHandler");
            this->run();
        };
        mpThread = std::make_unique<std::thread>(Runable);
    }
}

void faultLightHandler::stop()
{
    DIAG_LOG_D << "faultLightHandler stop()";
    if((nullptr != mpThread)&& (false == mbStop))
    {
        mbStop = true;
        // pthread_cancel(mpThread->native_handle());
    }
}

void faultLightHandler::join() const
{
    if(nullptr != mpThread)
    {
        mpThread->join();
    }
    std::ignore = FDB_CONTEXT->destroy();
    DIAG_LOG_D << "faultLightHandler join()";
}

void faultLightHandler::clear()
{
    m_lightdata.assign(29,0x03);
}
