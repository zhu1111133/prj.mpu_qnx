#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "ICNetif.h"

using localEsm::ICNetif;  /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICRMU;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class CNetifMock: public ICNetif
{
public:
    MOCK_METHOD2(sendData, int(uint8_t *, uint32_t));
    MOCK_METHOD1(registerClient, void(ICRMU *));
};