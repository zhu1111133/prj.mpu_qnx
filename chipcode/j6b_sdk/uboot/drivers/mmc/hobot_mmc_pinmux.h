#ifndef HOBOT_MMC_PINMUX_H_
#define HOBOT_MMC_PINMUX_H_


/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <common.h>
#include <stdint.h>
#include <asm/io.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define REG_SIZE (4)

#define DS_SHIFT (0)
#define IE_SHIFT (4)
#define PD_SHIFT (5)
#define PU_SHIFT (6)
#define ST_SHIFT (7)

#define FUNC_SHIFT (0)

#define FUNC_0 0
#define FUNC_1 1
#define FUNC_2 2
#define FUNC_3 3

#define OFF 0
#define ON  1

#define POWER_MODE_3_V_3 0
#define POWER_MODE_1_V_8 3
#define POWER_MODE_MMC_1_V_8 1

#define DS_0  0
#define DS_1  1
#define DS_2  2
#define DS_3  3
#define DS_4  4
#define DS_5  5
#define DS_6  6
#define DS_7  7
#define DS_8  8
#define DS_9  9
#define DS_10 10
#define DS_11 10
#define DS_12 12
#define DS_13 13
#define DS_14 14
#define DS_15 15

enum status {
	SUCCESS = 0,
	ERROR
};

#define PINREG(_func, _st, _pu, _pd, _ie, _ds,  _pmux_addr, _pconf_addr) \
    { \
        .func = _func, \
        .st = _st, \
        .pu = _pu, \
        .pd = _pd, \
        .ie = _ie, \
        .ds = _ds, \
        .pmux_addr = _pmux_addr, \
        .pconf_addr = _pconf_addr, \
    }


/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
struct pinreg {
    uint8_t func:2;
    uint8_t :0;
    uint8_t st:1;
    uint8_t pu:1;
    uint8_t pd:1;
    uint8_t ie:1;
    uint8_t ds:4;
    uintptr_t pmux_addr;
    uintptr_t pconf_addr;
};

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
/**
 * @brief write pinctrl power mode register
 * @return
 * @note
 * @todo
 */
#if defined(CONFIG_HOBOT_J6B)
#define SD_POWER_MODE   0x25009040
#elif defined(CONFIG_HOBOT_J6P)
#define SD_POWER_MODE   0x39221040
#else // others as j6e
#define SD_POWER_MODE   0x39ff5040
#endif

static inline void set_pinctrl_powermode_reg(uint32_t val)
{
	writel(val, SD_POWER_MODE);
};

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
/**
 * @brief write pinctrl func register
 * @return
 * @note
 * @todo
 */
static inline void set_pinctrl_func_reg(uint32_t val, uintptr_t addr)
{
	writel(val << FUNC_SHIFT, addr);
};

/**
 * @brief write pinctrl ctrl register
 * @return
 * @note
 * @todo
 */
static inline void set_pinctrl_ctrl_reg(bool st, bool pu, bool pd, bool ie, uint8_t ds, uintptr_t addr)
{
	writel((ds << DS_SHIFT) | (ie << IE_SHIFT) | (pd << PD_SHIFT) | (pu << PU_SHIFT) | (st << ST_SHIFT), addr);
}

#if defined(CONFIG_HOBOT_J6B)
#define PERI_IOMUX_BASE     (0x25009000)
#define PERI_IO_PG4_BASE    (0x25008000)

#define SD_CLK_FUNC       (PERI_IOMUX_BASE + 0xdc)
#define SD_CMD_FUNC       (PERI_IOMUX_BASE + 0xe0)
#define SD_DATA0_FUNC     (PERI_IOMUX_BASE + 0xe4)
#define SD_DATA1_FUNC     (PERI_IOMUX_BASE + 0xe8)
#define SD_DATA2_FUNC     (PERI_IOMUX_BASE + 0xec)
#define SD_DATA3_FUNC     (PERI_IOMUX_BASE + 0xf0)
#define SD_DATA4_FUNC     (PERI_IOMUX_BASE + 0xc8)
#define SD_DATA5_FUNC     (PERI_IOMUX_BASE + 0xcc)
#define SD_DATA6_FUNC     (PERI_IOMUX_BASE + 0xd0)
#define SD_DATA7_FUNC     (PERI_IOMUX_BASE + 0xd4)
#define SD_DATA_STRB_FUNC (PERI_IOMUX_BASE + 0xd8)
#define SD_RST_FUNC       (PERI_IOMUX_BASE + 0x134)

#define SD_CLK_CTRL       (PERI_IO_PG4_BASE + 0x8c)
#define SD_CMD_CTRL       (PERI_IO_PG4_BASE + 0x90)
#define SD_DATA0_CTRL     (PERI_IO_PG4_BASE + 0x94)
#define SD_DATA1_CTRL     (PERI_IO_PG4_BASE + 0x98)
#define SD_DATA2_CTRL     (PERI_IO_PG4_BASE + 0x9c)
#define SD_DATA3_CTRL     (PERI_IO_PG4_BASE + 0xa0)
#define SD_DATA4_CTRL     (PERI_IO_PG4_BASE + 0x78)
#define SD_DATA5_CTRL     (PERI_IO_PG4_BASE + 0x7c)
#define SD_DATA6_CTRL     (PERI_IO_PG4_BASE + 0x80)
#define SD_DATA7_CTRL     (PERI_IO_PG4_BASE + 0x84)
#define SD_DATA_STRB_CTRL (PERI_IO_PG4_BASE + 0x88)
#define SD_RST_CTRL       (PERI_IO_PG4_BASE + 0xe4)

#elif defined(CONFIG_HOBOT_J6P)

#define PERI_IOMUX_BASE                 (0x39221000)
#define PERI_IO_PG4_BASE                (0x39225000)

#define SD_CLK_FUNC                     (PERI_IOMUX_BASE + 0x60)
#define SD_CMD_FUNC                     (PERI_IOMUX_BASE + 0x64)
#define SD_DATA0_FUNC                   (PERI_IOMUX_BASE + 0x68)
#define SD_DATA1_FUNC                   (PERI_IOMUX_BASE + 0x6C)
#define SD_DATA2_FUNC                   (PERI_IOMUX_BASE + 0x70)
#define SD_DATA3_FUNC                   (PERI_IOMUX_BASE + 0x74)
#define SD_DATA4_FUNC                   (PERI_IOMUX_BASE + 0x78)
#define SD_DATA5_FUNC                   (PERI_IOMUX_BASE + 0x7C)
#define SD_DATA6_FUNC                   (PERI_IOMUX_BASE + 0x80)
#define SD_DATA7_FUNC                   (PERI_IOMUX_BASE + 0x84)
#define SD_DATA_STRB_FUNC               (PERI_IOMUX_BASE + 0x88)

#define SD_CLK_CTRL                     (PERI_IO_PG4_BASE + 0x10)
#define SD_CMD_CTRL                     (PERI_IO_PG4_BASE + 0x14)
#define SD_DATA0_CTRL                   (PERI_IO_PG4_BASE + 0x18)
#define SD_DATA1_CTRL                   (PERI_IO_PG4_BASE + 0x1C)
#define SD_DATA2_CTRL                   (PERI_IO_PG4_BASE + 0x20)
#define SD_DATA3_CTRL                   (PERI_IO_PG4_BASE + 0x24)
#define SD_DATA4_CTRL                   (PERI_IO_PG4_BASE + 0x28)
#define SD_DATA5_CTRL                   (PERI_IO_PG4_BASE + 0x2C)
#define SD_DATA6_CTRL                   (PERI_IO_PG4_BASE + 0x30)
#define SD_DATA7_CTRL                   (PERI_IO_PG4_BASE + 0x34)
#define SD_DATA_STRB_CTRL               (PERI_IO_PG4_BASE + 0x38)

#else // else as j6e

#define PERI_IOMUX_BASE                 (0x39FF5000)
#define PERI_IO_PG4_BASE                (0x39FF6000)

#define SD_CLK_FUNC                     (PERI_IOMUX_BASE + 0x70)
#define SD_CMD_FUNC                     (PERI_IOMUX_BASE + 0x74)
#define SD_DATA0_FUNC                   (PERI_IOMUX_BASE + 0x78)
#define SD_DATA1_FUNC                   (PERI_IOMUX_BASE + 0x7C)
#define SD_DATA2_FUNC                   (PERI_IOMUX_BASE + 0x80)
#define SD_DATA3_FUNC                   (PERI_IOMUX_BASE + 0x84)
#define SD_DATA4_FUNC                   (PERI_IOMUX_BASE + 0x88)
#define SD_DATA5_FUNC                   (PERI_IOMUX_BASE + 0x8C)
#define SD_DATA6_FUNC                   (PERI_IOMUX_BASE + 0x90)
#define SD_DATA7_FUNC                   (PERI_IOMUX_BASE + 0x94)
#define SD_DATA_STRB_FUNC               (PERI_IOMUX_BASE + 0x98)
#define SD_DET_N_FUNC                   (PERI_IOMUX_BASE + 0x9C)
#define SD_WPROT_FUNC                   (PERI_IOMUX_BASE + 0xA0)

#define SD_CLK_CTRL                     (PERI_IO_PG4_BASE + 0x20)
#define SD_CMD_CTRL                     (PERI_IO_PG4_BASE + 0x24)
#define SD_DATA0_CTRL                   (PERI_IO_PG4_BASE + 0x28)
#define SD_DATA1_CTRL                   (PERI_IO_PG4_BASE + 0x2C)
#define SD_DATA2_CTRL                   (PERI_IO_PG4_BASE + 0x30)
#define SD_DATA3_CTRL                   (PERI_IO_PG4_BASE + 0x34)
#define SD_DATA4_CTRL                   (PERI_IO_PG4_BASE + 0x38)
#define SD_DATA5_CTRL                   (PERI_IO_PG4_BASE + 0x3C)
#define SD_DATA6_CTRL                   (PERI_IO_PG4_BASE + 0x40)
#define SD_DATA7_CTRL                   (PERI_IO_PG4_BASE + 0x44)
#define SD_DATA_STRB_CTRL               (PERI_IO_PG4_BASE + 0x48)
#define SD_DET_N_CTRL                   (PERI_IO_PG4_BASE + 0x4C)
#define SD_WPROT_CTRL                   (PERI_IO_PG4_BASE + 0x50)

#endif

#if defined(CONFIG_HOBOT_J6B)
static const struct pinreg sdemmc_pins_DS_4[] = {
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_4, SD_CLK_FUNC, SD_CLK_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_4, SD_CMD_FUNC, SD_CMD_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_4, SD_DATA0_FUNC, SD_DATA0_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_4, SD_DATA1_FUNC, SD_DATA1_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_4, SD_DATA2_FUNC, SD_DATA2_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_4, SD_DATA3_FUNC, SD_DATA3_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_4, SD_DATA4_FUNC, SD_DATA4_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_4, SD_DATA5_FUNC, SD_DATA5_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_4, SD_DATA6_FUNC, SD_DATA6_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_4, SD_DATA7_FUNC, SD_DATA7_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_4, SD_DATA_STRB_FUNC, SD_DATA_STRB_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_2, SD_RST_FUNC, SD_RST_CTRL),
};
static const struct pinreg sdemmc_pins_DS_5[] = {
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_5, SD_CLK_FUNC, SD_CLK_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_5, SD_CMD_FUNC, SD_CMD_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_5, SD_DATA0_FUNC, SD_DATA0_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_5, SD_DATA1_FUNC, SD_DATA1_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_5, SD_DATA2_FUNC, SD_DATA2_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_5, SD_DATA3_FUNC, SD_DATA3_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_5, SD_DATA4_FUNC, SD_DATA4_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_5, SD_DATA5_FUNC, SD_DATA5_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_5, SD_DATA6_FUNC, SD_DATA6_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_5, SD_DATA7_FUNC, SD_DATA7_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_5, SD_DATA_STRB_FUNC, SD_DATA_STRB_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_2, SD_RST_FUNC, SD_RST_CTRL),
};
static const struct pinreg sdemmc_pins_DS_6[] = {
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_CLK_FUNC, SD_CLK_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_CMD_FUNC, SD_CMD_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_DATA0_FUNC, SD_DATA0_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_DATA1_FUNC, SD_DATA1_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_DATA2_FUNC, SD_DATA2_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_DATA3_FUNC, SD_DATA3_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_DATA4_FUNC, SD_DATA4_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_DATA5_FUNC, SD_DATA5_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_DATA6_FUNC, SD_DATA6_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_DATA7_FUNC, SD_DATA7_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_DATA_STRB_FUNC, SD_DATA_STRB_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_2, SD_RST_FUNC, SD_RST_CTRL),
};
#elif defined(CONFIG_HOBOT_J6P)
static const struct pinreg sdemmc_pins[] = {
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_5, SD_CLK_FUNC, SD_CLK_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_6, SD_CMD_FUNC, SD_CMD_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA0_FUNC, SD_DATA0_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA1_FUNC, SD_DATA1_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA2_FUNC, SD_DATA2_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA3_FUNC, SD_DATA3_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA4_FUNC, SD_DATA4_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA5_FUNC, SD_DATA5_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA6_FUNC, SD_DATA6_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA7_FUNC, SD_DATA7_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_8, SD_DATA_STRB_FUNC, SD_DATA_STRB_CTRL),
};
#else //as j6e
static const struct pinreg sdemmc_pins[] = {
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_6, SD_CLK_FUNC, SD_CLK_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_CMD_FUNC, SD_CMD_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA0_FUNC, SD_DATA0_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA1_FUNC, SD_DATA1_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA2_FUNC, SD_DATA2_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA3_FUNC, SD_DATA3_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA4_FUNC, SD_DATA4_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA5_FUNC, SD_DATA5_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA6_FUNC, SD_DATA6_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_4, SD_DATA7_FUNC, SD_DATA7_CTRL),
       PINREG(FUNC_0, OFF, OFF, OFF, ON, DS_6, SD_DATA_STRB_FUNC, SD_DATA_STRB_CTRL),
	   /* just feat for RX4/EMMC pinmux we do not use this pin */
       PINREG(FUNC_3, OFF, ON, OFF, ON, DS_8, SD_DET_N_FUNC, SD_DET_N_CTRL),
       PINREG(FUNC_0, OFF, ON, OFF, ON, DS_8, SD_WPROT_FUNC, SD_WPROT_CTRL),
};
#endif

#endif  // HOBOT_MMC_PINMUX_H_