#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <sys/socket.h>
#include <sys/time.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>
#include "esmLog.h"
#include "EsmShellCmd.h"

#include <iostream>


using ::testing::Return;
using ::testing::_;

using namespace std;
using localEsm::esmShellCmdPing;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class EsmShellCmdTest : public ::testing::Test {

public:
esmShellCmdPing esmShellCmd_UT;

void SetUp() override {
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    cout << "TearDown runs after each case." << endl;
}
};

TEST_F(EsmShellCmdTest, TestesmShellCmdPing) {
    for (int i = 0; i < 9; i++)
    {
        EXPECT_EQ(esmShellCmd_UT.EsmShell_ping("10.43.0.47"), -1);
    }

    EXPECT_EQ(esmShellCmd_UT.EsmShell_ping("10.43.0.147"), 0);
    EXPECT_EQ(esmShellCmd_UT.EsmShell_ping("10.43.0.147"), -1);
}

TEST_F(EsmShellCmdTest, TestIcmpPingRspUnpack) {
    uint8_t data[256];
    memset(data, 1, sizeof(uint8_t)*256);
    EXPECT_EQ(esmShellCmd_UT.IcmpPingRspUnpack((char *)&data, 100), -1);
}

TEST_F(EsmShellCmdTest, TestIcmpPingReqPack) {
    char *pkg_buffer = new char[ICMP_BUF_SIZE]();
    EXPECT_NE(esmShellCmd_UT.IcmpPingReqPack((void *)pkg_buffer, nullptr, 100), 0);

    EXPECT_NE(esmShellCmd_UT.IcmpPingReqPack((void *)pkg_buffer, (const void *)pkg_buffer, 500), 0);
}

TEST_F(EsmShellCmdTest, TestIcmpGetChecksum) {
    unsigned short data = 1;
    EXPECT_NE(esmShellCmd_UT.IcmpGetChecksum(&data, 1), 0);
}
