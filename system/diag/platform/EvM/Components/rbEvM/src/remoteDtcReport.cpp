#include "remoteDtcReport.h"
#include "evmDispacther.h"
#include "DiagUtilities.h"
#include "VHM_Alm_FdbClient.h"
#include "DiagLog.h"

using Diag::EvM::remoteDtcReport;

namespace Diag
{
namespace EvM
{
static VHM_Alm_FdbClient vhm_client;
}   // end of namespace EvM
}   // end of namespace Diag

remoteDtcReport::remoteDtcReport()
{
    std::ignore = evmDispacther::getInstance().registCallback(MASTER_MCU, REMOTE_DTC_REPORT,
        [this](const std::vector<uint8_t>& data, int32_t msg_status){      /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
            this->receiveMsg(data, msg_status);
        }
    );
    init();
}

void remoteDtcReport::init()    /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    vhm_client.launch();
}

remoteDtcReport& remoteDtcReport::getInstance()
{
    static remoteDtcReport sInstance;
    return sInstance;
}

void remoteDtcReport::receiveMsg(std::vector<uint8_t> data, int32_t msg_status) const
{
    IDT_UpdateAlmDtcRecord almDTCRecord;

    IDT_AlmDtcEventObj obj;
    
    DIAG_LOG_D << "msg status" << msg_status;
    
    if(data.size() >= 4)
    {
        for(uint8_t i = 0; i < data.size()/4; i++)      /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/
        {
            obj.DTE_almUnitId = 0x1800;
            obj.DTE_almDtcHighByte = data[4*i];
            obj.DTE_almDtcMiddleByte = data[4*i+1];
            obj.DTE_almDtcLowByte = data[4*i+2];
            obj.DTE_almDtcStatus = data[4*i+3];
            almDTCRecord.DTE_almDtcEventObjArray.Add(obj);
        }
    }
    else
    {
        DIAG_LOG_E << "data Error size is"<< data.size();
    }

    almDTCRecord.DTE_updateAlmDtcCallerId = 0x8C0A;

    // vhm_client wll nerver be null because it's a static varriable
    std::ignore = vhm_client.FF_updateAlmDtc(almDTCRecord);
}


