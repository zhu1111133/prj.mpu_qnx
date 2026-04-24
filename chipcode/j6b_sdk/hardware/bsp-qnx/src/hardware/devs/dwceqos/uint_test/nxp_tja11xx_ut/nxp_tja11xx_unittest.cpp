#include <gtest/gtest.h>

extern "C" {
#include "nxp_tja11xx_ut.h"
}

extern int g_phy_read_val;
extern int g_phy_write_called;
extern int phy_read_values[10];
extern int phy_read_idx;
extern int mock_copyout_ret;
extern int encprop;
extern int phy_write_value;
extern struct timeval fake_times[10];
extern int time_idx;

TEST(Tja11xxTest, Probe)
{
    device_t device= {0};
    int ret = tja11xxphy_probe(device);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_UNKNOWNMII)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_RGMII_EINVAL)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_RGMII, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = 0;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_RGMII)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_RGMII, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = RGMII_ABILITY;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_RGMII_ID_EINVAL)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_RGMII_ID, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;  

    phy_read_idx = 0;
    phy_read_values[2] = 0;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_RGMII_ID)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_RGMII_ID, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = RGMII_ID_ABILITY;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, CheckDelay_MINIDPS_Success)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_RGMII_ID, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = RGMII_ID_ABILITY;

    encprop = 1;

    int ret = tja11xxphy_attach(&phy_dev);
    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, CheckDelay_MAXIDPS_Success)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_RGMII_ID, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = RGMII_ID_ABILITY;

    encprop = 2300;

    int ret = tja11xxphy_attach(&phy_dev);
    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, GetDelay_Success)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_RGMII_ID, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;

    phy_read_idx = 0;
    phy_read_values[2] = RGMII_ID_ABILITY;

    encprop = 1800;

    tja11xxphy_c45_get_delays(&phy_sc);

    SUCCEED();
}

TEST(Tja11xxTest, Set_Delays)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;

    phy_read_idx = 0;
    phy_read_values[2] = RGMII_ID_ABILITY;

    tja11xxphy_c45_set_delays(&phy_sc);

    SUCCEED();
}

TEST(Tja11xxTest, Attach_1120_Path_MII_EINVAL)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_MII, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = 0;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_MII)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_MII, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = MII_ABILITY;
    
    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_REVMII_EINVAL)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_REVMII, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = 0;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_REVMII)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_REVMII, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = REVMII_ABILITY;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_RMII_EINVAL)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_RMII, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = 0;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_RMII)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_RMII, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = RMII_ABILITY;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_SGMII_EINVAL)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_SGMII, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = 0;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1120_Path_SGMII)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_SGMII, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1120;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    phy_read_idx = 0;
    phy_read_values[2] = SGMII_ABILITY;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1103_Path)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1103;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Attach_1103_Path_memMap)
{
    struct dwceqos_softc mac_sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_softc phy_sc = {0};

    struct fake_device mac_dev = {0};
    struct fake_device phy_dev = {0};

    mac_dev.softc = &mac_sc;
    phy_dev.softc = &phy_sc;

    phy_dev.parent = &mac_dev;

    phy_sc.mii_dev = (device_t)&phy_dev;
    phy_sc.mii_mpd_model = MII_MODEL_xxNXP_1103;
    phy_sc.phy_co = {0};
    phy_sc.phy_co.has_run = 0;

    int ret = tja11xxphy_attach(&phy_dev);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Service_PollStat)
{
    struct mii_softc sc = {0};
    struct mii_data mii = {0};

    int ret = tja11xxphy_service(&sc, &mii, MII_POLLSTAT);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Service_MediaChg)
{
    struct mii_softc sc = {0};
    struct mii_data mii = {0};

    int ret = tja11xxphy_service(&sc, &mii, MII_MEDIACHG);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Service_Tick_Normal)
{
    struct mii_softc sc = {0};
    struct mii_data mii = {0};

    int ret = tja11xxphy_service(&sc, &mii, MII_TICK);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Service_Tick_EJUSTRETURN)
{
    struct mii_softc sc = {0};
    sc.mii_mpd_model = 1;
    struct mii_data mii = {0};

    int ret = tja11xxphy_service(&sc, &mii, MII_TICK);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Status_LinkDown)
{
    struct mii_data mii = {0};
    struct mii_softc phy = {0};

    phy.mii_pdata = &mii;

    phy_read_idx = 0;
    phy_read_values[0] = 0;  // STAT1: link down

    tja11xxphy_status(&phy);

    EXPECT_EQ(mii.mii_media_active, IFM_NONE);
    EXPECT_EQ(mii.mii_media_status, 0);
}

TEST(Tja11xxTest, Status_ReadFail_Stat1)
{
    struct mii_data mii = {0};
    struct mii_softc phy = {0};

    phy.mii_pdata = &mii;

    phy_read_idx = 0;
    phy_read_values[0] = -1;

    tja11xxphy_status(&phy);

    EXPECT_EQ(mii.mii_media_active, IFM_NONE);
    EXPECT_EQ(mii.mii_media_status, 0);
}

TEST(Tja11xxTest, Status_ReadFail_Ctrl1)
{
    struct mii_data mii = {0};
    struct mii_softc phy = {0};

    phy.mii_pdata = &mii;

    phy_read_idx = 0;
    phy_read_values[0] = CL45_AN_STAT1_LSTATUS; // link up
    phy_read_values[1] = -1;                    // CTRL1 fail

    tja11xxphy_status(&phy);

    EXPECT_EQ(mii.mii_media_active, IFM_NONE);
    EXPECT_EQ(mii.mii_media_status, 0);
}

TEST(Tja11xxTest, Status_100M)
{
    struct mii_data mii = {0};
    struct mii_softc phy = {0};

    phy.mii_pdata = &mii;

    phy_read_idx = 0;
    phy_read_values[0] = CL45_AN_STAT1_LSTATUS;
    phy_read_values[1] = CL45_PMA_CTRL1_100;

    tja11xxphy_status(&phy);

    SUCCEED();
}

TEST(Tja11xxTest, Status_1000M)
{
    struct mii_data mii = {0};
    struct mii_softc phy = {0};

    phy.mii_pdata = &mii;

    phy_read_idx = 0;
    phy_read_values[0] = CL45_AN_STAT1_LSTATUS;
    phy_read_values[1] = CL45_PMA_CTRL1_1000;

    tja11xxphy_status(&phy);

    SUCCEED();
}

TEST(Tja11xxTest, Status_UnknownSpeed)
{
    struct mii_data mii = {0};
    struct mii_softc phy = {0};

    phy.mii_pdata = &mii;

    phy_read_idx = 0;
    phy_read_values[0] = CL45_AN_STAT1_LSTATUS;
    phy_read_values[1] = 0xFFFF;

    tja11xxphy_status(&phy);

    SUCCEED();
}


TEST(Tja11xxTest, ReturnENODEV_WhenNoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};

    mii.mii_phys.lh_first = NULL;
    sc.mii_softc = &mii;

    int ret = tja11xx_enable_test_mode(&sc, 1);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, EnableTestMode_1103_ValidCmd)
{
    struct mii_softc phy = {0};
    struct mii_data mii = {0};
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    mii.mii_phys.lh_first = &phy;
    sc.mii_softc = &mii;

    int ret = tja11xx_enable_test_mode(&sc, 3);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReturnEOPNOTSUPP_WhenCmdTooLarge)
{
    struct mii_softc phy = {0};
    struct mii_data mii = {0};
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    mii.mii_phys.lh_first = &phy;
    sc.mii_softc = &mii;

    int ret = tja11xx_enable_test_mode(&sc, 6);

    EXPECT_EQ(ret, EOPNOTSUPP);
}

TEST(Tja11xxTest, EnableTestMode_1120_Path)
{
    struct mii_softc phy = {0};
    struct mii_data mii = {0};
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};

    phy.mii_mpd_model = 999;

    mii.mii_phys.lh_first = &phy;
    sc.mii_softc = &mii;

    int ret = tja11xx_enable_test_mode(&sc, 2);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReturnENODEVInDisableTestMode_WhenNoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};

    mii.mii_phys.lh_first = NULL;
    sc.mii_softc = &mii;

    int ret = tja11xx_disable_test_mode(&sc);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, DisableTestMode_1103_ValidCmd)
{
    struct mii_softc phy = {0};
    struct mii_data mii = {0};
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    mii.mii_phys.lh_first = &phy;
    sc.mii_softc = &mii;

    int ret = tja11xx_disable_test_mode(&sc);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, DisableTestMode_1120_Path)
{
    struct mii_softc phy = {0};
    struct mii_data mii = {0};
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};

    phy.mii_mpd_model = 999;

    mii.mii_phys.lh_first = &phy;
    sc.mii_softc = &mii;

    int ret = tja11xx_disable_test_mode(&sc);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReadTestMode_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_read_test_mode(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, ReadTestMode_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_read_test_mode(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, ReadTestMode_1103_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;

    int ret = tja11xx_read_test_mode(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReadTestMode_999_Path)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = 999;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_read_test_mode(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReadTestMode_CopyoutFail)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 1;

    int ret = tja11xx_read_test_mode(&sc, &ifd);

    EXPECT_EQ(ret, EFAULT);
}

TEST(Tja11xxTest, ReadLinkStatus_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_get_link_status(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, ReadLinkStatus_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_get_link_status(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, ReadLinkStatus_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;

    int ret = tja11xx_get_link_status(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReadLinkStatus_CopyoutFail)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 1;

    int ret = tja11xx_get_link_status(&sc, &ifd);

    EXPECT_EQ(ret, EFAULT);
}

TEST(Tja11xxTest, ReadLinkLossCounter_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_get_link_losses_counter(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, ReadLinkLossCounter_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_get_link_losses_counter(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, ReadLinkLossCounter_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;

    int ret = tja11xx_get_link_losses_counter(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReadLinkLossCounter_CopyoutFail)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 1;

    int ret = tja11xx_get_link_losses_counter(&sc, &ifd);

    EXPECT_EQ(ret, EFAULT);
}

TEST(Tja11xxTest, ReadSQI_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_get_sqi(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, ReadSQI_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_get_sqi(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, ReadSQI_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;

    int ret = tja11xx_get_sqi(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReadSQI_CopyoutFail)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 1;

    int ret = tja11xx_get_sqi(&sc, &ifd);

    EXPECT_EQ(ret, EFAULT);
}

TEST(Tja11xxTest, ReadSQIWorst_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_get_sqi_worst(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, ReadSQIWorst_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_get_sqi_worst(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, ReadSQIWorst_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;

    int ret = tja11xx_get_sqi_worst(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReadSQIWorst_CopyoutFail)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 1;

    int ret = tja11xx_get_sqi_worst(&sc, &ifd);

    EXPECT_EQ(ret, EFAULT);
}

TEST(Tja11xxTest, SetMasterSlave_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_set_master_slave(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, SetMasterSlave_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_set_master_slave(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, SetMasterSlave_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;

    int ret = tja11xx_set_master_slave(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReadMasterSlave_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_read_master_slave(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, ReadMasterSlave_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_read_master_slave(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, ReadMasterSlave_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;

    int ret = tja11xx_read_master_slave(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReadMasterSlave_CopyoutFail)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 1;

    int ret = tja11xx_read_master_slave(&sc, &ifd);

    EXPECT_EQ(ret, EFAULT);
}

TEST(Tja11xxTest, ReadPolarity_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_read_polarity_detection(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, ReadPolarity_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_read_polarity_detection(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, ReadPolarity_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;

    int ret = tja11xx_read_polarity_detection(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ReadPolarity_CopyoutFail)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 1;

    int ret = tja11xx_read_polarity_detection(&sc, &ifd);

    EXPECT_EQ(ret, EFAULT);
}

TEST(Tja11xxTest, ActDeactPhy_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_activate_deactivate_phy(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, ActDeactPhy_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_activate_deactivate_phy(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, GetCableFault_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_get_cable_fault(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, GetCableFault_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_get_cable_fault(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, GetCableFault1103_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;
    phy_read_idx = 0;
    phy_read_values[4] = CABLE_TEST_VALID;

    int ret = tja11xx_get_cable_fault(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, GetCableFault1103_Timeout)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;
    phy_read_idx = 0;
    phy_read_values[4] = 0;

    int ret = tja11xx_get_cable_fault(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, GetCableFault1103_CopyoutFail)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 1;

    int ret = tja11xx_get_cable_fault(&sc, &ifd);

    EXPECT_EQ(ret, EFAULT);
}

TEST(Tja11xxTest, GetCableFault1120_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1120;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    phy_read_idx = 0;
    phy_read_values[10] = CABLE_TEST_TDR_VALID;

    mock_copyout_ret = 0;

    int ret = tja11xx_get_cable_fault(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, GetCableFault1120_Timeout)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1120;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    phy_read_idx = 0;
    phy_read_values[10] = 0;

    mock_copyout_ret = 0;

    int ret = tja11xx_get_cable_fault(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, GetCableFault1120_CopyoutFail)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1120;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 1;

    int ret = tja11xx_get_cable_fault(&sc, &ifd);

    EXPECT_EQ(ret, EFAULT);
}

TEST(Tja11xxTest, ActDeactPhy_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    phy_read_idx = 0;
    phy_read_values[0] = CABLE_TEST_TDR_VALID; 

    mock_copyout_ret = 0;

    int ret = tja11xx_activate_deactivate_phy(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Reset_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    int ret = tja11xx_reset(&sc);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, ResetVal_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    phy_read_idx = 0;
    phy_read_values[0] = -1; 

    int ret = tja11xx_reset(&sc);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ResetZero_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    phy_read_idx = 0;
    phy_read_values[0] = 1; 

    int ret = tja11xx_reset(&sc);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ResetTimeout_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    phy_read_idx = 0;
    phy_read_values[0] = DEVICE_CONTROL_RESET;

    time_idx = 0;
    fake_times[0] = (struct timeval){.tv_sec=0, .tv_usec=0};
    fake_times[1] = (struct timeval){.tv_sec=30000, .tv_usec=0};

    int ret = tja11xx_reset(&sc);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, Reset_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    phy_read_idx = 0;
    phy_read_values[0] = DEVICE_CONTROL_RESET;

    time_idx = 0;
    fake_times[0] = (struct timeval){.tv_sec=0, .tv_usec=0};
    fake_times[1] = (struct timeval){.tv_sec=0, .tv_usec=0};

    int ret = tja11xx_reset(&sc);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ActDeactPort_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_activate_deactivate_port(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, ActDeactPort_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_activate_deactivate_port(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, ActDeactPort_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    int cmd = 1;
    ifd.ifd_data = &cmd;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;

    int ret = tja11xx_activate_deactivate_port(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, GetCodeError_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_get_code_error_count(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, GetCodeError_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_get_code_error_count(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, GetCodeError_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(int);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;

    int ret = tja11xx_get_code_error_count(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, GetCodeError_CopyoutFail)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = sizeof(int);
    ifd.ifd_data = &out;

    mock_copyout_ret = 1;

    int ret = tja11xx_get_code_error_count(&sc, &ifd);

    EXPECT_EQ(ret, EFAULT);
}

TEST(Tja11xxTest, GetCrcError_NoPhy)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = NULL;

    ifd.ifd_len = sizeof(char);

    int ret = tja11xx_get_crc_error_count(&sc, &ifd);

    EXPECT_EQ(ret, ENODEV);
}

TEST(Tja11xxTest, GetCrcError_InvalidLen)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = 2;

    int ret = tja11xx_get_crc_error_count(&sc, &ifd);

    EXPECT_EQ(ret, ENOBUFS);
}

TEST(Tja11xxTest, GetCrcError_Success)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    phy.mii_mpd_model = MII_MODEL_xxNXP_1103;

    ifd.ifd_len = sizeof(int);
    ifd.ifd_data = &out;

    mock_copyout_ret = 0;

    int ret = tja11xx_get_crc_error_count(&sc, &ifd);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, GetCrcError_CopyoutFail)
{
    struct dwceqos_softc sc = {MII_CONTYPE_UNKNOWN, nullptr};
    struct mii_data mii = {0};
    struct mii_softc phy = {0};
    struct ifdrv ifd = {0};
    char out = 0;

    sc.mii_softc = &mii;
    mii.mii_phys.lh_first = &phy;

    ifd.ifd_len = sizeof(int);
    ifd.ifd_data = &out;

    mock_copyout_ret = 1;

    int ret = tja11xx_get_crc_error_count(&sc, &ifd);

    EXPECT_EQ(ret, EFAULT);
}

TEST(Tja11xxTest, SetBit_Success)
{
    struct mii_softc phy;

    phy_read_values[0] = -1;
    phy_read_idx = 0;

    int ret = phy_set_bits_mmd(&phy, 1, 2, 0x01);

    EXPECT_EQ(ret, -1);
}

TEST(Tja11xxTest, SetBitValue_Success)
{
    struct mii_softc phy;

    phy_read_values[0] = 0;
    phy_read_idx = 0;

    int ret = phy_set_bits_mmd(&phy, 1, 2, 0x00);

    EXPECT_EQ(ret, 0);
}

TEST(Tja11xxTest, ClearBit_Success)
{
    struct mii_softc phy;

    phy_write_value = -1;

    int ret = phy_clear_bits_mmd(&phy, 1, 2, 0x01);

    EXPECT_EQ(ret, -1);
}

TEST(Tja11xxTest, ClearBitValue_Success)
{
    struct mii_softc phy;

    phy_read_values[0] = -1;
    phy_read_idx = 0;

    int ret = phy_clear_bits_mmd(&phy, 1, 2, 0x01);

    EXPECT_EQ(ret, -1);
}