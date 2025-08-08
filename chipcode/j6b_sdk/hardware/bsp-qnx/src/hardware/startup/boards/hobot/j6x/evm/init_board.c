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
#include <string.h>
#include "startup.h"
#include "board.h"
#include "aarch64/hobot_j6e.h"

#define ARRAY_SIZE(x)                   (sizeof(x) / sizeof((x)[0]))

static inline void set_pinctrl_func_reg(const uint32_t val, const uintptr_t addr)
{
    out32(addr, val << FUNC_SHIFT);
}

static inline void set_pinctrl_ctrl_reg(const uint32_t st, const uint32_t pu, const uint32_t pd, const uint32_t ie, const uint32_t ds, const uintptr_t addr)
{
    const uint32_t val = (ds << DS_SHIFT) | (ie << IE_SHIFT) | (pd << PD_SHIFT) | (pu << PU_SHIFT) | (st << ST_SHIFT);

    out32(addr, val);
}

//coverity[HIS_STMT:SUPPRESS],## violation reason SYSSW_V_STMT_02
//coverity[HIS_VOCF:SUPPRESS],## violation reason SYSSW_V_VOCF_04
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

//coverity[HIS_VOCF:SUPPRESS] ## violation reason SYSSW_V_VOCF_04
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

//coverity[HIS_VOCF:SUPPRESS]## violation reason SYSSW_V_VOCF_04
static void uart_pinmux_init(void)
{
    struct pinreg const uart_pins[] = {
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_2, .pmux_addr = UART0_TXD_FUNC, .pconf_addr = UART0_TXD_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_2, .pmux_addr = UART0_RXD_FUNC, .pconf_addr = UART0_RXD_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_1, .pmux_addr = UART0_RTSN_FUNC, .pconf_addr = UART0_RTSN_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_2, .pmux_addr = UART0_CTSN_FUNC, .pconf_addr = UART0_CTSN_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_2, .pmux_addr = UART1_TXD_FUNC, .pconf_addr = UART1_TXD_CTRL},
        {.func = FUNC_0, .st = OFF, .pu = ON, .pd = OFF, .ie = ON, .ds = DS_2, .pmux_addr = UART1_RXD_FUNC, .pconf_addr = UART1_RXD_CTRL},
    };

    for (uint32_t i = 0; i < ARRAY_SIZE(uart_pins); i++) {
        set_pinctrl_func_reg(uart_pins[i].func, uart_pins[i].pmux_addr);
        set_pinctrl_ctrl_reg(uart_pins[i].st, uart_pins[i].pu, uart_pins[i].pd,
            uart_pins[i].ie, uart_pins[i].ds, uart_pins[i].pconf_addr);
    }
}

static int hb_ddr_bank_get(struct mem_region *ram_region)
{
	uint32_t i = 0;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	struct sci_boot_flags *boot_flags_p = (struct sci_boot_flags *)SCI_BOOT_FLAGS_BASE;

	if (ram_region == NULL) {
		return -1;
	}

	for (i = 0; i < MAX_RAM_REGIONS; i++) {
		if (boot_flags_p->ddr_bank[i].size == 0UL)
			break;

		ram_region[i].paddr = boot_flags_p->ddr_bank[i].start;
		ram_region[i].size  = boot_flags_p->ddr_bank[i].size;
		strcpy(ram_region[i].name, "ram_bank");
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS]## violation reason SYSSW_V_VOCF_04
void init_board_early()
{
	if (hb_ddr_bank_get(ram_rgns) != 0) {
		ram_rgns[0].paddr = HBT_SDRAM0_BASE;
		ram_rgns[0].size = HBT_SDRAM0_SIZE;
		strncpy(ram_rgns[0].name, "ram0", MEM_REGION_NAME_SIZE);

#ifdef USE_above4G
		ram_rgns[1].paddr = HBT_SDRAM1_BASE;
		ram_rgns[1].size = HBT_SDRAM1_SIZE;
		strncpy(ram_rgns[1].name, "above4G", MEM_REGION_NAME_SIZE);

		ram_rgns[2].paddr = HBT_SDRAM2_BASE;
		ram_rgns[2].size = HBT_SDRAM2_SIZE;
		strncpy(ram_rgns[2].name,"above4G", MEM_REGION_NAME_SIZE);

		ram_rgns[3].paddr = HBT_SDRAM3_BASE;
		ram_rgns[3].size = HBT_SDRAM3_SIZE;
		strncpy(ram_rgns[3].name, "above4G", MEM_REGION_NAME_SIZE);
#endif
	}

	hobot_machine_string = "hobot_j6e_evm";
}

void init_board(void)
{
    mmc_pinmux_init();
    spi_pinmux_init();
    uart_pinmux_init();
}
