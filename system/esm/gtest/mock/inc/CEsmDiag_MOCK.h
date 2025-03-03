#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "CEsmDiag.h"

//using namespace std;
using localEsm::ICEsmDiag;  /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class CEsmDiagMock: public ICEsmDiag
{
public:
    MOCK_METHOD2(processResp, void(uint32_t *, uint16_t));
    MOCK_METHOD1(triggerDiag, void(uint8_t *));
    MOCK_METHOD0(handleDiagTimeout, bool());
    MOCK_METHOD0(getSwitchATUTable, bool());
    MOCK_METHOD1(getSwitchMIBInfo, bool(uint8_t *));
    MOCK_METHOD0(ATUCfgLoadFailRepair, void(void));  
};