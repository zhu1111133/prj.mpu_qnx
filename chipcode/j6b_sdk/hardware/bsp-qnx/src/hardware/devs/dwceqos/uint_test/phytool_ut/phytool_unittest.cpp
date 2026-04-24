extern "C" {
#include "phytool_ut.h"
}

#include <gtest/gtest.h>
#include <cstring>

extern int g_last_mode;

uint64_t fake_if_get_counter(if_t ifp, ift_counter cnt)
{
    return 123;
}

TEST(PhytoolTest, ReturnsEFAULTWhenDataIsNull)
{
    struct ifnet ifp{};

    int ret = phytool_ioctl(&ifp, nullptr);

    EXPECT_EQ(ret, EFAULT);
}

TEST(PhytoolTest, ReturnsEINVALWhenNameMismatch)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth1");

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, EINVAL);
}

TEST(PhytoolTest, CallsTestMode1Correctly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE1;

    g_last_mode = -1;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(g_last_mode, 1);
}

TEST(PhytoolTest, CallsTestMode2Correctly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE2;

    g_last_mode = -1;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(g_last_mode, 2);
}

TEST(PhytoolTest, CallsTestMode4Correctly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE4;

    g_last_mode = -1;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(g_last_mode, 4);
}

TEST(PhytoolTest, CallsTestMode5Correctly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE5;

    g_last_mode = -1;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(g_last_mode, 5);
}

TEST(PhytoolTest, CallsExitTestModeCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_EXITTESTMODE;

    g_last_mode = -1;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsTestMode6Correctly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE6_1120;

    g_last_mode = -1;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(g_last_mode, 6);
}

TEST(PhytoolTest, CallsTestMode7Correctly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE7_1120;

    g_last_mode = -1;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(g_last_mode, 7);
}

TEST(PhytoolTest, CallsLinkStatusCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_LINKSTATUS;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsSQICorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_SQI;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsMasterSlaveCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_MASTER_SLAVE;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsActivatePhyCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_ACTIVATE_DEACTIVATE_PHY;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsResetCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_RESET;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsCableTestCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_CABLE_TEST;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsCRCErrorCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_CRC_ERROR_COUNT;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsActivePortCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_ACTIVATE_DEACTIVATE_PORT;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsLinkLossCounterCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_LINK_LOSSES_COUNT;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsCodeErrorCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_CODE_ERROR_COUNT;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsSQIWorstCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_SQI_WORST;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsReadTestModeCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_READ_TESTMODE;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsReadMasterSlaveCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_READ_MASTER_SLAVE;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsReadPolarityCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_READ_POLARITY_DETECTION;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsReadIpacketsCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");
    ifp.if_get_counter = fake_if_get_counter;

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_READ_IPACKETS;

    int data = 123;
    ifd.ifd_data = &data;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsReadIdroppacketsCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");
    ifp.if_get_counter = fake_if_get_counter;

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_READ_IDROPPACKETS;

    int data = 123;
    ifd.ifd_data = &data;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, 0);
}

TEST(PhytoolTest, CallsDefaultCorrectly)
{
    struct ifnet ifp{};
    strcpy(ifp.if_xname, "eth0");

    struct ifdrv ifd{};
    strcpy(ifd.ifd_name, "eth0");
    ifd.ifd_cmd = DWCEQOS_CMD_DEFAULT;

    int ret = phytool_ioctl(&ifp, (caddr_t)&ifd);

    EXPECT_EQ(ret, EOPNOTSUPP);
}