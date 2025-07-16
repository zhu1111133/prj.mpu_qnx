
/* This file is auto-generated from the J6E pin-documents(v0.0.14) */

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

#include <of_fdt.h>
// #include <linux/err.h>
// #include <linux/platform_device.h>
#include <pinconf-generic.h>
#include <pinmux.h>
#include <pinconf.h>
#include <pinctrl.h>


#include "pinctrl-hobot.h"
#include "pinctrl-osdep.h"

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
uint32_t gpio_num = 512;
/* Define pins for peri */
static const struct pinctrl_pin_desc j6e_pins_peri[] = {
	PINCTRL_PIN(0, "UFS_REF_CLK"),
	PINCTRL_PIN(1, "UFS_RSTO"),
	PINCTRL_PIN(2, "EMAC_MDC_HSI0"),
	PINCTRL_PIN(3, "EMAC_MDIO_HSI0"),
	PINCTRL_PIN(4, "SD_CLK"),
	PINCTRL_PIN(5, "SD_CMD"),
	PINCTRL_PIN(6, "SD_DATA0"),
	PINCTRL_PIN(7, "SD_DATA1"),
	PINCTRL_PIN(8, "SD_DATA2"),
	PINCTRL_PIN(9, "SD_DATA3"),
	PINCTRL_PIN(10, "SD_DATA4"),
	PINCTRL_PIN(11, "SD_DATA5"),
	PINCTRL_PIN(12, "SD_DATA6"),
	PINCTRL_PIN(13, "SD_DATA7"),
	PINCTRL_PIN(14, "SD_DATA_STRB"),
	PINCTRL_PIN(15, "SD_DET_N"),
	PINCTRL_PIN(16, "SD_WPROT"),
	PINCTRL_PIN(17, "I2C5_SCL"),
	PINCTRL_PIN(18, "I2C5_SDA"),
	PINCTRL_PIN(19, "SPI0_CSN0"),
	PINCTRL_PIN(20, "SPI0_CSN1"),
	PINCTRL_PIN(21, "SPI0_MOSI"),
	PINCTRL_PIN(22, "SPI0_MISO"),
	PINCTRL_PIN(23, "SPI0_SCLK"),
	PINCTRL_PIN(24, "SPI1_CSN0"),
	PINCTRL_PIN(25, "SPI1_CSN1"),
	PINCTRL_PIN(26, "SPI1_MOSI"),
	PINCTRL_PIN(27, "SPI1_MISO"),
	PINCTRL_PIN(28, "SPI1_SCLK"),
	PINCTRL_PIN(29, "UART0_TXD"),
	PINCTRL_PIN(30, "UART0_RXD"),
	PINCTRL_PIN(31, "UART0_RTSN"),
	PINCTRL_PIN(32, "UART0_CTSN"),
	PINCTRL_PIN(33, "UART1_TXD"),
	PINCTRL_PIN(34, "UART1_RXD"),
	PINCTRL_PIN(35, "PCM0_MCLK"),
	PINCTRL_PIN(36, "PCM0_BCLK"),
	PINCTRL_PIN(37, "PCM0_FSYNC"),
	PINCTRL_PIN(38, "PCM0_DATA0"),
	PINCTRL_PIN(39, "PCM0_DATA1"),
};

/* Declare pins for peri */
DECLARE_PINS(peri_ufs_ref_clk, 0);
DECLARE_PINS(peri_ufs_rsto, 1);
DECLARE_PINS(peri_emac_mdc_hsi0, 2);
DECLARE_PINS(peri_emac_mdio_hsi0, 3);
DECLARE_PINS(peri_sd_clk, 4);
DECLARE_PINS(peri_sd_cmd, 5);
DECLARE_PINS(peri_sd_data0, 6);
DECLARE_PINS(peri_sd_data1, 7);
DECLARE_PINS(peri_sd_data2, 8);
DECLARE_PINS(peri_sd_data3, 9);
DECLARE_PINS(peri_sd_data4, 10);
DECLARE_PINS(peri_sd_data5, 11);
DECLARE_PINS(peri_sd_data6, 12);
DECLARE_PINS(peri_sd_data7, 13);
DECLARE_PINS(peri_sd_data_strb, 14);
DECLARE_PINS(peri_sd_det_n, 15);
DECLARE_PINS(peri_sd_wprot, 16);
DECLARE_PINS(peri_i2c5_scl, 17);
DECLARE_PINS(peri_i2c5_sda, 18);
DECLARE_PINS(peri_spi0_csn0, 19);
DECLARE_PINS(peri_spi0_csn1, 20);
DECLARE_PINS(peri_spi0_mosi, 21);
DECLARE_PINS(peri_spi0_miso, 22);
DECLARE_PINS(peri_spi0_sclk, 23);
DECLARE_PINS(peri_spi1_csn0, 24);
DECLARE_PINS(peri_spi1_csn1, 25);
DECLARE_PINS(peri_spi1_mosi, 26);
DECLARE_PINS(peri_spi1_miso, 27);
DECLARE_PINS(peri_spi1_sclk, 28);
DECLARE_PINS(peri_uart0_txd, 29);
DECLARE_PINS(peri_uart0_rxd, 30);
DECLARE_PINS(peri_uart0_rtsn, 31);
DECLARE_PINS(peri_uart0_ctsn, 32);
DECLARE_PINS(peri_uart1_txd, 33);
DECLARE_PINS(peri_uart1_rxd, 34);
DECLARE_PINS(peri_pcm0_mclk, 35);
DECLARE_PINS(peri_pcm0_bclk, 36);
DECLARE_PINS(peri_pcm0_fsync, 37);
DECLARE_PINS(peri_pcm0_data0, 38);
DECLARE_PINS(peri_pcm0_data1, 39);


/* Declare function enum for _peri */
enum hobot_functions_peri
{
	func_peri_ufs,
	func_peri_emac,
	func_peri_clkout,
	func_peri_gpio,
	func_peri_sd,
	func_peri_pcm1_bclk,
	func_peri_pcm1_fsync,
	func_peri_i2c5,
	func_peri_uart2_rxd,
	func_peri_uart2_txd,
	func_peri_spi0,
	func_peri_uart3_rxd,
	func_peri_spi1,
	func_peri_uart3_txd,
	func_peri_uart0,
	func_peri_pcm1_mclk,
	func_peri_uart1,
	func_peri_pcm1_data1,
	func_peri_pcm1_data0,
	func_peri_pcm0,
	func_peri_na,
};
/* Declare pin groups for peri */
static const struct hobot_pingroup j6e_groups_peri[] = {
	PINGROUP(peri, (0), ufs_ref_clk, ufs, na, na, na, (0), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (1), ufs_rsto, ufs, na, na, na, (1), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (2), emac_mdc_hsi0, emac, clkout, na, gpio, (2), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (3), emac_mdio_hsi0, emac, na, na, gpio, (3), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (4), sd_clk, sd, na, na, gpio, (4), PINCONF_TYPE0, (1), (0), (1)),
	PINGROUP(peri, (5), sd_cmd, sd, na, na, gpio, (5), PINCONF_TYPE0, (1), (0), (1)),
	PINGROUP(peri, (6), sd_data0, sd, na, na, gpio, (6), PINCONF_TYPE4, (1), (0), (1)),
	PINGROUP(peri, (7), sd_data1, sd, na, na, gpio, (7), PINCONF_TYPE4, (1), (0), (1)),
	PINGROUP(peri, (8), sd_data2, sd, na, na, gpio, (8), PINCONF_TYPE4, (1), (0), (1)),
	PINGROUP(peri, (9), sd_data3, sd, na, na, gpio, (9), PINCONF_TYPE4, (1), (0), (1)),
	PINGROUP(peri, (10), sd_data4, sd, na, na, gpio, (10), PINCONF_TYPE4, (1), (0), (0)),
	PINGROUP(peri, (11), sd_data5, sd, na, na, gpio, (11), PINCONF_TYPE4, (1), (0), (0)),
	PINGROUP(peri, (12), sd_data6, sd, na, na, gpio, (12), PINCONF_TYPE4, (1), (0), (0)),
	PINGROUP(peri, (13), sd_data7, sd, na, na, gpio, (13), PINCONF_TYPE4, (1), (0), (0)),
	PINGROUP(peri, (14), sd_data_strb, sd, na, na, gpio, (14), PINCONF_TYPE4, (1), (0), (0)),
	PINGROUP(peri, (15), sd_det_n, sd, pcm1_bclk, na, gpio, (15), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (16), sd_wprot, sd, pcm1_fsync, na, gpio, (16), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (17), i2c5_scl, i2c5, uart2_rxd, na, gpio, (17), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (18), i2c5_sda, i2c5, uart2_txd, na, gpio, (18), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (19), spi0_csn0, spi0, na, na, gpio, (19), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (20), spi0_csn1, spi0, uart3_rxd, na, gpio, (20), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (21), spi0_mosi, spi0, na, na, gpio, (21), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (22), spi0_miso, spi0, na, na, gpio, (22), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (23), spi0_sclk, spi0, na, na, gpio, (23), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (24), spi1_csn0, spi1, na, na, gpio, (24), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (25), spi1_csn1, spi1, uart3_txd, na, gpio, (25), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (26), spi1_mosi, spi1, na, na, gpio, (26), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (27), spi1_miso, spi1, na, na, gpio, (27), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (28), spi1_sclk, spi1, na, na, gpio, (28), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (29), uart0_txd, uart0, na, na, gpio, (29), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (30), uart0_rxd, uart0, na, na, gpio, (30), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (31), uart0_rtsn, uart0, pcm1_mclk, na, gpio, (31), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (32), uart0_ctsn, uart0, na, na, gpio, (32), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (33), uart1_txd, uart1, pcm1_data1, na, gpio, (33), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (34), uart1_rxd, uart1, pcm1_data0, na, gpio, (34), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (35), pcm0_mclk, pcm0, na, na, gpio, (35), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(peri, (36), pcm0_bclk, pcm0, na, na, gpio, (36), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (37), pcm0_fsync, pcm0, na, na, gpio, (37), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (38), pcm0_data0, pcm0, na, na, gpio, (38), PINCONF_TYPE3, (0), (0), (0)),
	PINGROUP(peri, (39), pcm0_data1, pcm0, na, na, gpio, (39), PINCONF_TYPE2, (0), (0), (0)),
};
static const char *const peri_ufs_groups[] = {
	"peri_ufs_ref_clk",
	"peri_ufs_rsto",
};
static const char *const peri_emac_groups[] = {
	"peri_emac_mdc_hsi0",
	"peri_emac_mdio_hsi0",
};
static const char *const peri_clkout_groups[] = {
	"peri_emac_mdc_hsi0",
};
static const char *const peri_gpio_groups[] = {
	"peri_emac_mdc_hsi0",
	"peri_emac_mdio_hsi0",
	"peri_sd_clk",
	"peri_sd_cmd",
	"peri_sd_data0",
	"peri_sd_data1",
	"peri_sd_data2",
	"peri_sd_data3",
	"peri_sd_data4",
	"peri_sd_data5",
	"peri_sd_data6",
	"peri_sd_data7",
	"peri_sd_data_strb",
	"peri_sd_det_n",
	"peri_sd_wprot",
	"peri_i2c5_scl",
	"peri_i2c5_sda",
	"peri_spi0_csn0",
	"peri_spi0_csn1",
	"peri_spi0_mosi",
	"peri_spi0_miso",
	"peri_spi0_sclk",
	"peri_spi1_csn0",
	"peri_spi1_csn1",
	"peri_spi1_mosi",
	"peri_spi1_miso",
	"peri_spi1_sclk",
	"peri_uart0_txd",
	"peri_uart0_rxd",
	"peri_uart0_rtsn",
	"peri_uart0_ctsn",
	"peri_uart1_txd",
	"peri_uart1_rxd",
	"peri_pcm0_mclk",
	"peri_pcm0_bclk",
	"peri_pcm0_fsync",
	"peri_pcm0_data0",
	"peri_pcm0_data1",
};
static const char *const peri_sd_groups[] = {
	"peri_sd_clk",
	"peri_sd_cmd",
	"peri_sd_data0",
	"peri_sd_data1",
	"peri_sd_data2",
	"peri_sd_data3",
	"peri_sd_data4",
	"peri_sd_data5",
	"peri_sd_data6",
	"peri_sd_data7",
	"peri_sd_data_strb",
	"peri_sd_det_n",
	"peri_sd_wprot",
};
static const char *const peri_pcm1_bclk_groups[] = {
	"peri_sd_det_n",
};
static const char *const peri_pcm1_fsync_groups[] = {
	"peri_sd_wprot",
};
static const char *const peri_i2c5_groups[] = {
	"peri_i2c5_scl",
	"peri_i2c5_sda",
};
static const char *const peri_uart2_rxd_groups[] = {
	"peri_i2c5_scl",
};
static const char *const peri_uart2_txd_groups[] = {
	"peri_i2c5_sda",
};
static const char *const peri_spi0_groups[] = {
	"peri_spi0_csn0",
	"peri_spi0_csn1",
	"peri_spi0_mosi",
	"peri_spi0_miso",
	"peri_spi0_sclk",
};
static const char *const peri_uart3_rxd_groups[] = {
	"peri_spi0_csn1",
};
static const char *const peri_spi1_groups[] = {
	"peri_spi1_csn0",
	"peri_spi1_csn1",
	"peri_spi1_mosi",
	"peri_spi1_miso",
	"peri_spi1_sclk",
};
static const char *const peri_uart3_txd_groups[] = {
	"peri_spi1_csn1",
};
static const char *const peri_uart0_groups[] = {
	"peri_uart0_txd",
	"peri_uart0_rxd",
	"peri_uart0_rtsn",
	"peri_uart0_ctsn",
};
static const char *const peri_pcm1_mclk_groups[] = {
	"peri_uart0_rtsn",
};
static const char *const peri_uart1_groups[] = {
	"peri_uart1_txd",
	"peri_uart1_rxd",
};
static const char *const peri_pcm1_data1_groups[] = {
	"peri_uart1_txd",
};
static const char *const peri_pcm1_data0_groups[] = {
	"peri_uart1_rxd",
};
static const char *const peri_pcm0_groups[] = {
	"peri_pcm0_mclk",
	"peri_pcm0_bclk",
	"peri_pcm0_fsync",
	"peri_pcm0_data0",
	"peri_pcm0_data1",
};
static const struct hobot_function j6e_functions_peri[20] = {
	FUNCTION(peri_ufs),
	FUNCTION(peri_emac),
	FUNCTION(peri_clkout),
	FUNCTION(peri_gpio),
	FUNCTION(peri_sd),
	FUNCTION(peri_pcm1_bclk),
	FUNCTION(peri_pcm1_fsync),
	FUNCTION(peri_i2c5),
	FUNCTION(peri_uart2_rxd),
	FUNCTION(peri_uart2_txd),
	FUNCTION(peri_spi0),
	FUNCTION(peri_uart3_rxd),
	FUNCTION(peri_spi1),
	FUNCTION(peri_uart3_txd),
	FUNCTION(peri_uart0),
	FUNCTION(peri_pcm1_mclk),
	FUNCTION(peri_uart1),
	FUNCTION(peri_pcm1_data1),
	FUNCTION(peri_pcm1_data0),
	FUNCTION(peri_pcm0),
};
/* Define pins for cam */
static const struct pinctrl_pin_desc j6e_pins_cam[] = {
	PINCTRL_PIN(0, "LPWM0_DOUT0"),
	PINCTRL_PIN(1, "LPWM0_DOUT1"),
	PINCTRL_PIN(2, "LPWM0_DOUT2"),
	PINCTRL_PIN(3, "LPWM0_DOUT3"),
	PINCTRL_PIN(4, "LPWM1_DOUT0"),
	PINCTRL_PIN(5, "LPWM1_DOUT1"),
	PINCTRL_PIN(6, "LPWM1_DOUT2"),
	PINCTRL_PIN(7, "LPWM1_DOUT3"),
	PINCTRL_PIN(8, "I2C0_SCL"),
	PINCTRL_PIN(9, "I2C0_SDA"),
	PINCTRL_PIN(10, "I2C1_SCL"),
	PINCTRL_PIN(11, "I2C1_SDA"),
	PINCTRL_PIN(12, "I2C2_SCL"),
	PINCTRL_PIN(13, "I2C2_SDA"),
	PINCTRL_PIN(14, "I2C3_SCL"),
	PINCTRL_PIN(15, "I2C3_SDA"),
	PINCTRL_PIN(16, "I2C4_SCL"),
	PINCTRL_PIN(17, "I2C4_SDA"),
};

/* Declare pins for cam */
DECLARE_PINS(cam_lpwm0_dout0, 0);
DECLARE_PINS(cam_lpwm0_dout1, 1);
DECLARE_PINS(cam_lpwm0_dout2, 2);
DECLARE_PINS(cam_lpwm0_dout3, 3);
DECLARE_PINS(cam_lpwm1_dout0, 4);
DECLARE_PINS(cam_lpwm1_dout1, 5);
DECLARE_PINS(cam_lpwm1_dout2, 6);
DECLARE_PINS(cam_lpwm1_dout3, 7);
DECLARE_PINS(cam_i2c0_scl, 8);
DECLARE_PINS(cam_i2c0_sda, 9);
DECLARE_PINS(cam_i2c1_scl, 10);
DECLARE_PINS(cam_i2c1_sda, 11);
DECLARE_PINS(cam_i2c2_scl, 12);
DECLARE_PINS(cam_i2c2_sda, 13);
DECLARE_PINS(cam_i2c3_scl, 14);
DECLARE_PINS(cam_i2c3_sda, 15);
DECLARE_PINS(cam_i2c4_scl, 16);
DECLARE_PINS(cam_i2c4_sda, 17);


/* Declare function enum for _cam */
enum hobot_functions_cam
{
	func_cam_lpwm0,
	func_cam_gpio,
	func_cam_lpwm1,
	func_cam_emac_mdc_hsi1_1,
	func_cam_emac_mdio_hsi1_1,
	func_cam_clkout,
	func_cam_i2c0,
	func_cam_i2c1,
	func_cam_i2c2,
	func_cam_i2c3,
	func_cam_i2c4,
	func_cam_na,
};
/* Declare pin groups for cam */
static const struct hobot_pingroup j6e_groups_cam[] = {
	PINGROUP(cam, (0), lpwm0_dout0, lpwm0, na, na, gpio, (0), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (1), lpwm0_dout1, lpwm0, na, na, gpio, (1), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (2), lpwm0_dout2, lpwm0, na, na, gpio, (2), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (3), lpwm0_dout3, lpwm0, na, na, gpio, (3), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (4), lpwm1_dout0, lpwm1, na, na, gpio, (4), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (5), lpwm1_dout1, lpwm1, na, na, gpio, (5), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (6), lpwm1_dout2, lpwm1, emac_mdc_hsi1_1, na, gpio, (6), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (7), lpwm1_dout3, lpwm1, emac_mdio_hsi1_1, clkout, gpio, (7), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (8), i2c0_scl, i2c0, na, na, gpio, (8), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (9), i2c0_sda, i2c0, na, na, gpio, (9), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (10), i2c1_scl, i2c1, na, na, gpio, (10), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (11), i2c1_sda, i2c1, na, na, gpio, (11), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (12), i2c2_scl, i2c2, na, na, gpio, (12), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (13), i2c2_sda, i2c2, na, na, gpio, (13), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (14), i2c3_scl, i2c3, na, na, gpio, (14), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (15), i2c3_sda, i2c3, na, na, gpio, (15), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (16), i2c4_scl, i2c4, na, na, gpio, (16), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (17), i2c4_sda, i2c4, na, na, gpio, (17), PINCONF_TYPE2, (0), (0), (0)),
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
	"cam_lpwm1_dout0",
	"cam_lpwm1_dout1",
	"cam_lpwm1_dout2",
	"cam_lpwm1_dout3",
	"cam_i2c0_scl",
	"cam_i2c0_sda",
	"cam_i2c1_scl",
	"cam_i2c1_sda",
	"cam_i2c2_scl",
	"cam_i2c2_sda",
	"cam_i2c3_scl",
	"cam_i2c3_sda",
	"cam_i2c4_scl",
	"cam_i2c4_sda",
};
static const char *const cam_lpwm1_groups[] = {
	"cam_lpwm1_dout0",
	"cam_lpwm1_dout1",
	"cam_lpwm1_dout2",
	"cam_lpwm1_dout3",
};
static const char *const cam_emac_mdc_hsi1_1_groups[] = {
	"cam_lpwm1_dout2",
};
static const char *const cam_emac_mdio_hsi1_1_groups[] = {
	"cam_lpwm1_dout3",
};
static const char *const cam_clkout_groups[] = {
	"cam_lpwm1_dout3",
};
static const char *const cam_i2c0_groups[] = {
	"cam_i2c0_scl",
	"cam_i2c0_sda",
};
static const char *const cam_i2c1_groups[] = {
	"cam_i2c1_scl",
	"cam_i2c1_sda",
};
static const char *const cam_i2c2_groups[] = {
	"cam_i2c2_scl",
	"cam_i2c2_sda",
};
static const char *const cam_i2c3_groups[] = {
	"cam_i2c3_scl",
	"cam_i2c3_sda",
};
static const char *const cam_i2c4_groups[] = {
	"cam_i2c4_scl",
	"cam_i2c4_sda",
};
static const struct hobot_function j6e_functions_cam[11] = {
	FUNCTION(cam_lpwm0),
	FUNCTION(cam_gpio),
	FUNCTION(cam_lpwm1),
	FUNCTION(cam_emac_mdc_hsi1_1),
	FUNCTION(cam_emac_mdio_hsi1_1),
	FUNCTION(cam_clkout),
	FUNCTION(cam_i2c0),
	FUNCTION(cam_i2c1),
	FUNCTION(cam_i2c2),
	FUNCTION(cam_i2c3),
	FUNCTION(cam_i2c4),
};
/* Define pins for video */
static const struct pinctrl_pin_desc j6e_pins_video[] = {
	PINCTRL_PIN(0, "GNSS_INT"),
	PINCTRL_PIN(1, "PERI_RSTO"),
	PINCTRL_PIN(2, "CAM_PINT"),
	PINCTRL_PIN(3, "SD_1V8"),
	PINCTRL_PIN(4, "SD_BUS_POW"),
	PINCTRL_PIN(5, "SENSOR0_ERR"),
	PINCTRL_PIN(6, "SENSOR1_ERR"),
	PINCTRL_PIN(7, "SENSOR2_ERR"),
	PINCTRL_PIN(8, "SENSOR3_ERR"),
	PINCTRL_PIN(9, "SENSOR4_ERR"),
	PINCTRL_PIN(10, "SENSOR5_ERR"),
	PINCTRL_PIN(11, "SENSOR6_ERR"),
	PINCTRL_PIN(12, "SENSOR7_ERR"),
	PINCTRL_PIN(13, "SENSOR8_ERR"),
	PINCTRL_PIN(14, "SENSOR9_ERR"),
	PINCTRL_PIN(15, "SENSOR10_ERR"),
	PINCTRL_PIN(16, "SENSOR11_ERR"),
};

/* Declare pins for video */
DECLARE_PINS(video_gnss_int, 0);
DECLARE_PINS(video_peri_rsto, 1);
DECLARE_PINS(video_cam_pint, 2);
DECLARE_PINS(video_sd_1v8, 3);
DECLARE_PINS(video_sd_bus_pow, 4);
DECLARE_PINS(video_sensor0_err, 5);
DECLARE_PINS(video_sensor1_err, 6);
DECLARE_PINS(video_sensor2_err, 7);
DECLARE_PINS(video_sensor3_err, 8);
DECLARE_PINS(video_sensor4_err, 9);
DECLARE_PINS(video_sensor5_err, 10);
DECLARE_PINS(video_sensor6_err, 11);
DECLARE_PINS(video_sensor7_err, 12);
DECLARE_PINS(video_sensor8_err, 13);
DECLARE_PINS(video_sensor9_err, 14);
DECLARE_PINS(video_sensor10_err, 15);
DECLARE_PINS(video_sensor11_err, 16);


/* Declare function enum for _video */
enum hobot_functions_video
{
	func_video_gpio,
	func_video_peri_rsto,
	func_video_sd,
	func_video_lpwm2_dout0,
	func_video_lpwm2_dout1,
	func_video_sensor0_err,
	func_video_sensor1,
	func_video_sensor2_err,
	func_video_sensor3_err,
	func_video_sensor4_err,
	func_video_sensor5_err,
	func_video_sensor6_err,
	func_video_sensor7_err,
	func_video_sensor8_err,
	func_video_sensor9_err,
	func_video_sensor10_err,
	func_video_sensor11_err,
	func_video_na,
};
/* Declare pin groups for video */
static const struct hobot_pingroup j6e_groups_video[] = {
	PINGROUP(video, (0), gnss_int, na, na, na, gpio, (0), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (1), peri_rsto, peri_rsto, na, na, gpio, (1), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (2), cam_pint, na, na, na, gpio, (2), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (3), sd_1v8, sd, lpwm2_dout0, na, gpio, (3), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (4), sd_bus_pow, sd, lpwm2_dout1, na, gpio, (4), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (5), sensor0_err, sensor0_err, na, na, gpio, (5), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (6), sensor1_err, sensor1, na, na, gpio, (6), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (7), sensor2_err, sensor2_err, na, na, gpio, (7), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (8), sensor3_err, sensor3_err, na, na, gpio, (8), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (9), sensor4_err, sensor4_err, na, na, gpio, (9), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (10), sensor5_err, sensor5_err, na, na, gpio, (10), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (11), sensor6_err, sensor6_err, na, na, gpio, (11), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (12), sensor7_err, sensor7_err, na, na, gpio, (12), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (13), sensor8_err, sensor8_err, na, na, gpio, (13), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (14), sensor9_err, sensor9_err, na, na, gpio, (14), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (15), sensor10_err, sensor10_err, na, na, gpio, (15), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(video, (16), sensor11_err, sensor11_err, na, na, gpio, (16), PINCONF_TYPE2, (0), (0), (0)),
};
static const char *const video_gpio_groups[] = {
	"video_gnss_int",
	"video_peri_rsto",
	"video_cam_pint",
	"video_sd_1v8",
	"video_sd_bus_pow",
	"video_sensor0_err",
	"video_sensor1_err",
	"video_sensor2_err",
	"video_sensor3_err",
	"video_sensor4_err",
	"video_sensor5_err",
	"video_sensor6_err",
	"video_sensor7_err",
	"video_sensor8_err",
	"video_sensor9_err",
	"video_sensor10_err",
	"video_sensor11_err",
};
static const char *const video_peri_rsto_groups[] = {
	"video_peri_rsto",
};
static const char *const video_sd_groups[] = {
	"video_sd_1v8",
	"video_sd_bus_pow",
};
static const char *const video_lpwm2_dout0_groups[] = {
	"video_sd_1v8",
};
static const char *const video_lpwm2_dout1_groups[] = {
	"video_sd_bus_pow",
};
static const char *const video_sensor0_err_groups[] = {
	"video_sensor0_err",
};
static const char *const video_sensor1_groups[] = {
	"video_sensor1_err",
};
static const char *const video_sensor2_err_groups[] = {
	"video_sensor2_err",
};
static const char *const video_sensor3_err_groups[] = {
	"video_sensor3_err",
};
static const char *const video_sensor4_err_groups[] = {
	"video_sensor4_err",
};
static const char *const video_sensor5_err_groups[] = {
	"video_sensor5_err",
};
static const char *const video_sensor6_err_groups[] = {
	"video_sensor6_err",
};
static const char *const video_sensor7_err_groups[] = {
	"video_sensor7_err",
};
static const char *const video_sensor8_err_groups[] = {
	"video_sensor8_err",
};
static const char *const video_sensor9_err_groups[] = {
	"video_sensor9_err",
};
static const char *const video_sensor10_err_groups[] = {
	"video_sensor10_err",
};
static const char *const video_sensor11_err_groups[] = {
	"video_sensor11_err",
};
static const struct hobot_function j6e_functions_video[17] = {
	FUNCTION(video_gpio),
	FUNCTION(video_peri_rsto),
	FUNCTION(video_sd),
	FUNCTION(video_lpwm2_dout0),
	FUNCTION(video_lpwm2_dout1),
	FUNCTION(video_sensor0_err),
	FUNCTION(video_sensor1),
	FUNCTION(video_sensor2_err),
	FUNCTION(video_sensor3_err),
	FUNCTION(video_sensor4_err),
	FUNCTION(video_sensor5_err),
	FUNCTION(video_sensor6_err),
	FUNCTION(video_sensor7_err),
	FUNCTION(video_sensor8_err),
	FUNCTION(video_sensor9_err),
	FUNCTION(video_sensor10_err),
	FUNCTION(video_sensor11_err),
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct hobot_pinctrl_soc_data j6e_pinctrl_data[] = {

	{
		.name = "peri",
		.pins = j6e_pins_peri,
		.npins = (uint32_t)ARRAY_SIZE(j6e_pins_peri),
		.functions = j6e_functions_peri,
		.nfunctions = (uint32_t)ARRAY_SIZE(j6e_functions_peri),
		.groups = j6e_groups_peri,
		.ngroups = (uint32_t)ARRAY_SIZE(j6e_groups_peri),
		.ngpios = (uint32_t)ARRAY_SIZE(j6e_groups_peri),
	},

	{
		.name = "cam",
		.pins = j6e_pins_cam,
		.npins = (uint32_t)ARRAY_SIZE(j6e_pins_cam),
		.functions = j6e_functions_cam,
		.nfunctions = (uint32_t)ARRAY_SIZE(j6e_functions_cam),
		.groups = j6e_groups_cam,
		.ngroups = (uint32_t)ARRAY_SIZE(j6e_groups_cam),
		.ngpios = (uint32_t)ARRAY_SIZE(j6e_groups_cam),
	},

	{
		.name = "video",
		.pins = j6e_pins_video,
		.npins = (uint32_t)ARRAY_SIZE(j6e_pins_video),
		.functions = j6e_functions_video,
		.nfunctions = (uint32_t)ARRAY_SIZE(j6e_functions_video),
		.groups = j6e_groups_video,
		.ngroups = (uint32_t)ARRAY_SIZE(j6e_groups_video),
		.ngpios = (uint32_t)ARRAY_SIZE(j6e_groups_video),
	},

};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
int32_t j6e_pinctrl_probe(struct platform_device *pdev)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = hobot_pinctrl_init(pdev, j6e_pinctrl_data, (uint32_t)ARRAY_SIZE(j6e_pinctrl_data));
	if (ret) {
		osal_pr_err("hobot pinctrl init failed, ret = %d \n", ret);
		return ret;
	}
	ret = pinctrl_cdev_create();
	if (ret) {
		osal_pr_err("pinctrl cdev create failed, ret = %d \n", ret);
		return ret;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int gpio_dts_parse(struct platform_device *pdev)
{
	struct device_node *np, *sub_np;
	np = pdev->dev.of_node;
	struct resource *res;
	int ret;
	struct pinctrl_gpio_range *range;
	char buffer[64];
	struct pinctrl_dev *pctrl;
	struct device_node *p;
	phandle parent;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	range = osal_kzalloc(sizeof(*range), OSAL_KMALLOC_KERNEL);
	if (range == NULL) {
		osal_pr_err("failed to allocate pin ranges\n");
		return -ENOMEM;
	}

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res == NULL) {
		osal_pr_err("Can't get gpio resource error\n");
		ret = -ENODEV;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}
	sprintf(buffer, "%lx.gpio", res->start);
	sub_np = np->child;
	if (sub_np == NULL) {
        osal_pr_err("Failed to find gpio-controller node\n");
        ret = -ENODEV;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
    }

	ret = of_property_read_u32(sub_np, "snps,nr-gpios", &range->npins);
    if (ret) {
        osal_pr_err("Failed to read snps,nr-gpios property\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
    }
	ret = of_property_read_u32_index(sub_np, "gpio-ranges", 2, &range->pin_base);
	if (ret) {
        osal_pr_err("Failed to read snps,nr-gpios property\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
    }
	osal_pr_info("buffer %s\n", buffer);
	osal_pr_info("range->npins %d\n", range->npins);
	osal_pr_info("range->pin_base %d\n", range->pin_base);

	if((of_property_read_u32_index(sub_np, "gpio-ranges", 0, &parent))) {
		osal_pr_err("of_property_read_u32_index 0 failed\n");
		ret = -ENOTSUP;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}
	p = of_find_node_by_phandle(parent);
	if (!((p != NULL) && (p->dev != NULL))) {
		osal_pr_err("of_find_node_by_phandle failed\n");
		ret = -ENOTSUP;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	range->id = 0;
	range->name = strdup(buffer);
	range->base = gpio_num - range->npins;
	gpio_num = gpio_num - range->npins;
	pctrl = (struct pinctrl_dev *)dev_get_drvdata(p->dev);
	pinctrl_add_gpio_range(pctrl, range);
	return 0;
error:
	osal_kfree(range);
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void* j6e_pinctrl_init(void *arg)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device("j6e-pinctrl",  "horizon,j6e-pinctrl", j6e_pinctrl_probe);
    if (pdev == NULL) {
		osal_pr_err("Can not find pinctrl\n");
	}
	pdev = qnx_drv_register_device("gpio", "snps,dw-apb-gpio", gpio_dts_parse);
	if (pdev == NULL) {
		osal_pr_err("Can not find gpio device\n");
	}
	return NULL;
}
// //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
// //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
// //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
// subsys_initcall(j6e_pinctrl_init);

// static void __exit j6e_pinctrl_exit(void)
// {
//        platform_driver_unregister(&j6e_pinctrl_driver);
// }
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
// module_exit(j6e_pinctrl_exit);

MODULE_DESCRIPTION("Hobot J6 pinctrl driver");
MODULE_LICENSE("GPL v2");

