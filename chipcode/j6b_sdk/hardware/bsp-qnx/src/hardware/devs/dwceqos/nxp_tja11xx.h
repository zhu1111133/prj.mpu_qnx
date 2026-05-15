#include <sys/cdefs.h>
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/kernel.h>
#include <sys/socket.h>
#include <sys/errno.h>
#include <sys/module.h>
#include <sys/bus.h>
#include <sys/bus_dma.h>  

#include <stdlib.h>
#include <unistd.h>

#include <net/if.h>
#include <net/if_media.h>

// #include <dev/mii/mii.h>
// #include <dev/mii/miivar.h>
// #include <if_dwceqosvar.h>

#include "miibus_if.h"
#include "miidevs.h"
#include "dwceqos_pinctrl.h"
#include "diaglib.h"

#include "mii.h"
#include "miivar.h"
#include "if_dwceqosvar.h"

#ifndef BIT
#define BIT(n) (1U << (n))
#endif
#define div_u64(x, y)           ((x) / (y))

#define XDOMAIN_B_Rserved   0x41B00000  /* size 0x01 */

#define	MII_OUI_xxNXP				0x006037
#define	MII_MODEL_xxNXP_1103	0x1
#define	MII_STR_xxNXP_1103	"NXP 1103 100M PHY"
#define	MII_MODEL_xxNXP_1120	0x3
#define	MII_STR_xxNXP_1120	"NXP 1120 1000M PHY"


#define VEND1_DEVICE_CONTROL		0x0040
#define DEVICE_CONTROL_RESET		BIT(15)
#define DEVICE_CONTROL_CONFIG_GLOBAL_EN	BIT(14)
#define DEVICE_CONTROL_CONFIG_ALL_EN	BIT(13)

#define PMA_TEST_CONTROL_REG  0x0836
#define PMA_TEST_CONTROL_REG_1120 0x904

#define VEND1_ABILITIES			0xAFC4
#define RGMII_ID_ABILITY		BIT(15)
#define RGMII_ABILITY			BIT(14)
#define RMII_ABILITY			BIT(10)
#define REVMII_ABILITY			BIT(9)
#define MII_ABILITY			BIT(8)
#define SGMII_ABILITY			BIT(0)

#define VEND1_MII_BASIC_CONFIG		0xAFC6
#define MII_BASIC_CONFIG_REV		BIT(4)
#define MII_BASIC_CONFIG_SGMII		0x9
#define MII_BASIC_CONFIG_RGMII		0x7
#define MII_BASIC_CONFIG_RMII		0x5
#define MII_BASIC_CONFIG_MII		0x4

#define VEND1_RXID			0xAFCC
#define VEND1_TXID			0xAFCD
#define ID_ENABLE			BIT(15)

#define VEND1_PORT_CONTROL		0x8040
#define PORT_CONTROL_EN			BIT(14)

#define VEND1_PHY_CONTROL		0x8100
#define PHY_CONFIG_EN			BIT(14)
#define PHY_START_OP			BIT(0)

#define VEND1_PORT_INFRA_CONTROL	0xAC00
#define PORT_INFRA_CONTROL_EN		BIT(14)

#define PHY_STATUS_REG		0x8102
#define PHY_LINK_LOSSES		0x8353

#define IGNAL_QUALITY_REG   0x8320

#define CABLE_TEST_REG   0x8330
#define CABLE_TEST_EN    BIT(15)
#define CABLE_TEST_START BIT(14)
#define CABLE_TEST_VALID BIT(13)

#define CABLE_TEST_TDR_CONTROL   0x8360
#define CABLE_TEST_TDR_EN    BIT(15)
#define CABLE_TEST_TDR_START BIT(14)
#define CABLE_TEST_TDR_LINK_TEST BIT(12)

#define CABLE_TEST_TDR_STATUS   0x8361
#define CABLE_TEST_TDR_VALID    BIT(15)

#define WAVELET_CONFIG_REG 0x8367
#define LOG2_T1 BIT(3)

#define PMA_CONTROL_REG   0x834

#define PORT_FUNC_ENABLE   0x8048

#define PORT_CONFIG_REG   0x101

#define R_BAD_FRAME_CNT_REG   0xA8D2

#define R_SYMBOL_ERROR_COUNTER   0x8350

#define VEND1_PHY_CONFIG		0x8108
#define PHY_CONFIG_AUTO			BIT(0)

#define VEND1_SYMBOL_ERROR_COUNTER	0x8350
#define VEND1_LINK_DROP_COUNTER		0x8352
#define VEND1_LINK_LOSSES_AND_FAILURES	0x8353
#define VEND1_RX_PREAMBLE_COUNT		0xAFCE
#define VEND1_TX_PREAMBLE_COUNT		0xAFCF
#define VEND1_RX_IPG_LENGTH		0xAFD0
#define VEND1_TX_IPG_LENGTH		0xAFD1
#define COUNTER_EN			BIT(15)

#define VEND1_SYMBOL_ERROR_CNT_XTD	0x8351
#define EXTENDED_CNT_EN			BIT(15)
#define VEND1_MONITOR_STATUS		0xAC80
#define MONITOR_RESET			BIT(15)
#define VEND1_MONITOR_CONFIG		0xAC86
#define LOST_FRAMES_CNT_EN		BIT(9)
#define ALL_FRAMES_CNT_EN		BIT(8)

#define ALWAYS_ACCESSIBLE 0x801F

#define FUSA_STATUS 0x1202

#define CORE_SUPPLY_STATUS 0x313

#define RGMII_PERIOD_PS			8000U
#define PS_PER_DEGREE			div_u64(RGMII_PERIOD_PS, 360)
#define MIN_ID_PS			1644U
#define MAX_ID_PS			2260U
#define DEFAULT_ID_PS			2000U

#define DWCEQOS_CMD_TESTMODE1    1000
#define DWCEQOS_CMD_TESTMODE2    1001
#define DWCEQOS_CMD_TESTMODE3    1002
#define DWCEQOS_CMD_TESTMODE4    1003
#define DWCEQOS_CMD_TESTMODE5    1004
#define DWCEQOS_CMD_EXITTESTMODE    1005

#define DWCEQOS_CMD_TESTMODE1_1120    1120
#define DWCEQOS_CMD_TESTMODE6_1120    1125
#define DWCEQOS_CMD_TESTMODE7_1120    1126

#define DWCEQOS_CMD_LINKSTATUS    1006
#define DWCEQOS_CMD_SQI    1007
#define DWCEQOS_CMD_MASTER_SLAVE    1008
#define DWCEQOS_CMD_ACTIVATE_DEACTIVATE_PHY    1009
#define DWCEQOS_CMD_RESET    1010
#define DWCEQOS_CMD_CABLE_TEST    1011
#define DWCEQOS_CMD_CRC_ERROR_COUNT    1012
#define DWCEQOS_CMD_ACTIVATE_DEACTIVATE_PORT    1013
#define DWCEQOS_CMD_LINK_LOSSES_COUNT    1014
#define DWCEQOS_CMD_CODE_ERROR_COUNT    1015
#define DWCEQOS_CMD_SQI_WORST  1016
#define DWCEQOS_CMD_READ_TESTMODE  1017
#define DWCEQOS_CMD_READ_MASTER_SLAVE  1018
#define DWCEQOS_CMD_READ_POLARITY_DETECTION  1019
#define DWCEQOS_CMD_READ_IPACKETS  1100
#define DWCEQOS_CMD_READ_IDROPPACKETS  1101

//mdio operation
int phy_read_mmd_poll_timeout(struct mii_softc *phy, int devad, int regnum, int cond,
                              uint32_t timeout_us, uint32_t delay_us);
int phy_set_bits_mmd(struct mii_softc *phy, int devad, uint32_t regnum, uint16_t set);
int phy_clear_bits_mmd(struct mii_softc *phy, int devad,
				     uint32_t regnum, uint16_t val);

//config init
int tja11xxphy_c45_config_init(struct mii_softc *phy);
void tja11xxphy_c45_config_enable(struct mii_softc *phy);
int tja11xxphy_c45_set_phy_mode(struct mii_softc *phy);
void tja11xxphy_c45_counters_enable(struct mii_softc *phy);
int tja11xxphy_c45_start_op(struct mii_softc *phy);

//time delay
int tja11xxphy_c45_check_delay(struct mii_softc *phy, uint32_t delay);
uint64_t tja11xxphy_c45_get_phase_shift(uint64_t phase_offset_raw);
void tja11xxphy_c45_disable_delays(struct mii_softc *phy);
void tja11xxphy_c45_set_delays(struct mii_softc *phy);
int tja11xxphy_c45_get_delays(struct mii_softc *phy);

//soft reset
void tja11xxphy_c45_soft_reset(struct mii_softc *phy);

//config_aneg
//int tja11xxphy_c45_config_aneg(struct mii_softc *phy);

int tja11xxphy_probe(device_t);
int tja11xxphy_attach(device_t);

int tja11xxphy_service(struct mii_softc *, struct mii_data *, int);

void tja11xxphy_status(struct mii_softc *);

//test mode
int tja11xx_enable_test_mode(struct dwceqos_softc *sc, unsigned long cmd);
int tja11xx_disable_test_mode(struct dwceqos_softc *sc);
int tja11xx_read_test_mode(struct dwceqos_softc *sc, struct ifdrv *ifd);

//link status
int tja11xx_get_link_status(struct dwceqos_softc *sc, struct ifdrv *ifd);

//link losses counter
int tja11xx_get_link_losses_counter(struct dwceqos_softc *sc, struct ifdrv *ifd);

//SQI
int tja11xx_get_sqi(struct dwceqos_softc *sc, struct ifdrv *ifd);
int tja11xx_get_sqi_worst(struct dwceqos_softc *sc, struct ifdrv *ifd);

//Phy master slave
int tja11xx_set_master_slave(struct dwceqos_softc *sc, struct ifdrv *ifd);
int tja11xx_read_master_slave(struct dwceqos_softc *sc, struct ifdrv *ifd);

//Polarity detection
int tja11xx_read_polarity_detection(struct dwceqos_softc *sc, struct ifdrv *ifd);

//Phy activate deactivate
int tja11xx_activate_deactivate_phy(struct dwceqos_softc *sc, struct ifdrv *ifd);

//Phy reset
int tja11xx_reset(struct dwceqos_softc *sc);

//CABLE_TEST
int tja11xx_get_cable_fault(struct dwceqos_softc *sc, struct ifdrv *ifd);

//CRC error
int tja11xx_get_crc_error_count(struct dwceqos_softc *sc, struct ifdrv *ifd);

//Code error
int tja11xx_get_code_error_count(struct dwceqos_softc *sc, struct ifdrv *ifd);

//Port activate deactivate
int tja11xx_activate_deactivate_port(struct dwceqos_softc *sc, struct ifdrv *ifd);