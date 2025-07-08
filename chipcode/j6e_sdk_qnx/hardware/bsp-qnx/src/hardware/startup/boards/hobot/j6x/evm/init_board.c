/*
 * Copyright 2024, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */

/*
 * init_board.c
 *  Board specific configuration
 */
#include "startup.h"
#include "board.h"
#include "aarch64/hobot_j6e.h"

#define ARRAY_SIZE(x)                   (sizeof(x) / sizeof((x)[0]))

#ifdef  HOBOT_RESERVE_RAM

struct mem_region mem_rsvd[HOBOT_RESERVE_RAM_SIZE] = {
	{.paddr = 0xA0000000, .size = 0x00100000, .name = "configure_region"},
	{.paddr = 0xA0100000, .size = 0x01000000, .name = "atf_region"},
	{.paddr = 0xA1100000, .size = 0x00F00000, .name = "spl"},
	{.paddr = 0xA2000000, .size = 0x08000000, .name = "optee_region"},
	{.paddr = 0xAB000000, .size = 0x00100000, .name = "acore_cfg"},
	{.paddr = 0xAB200000, .size = 0x00200000, .name = "uboot"},
	{.paddr = 0xB0000000, .size = 0x04000000, .name = "dsp0_ddr_reserved"},
	{.paddr = 0xB4000000, .size = 0x02000000, .name = "dsp0_ddr_ipc"},
	{.paddr = 0xB6000000, .size = 0x02000000, .name = "etas_rtrace_buffer"},
    {.paddr = 0xB8000000, .size = 0x00001000, .name = "ippc"},
	{.paddr = 0x830000000, .size = 0xC8000000, .name = "etas_dma_buffer"},
	 {.paddr = 0xAA000000, .size = 0x00100000, .name = "ddr_stl_region"},
    {.paddr = 0xCF000000, .size = 0x00500000, .name = "vspiflash_reserved"},
    {.paddr = 0xD0000000, .size = 0x04000000, .name = "vpu_ddr_reserved"},
#ifdef ENABLE_QNX_SMMU
	{.paddr = 0xC0000000, .size = 0x02600000, .name = "pcie0"},
#if 0
	{.paddr = 0xC4000000, .size = 0x02600000, .name = "pcie1"},
#endif
#endif
	{.paddr = 0xAB100000, .size = 0x00100000, .name = "hsm_log"},
	{.paddr = 0x9A000000, .size = 0x06000000, .name = "bpu_region"},
	{.paddr = 0xA5E00000, .size = 0x04000000, .name = "optee_shm"},
#if 0
	{.paddr = 0x82000000, .size = 0x00200000, .name = "dtb"},
	{.paddr = 0x400000000, .size = 0x80000000, .name = "ion_reserved"},
	{.paddr = 0x800000000, .size = 0x80000000, .name = "ion_carveout"},
	{.paddr = 0xC80000000, .size = 0x20000000, .name = "ion_cma"}
#endif
    {.paddr = 0, .size = 0, .name = NULL}
};
#endif

static inline void set_pinctrl_func_reg(const uint32_t val, const uintptr_t addr)
{
    out32(addr, val << FUNC_SHIFT);
}

static inline void set_pinctrl_ctrl_reg(const uint32_t st, const uint32_t pu, const uint32_t pd, const uint32_t ie, const uint32_t ds, const uintptr_t addr)
{
    const uint32_t val = (ds << DS_SHIFT) | (ie << IE_SHIFT) | (pd << PD_SHIFT) | (pu << PU_SHIFT) | (st << ST_SHIFT);

    out32(addr, val);
}

static void mmc_pinmux_init(void)
{
    struct pinreg const sdemmc_pins[] = {
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SD_CLK_FUNC, .pconf_addr = SD_CLK_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SD_CMD_FUNC, .pconf_addr = SD_CMD_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SD_DATA0_FUNC, .pconf_addr = SD_DATA0_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SD_DATA1_FUNC, .pconf_addr = SD_DATA1_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SD_DATA2_FUNC, .pconf_addr = SD_DATA2_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SD_DATA3_FUNC, .pconf_addr = SD_DATA3_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SD_DATA4_FUNC, .pconf_addr = SD_DATA4_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SD_DATA5_FUNC, .pconf_addr = SD_DATA5_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SD_DATA6_FUNC, .pconf_addr = SD_DATA6_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SD_DATA7_FUNC, .pconf_addr = SD_DATA7_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = OFF, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SD_DATA_STRB_FUNC, .pconf_addr = SD_DATA_STRB_CTRL},
    };

    struct pinreg const sdemmc_rst_pin[] = {
       {.func =FUNC_3, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = EMMC_PERI_RSTO_FUNC, .pconf_addr = EMMC_PERI_RSTO_CTRL},
    };

    for (uint32_t i = 0; i < ARRAY_SIZE(sdemmc_pins); i++) {
        set_pinctrl_func_reg(sdemmc_pins[i].func, sdemmc_pins[i].pmux_addr);
        set_pinctrl_ctrl_reg(sdemmc_pins[i].st, sdemmc_pins[i].pu, sdemmc_pins[i].pd,
            sdemmc_pins[i].ie, sdemmc_pins[i].ds, sdemmc_pins[i].pconf_addr);
    }

    out32(SD_POWER_MODE_ADDR, POWER_MODE_1_V_8);

    for (uint32_t i = 0; i < ARRAY_SIZE(sdemmc_rst_pin); i++) {
        set_pinctrl_func_reg(sdemmc_rst_pin[i].func, (sdemmc_rst_pin[i].pmux_addr));
        set_pinctrl_ctrl_reg(sdemmc_rst_pin[i].st, sdemmc_rst_pin[i].pu, sdemmc_rst_pin[i].pd,
            sdemmc_rst_pin[i].ie, sdemmc_rst_pin[i].ds, sdemmc_rst_pin[i].pconf_addr);
    }
}

static void spi_pinmux_init(void)
{
    struct pinreg const spi_pins[] = {
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = OFF, .ds = DS_8, .pmux_addr = SPI0_CSN0_FUNC, .pconf_addr = SPI0_CSN0_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = OFF, .ds = DS_8, .pmux_addr = SPI0_CSN1_FUNC, .pconf_addr = SPI0_CSN1_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = OFF, .ds = DS_8, .pmux_addr = SPI0_MOSI_FUNC, .pconf_addr = SPI0_MOSI_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SPI0_MISO_FUNC, .pconf_addr = SPI0_MISO_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = OFF, .ds = DS_8, .pmux_addr = SPI0_SCLK_FUNC, .pconf_addr = SPI0_SCLK_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = OFF, .ds = DS_8, .pmux_addr = SPI1_CSN0_FUNC, .pconf_addr = SPI1_CSN0_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = OFF, .ds = DS_8, .pmux_addr = SPI1_CSN1_FUNC, .pconf_addr = SPI1_CSN1_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = OFF, .ds = DS_8, .pmux_addr = SPI1_MOSI_FUNC, .pconf_addr = SPI1_MOSI_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_8, .pmux_addr = SPI1_MISO_FUNC, .pconf_addr = SPI1_MISO_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = OFF, .ds = DS_8, .pmux_addr = SPI1_SCLK_FUNC, .pconf_addr = SPI1_SCLK_CTRL},
    };

    for (uint32_t i = 0; i < ARRAY_SIZE(spi_pins); i++) {
        set_pinctrl_func_reg(spi_pins[i].func, spi_pins[i].pmux_addr);
        set_pinctrl_ctrl_reg(spi_pins[i].st, spi_pins[i].pu, spi_pins[i].pd,
            spi_pins[i].ie, spi_pins[i].ds, spi_pins[i].pconf_addr);
    }
}

void init_board_early()
{
	ram_rgns[0].paddr = HBT_SDRAM0_BASE;
	ram_rgns[0].size = HBT_SDRAM0_SIZE;
	ram_rgns[0].name = "ram0";

#ifdef USE_above4G
	ram_rgns[1].paddr = HBT_SDRAM1_BASE;
	ram_rgns[1].size = HBT_SDRAM1_SIZE;
	ram_rgns[1].name = "above4G";

	ram_rgns[2].paddr = HBT_SDRAM2_BASE;
	ram_rgns[2].size = HBT_SDRAM2_SIZE;
	ram_rgns[2].name = "above4G";

	ram_rgns[3].paddr = HBT_SDRAM3_BASE;
	ram_rgns[3].size = HBT_SDRAM3_SIZE;
	ram_rgns[3].name = "above4G";
#endif
	hobot_machine_string = "hobot_j6e_evm";

	carveout_rgns[0].paddr = J6E_CARVEOUT_ADDR;
	carveout_rgns[0].size = J6E_CARVEOUT_SIZE;
	carveout_rgns[0].name = "carveout";

	carveout_rgns[1].paddr = J6E_RESERVED_ADDR;
	carveout_rgns[1].size = J6E_RESERVED_SIZE;
	carveout_rgns[1].name = "cma_reserved";

	carveout_rgns[2].paddr = J6E_CMA_ADDR;
	carveout_rgns[2].size = J6E_CMA_SIZE;
	carveout_rgns[2].name = "cma";
}

void init_board(void)
{
    mmc_pinmux_init();
    spi_pinmux_init();

}
