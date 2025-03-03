#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "CEsmNwMgr.h"

//using namespace std;
using localEsm::ICEsmNwMgr;  /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::eNwState;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class CEsmNwMgrMOCK: public ICEsmNwMgr
{
public:
    MOCK_METHOD0(threadNwStateMachine, bool());
    MOCK_METHOD1(listenLcmState, void(eNwState));
};