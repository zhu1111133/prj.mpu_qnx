#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "CNetif.h"
#include "EsmDefinition.h"

#include "CRMU_MOCK.h"


using ::testing::Return;
using ::testing::_;

using namespace std;
using localEsm::CNetif;
using localEsm::tBPFHdr;
using localEsm::ethhdr_t;

class CRMUMock;
class CNetif;

class CNetifTest : public ::testing::Test {

public:
CRMUMock rmuMock;
CNetif *netif_UT;

void SetUp() override {
    netif_UT = new CNetif();
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    delete netif_UT;
    cout << "TearDown runs after each case." << endl;
}
};

TEST_F(CNetifTest, TestregisterClient) {
    netif_UT->registerClient(nullptr);
}

TEST_F(CNetifTest, TestInit) {
    CNetif *netif_UT2;
    netif_UT2 = new CNetif();
    delete netif_UT2;
}

TEST_F(CNetifTest, TestsendData) {
    uint32_t len = 1;
    uint8_t test = 0; 
    netif_UT->mBpfd = -1;
    EXPECT_EQ(netif_UT->sendData(nullptr, len), ESM_SUCCESS);
    EXPECT_EQ(netif_UT->sendData(&test, len), ESM_SUCCESS);
    netif_UT->mBpfd = 0;
    EXPECT_EQ(netif_UT->sendData(&test, len), ESM_SUCCESS);
}

TEST_F(CNetifTest, TestthreadFuncNetifRx) {
    netif_UT->threadFuncNetifRx(nullptr);
    CNetif *netif_UT3;
    netif_UT3 = new CNetif();
    netif_UT3->mBpfBufLen = 10;
    netif_UT->threadFuncNetifRx(netif_UT3);
    netif_UT3->mBpfBufLen = 8;
    netif_UT->threadFuncNetifRx(netif_UT3);
    delete netif_UT3;
}

/*
TEST_F(CNetifTest, TestparseFrame) {
    netif_UT->registerClient(&rmuMock);
    tBPFHdr packet = {0};
    packet.bh_hdrlen = 0;
    netif_UT->parseFrame(&packet, 10);
    ethhdr_t buf = {0};
    buf.ethertype = APP_HTONS(RMU_ETHTYPE);
    static_cast<void>(memcpy(&packet, &buf, sizeof(ethhdr_t)));
    EXPECT_CALL(rmuMock, enqueueRxFrame(_,_)).Times(1);
    netif_UT->parseFrame(&packet, 10);
}
*/
