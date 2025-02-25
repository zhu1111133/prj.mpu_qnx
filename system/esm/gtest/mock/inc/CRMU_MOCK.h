#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "ICRMU.h"

using localEsm::ICRMU;  /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::SwitchRegInfo;  /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class CRMUMock: public ICRMU
{
public:
	~CRMUMock() override = default;
    MOCK_METHOD0(init, bool());
    MOCK_METHOD2(registerClient, void(void*, uint8_t));
    MOCK_METHOD0(getSwitchDevID, bool());
    MOCK_METHOD2(enqueueRxFrame, void(const uint8_t *, uint32_t));
    MOCK_METHOD6(sendRMURequest, uint8_t(uint8_t, uint16_t, uint8_t *, uint16_t, uint8_t, SwitchRegInfo*));
    MOCK_METHOD4(dumpATU, uint8_t(uint16_t, uint8_t, bool, uint64_t));
    MOCK_METHOD4(dumpMIBInfo, uint8_t(uint8_t, uint16_t, uint8_t, bool));
    MOCK_METHOD4(setRegCmd, uint32_t(uint8_t, uint8_t, uint8_t, uint16_t));
    MOCK_METHOD2(clearMapOnTimeout, bool(uint8_t, uint16_t));

    void initTest()
    {
        ON_CALL(*this, registerClient).WillByDefault([this](void*, uint8_t) {
            test();
        });
    }

private:
    void test() { return; };
};
