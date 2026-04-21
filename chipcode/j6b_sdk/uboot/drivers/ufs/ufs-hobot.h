/**
 * @file ufs-hobot.h
 *
 * @NO{S03E02C03}
 * @ASIL{B}
 */

#ifndef _UFS_HOBOT_H_
#define _UFS_HOBOT_H_

#include "ufs.h"
#include "ufs-hobot-hsi.h"

#define UFSHC_VER_MAJOR_SHIFT	(8U)
#define UFSHC_VER_MAJOR_MASK	(0xFFU << UFSHC_VER_MAJOR_SHIFT)
#define UFSHC_VER_MINOR_SHIFT	(4U)
#define UFSHC_VER_MINOR_MASK	(0xFU << UFSHC_VER_MINOR_SHIFT)
#define UFSHC_VER_SUFFIX_SHIFT	(0U)
#define UFSHC_VER_SUFFIX_MASK	(0xFU << UFSHC_VER_SUFFIX_SHIFT)

#define UFSHC_V3_0				(0x300U)
#define UFSHC_VER_MAJOR(ver) 	(((ver) & UFSHC_VER_MAJOR_MASK) >> UFSHC_VER_MAJOR_SHIFT)
#define UFSHC_VER_MINOR(ver) 	(((ver) & UFSHC_VER_MINOR_MASK) >> UFSHC_VER_MINOR_SHIFT)
#define UFSHC_VER_SUFFIX(ver) 	(((ver) & UFSHC_VER_SUFFIX_MASK) >> UFSHC_VER_SUFFIX_SHIFT)

/* SIGIE UFS SYS REG */
#define OFST_PERI_REG_CLOCK_GATE_EN0   		(0x0)
#define BIT_CGM_GPIO1_EN					(BIT(21))
#define BIT_CGM_GPIO2_EN					(BIT(22))
#define BIT_CGM_GPIO3_EN					(BIT(23))
#define UFS_AXI_CACHE						(BIT_CGM_GPIO1_EN | BIT_CGM_GPIO2_EN | BIT_CGM_GPIO3_EN)
#define OFST_PERI_REG_CLOCK_GATE_EN1		(0x4)
#define BIT_CGM_UFS_EN						(BIT(18))
#define OFST_PERI_REG_RESET_SOFT2			(0x14)
#define OFST_PERI_REG_UFS_SRAM_CTRL_STATUS	(0x28)
#define BIT_UFSPHY_SRAM_EXT_LD_DONE			(BIT(1))
#define BIT_UFSPHY_SRAM_INIT_DONE			(BIT(2))
#define OFST_PERI_REG_UART_CFG				(0x2c)

/* SIGIP UFS SYS REG */
#define SIGIP_OFST_HSI_REG_AXI_CACHE   				(uint32_t)(0x10)
#define SIGIP_UFS_AXI_CACHE							(uint32_t)(0x3ff)
#define SIGIP_OFST_HSI_REG_UFS_SRAM_CTRL_STATUS		(uint32_t)(0x0)
#define SIGIP_BIT_UFSPHY_SRAM_EXT_LD_DONE			(uint32_t)(BIT(1))
#define SIGIP_BIT_UFSPHY_SRAM_INIT_DONE				(uint32_t)(BIT(2))
#define SIGIP_OFST_HSI_REG_RESET_SOFT				(uint32_t)(0xc)
#define SIGIP_OFST_HSI_REG_CLOCK_GATE_EN_UFS		(uint32_t)(0x94)

/* Adpat type for PA_TXHSADAPTTYPE attribute */
#define PA_TXHSADAPTTYPE       0x15D4
#define PA_REFRESH_ADAPT       0x00
#define PA_INITIAL_ADAPT       0x01
#define PA_NO_ADAPT            0x03

/**
 * @struct ufs_hobot_host
 * @brief ufs hobot private host structure
 * @NO{S03E02C02}
 */
struct ufs_hobot_host {
	struct ufs_hba *hba;		/**< host bus adapter */
	struct ufs_hobot_hsi hsi;	/**< hardware software interfaces */
	void __iomem *sys_base;				/**< sys reg base */
	void __iomem *sys_clk_base;			/**< sys clk base */
	void __iomem *ufs_wrap_base;		/**< ufs-related reg base */
	struct regmap *sys_map;		/**< sysreg map */
	uint32_t caps;				/**< host capacity */
	bool in_suspend;			/**< whether it has been suspended */
	struct clk *clk_host;		/**< host core clk */
	struct clk *clk_mphy;		/**< unipro and MPHY clk */
	struct reset_ctl *device_reset;		/**< reset ufs device */
	struct reset_ctl *ufs_reset;		/**< ufs host reset */
	struct reset_ctl *ufs_axi_reset;	/**< ufs host axi reset */
	struct reset_ctl *ufs_mphy_reset;	/**< ufs host mphy reset */
};

#endif