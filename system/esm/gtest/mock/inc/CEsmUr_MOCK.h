#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "CEsmUr.h"

//using namespace std;
using localEsm::ICEsmUr;  /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::urStatus;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */


class CEsmUrMock: public ICEsmUr
{

public:
    MOCK_METHOD2(processResp, void(uint32_t *, uint16_t));
    MOCK_METHOD1(handleTimeout, bool(uint16_t));
    MOCK_METHOD0(ReqBuildString, void());
    MOCK_METHOD0(ReqFwVersion, void());
    MOCK_METHOD0(GetFwVersion, std::string&());
    MOCK_METHOD0(GetUpdateState, urStatus());
    MOCK_METHOD1(triggerUr, void(const char *));
    //MOCK_METHOD0(handleUrTimeout, bool());
};
