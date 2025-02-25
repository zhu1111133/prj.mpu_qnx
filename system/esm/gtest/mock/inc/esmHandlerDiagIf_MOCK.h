#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "esmHandlerDiagIf.h"

//using namespace std;
using localEsm::esmHandlerDiagIf;  /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::EsmMcuComCmdId;  /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */


class esmHandlerDiagIfMock: public esmHandlerDiagIf
{
public:
    MOCK_METHOD3(GetReqPktHeader, void(uint16_t, uint16_t, uint8_t *));
    MOCK_METHOD2(SendMcuComPkt, void(uint8_t *, uint32_t));
    MOCK_METHOD0(WaitForMcuReplay, bool());
    MOCK_CONST_METHOD2(RcvMcuComReplyPkt, void(uint8_t * , int32_t *));
    MOCK_METHOD4(ReqDiagInfoFromMcu, bool(EsmMcuComCmdId, const vector_uint8_t&, uint8_t *, int32_t *));
    //MOCK_METHOD1(GetEqosPortPos, uint8_t(const vector_uint8_t&));
    MOCK_METHOD1(TickCycTimerThread, void *(void *));
    MOCK_METHOD0(TcpdumpManageCycTask, void());
    MOCK_METHOD0(NetworkMonitor, void());
};
