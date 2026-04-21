
/* This file is auto-generated from the J6B pin-documents(v0.0.7.39) */

/**
 * HOBOT J6 soc linux pinctrl driver source
 *
 * Copyright (C) 2023, Hobot.
 *
 * This software file (the "File") is distributed by Hobot International
 * Ltd. under the terms of the GNU General Public License Version 2, June 1991
 * (the "License").  You may use, redistribute and/or modify this File in
 * accordance with the terms and conditions of the License, a copy of which
 * is available on the worldwide web at
 * http://www.gnu.org/licenses/old-licenses/gpl-2.0.txt.
 *
 * THE FILE IS DISTRIBUTED AS-IS, WITHOUT WARRANTY OF ANY KIND, AND THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE
 * ARE EXPRESSLY DISCLAIMED.  The License provides additional details about
 * this warranty disclaimer.
 **/
#if defined __linux__
#include <linux/of.h>
#include <linux/err.h>
#include <linux/platform_device.h>
#include <linux/pinctrl/pinconf-generic.h>
#include <linux/pinctrl/pinmux.h>
#include <linux/pinctrl/pinconf.h>
#include <linux/pinctrl/pinctrl.h>
#include <linux/spinlock.h>
#include <linux/io.h>
#elif defined __QNX__
#include <of_fdt.h>
#include <pinconf-generic.h>
#include <pinmux.h>
#include <pinconf.h>
#include <pinctrl.h>
#include "pinctrl-osdep.h"
#endif

#include "pinctrl-hobot.h"


/* Define pinctrl_pin_desc for peri */
static const struct pinctrl_pin_desc j6b_pins_peri[] = {
	PINCTRL_PIN(0, "CAM_PINT"),
	PINCTRL_PIN(1, "SENSOR4_ERR"),
	PINCTRL_PIN(2, "SENSOR5_ERR"),
	PINCTRL_PIN(3, "I2C0_SCL"),
	PINCTRL_PIN(4, "I2C0_SDA"),
	PINCTRL_PIN(5, "I2C1_SCL"),
	PINCTRL_PIN(6, "I2C1_SDA"),
	PINCTRL_PIN(7, "SPI0_CSN0"),
	PINCTRL_PIN(8, "SPI0_CSN1"),
	PINCTRL_PIN(9, "SPI0_SCLK"),
	PINCTRL_PIN(10, "SPI0_MOSI"),
	PINCTRL_PIN(11, "SPI0_MISO"),
	PINCTRL_PIN(12, "I2C3_SCL"),
	PINCTRL_PIN(13, "I2C3_SDA"),
	PINCTRL_PIN(14, "SPI1_CSN0"),
	PINCTRL_PIN(15, "SPI1_CSN1"),
	PINCTRL_PIN(16, "SPI1_SCLK"),
	PINCTRL_PIN(17, "SPI1_MOSI"),
	PINCTRL_PIN(18, "SPI1_MISO"),
	PINCTRL_PIN(19, "QSPI_HOLD_IO3"),
	PINCTRL_PIN(20, "QSPI_SCK"),
	PINCTRL_PIN(21, "QSPI_SO_IO1"),
	PINCTRL_PIN(22, "QSPI_SI_IO0"),
	PINCTRL_PIN(23, "QSPI_CSN"),
	PINCTRL_PIN(24, "QSPI_WP_IO2"),
	PINCTRL_PIN(25, "XTALO1_25M"),
	PINCTRL_PIN(26, "EMMC_DATA4"),
	PINCTRL_PIN(27, "EMMC_DATA5"),
	PINCTRL_PIN(28, "EMMC_DATA6"),
	PINCTRL_PIN(29, "EMMC_DATA7"),
	PINCTRL_PIN(30, "EMMC_STRB"),
	PINCTRL_PIN(31, "EMMC_CLK"),
	PINCTRL_PIN(32, "EMMC_CMD"),
	PINCTRL_PIN(33, "EMMC_DATA0"),
	PINCTRL_PIN(34, "EMMC_DATA1"),
	PINCTRL_PIN(35, "EMMC_DATA2"),
	PINCTRL_PIN(36, "EMMC_DATA3"),
	PINCTRL_PIN(37, "EMAC0_TX_EN"),
	PINCTRL_PIN(38, "EMAC0_TX_D3"),
	PINCTRL_PIN(39, "EMAC0_TX_D2"),
	PINCTRL_PIN(40, "EMAC0_TX_CLK"),
	PINCTRL_PIN(41, "EMAC0_TX_D1"),
	PINCTRL_PIN(42, "EMAC0_TX_D0"),
	PINCTRL_PIN(43, "EMAC0_RX_CLK"),
	PINCTRL_PIN(44, "EMAC0_RX_DV"),
	PINCTRL_PIN(45, "EMAC0_RX_D3"),
	PINCTRL_PIN(46, "EMAC0_RX_D2"),
	PINCTRL_PIN(47, "EMAC0_RX_D1"),
	PINCTRL_PIN(48, "EMAC0_RX_D0"),
	PINCTRL_PIN(49, "EMAC0_MDC"),
	PINCTRL_PIN(50, "EMAC0_MDIO"),
	PINCTRL_PIN(51, "UART0_TXD"),
	PINCTRL_PIN(52, "UART0_RXD"),
	PINCTRL_PIN(53, "PERI_RSTO"),
	PINCTRL_PIN(54, "GNSS_INT"),
};

/* Declare pins for peri */
DECLARE_PINS(peri_cam_pint, 0);
DECLARE_PINS(peri_sensor4_err, 1);
DECLARE_PINS(peri_sensor5_err, 2);
DECLARE_PINS(peri_i2c0_scl, 3);
DECLARE_PINS(peri_i2c0_sda, 4);
DECLARE_PINS(peri_i2c1_scl, 5);
DECLARE_PINS(peri_i2c1_sda, 6);
DECLARE_PINS(peri_spi0_csn0, 7);
DECLARE_PINS(peri_spi0_csn1, 8);
DECLARE_PINS(peri_spi0_sclk, 9);
DECLARE_PINS(peri_spi0_mosi, 10);
DECLARE_PINS(peri_spi0_miso, 11);
DECLARE_PINS(peri_i2c3_scl, 12);
DECLARE_PINS(peri_i2c3_sda, 13);
DECLARE_PINS(peri_spi1_csn0, 14);
DECLARE_PINS(peri_spi1_csn1, 15);
DECLARE_PINS(peri_spi1_sclk, 16);
DECLARE_PINS(peri_spi1_mosi, 17);
DECLARE_PINS(peri_spi1_miso, 18);
DECLARE_PINS(peri_qspi_hold_io3, 19);
DECLARE_PINS(peri_qspi_sck, 20);
DECLARE_PINS(peri_qspi_so_io1, 21);
DECLARE_PINS(peri_qspi_si_io0, 22);
DECLARE_PINS(peri_qspi_csn, 23);
DECLARE_PINS(peri_qspi_wp_io2, 24);
DECLARE_PINS(peri_xtalo1_25m, 25);
DECLARE_PINS(peri_emmc_data4, 26);
DECLARE_PINS(peri_emmc_data5, 27);
DECLARE_PINS(peri_emmc_data6, 28);
DECLARE_PINS(peri_emmc_data7, 29);
DECLARE_PINS(peri_emmc_strb, 30);
DECLARE_PINS(peri_emmc_clk, 31);
DECLARE_PINS(peri_emmc_cmd, 32);
DECLARE_PINS(peri_emmc_data0, 33);
DECLARE_PINS(peri_emmc_data1, 34);
DECLARE_PINS(peri_emmc_data2, 35);
DECLARE_PINS(peri_emmc_data3, 36);
DECLARE_PINS(peri_emac0_tx_en, 37);
DECLARE_PINS(peri_emac0_tx_d3, 38);
DECLARE_PINS(peri_emac0_tx_d2, 39);
DECLARE_PINS(peri_emac0_tx_clk, 40);
DECLARE_PINS(peri_emac0_tx_d1, 41);
DECLARE_PINS(peri_emac0_tx_d0, 42);
DECLARE_PINS(peri_emac0_rx_clk, 43);
DECLARE_PINS(peri_emac0_rx_dv, 44);
DECLARE_PINS(peri_emac0_rx_d3, 45);
DECLARE_PINS(peri_emac0_rx_d2, 46);
DECLARE_PINS(peri_emac0_rx_d1, 47);
DECLARE_PINS(peri_emac0_rx_d0, 48);
DECLARE_PINS(peri_emac0_mdc, 49);
DECLARE_PINS(peri_emac0_mdio, 50);
DECLARE_PINS(peri_uart0_txd, 51);
DECLARE_PINS(peri_uart0_rxd, 52);
DECLARE_PINS(peri_peri_rsto, 53);
DECLARE_PINS(peri_gnss_int, 54);


/* Declare function enum for _peri */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
enum hobot_functions_peri
{
	func_peri_cam_pint,
	func_peri_gpio,
	func_peri_sensor4_err,
	func_peri_sensor5_err,
	func_peri_i2c0,
	func_peri_i2c1,
	func_peri_i2c2,
	func_peri_spi0,
	func_peri_xtalo2_25m,
	func_peri_i2c3,
	func_peri_xtalo4_25m,
	func_peri_emac1,
	func_peri_xtalo0_25m,
	func_peri_spi1,
	func_peri_xtalo3_25m,
	func_peri_qspi,
	func_peri_xtalo1_25m,
	func_peri_emmc,
	func_peri_sd_det_n,
	func_peri_sd_wprot,
	func_peri_sd_1v8,
	func_peri_sd_bus_pow,
	func_peri_emac0,
	func_peri_emac1_tx_en,
	func_peri_emac1_tx_d3,
	func_peri_emac1_tx_d2,
	func_peri_emac1_tx_clk,
	func_peri_emac1_tx_d1,
	func_peri_emac1_tx_d0,
	func_peri_emac1_rx_clk,
	func_peri_emac1_rx_dv,
	func_peri_emac1_rx_d3,
	func_peri_emac1_rx_d2,
	func_peri_emac1_rx_d1,
	func_peri_emac1_rx_d0,
	func_peri_emac1_mdc,
	func_peri_emac1_mdio,
	func_peri_uart0,
	func_peri_peri_rsto,
	func_peri_gnssdetection,
	func_peri_na,
};
/* Declare pin groups for peri */
static const struct hobot_pingroup j6b_groups_peri[] = {
	PINGROUP(peri, (0), cam_pint, cam_pint, na, na, gpio, (0), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (1), sensor4_err, sensor4_err, i2c2, na, gpio, (1), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (2), sensor5_err, sensor5_err, i2c2, na, gpio, (2), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (3), i2c0_scl, i2c0, na, na, gpio, (3), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (4), i2c0_sda, i2c0, na, na, gpio, (4), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (5), i2c1_scl, i2c1, na, na, gpio, (5), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (6), i2c1_sda, i2c1, na, na, gpio, (6), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (7), spi0_csn0, spi0, na, na, gpio, (7), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (8), spi0_csn1, spi0, xtalo2_25m, na, gpio, (8), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (9), spi0_sclk, spi0, na, na, gpio, (9), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (10), spi0_mosi, spi0, na, na, gpio, (10), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (11), spi0_miso, spi0, na, na, gpio, (11), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (12), i2c3_scl, i2c3, xtalo4_25m, emac1, gpio, (12), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (13), i2c3_sda, i2c3, xtalo0_25m, emac1, gpio, (13), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (14), spi1_csn0, spi1, na, emac1, gpio, (14), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (15), spi1_csn1, spi1, xtalo3_25m, emac1, gpio, (15), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (16), spi1_sclk, spi1, na, emac1, gpio, (16), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (17), spi1_mosi, spi1, na, emac1, gpio, (17), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (18), spi1_miso, spi1, na, emac1, gpio, (18), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (19), qspi_hold_io3, qspi, na, emac1, gpio, (19), PINCONF_TYPE1, (1), (0), (1)),
	PINGROUP(peri, (20), qspi_sck, qspi, na, emac1, gpio, (20), PINCONF_TYPE1, (1), (0), (1)),
	PINGROUP(peri, (21), qspi_so_io1, qspi, na, emac1, gpio, (21), PINCONF_TYPE4, (1), (0), (1)),
	PINGROUP(peri, (22), qspi_si_io0, qspi, na, emac1, gpio, (22), PINCONF_TYPE1, (1), (0), (1)),
	PINGROUP(peri, (23), qspi_csn, qspi, na, emac1, gpio, (23), PINCONF_TYPE4, (1), (0), (1)),
	PINGROUP(peri, (24), qspi_wp_io2, qspi, na, emac1, gpio, (24), PINCONF_TYPE4, (1), (0), (1)),
	PINGROUP(peri, (25), xtalo1_25m, xtalo1_25m, na, emac1, gpio, (25), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (26), emmc_data4, emmc, sd_det_n, na, gpio, (26), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (27), emmc_data5, emmc, sd_wprot, na, gpio, (27), PINCONF_TYPE4, (0), (0), (0)),
	PINGROUP(peri, (28), emmc_data6, emmc, sd_1v8, na, gpio, (28), PINCONF_TYPE4, (0), (0), (0)),
	PINGROUP(peri, (29), emmc_data7, emmc, sd_bus_pow, na, gpio, (29), PINCONF_TYPE4, (0), (0), (0)),
	PINGROUP(peri, (30), emmc_strb, emmc, na, na, gpio, (30), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (31), emmc_clk, emmc, na, na, gpio, (31), PINCONF_TYPE4, (1), (0), (0)),
	PINGROUP(peri, (32), emmc_cmd, emmc, na, na, gpio, (32), PINCONF_TYPE1, (1), (0), (0)),
	PINGROUP(peri, (33), emmc_data0, emmc, na, na, gpio, (33), PINCONF_TYPE4, (1), (0), (0)),
	PINGROUP(peri, (34), emmc_data1, emmc, na, na, gpio, (34), PINCONF_TYPE4, (1), (0), (0)),
	PINGROUP(peri, (35), emmc_data2, emmc, na, na, gpio, (35), PINCONF_TYPE4, (1), (0), (0)),
	PINGROUP(peri, (36), emmc_data3, emmc, na, na, gpio, (36), PINCONF_TYPE4, (1), (0), (0)),
	PINGROUP(peri, (37), emac0_tx_en, emac0, emac1_tx_en, na, gpio, (37), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (38), emac0_tx_d3, emac0, emac1_tx_d3, na, gpio, (38), PINCONF_TYPE4, (0), (0), (0)),
	PINGROUP(peri, (39), emac0_tx_d2, emac0, emac1_tx_d2, na, gpio, (39), PINCONF_TYPE4, (0), (0), (0)),
	PINGROUP(peri, (40), emac0_tx_clk, emac0, emac1_tx_clk, na, gpio, (40), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (41), emac0_tx_d1, emac0, emac1_tx_d1, na, gpio, (41), PINCONF_TYPE4, (0), (0), (0)),
	PINGROUP(peri, (42), emac0_tx_d0, emac0, emac1_tx_d0, na, gpio, (42), PINCONF_TYPE4, (0), (0), (0)),
	PINGROUP(peri, (43), emac0_rx_clk, emac0, emac1_rx_clk, na, gpio, (43), PINCONF_TYPE4, (0), (0), (0)),
	PINGROUP(peri, (44), emac0_rx_dv, emac0, emac1_rx_dv, na, gpio, (44), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (45), emac0_rx_d3, emac0, emac1_rx_d3, na, gpio, (45), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (46), emac0_rx_d2, emac0, emac1_rx_d2, na, gpio, (46), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (47), emac0_rx_d1, emac0, emac1_rx_d1, na, gpio, (47), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (48), emac0_rx_d0, emac0, emac1_rx_d0, na, gpio, (48), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (49), emac0_mdc, emac0, emac1_mdc, na, gpio, (49), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (50), emac0_mdio, emac0, emac1_mdio, na, gpio, (50), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (51), uart0_txd, uart0, na, na, gpio, (51), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (52), uart0_rxd, uart0, na, na, gpio, (52), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (53), peri_rsto, peri_rsto, na, na, gpio, (53), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (54), gnss_int, gnssdetection, na, na, gpio, (54), PINCONF_TYPE3, (0), (0), (0)),
};
static const char *const peri_cam_pint_groups[] = {
	"peri_cam_pint",
};
static const char *const peri_gpio_groups[] = {
	"peri_cam_pint",
	"peri_sensor4_err",
	"peri_sensor5_err",
	"peri_i2c0_scl",
	"peri_i2c0_sda",
	"peri_i2c1_scl",
	"peri_i2c1_sda",
	"peri_spi0_csn0",
	"peri_spi0_csn1",
	"peri_spi0_sclk",
	"peri_spi0_mosi",
	"peri_spi0_miso",
	"peri_i2c3_scl",
	"peri_i2c3_sda",
	"peri_spi1_csn0",
	"peri_spi1_csn1",
	"peri_spi1_sclk",
	"peri_spi1_mosi",
	"peri_spi1_miso",
	"peri_qspi_hold_io3",
	"peri_qspi_sck",
	"peri_qspi_so_io1",
	"peri_qspi_si_io0",
	"peri_qspi_csn",
	"peri_qspi_wp_io2",
	"peri_xtalo1_25m",
	"peri_emmc_data4",
	"peri_emmc_data5",
	"peri_emmc_data6",
	"peri_emmc_data7",
	"peri_emmc_strb",
	"peri_emmc_clk",
	"peri_emmc_cmd",
	"peri_emmc_data0",
	"peri_emmc_data1",
	"peri_emmc_data2",
	"peri_emmc_data3",
	"peri_emac0_tx_en",
	"peri_emac0_tx_d3",
	"peri_emac0_tx_d2",
	"peri_emac0_tx_clk",
	"peri_emac0_tx_d1",
	"peri_emac0_tx_d0",
	"peri_emac0_rx_clk",
	"peri_emac0_rx_dv",
	"peri_emac0_rx_d3",
	"peri_emac0_rx_d2",
	"peri_emac0_rx_d1",
	"peri_emac0_rx_d0",
	"peri_emac0_mdc",
	"peri_emac0_mdio",
	"peri_uart0_txd",
	"peri_uart0_rxd",
	"peri_peri_rsto",
	"peri_gnss_int",
};
static const char *const peri_sensor4_err_groups[] = {
	"peri_sensor4_err",
};
static const char *const peri_i2c2_groups[] = {
	"peri_sensor4_err",
	"peri_sensor5_err",
};
static const char *const peri_sensor5_err_groups[] = {
	"peri_sensor5_err",
};
static const char *const peri_i2c0_groups[] = {
	"peri_i2c0_scl",
	"peri_i2c0_sda",
};
static const char *const peri_i2c1_groups[] = {
	"peri_i2c1_scl",
	"peri_i2c1_sda",
};
static const char *const peri_spi0_groups[] = {
	"peri_spi0_csn0",
	"peri_spi0_csn1",
	"peri_spi0_sclk",
	"peri_spi0_mosi",
	"peri_spi0_miso",
};
static const char *const peri_xtalo2_25m_groups[] = {
	"peri_spi0_csn1",
};
static const char *const peri_i2c3_groups[] = {
	"peri_i2c3_scl",
	"peri_i2c3_sda",
};
static const char *const peri_xtalo4_25m_groups[] = {
	"peri_i2c3_scl",
};
static const char *const peri_emac1_groups[] = {
	"peri_i2c3_scl",
	"peri_i2c3_sda",
	"peri_spi1_csn0",
	"peri_spi1_csn1",
	"peri_spi1_sclk",
	"peri_spi1_mosi",
	"peri_spi1_miso",
	"peri_qspi_hold_io3",
	"peri_qspi_sck",
	"peri_qspi_so_io1",
	"peri_qspi_si_io0",
	"peri_qspi_csn",
	"peri_qspi_wp_io2",
	"peri_xtalo1_25m"
};
static const char *const peri_xtalo0_25m_groups[] = {
	"peri_i2c3_sda",
};
static const char *const peri_spi1_groups[] = {
	"peri_spi1_csn0",
	"peri_spi1_csn1",
	"peri_spi1_sclk",
	"peri_spi1_mosi",
	"peri_spi1_miso",
};
static const char *const peri_xtalo3_25m_groups[] = {
	"peri_spi1_csn1",
};
static const char *const peri_qspi_groups[] = {
	"peri_qspi_hold_io3",
	"peri_qspi_sck",
	"peri_qspi_so_io1",
	"peri_qspi_si_io0",
	"peri_qspi_csn",
	"peri_qspi_wp_io2",
};
static const char *const peri_xtalo1_25m_groups[] = {
	"peri_xtalo1_25m",
};
static const char *const peri_emmc_groups[] = {
	"peri_emmc_data4",
	"peri_emmc_data5",
	"peri_emmc_data6",
	"peri_emmc_data7",
	"peri_emmc_strb",
	"peri_emmc_clk",
	"peri_emmc_cmd",
	"peri_emmc_data0",
	"peri_emmc_data1",
	"peri_emmc_data2",
	"peri_emmc_data3",
};
static const char *const peri_sd_det_n_groups[] = {
	"peri_emmc_data4",
};
static const char *const peri_sd_wprot_groups[] = {
	"peri_emmc_data5",
};
static const char *const peri_sd_1v8_groups[] = {
	"peri_emmc_data6",
};
static const char *const peri_sd_bus_pow_groups[] = {
	"peri_emmc_data7",
};
static const char *const peri_emac0_groups[] = {
	"peri_emac0_tx_en",
	"peri_emac0_tx_d3",
	"peri_emac0_tx_d2",
	"peri_emac0_tx_clk",
	"peri_emac0_tx_d1",
	"peri_emac0_tx_d0",
	"peri_emac0_rx_clk",
	"peri_emac0_rx_dv",
	"peri_emac0_rx_d3",
	"peri_emac0_rx_d2",
	"peri_emac0_rx_d1",
	"peri_emac0_rx_d0",
	"peri_emac0_mdc",
	"peri_emac0_mdio",
};
static const char *const peri_emac1_tx_en_groups[] = {
	"peri_emac0_tx_en",
};
static const char *const peri_emac1_tx_d3_groups[] = {
	"peri_emac0_tx_d3",
};
static const char *const peri_emac1_tx_d2_groups[] = {
	"peri_emac0_tx_d2",
};
static const char *const peri_emac1_tx_clk_groups[] = {
	"peri_emac0_tx_clk",
};
static const char *const peri_emac1_tx_d1_groups[] = {
	"peri_emac0_tx_d1",
};
static const char *const peri_emac1_tx_d0_groups[] = {
	"peri_emac0_tx_d0",
};
static const char *const peri_emac1_rx_clk_groups[] = {
	"peri_emac0_rx_clk",
};
static const char *const peri_emac1_rx_dv_groups[] = {
	"peri_emac0_rx_dv",
};
static const char *const peri_emac1_rx_d3_groups[] = {
	"peri_emac0_rx_d3",
};
static const char *const peri_emac1_rx_d2_groups[] = {
	"peri_emac0_rx_d2",
};
static const char *const peri_emac1_rx_d1_groups[] = {
	"peri_emac0_rx_d1",
};
static const char *const peri_emac1_rx_d0_groups[] = {
	"peri_emac0_rx_d0",
};
static const char *const peri_emac1_mdc_groups[] = {
	"peri_emac0_mdc",
};
static const char *const peri_emac1_mdio_groups[] = {
	"peri_emac0_mdio",
};
static const char *const peri_uart0_groups[] = {
	"peri_uart0_txd",
	"peri_uart0_rxd",
};
static const char *const peri_peri_rsto_groups[] = {
	"peri_peri_rsto",
};
static const char *const peri_gnssdetection_groups[] = {
	"peri_gnss_int",
};
//coverity[misra_c_2012_rule_9_5_violation:SUPPRESS], ## violation reason SYSSW_V_9.5_01
static const struct hobot_function j6b_functions_peri[] = {
	FUNCTION(peri_cam_pint),
	FUNCTION(peri_gpio),
	FUNCTION(peri_sensor4_err),
	FUNCTION(peri_sensor5_err),
	FUNCTION(peri_i2c0),
	FUNCTION(peri_i2c1),
	FUNCTION(peri_i2c2),
	FUNCTION(peri_spi0),
	FUNCTION(peri_xtalo2_25m),
	FUNCTION(peri_i2c3),
	FUNCTION(peri_xtalo4_25m),
	FUNCTION(peri_emac1),
	FUNCTION(peri_xtalo0_25m),
	FUNCTION(peri_spi1),
	FUNCTION(peri_xtalo3_25m),
	FUNCTION(peri_qspi),
	FUNCTION(peri_xtalo1_25m),
	FUNCTION(peri_emmc),
	FUNCTION(peri_sd_det_n),
	FUNCTION(peri_sd_wprot),
	FUNCTION(peri_sd_1v8),
	FUNCTION(peri_sd_bus_pow),
	FUNCTION(peri_emac0),
	FUNCTION(peri_emac1_tx_en),
	FUNCTION(peri_emac1_tx_d3),
	FUNCTION(peri_emac1_tx_d2),
	FUNCTION(peri_emac1_tx_clk),
	FUNCTION(peri_emac1_tx_d1),
	FUNCTION(peri_emac1_tx_d0),
	FUNCTION(peri_emac1_rx_clk),
	FUNCTION(peri_emac1_rx_dv),
	FUNCTION(peri_emac1_rx_d3),
	FUNCTION(peri_emac1_rx_d2),
	FUNCTION(peri_emac1_rx_d1),
	FUNCTION(peri_emac1_rx_d0),
	FUNCTION(peri_emac1_mdc),
	FUNCTION(peri_emac1_mdio),
	FUNCTION(peri_uart0),
	FUNCTION(peri_peri_rsto),
	FUNCTION(peri_gnssdetection),
};
/* Define pinctrl_pin_desc for cam */
static const struct pinctrl_pin_desc j6b_pins_cam[] = {
	PINCTRL_PIN(0, "LPWM0_DOUT0"),
	PINCTRL_PIN(1, "LPWM0_DOUT1"),
	PINCTRL_PIN(2, "LPWM0_DOUT2"),
	PINCTRL_PIN(3, "LPWM0_DOUT3"),
	PINCTRL_PIN(4, "SENSOR0_ERR"),
	PINCTRL_PIN(5, "SENSOR1_ERR"),
	PINCTRL_PIN(6, "SENSOR2_ERR"),
	PINCTRL_PIN(7, "SENSOR3_ERR"),
};

/* Declare pins for cam */
DECLARE_PINS(cam_lpwm0_dout0, 0);
DECLARE_PINS(cam_lpwm0_dout1, 1);
DECLARE_PINS(cam_lpwm0_dout2, 2);
DECLARE_PINS(cam_lpwm0_dout3, 3);
DECLARE_PINS(cam_sensor0_err, 4);
DECLARE_PINS(cam_sensor1_err, 5);
DECLARE_PINS(cam_sensor2_err, 6);
DECLARE_PINS(cam_sensor3_err, 7);


/* Declare function enum for _cam */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
enum hobot_functions_cam
{
	func_cam_lpwm0,
	func_cam_gpio,
	func_cam_sensor0_err,
	func_cam_sensor1_err,
	func_cam_sensor2_err,
	func_cam_sensor3_err,
	func_cam_na,
};
/* Declare pin groups for cam */
static const struct hobot_pingroup j6b_groups_cam[] = {
	PINGROUP(cam, (0), lpwm0_dout0, lpwm0, na, na, gpio, (0), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (1), lpwm0_dout1, lpwm0, na, na, gpio, (1), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(cam, (2), lpwm0_dout2, lpwm0, na, na, gpio, (2), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(cam, (3), lpwm0_dout3, lpwm0, na, na, gpio, (3), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(cam, (4), sensor0_err, sensor0_err, na, na, gpio, (4), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (5), sensor1_err, sensor1_err, na, na, gpio, (5), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(cam, (6), sensor2_err, sensor2_err, na, na, gpio, (6), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(cam, (7), sensor3_err, sensor3_err, na, na, gpio, (7), PINCONF_TYPE3, (0), (0), (0)),
};
static const char *const cam_lpwm0_groups[] = {
	"cam_lpwm0_dout0",
	"cam_lpwm0_dout1",
	"cam_lpwm0_dout2",
	"cam_lpwm0_dout3",
};
static const char *const cam_gpio_groups[] = {
	"cam_lpwm0_dout0",
	"cam_lpwm0_dout1",
	"cam_lpwm0_dout2",
	"cam_lpwm0_dout3",
	"cam_sensor0_err",
	"cam_sensor1_err",
	"cam_sensor2_err",
	"cam_sensor3_err",
};
static const char *const cam_sensor0_err_groups[] = {
	"cam_sensor0_err",
};
static const char *const cam_sensor1_err_groups[] = {
	"cam_sensor1_err",
};
static const char *const cam_sensor2_err_groups[] = {
	"cam_sensor2_err",
};
static const char *const cam_sensor3_err_groups[] = {
	"cam_sensor3_err",
};
//coverity[misra_c_2012_rule_9_5_violation:SUPPRESS], ## violation reason SYSSW_V_9.5_01
static const struct hobot_function j6b_functions_cam[] = {
	FUNCTION(cam_lpwm0),
	FUNCTION(cam_gpio),
	FUNCTION(cam_sensor0_err),
	FUNCTION(cam_sensor1_err),
	FUNCTION(cam_sensor2_err),
	FUNCTION(cam_sensor3_err),
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct hobot_pinctrl_soc_data j6b_pinctrl_data[] = {

	{
		.name = "peri",
		.pins = j6b_pins_peri,
		.npins = (uint32_t)ARRAY_SIZE(j6b_pins_peri),
		.functions = j6b_functions_peri,
		.nfunctions = (uint32_t)ARRAY_SIZE(j6b_functions_peri),
		.groups = j6b_groups_peri,
		.ngroups = (uint32_t)ARRAY_SIZE(j6b_groups_peri),
		.ngpios = (uint32_t)ARRAY_SIZE(j6b_groups_peri),
	},

	{
		.name = "cam",
		.pins = j6b_pins_cam,
		.npins = (uint32_t)ARRAY_SIZE(j6b_pins_cam),
		.functions = j6b_functions_cam,
		.nfunctions = (uint32_t)ARRAY_SIZE(j6b_functions_cam),
		.groups = j6b_groups_cam,
		.ngroups = (uint32_t)ARRAY_SIZE(j6b_groups_cam),
		.ngpios = (uint32_t)ARRAY_SIZE(j6b_groups_cam),
	},

};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
int32_t j6b_pinctrl_probe(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return hobot_pinctrl_init(pdev, j6b_pinctrl_data, ARRAY_SIZE(j6b_pinctrl_data));
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t j6b_pinctrl_init()
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device("j6b-pinctrl",  "horizon,j6b-pinctrl", j6b_pinctrl_probe);
    if (pdev == NULL) {
		osal_pr_err("Can not find pinctrl\n");
		return -1;
	}
	return 0;
}

#ifdef __linux__
static int32_t j6b_pinctrl_suspend(struct device *dev)
{
	int32_t ret = 0;
	dev_info(dev, "%s\n", __func__);
	return ret;
}

static int32_t j6b_pinctrl_resume(struct device *dev)
{
	int32_t ret = 0;
	dev_info(dev, "%s\n", __func__);
	return ret;
}

static const struct dev_pm_ops pinctrl_pm_ops = {
	.suspend = j6b_pinctrl_suspend,
	.resume = j6b_pinctrl_resume,
};

static const struct of_device_id j6b_pinctrl_of_match[] = {
	{
		.compatible = "horizon,j6b-pinctrl",
	},
	{},
};

static struct platform_driver j6b_pinctrl_driver = {
	.driver = {
		.name = "j6b-pinctrl",
		.of_match_table = j6b_pinctrl_of_match,
		.pm = &pinctrl_pm_ops,
	},
	.probe = j6b_pinctrl_probe,
};

module_platform_driver(j6b_pinctrl_driver);

MODULE_DESCRIPTION("Hobot J6 pinctrl driver");
MODULE_LICENSE("GPL v2");
#endif

