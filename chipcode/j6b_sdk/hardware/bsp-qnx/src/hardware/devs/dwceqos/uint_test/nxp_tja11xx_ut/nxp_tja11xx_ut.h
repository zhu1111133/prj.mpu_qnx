#ifndef NXP_TJA11XX_UT_H
#define NXP_TJA11XX_UT_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <sys/time.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef BIT
#define BIT(n) (1U << (n))
#endif
#define div_u64(x, y)           ((x) / (y))

#define	MII_OUI_xxNXP				0x006037
#define	MII_MODEL_xxNXP_1103	0x1
#define	MII_STR_xxNXP_1103	"NXP 1103 100M PHY"
#define	MII_MODEL_xxNXP_1120	0x3
#define	MII_STR_xxNXP_1120	"NXP 1120 1000M PHY"

#define XDOMAIN_B_Rserved   0x41B00000  /* size 0x01 */
#define MAP_FAILED	((void *) -1)
#define	PROT_READ	0x01	/* pages can be read */
#define	PROT_WRITE	0x02	/* pages can be written */
#define exit(x) mock_exit(x)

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

#define ALWAYS_ACCESSIBLE 0x801F

#define FUSA_STATUS 0x1202

#define CORE_SUPPLY_STATUS 0x313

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

#define RGMII_PERIOD_PS			8000U
#define PS_PER_DEGREE			div_u64(RGMII_PERIOD_PS, 360)
#define MIN_ID_PS			1644U
#define MAX_ID_PS			2260U
#define DEFAULT_ID_PS			2000U

/*
 * MDIO Manageable Device Addresses (MMD)
 * Table 45-1 - Section 45.2
 */
#define CL45_MMD_RESERVED	0	/* Reserved */
#define CL45_MMD_PMAPMD		1	/* Physical Medium Attachment */
					/* Physical Medium Dependent */
#define CL45_MMD_WIS		2	/* WAN Interface Sublayer */
#define CL45_MMD_PCS		3	/* Physical Coding Sublayer */
#define CL45_MMD_PHYXS		4	/* PHY Extender Sublayer */
#define CL45_MMD_DTEXS		5	/* DTE Extender Sublayer */
#define CL45_MMD_TC		6	/* Transmission Convergence */
#define CL45_MMD_AN		7	/* Auto-Negotiation */
#define CL45_MMD_SEP_PMA1	8	/* Separated PMA (1) */
#define CL45_MMD_SEP_PMA2	9	/* Separated PMA (2) */
#define CL45_MMD_SEP_PMA3	10	/* Separated PMA (3) */
#define CL45_MMD_SEP_PMA4	11	/* Separated PMA (4) */
#define CL45_MMD_OFDM		12	/* OFDM Sublayer */
#define CL45_MMD_PWRUNIT	13	/* Power Management Unit */
/* 14 through 28 are reserved */
#define CL45_MMD_C22EXT		29	/* Clause 22 extension */
#define CL45_MMD_VEND1		30	/* Vendor specific 1 */
#define CL45_MMD_VEND2		31	/* Vendor specific 2 */

/*
 * Generic MDIO registers shared across MMDs
 * Table 45-3
 */
#define CL45_CTRL1		0x00 /* Control 1 */
#define CL45_STAT1		0x01 /* Status 1 */
#define CL45_DEVID1		0x02 /* Device identifier 1 */
#define CL45_DEVID2		0x03 /* Device identifier 2 */
#define CL45_SPEED		4	/* Speed ability */
#define CL45_DEVS1		5	/* Devices in package 1 */
#define CL45_DEVS2		6	/* Devices in package 2 */
#define CL45_CTRL2		7	/* Control 2 */
#define CL45_STAT2		8	/* Status 2 */
#define CL45_PMA_TXDIS		9	/* Transmit disable */
#define CL45_PMA_RXDET		10	/* Receive signal detect */
#define CL45_PMA_EXTABLE	11	/* Extended ability */
#define CL45_PKGID1		14	/* Package identifier1 */
#define CL45_PKGID2		15	/* Package identifier2 */
#define CL45_AN_ADVERTISE	16	/* AN advertising (base page) */
#define CL45_AN_ADVERTISE2	17	/* AN advertisement register 2 */
#define CL45_AN_ADVERTISE3	18	/* AN advertisement register 3 */
#define CL45_AN_LPA		19	/* AN LP abilities (base page) */
#define CL45_AN_LPA2		20	/* AN LP abilities register 2 */
#define CL45_AN_LPA3		21	/* AN LP abilities register 3 */
#define CL45_PHYXS_LNSTAT	24	/* PHY XGXS lane state */

#define CL45_AN_STAT1_LSTATUS		0x0004	/* Link status */

/* Control Register 1 Speed Selection */
#define CL45_PMA_CTRL1_10			0x0000 /* 10 Mbps */
#define CL45_PMA_CTRL1_100			0x2000 /* 100 Mbps */
#define CL45_PMA_CTRL1_1000			0x0040 /* 1000 Mbps */
/* When b6 and b13 = 1, then refer to b2-5 */
#define CL45_PMA_CTRL1_SPEEDSELEXT		(CL45_PMA_CTRL1_100 | CL45_PMA_CTRL1_1000)

#ifndef DELAY
#include <unistd.h>

#define DELAY(us) usleep(us)   // usleep 参数是微秒
#endif

enum mii_contype {
	MII_CONTYPE_UNKNOWN,	/* Must be have value 0. */

	MII_CONTYPE_MII,
	MII_CONTYPE_GMII,
	MII_CONTYPE_SGMII,
	MII_CONTYPE_QSGMII,
	MII_CONTYPE_TBI,
	MII_CONTYPE_REVMII,	/* Reverse MII */
	MII_CONTYPE_RMII,
	MII_CONTYPE_RGMII,	/* Delays provided by MAC or PCB */
	MII_CONTYPE_RGMII_ID,	/* Rx and tx delays provided by PHY */
	MII_CONTYPE_RGMII_RXID,	/* Only rx delay provided by PHY */
	MII_CONTYPE_RGMII_TXID,	/* Only tx delay provided by PHY */
	MII_CONTYPE_RTBI,
	MII_CONTYPE_SMII,
	MII_CONTYPE_XGMII,
	MII_CONTYPE_TRGMII,
	MII_CONTYPE_2000BX,
	MII_CONTYPE_2500BX,
	MII_CONTYPE_RXAUI,

	MII_CONTYPE_COUNT	/* Add new types before this line. */
};

#define DEVMETHOD_END {0, NULL}
#define MII_PHY_END	{ 0, 0, NULL }
#define MII_PHY_DESC(a, b) { MII_OUI_ ## a, MII_MODEL_ ## a ## _ ## b, \
	MII_STR_ ## a ## _ ## b }

#define EJUSTRETURN 1
#define IFM_NONE 0
#define IFM_AVALID 1
#define IFM_ETHER 2
#define IFM_100_TX 100
#define IFM_1000_T 1000
#define IFM_FDX 3
#define IFM_ACTIVE 1
#define device_probe   1
#define device_attach  2
#define device_detach  3
#define mii_phy_detach 4
#define bus_generic_shutdown 5
#define device_shutdown 6
#define MII_POLLSTAT 1
#define MII_MEDIACHG 2
#define MII_TICK 3
#define BUS_PROBE_DEFAULT 0
#define MIIF_NOMANPAUSE 0

#define tja11xxphy NULL

typedef uintptr_t _uintptr;

typedef enum mii_contype mii_contype_t;
// ===== fake 结构 =====
typedef unsigned int u_int;

// ===== 简化版 LIST =====
#define LIST_HEAD(name, mii_softc) \
struct name { \
    struct mii_softc *lh_first; \
}

#define LIST_FIRST(head) ((head)->lh_first)

struct ifdrv {
    char ifd_name[16];
    int ifd_cmd;
    size_t		ifd_len;
	void		*ifd_data;
};

typedef struct fake_device {
    void *softc;
    struct fake_device *parent;
} *device_t;

#define device_get_parent(dev) (((struct fake_device *)(dev))->parent)
#define device_get_softc(dev)  (((struct fake_device *)(dev))->softc)

struct callout {
	short	c_flags;			/* User State */
	short	c_iflags;			/* Internal State */
	volatile int c_cpu;			/* CPU we're scheduled on */
	int has_run;
};

struct mii_softc {
    int mii_mpd_model;
    device_t mii_dev;		/* generic device glue */
    struct mii_data *mii_pdata;	/* pointer to parent's mii_data */
    u_int mii_inst;			/* instance for ifmedia */
	struct callout phy_co;
	void* mem_mapped;
};

LIST_HEAD(mii_listhead, mii_softc);

struct ifmedia {
    int ifm_cur;
    int ifm_mask;
    int ifm_status;
    void *ifm_data;
};

struct mii_data {
	/*
	 * PHY driver fills this in with active media status.
	 */
	u_int mii_media_status;
	u_int mii_media_active;
    struct mii_listhead mii_phys;
    struct ifmedia mii_media;	/* media information */
};

struct dwceqos_softc {
    mii_contype_t			phy_mode;
    struct mii_data *		mii_softc;
};

typedef struct {
    int id;
    void *func;
} device_method_t;

typedef struct {
    const char *name;
    void *methods;
    size_t size;
} driver_t;

struct mii_phy_funcs {
	int (*pf_service)(struct mii_softc *, struct mii_data *, int);
	void (*pf_status)(struct mii_softc *);
	void (*pf_reset)(struct mii_softc *);
};

typedef int phandle_t;
typedef unsigned int pcell_t;

int tja11xxphy_probe(device_t);
int tja11xxphy_attach(device_t);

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


#ifdef __cplusplus
}
#endif

#endif