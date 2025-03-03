#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "CEsmEfuse.h"

//using namespace std;
using localEsm::ICEsmEfuse;  /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class CEsmEfuseMock: public ICEsmEfuse
{
public:
    MOCK_METHOD2(processResp, void(uint32_t *, uint16_t));
    MOCK_METHOD0(ReqFWeHSMState, void());
    MOCK_CONST_METHOD0(GetEfuseStatus, uint8_t());
};
