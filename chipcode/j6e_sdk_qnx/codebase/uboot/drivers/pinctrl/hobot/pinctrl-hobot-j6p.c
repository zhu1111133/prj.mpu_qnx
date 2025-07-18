
#include <linux/err.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <common.h>
#include <dm.h>
#include <errno.h>
#include <dm/pinctrl.h>
#include <linux/sizes.h>
#include <asm/system.h>

#include "pinctrl-hobot.h"

/* Define pinctrl_pin_desc for hsi */
static const struct pinctrl_pin_desc j6p_pins_hsi[] = {
	PINCTRL_PIN(0, "SPI3_MOSI"),
	PINCTRL_PIN(1, "SPI3_MISO"),
	PINCTRL_PIN(2, "SPI3_CSN0"),
	PINCTRL_PIN(3, "SPI3_SCLK"),
	PINCTRL_PIN(4, "EMAC_MDC_HSI4"),
	PINCTRL_PIN(5, "EMAC_MDIO_HSI4"),
	PINCTRL_PIN(6, "EMAC_MDC_HSI5"),
	PINCTRL_PIN(7, "EMAC_MDIO_HSI5"),
	PINCTRL_PIN(8, "EMAC_MDC_HSI2"),
	PINCTRL_PIN(9, "EMAC_MDIO_HSI2"),
	PINCTRL_PIN(10, "EMAC_MDC_HSI3"),
	PINCTRL_PIN(11, "EMAC_MDIO_HSI3"),
	PINCTRL_PIN(12, "EMAC_MDC_HSI0"),
	PINCTRL_PIN(13, "EMAC_MDIO_HSI0"),
	PINCTRL_PIN(14, "EMAC_MDC_HSI1"),
	PINCTRL_PIN(15, "EMAC_MDIO_HSI1"),
	PINCTRL_PIN(16, "I2C0_SCL"),
	PINCTRL_PIN(17, "I2C0_SDA"),
	PINCTRL_PIN(18, "I2C1_SCL"),
	PINCTRL_PIN(19, "I2C1_SDA"),
	PINCTRL_PIN(20, "I2C2_SCL"),
	PINCTRL_PIN(21, "I2C2_SDA"),
	PINCTRL_PIN(22, "I2C3_SCL"),
	PINCTRL_PIN(23, "I2C3_SDA"),
	PINCTRL_PIN(24, "I2C4_SCL"),
	PINCTRL_PIN(25, "I2C4_SDA"),
	PINCTRL_PIN(26, "I2C5_SCL"),
	PINCTRL_PIN(27, "I2C5_SDA"),
	PINCTRL_PIN(28, "I2C6_SCL"),
	PINCTRL_PIN(29, "I2C6_SDA"),
	PINCTRL_PIN(30, "I2C7_SCL"),
	PINCTRL_PIN(31, "I2C7_SDA"),
	PINCTRL_PIN(32, "I2C8_SCL"),
	PINCTRL_PIN(33, "I2C8_SDA"),
	PINCTRL_PIN(34, "I2C9_SCL"),
	PINCTRL_PIN(35, "I2C9_SDA"),
	PINCTRL_PIN(36, "PCM0_MCLK"),
	PINCTRL_PIN(37, "PCM0_BCLK"),
	PINCTRL_PIN(38, "PCM0_FSYNC"),
	PINCTRL_PIN(39, "PCM0_DATA0"),
	PINCTRL_PIN(40, "PCM0_DATA1"),
	PINCTRL_PIN(41, "PCM1_MCLK"),
	PINCTRL_PIN(42, "PCM1_BCLK"),
	PINCTRL_PIN(43, "PCM1_FSYNC"),
	PINCTRL_PIN(44, "PCM1_DATA0"),
	PINCTRL_PIN(45, "PCM1_DATA1"),
	PINCTRL_PIN(46, "PCM2_MCLK"),
	PINCTRL_PIN(47, "PCM3_MCLK"),
	PINCTRL_PIN(48, "PCM2_BCLK"),
	PINCTRL_PIN(49, "PCM2_FSYNC"),
	PINCTRL_PIN(50, "PCM2_DATA0"),
	PINCTRL_PIN(51, "PCM2_DATA1"),
	PINCTRL_PIN(52, "PCM3_BCLK"),
	PINCTRL_PIN(53, "PCM3_FSYNC"),
	PINCTRL_PIN(54, "PCM3_DATA0"),
	PINCTRL_PIN(55, "PCM3_DATA1"),
	PINCTRL_PIN(56, "UFS_REF_CLK"),
	PINCTRL_PIN(57, "UFS_RST_N"),
	PINCTRL_PIN(58, "CLKIN_26M"),
	PINCTRL_PIN(59, "UART2_TXD"),
	PINCTRL_PIN(60, "UART2_RXD"),
	PINCTRL_PIN(61, "UART3_TXD"),
	PINCTRL_PIN(62, "UART3_RXD"),
	PINCTRL_PIN(63, "UART4_TXD"),
	PINCTRL_PIN(64, "UART4_RXD"),
	PINCTRL_PIN(65, "SPI0_CSN0"),
	PINCTRL_PIN(66, "SPI0_CSN1"),
	PINCTRL_PIN(67, "SPI0_MOSI"),
	PINCTRL_PIN(68, "SPI0_MISO"),
	PINCTRL_PIN(69, "SPI0_SCLK"),
};

/* Declare pins for hsi */
DECLARE_PINS(hsi_spi3_mosi, 0);
DECLARE_PINS(hsi_spi3_miso, 1);
DECLARE_PINS(hsi_spi3_csn0, 2);
DECLARE_PINS(hsi_spi3_sclk, 3);
DECLARE_PINS(hsi_emac_mdc_hsi4, 4);
DECLARE_PINS(hsi_emac_mdio_hsi4, 5);
DECLARE_PINS(hsi_emac_mdc_hsi5, 6);
DECLARE_PINS(hsi_emac_mdio_hsi5, 7);
DECLARE_PINS(hsi_emac_mdc_hsi2, 8);
DECLARE_PINS(hsi_emac_mdio_hsi2, 9);
DECLARE_PINS(hsi_emac_mdc_hsi3, 10);
DECLARE_PINS(hsi_emac_mdio_hsi3, 11);
DECLARE_PINS(hsi_emac_mdc_hsi0, 12);
DECLARE_PINS(hsi_emac_mdio_hsi0, 13);
DECLARE_PINS(hsi_emac_mdc_hsi1, 14);
DECLARE_PINS(hsi_emac_mdio_hsi1, 15);
DECLARE_PINS(hsi_i2c0_scl, 16);
DECLARE_PINS(hsi_i2c0_sda, 17);
DECLARE_PINS(hsi_i2c1_scl, 18);
DECLARE_PINS(hsi_i2c1_sda, 19);
DECLARE_PINS(hsi_i2c2_scl, 20);
DECLARE_PINS(hsi_i2c2_sda, 21);
DECLARE_PINS(hsi_i2c3_scl, 22);
DECLARE_PINS(hsi_i2c3_sda, 23);
DECLARE_PINS(hsi_i2c4_scl, 24);
DECLARE_PINS(hsi_i2c4_sda, 25);
DECLARE_PINS(hsi_i2c5_scl, 26);
DECLARE_PINS(hsi_i2c5_sda, 27);
DECLARE_PINS(hsi_i2c6_scl, 28);
DECLARE_PINS(hsi_i2c6_sda, 29);
DECLARE_PINS(hsi_i2c7_scl, 30);
DECLARE_PINS(hsi_i2c7_sda, 31);
DECLARE_PINS(hsi_i2c8_scl, 32);
DECLARE_PINS(hsi_i2c8_sda, 33);
DECLARE_PINS(hsi_i2c9_scl, 34);
DECLARE_PINS(hsi_i2c9_sda, 35);
DECLARE_PINS(hsi_pcm0_mclk, 36);
DECLARE_PINS(hsi_pcm0_bclk, 37);
DECLARE_PINS(hsi_pcm0_fsync, 38);
DECLARE_PINS(hsi_pcm0_data0, 39);
DECLARE_PINS(hsi_pcm0_data1, 40);
DECLARE_PINS(hsi_pcm1_mclk, 41);
DECLARE_PINS(hsi_pcm1_bclk, 42);
DECLARE_PINS(hsi_pcm1_fsync, 43);
DECLARE_PINS(hsi_pcm1_data0, 44);
DECLARE_PINS(hsi_pcm1_data1, 45);
DECLARE_PINS(hsi_pcm2_mclk, 46);
DECLARE_PINS(hsi_pcm3_mclk, 47);
DECLARE_PINS(hsi_pcm2_bclk, 48);
DECLARE_PINS(hsi_pcm2_fsync, 49);
DECLARE_PINS(hsi_pcm2_data0, 50);
DECLARE_PINS(hsi_pcm2_data1, 51);
DECLARE_PINS(hsi_pcm3_bclk, 52);
DECLARE_PINS(hsi_pcm3_fsync, 53);
DECLARE_PINS(hsi_pcm3_data0, 54);
DECLARE_PINS(hsi_pcm3_data1, 55);
DECLARE_PINS(hsi_ufs_ref_clk, 56);
DECLARE_PINS(hsi_ufs_rst_n, 57);
DECLARE_PINS(hsi_clkin_26m, 58);
DECLARE_PINS(hsi_uart2_txd, 59);
DECLARE_PINS(hsi_uart2_rxd, 60);
DECLARE_PINS(hsi_uart3_txd, 61);
DECLARE_PINS(hsi_uart3_rxd, 62);
DECLARE_PINS(hsi_uart4_txd, 63);
DECLARE_PINS(hsi_uart4_rxd, 64);
DECLARE_PINS(hsi_spi0_csn0, 65);
DECLARE_PINS(hsi_spi0_csn1, 66);
DECLARE_PINS(hsi_spi0_mosi, 67);
DECLARE_PINS(hsi_spi0_miso, 68);
DECLARE_PINS(hsi_spi0_sclk, 69);


/* Declare function enum for _hsi */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
enum hobot_functions_hsi
{
	func_hsi_spi3_mosi_spi3_mosi,
	func_hsi_uart0_txd_spi3_mosi,
	func_hsi_bpu2,
	func_hsi_gpio,
	func_hsi_spi3_miso_spi3_miso,
	func_hsi_uart0_rxd_spi3_miso,
	func_hsi_bpu3,
	func_hsi_spi3_csn0_spi3_csn0,
	func_hsi_uart1_txd_spi3_csn0,
	func_hsi_clk_out1,
	func_hsi_spi3_sclk_spi3_sclk,
	func_hsi_uart1_rxd_spi3_sclk,
	func_hsi_clk_out2,
	func_hsi_emac_mdc_hsi4_emac_mdc_hsi4,
	func_hsi_sensor8_err,
	func_hsi_emac_mdio_hsi4_emac_mdio_hsi4,
	func_hsi_sensor9_err,
	func_hsi_emac_mdc_hsi5_emac_mdc_hsi5,
	func_hsi_sensor10_err,
	func_hsi_emac_mdio_hsi5_emac_mdio_hsi5,
	func_hsi_sensor11_err,
	func_hsi_emac_mdc_hsi2_emac_mdc_hsi2,
	func_hsi_sensor12_err,
	func_hsi_emac_phy_int0,
	func_hsi_emac_mdio_hsi2_emac_mdio_hsi2,
	func_hsi_sensor13_err,
	func_hsi_emac_phy_int1,
	func_hsi_emac_mdc_hsi3_emac_mdc_hsi3,
	func_hsi_sensor14_err,
	func_hsi_emac_phy_int2,
	func_hsi_emac_mdio_hsi3_emac_mdio_hsi3,
	func_hsi_sensor15_err,
	func_hsi_emac_0,
	func_hsi_emac_mdc_hsi2_emac_mdc_hsi0,
	func_hsi_emac_mdc_hsi4_emac_mdc_hsi0,
	func_hsi_emac_mdio_hsi2_emac_mdio_hsi0,
	func_hsi_emac_mdio_hsi4_emac_mdio_hsi0,
	func_hsi_emac_1,
	func_hsi_emac_mdc_hsi3_emac_mdc_hsi1,
	func_hsi_emac_mdc_hsi5_emac_mdc_hsi1,
	func_hsi_emac_mdio_hsi3_emac_mdio_hsi1,
	func_hsi_emac_mdio_hsi5_emac_mdio_hsi1,
	func_hsi_i2c0,
	func_hsi_i2c1,
	func_hsi_i2c2,
	func_hsi_spi1_csn1_i2c2_scl,
	func_hsi_spi3_csn1_i2c2_sda,
	func_hsi_i2c3,
	func_hsi_spi1_csn0_i2c3_scl,
	func_hsi_spi1_mosi_i2c3_sda,
	func_hsi_i2c4,
	func_hsi_spi1_miso_i2c4_scl,
	func_hsi_spi1_sclk_i2c4_sda,
	func_hsi_i2c5,
	func_hsi_uart1_rtsn,
	func_hsi_spi2_csn0_i2c5_scl,
	func_hsi_uart1_ctsn,
	func_hsi_spi2_mosi_i2c5_sda,
	func_hsi_i2c6,
	func_hsi_uart0_rtsn,
	func_hsi_spi2_miso_i2c6_scl,
	func_hsi_uart0_ctsn,
	func_hsi_spi2_sclk_i2c6_sda,
	func_hsi_i2c7,
	func_hsi_uart5_txd_i2c7_scl,
	func_hsi_spi2_csn1_i2c7_scl,
	func_hsi_uart5_rxd_i2c7_sda,
	func_hsi_spi3_csn1_i2c7_sda,
	func_hsi_i2c8,
	func_hsi_uart6_txd_i2c8_scl,
	func_hsi_spi3_csn0_i2c8_scl,
	func_hsi_uart6_rxd_i2c8_sda,
	func_hsi_spi3_mosi_i2c8_sda,
	func_hsi_i2c9,
	func_hsi_uart7_txd_i2c9_scl,
	func_hsi_spi3_miso_i2c9_scl,
	func_hsi_uart7_rxd_i2c9_sda,
	func_hsi_spi3_sclk_i2c9_sda,
	func_hsi_pcm0,
	func_hsi_spi0_csn0_pcm0_mclk,
	func_hsi_spi0_csn1_pcm0_bclk,
	func_hsi_spi0_mosi_pcm0_fsync,
	func_hsi_spi0_miso_pcm0_data0,
	func_hsi_spi0_sclk_pcm0_data1,
	func_hsi_pcm1,
	func_hsi_uart0_txd_pcm1_bclk,
	func_hsi_spi1_csn0_pcm1_bclk,
	func_hsi_uart0_rxd_pcm1_fsync,
	func_hsi_spi1_mosi_pcm1_fsync,
	func_hsi_uart1_txd_pcm1_data0,
	func_hsi_spi1_miso_pcm1_data0,
	func_hsi_uart1_rxd_pcm1_data1,
	func_hsi_spi1_sclk_pcm1_data1,
	func_hsi_pcm2,
	func_hsi_uart1_txd_pcm2_mclk,
	func_hsi_bpu0,
	func_hsi_pcm3,
	func_hsi_uart1_rxd_pcm3_mclk,
	func_hsi_bpu1,
	func_hsi_uart4_txd_pcm2_bclk,
	func_hsi_spi2_csn0_pcm2_bclk,
	func_hsi_uart4_rxd_pcm2_fsync,
	func_hsi_spi2_mosi_pcm2_fsync,
	func_hsi_uart5_txd_pcm2_data0,
	func_hsi_spi2_miso_pcm2_data0,
	func_hsi_uart5_rxd_pcm2_data1,
	func_hsi_spi2_sclk_pcm2_data1,
	func_hsi_uart6_txd_pcm3_bclk,
	func_hsi_spi1_csn1_pcm3_bclk,
	func_hsi_uart6_rxd_pcm3_fsync,
	func_hsi_spi2_csn1_pcm3_fsync,
	func_hsi_bpu3_vsen_out0,
	func_hsi_uart7_txd_pcm3_data0,
	func_hsi_bpu3_vsen_out1,
	func_hsi_uart7_rxd_pcm3_data1,
	func_hsi_ufs,
	func_hsi_clkin_26m,
	func_hsi_uart2,
	func_hsi_bpu0_vsen_out0,
	func_hsi_bpu0_vsen_out1,
	func_hsi_uart3,
	func_hsi_bpu1_vsen_out0,
	func_hsi_peri_canfd2_txd,
	func_hsi_bpu1_vsen_out1,
	func_hsi_peri_canfd2_rxd,
	func_hsi_uart4_txd_uart4_txd,
	func_hsi_bpu2_vsen_out0,
	func_hsi_peri_canfd3_txd,
	func_hsi_uart4_rxd_uart4_rxd,
	func_hsi_bpu2_vsen_out1,
	func_hsi_peri_canfd3_rxd,
	func_hsi_spi0_csn0_spi0_csn0,
	func_hsi_peri_canfd1_txd,
	func_hsi_spi0_csn1_spi0_csn1,
	func_hsi_spi0_mosi_spi0_mosi,
	func_hsi_peri_canfd1_rxd,
	func_hsi_spi0_miso_spi0_miso,
	func_hsi_peri_canfd0_txd,
	func_hsi_spi0_sclk_spi0_sclk,
	func_hsi_peri_canfd0_rxd,
	func_hsi_na,
};
/* Declare pin groups for hsi */
static const struct hobot_pingroup j6p_groups_hsi[] = {
	PINGROUP(hsi, (0), spi3_mosi, spi3_mosi_spi3_mosi, uart0_txd_spi3_mosi, bpu2, gpio, (0), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (1), spi3_miso, spi3_miso_spi3_miso, uart0_rxd_spi3_miso, bpu3, gpio, (1), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (2), spi3_csn0, spi3_csn0_spi3_csn0, uart1_txd_spi3_csn0, clk_out1, gpio, (2), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (3), spi3_sclk, spi3_sclk_spi3_sclk, uart1_rxd_spi3_sclk, clk_out2, gpio, (3), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (4), emac_mdc_hsi4, emac_mdc_hsi4_emac_mdc_hsi4, sensor8_err, na, gpio, (4), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (5), emac_mdio_hsi4, emac_mdio_hsi4_emac_mdio_hsi4, sensor9_err, na, gpio, (5), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (6), emac_mdc_hsi5, emac_mdc_hsi5_emac_mdc_hsi5, sensor10_err, na, gpio, (6), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (7), emac_mdio_hsi5, emac_mdio_hsi5_emac_mdio_hsi5, sensor11_err, na, gpio, (7), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (8), emac_mdc_hsi2, emac_mdc_hsi2_emac_mdc_hsi2, sensor12_err, emac_phy_int0, gpio, (8), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (9), emac_mdio_hsi2, emac_mdio_hsi2_emac_mdio_hsi2, sensor13_err, emac_phy_int1, gpio, (9), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (10), emac_mdc_hsi3, emac_mdc_hsi3_emac_mdc_hsi3, sensor14_err, emac_phy_int2, gpio, (10), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (11), emac_mdio_hsi3, emac_mdio_hsi3_emac_mdio_hsi3, sensor15_err, na, gpio, (11), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (12), emac_mdc_hsi0, emac_0, emac_mdc_hsi2_emac_mdc_hsi0, emac_mdc_hsi4_emac_mdc_hsi0, gpio, (12), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (13), emac_mdio_hsi0, emac_0, emac_mdio_hsi2_emac_mdio_hsi0, emac_mdio_hsi4_emac_mdio_hsi0, gpio, (13), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (14), emac_mdc_hsi1, emac_1, emac_mdc_hsi3_emac_mdc_hsi1, emac_mdc_hsi5_emac_mdc_hsi1, gpio, (14), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (15), emac_mdio_hsi1, emac_1, emac_mdio_hsi3_emac_mdio_hsi1, emac_mdio_hsi5_emac_mdio_hsi1, gpio, (15), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (16), i2c0_scl, i2c0, na, na, gpio, (16), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (17), i2c0_sda, i2c0, na, na, gpio, (17), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (18), i2c1_scl, i2c1, na, na, gpio, (18), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (19), i2c1_sda, i2c1, na, na, gpio, (19), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (20), i2c2_scl, i2c2, na, spi1_csn1_i2c2_scl, gpio, (20), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (21), i2c2_sda, i2c2, na, spi3_csn1_i2c2_sda, gpio, (21), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (22), i2c3_scl, i2c3, na, spi1_csn0_i2c3_scl, gpio, (22), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (23), i2c3_sda, i2c3, na, spi1_mosi_i2c3_sda, gpio, (23), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (24), i2c4_scl, i2c4, na, spi1_miso_i2c4_scl, gpio, (24), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (25), i2c4_sda, i2c4, na, spi1_sclk_i2c4_sda, gpio, (25), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (26), i2c5_scl, i2c5, uart1_rtsn, spi2_csn0_i2c5_scl, gpio, (26), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (27), i2c5_sda, i2c5, uart1_ctsn, spi2_mosi_i2c5_sda, gpio, (27), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (28), i2c6_scl, i2c6, uart0_rtsn, spi2_miso_i2c6_scl, gpio, (28), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (29), i2c6_sda, i2c6, uart0_ctsn, spi2_sclk_i2c6_sda, gpio, (29), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (30), i2c7_scl, i2c7, uart5_txd_i2c7_scl, spi2_csn1_i2c7_scl, gpio, (30), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (31), i2c7_sda, i2c7, uart5_rxd_i2c7_sda, spi3_csn1_i2c7_sda, gpio, (31), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (32), i2c8_scl, i2c8, uart6_txd_i2c8_scl, spi3_csn0_i2c8_scl, gpio, (32), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (33), i2c8_sda, i2c8, uart6_rxd_i2c8_sda, spi3_mosi_i2c8_sda, gpio, (33), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (34), i2c9_scl, i2c9, uart7_txd_i2c9_scl, spi3_miso_i2c9_scl, gpio, (34), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (35), i2c9_sda, i2c9, uart7_rxd_i2c9_sda, spi3_sclk_i2c9_sda, gpio, (35), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (36), pcm0_mclk, pcm0, spi0_csn0_pcm0_mclk, na, gpio, (36), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (37), pcm0_bclk, pcm0, spi0_csn1_pcm0_bclk, na, gpio, (37), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (38), pcm0_fsync, pcm0, spi0_mosi_pcm0_fsync, na, gpio, (38), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (39), pcm0_data0, pcm0, spi0_miso_pcm0_data0, na, gpio, (39), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (40), pcm0_data1, pcm0, spi0_sclk_pcm0_data1, na, gpio, (40), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (41), pcm1_mclk, pcm1, na, na, gpio, (41), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (42), pcm1_bclk, pcm1, uart0_txd_pcm1_bclk, spi1_csn0_pcm1_bclk, gpio, (42), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (43), pcm1_fsync, pcm1, uart0_rxd_pcm1_fsync, spi1_mosi_pcm1_fsync, gpio, (43), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (44), pcm1_data0, pcm1, uart1_txd_pcm1_data0, spi1_miso_pcm1_data0, gpio, (44), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (45), pcm1_data1, pcm1, uart1_rxd_pcm1_data1, spi1_sclk_pcm1_data1, gpio, (45), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (46), pcm2_mclk, pcm2, uart1_txd_pcm2_mclk, bpu0, gpio, (46), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (47), pcm3_mclk, pcm3, uart1_rxd_pcm3_mclk, bpu1, gpio, (47), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (48), pcm2_bclk, pcm2, uart4_txd_pcm2_bclk, spi2_csn0_pcm2_bclk, gpio, (48), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (49), pcm2_fsync, pcm2, uart4_rxd_pcm2_fsync, spi2_mosi_pcm2_fsync, gpio, (49), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (50), pcm2_data0, pcm2, uart5_txd_pcm2_data0, spi2_miso_pcm2_data0, gpio, (50), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (51), pcm2_data1, pcm2, uart5_rxd_pcm2_data1, spi2_sclk_pcm2_data1, gpio, (51), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (52), pcm3_bclk, pcm3, uart6_txd_pcm3_bclk, spi1_csn1_pcm3_bclk, gpio, (52), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (53), pcm3_fsync, pcm3, uart6_rxd_pcm3_fsync, spi2_csn1_pcm3_fsync, gpio, (53), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (54), pcm3_data0, pcm3, bpu3_vsen_out0, uart7_txd_pcm3_data0, gpio, (54), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (55), pcm3_data1, pcm3, bpu3_vsen_out1, uart7_rxd_pcm3_data1, gpio, (55), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (56), ufs_ref_clk, ufs, na, na, na, (56), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (57), ufs_rst_n, ufs, na, na, na, (57), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (58), clkin_26m, clkin_26m, na, na, na, (58), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(hsi, (59), uart2_txd, uart2, bpu0_vsen_out0, na, gpio, (59), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(hsi, (60), uart2_rxd, uart2, bpu0_vsen_out1, na, gpio, (60), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(hsi, (61), uart3_txd, uart3, bpu1_vsen_out0, peri_canfd2_txd, gpio, (61), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(hsi, (62), uart3_rxd, uart3, bpu1_vsen_out1, peri_canfd2_rxd, gpio, (62), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(hsi, (63), uart4_txd, uart4_txd_uart4_txd, bpu2_vsen_out0, peri_canfd3_txd, gpio, (63), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(hsi, (64), uart4_rxd, uart4_rxd_uart4_rxd, bpu2_vsen_out1, peri_canfd3_rxd, gpio, (64), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(hsi, (65), spi0_csn0, spi0_csn0_spi0_csn0, na, peri_canfd1_txd, gpio, (65), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(hsi, (66), spi0_csn1, spi0_csn1_spi0_csn1, na, na, gpio, (66), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(hsi, (67), spi0_mosi, spi0_mosi_spi0_mosi, na, peri_canfd1_rxd, gpio, (67), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(hsi, (68), spi0_miso, spi0_miso_spi0_miso, na, peri_canfd0_txd, gpio, (68), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(hsi, (69), spi0_sclk, spi0_sclk_spi0_sclk, na, peri_canfd0_rxd, gpio, (69), PINCONF_TYPE1, (0), (0), (0)),
};
static const char *const hsi_spi3_mosi_spi3_mosi_groups[] = {
	"hsi_spi3_mosi",
};
static const char *const hsi_uart0_txd_spi3_mosi_groups[] = {
	"hsi_spi3_mosi",
};
static const char *const hsi_bpu2_groups[] = {
	"hsi_spi3_mosi",
};
static const char *const hsi_gpio_groups[] = {
	"hsi_spi3_mosi",
	"hsi_spi3_miso",
	"hsi_spi3_csn0",
	"hsi_spi3_sclk",
	"hsi_emac_mdc_hsi4",
	"hsi_emac_mdio_hsi4",
	"hsi_emac_mdc_hsi5",
	"hsi_emac_mdio_hsi5",
	"hsi_emac_mdc_hsi2",
	"hsi_emac_mdio_hsi2",
	"hsi_emac_mdc_hsi3",
	"hsi_emac_mdio_hsi3",
	"hsi_emac_mdc_hsi0",
	"hsi_emac_mdio_hsi0",
	"hsi_emac_mdc_hsi1",
	"hsi_emac_mdio_hsi1",
	"hsi_i2c0_scl",
	"hsi_i2c0_sda",
	"hsi_i2c1_scl",
	"hsi_i2c1_sda",
	"hsi_i2c2_scl",
	"hsi_i2c2_sda",
	"hsi_i2c3_scl",
	"hsi_i2c3_sda",
	"hsi_i2c4_scl",
	"hsi_i2c4_sda",
	"hsi_i2c5_scl",
	"hsi_i2c5_sda",
	"hsi_i2c6_scl",
	"hsi_i2c6_sda",
	"hsi_i2c7_scl",
	"hsi_i2c7_sda",
	"hsi_i2c8_scl",
	"hsi_i2c8_sda",
	"hsi_i2c9_scl",
	"hsi_i2c9_sda",
	"hsi_pcm0_mclk",
	"hsi_pcm0_bclk",
	"hsi_pcm0_fsync",
	"hsi_pcm0_data0",
	"hsi_pcm0_data1",
	"hsi_pcm1_mclk",
	"hsi_pcm1_bclk",
	"hsi_pcm1_fsync",
	"hsi_pcm1_data0",
	"hsi_pcm1_data1",
	"hsi_pcm2_mclk",
	"hsi_pcm3_mclk",
	"hsi_pcm2_bclk",
	"hsi_pcm2_fsync",
	"hsi_pcm2_data0",
	"hsi_pcm2_data1",
	"hsi_pcm3_bclk",
	"hsi_pcm3_fsync",
	"hsi_pcm3_data0",
	"hsi_pcm3_data1",
	"hsi_uart2_txd",
	"hsi_uart2_rxd",
	"hsi_uart3_txd",
	"hsi_uart3_rxd",
	"hsi_uart4_txd",
	"hsi_uart4_rxd",
	"hsi_spi0_csn0",
	"hsi_spi0_csn1",
	"hsi_spi0_mosi",
	"hsi_spi0_miso",
	"hsi_spi0_sclk",
};
static const char *const hsi_spi3_miso_spi3_miso_groups[] = {
	"hsi_spi3_miso",
};
static const char *const hsi_uart0_rxd_spi3_miso_groups[] = {
	"hsi_spi3_miso",
};
static const char *const hsi_bpu3_groups[] = {
	"hsi_spi3_miso",
};
static const char *const hsi_spi3_csn0_spi3_csn0_groups[] = {
	"hsi_spi3_csn0",
};
static const char *const hsi_uart1_txd_spi3_csn0_groups[] = {
	"hsi_spi3_csn0",
};
static const char *const hsi_clk_out1_groups[] = {
	"hsi_spi3_csn0",
};
static const char *const hsi_spi3_sclk_spi3_sclk_groups[] = {
	"hsi_spi3_sclk",
};
static const char *const hsi_uart1_rxd_spi3_sclk_groups[] = {
	"hsi_spi3_sclk",
};
static const char *const hsi_clk_out2_groups[] = {
	"hsi_spi3_sclk",
};
static const char *const hsi_emac_mdc_hsi4_emac_mdc_hsi4_groups[] = {
	"hsi_emac_mdc_hsi4",
};
static const char *const hsi_sensor8_err_groups[] = {
	"hsi_emac_mdc_hsi4",
};
static const char *const hsi_emac_mdio_hsi4_emac_mdio_hsi4_groups[] = {
	"hsi_emac_mdio_hsi4",
};
static const char *const hsi_sensor9_err_groups[] = {
	"hsi_emac_mdio_hsi4",
};
static const char *const hsi_emac_mdc_hsi5_emac_mdc_hsi5_groups[] = {
	"hsi_emac_mdc_hsi5",
};
static const char *const hsi_sensor10_err_groups[] = {
	"hsi_emac_mdc_hsi5",
};
static const char *const hsi_emac_mdio_hsi5_emac_mdio_hsi5_groups[] = {
	"hsi_emac_mdio_hsi5",
};
static const char *const hsi_sensor11_err_groups[] = {
	"hsi_emac_mdio_hsi5",
};
static const char *const hsi_emac_mdc_hsi2_emac_mdc_hsi2_groups[] = {
	"hsi_emac_mdc_hsi2",
};
static const char *const hsi_sensor12_err_groups[] = {
	"hsi_emac_mdc_hsi2",
};
static const char *const hsi_emac_phy_int0_groups[] = {
	"hsi_emac_mdc_hsi2",
};
static const char *const hsi_emac_mdio_hsi2_emac_mdio_hsi2_groups[] = {
	"hsi_emac_mdio_hsi2",
};
static const char *const hsi_sensor13_err_groups[] = {
	"hsi_emac_mdio_hsi2",
};
static const char *const hsi_emac_phy_int1_groups[] = {
	"hsi_emac_mdio_hsi2",
};
static const char *const hsi_emac_mdc_hsi3_emac_mdc_hsi3_groups[] = {
	"hsi_emac_mdc_hsi3",
};
static const char *const hsi_sensor14_err_groups[] = {
	"hsi_emac_mdc_hsi3",
};
static const char *const hsi_emac_phy_int2_groups[] = {
	"hsi_emac_mdc_hsi3",
};
static const char *const hsi_emac_mdio_hsi3_emac_mdio_hsi3_groups[] = {
	"hsi_emac_mdio_hsi3",
};
static const char *const hsi_sensor15_err_groups[] = {
	"hsi_emac_mdio_hsi3",
};
static const char *const hsi_emac_0_groups[] = {
	"hsi_emac_mdc_hsi0",
	"hsi_emac_mdio_hsi0",
};
static const char *const hsi_emac_mdc_hsi2_emac_mdc_hsi0_groups[] = {
	"hsi_emac_mdc_hsi0",
};
static const char *const hsi_emac_mdc_hsi4_emac_mdc_hsi0_groups[] = {
	"hsi_emac_mdc_hsi0",
};
static const char *const hsi_emac_mdio_hsi2_emac_mdio_hsi0_groups[] = {
	"hsi_emac_mdio_hsi0",
};
static const char *const hsi_emac_mdio_hsi4_emac_mdio_hsi0_groups[] = {
	"hsi_emac_mdio_hsi0",
};
static const char *const hsi_emac_1_groups[] = {
	"hsi_emac_mdc_hsi1",
	"hsi_emac_mdio_hsi1",
};
static const char *const hsi_emac_mdc_hsi3_emac_mdc_hsi1_groups[] = {
	"hsi_emac_mdc_hsi1",
};
static const char *const hsi_emac_mdc_hsi5_emac_mdc_hsi1_groups[] = {
	"hsi_emac_mdc_hsi1",
};
static const char *const hsi_emac_mdio_hsi3_emac_mdio_hsi1_groups[] = {
	"hsi_emac_mdio_hsi1",
};
static const char *const hsi_emac_mdio_hsi5_emac_mdio_hsi1_groups[] = {
	"hsi_emac_mdio_hsi1",
};
static const char *const hsi_i2c0_groups[] = {
	"hsi_i2c0_scl",
	"hsi_i2c0_sda",
};
static const char *const hsi_i2c1_groups[] = {
	"hsi_i2c1_scl",
	"hsi_i2c1_sda",
};
static const char *const hsi_i2c2_groups[] = {
	"hsi_i2c2_scl",
	"hsi_i2c2_sda",
};
static const char *const hsi_spi1_csn1_i2c2_scl_groups[] = {
	"hsi_i2c2_scl",
};
static const char *const hsi_spi3_csn1_i2c2_sda_groups[] = {
	"hsi_i2c2_sda",
};
static const char *const hsi_i2c3_groups[] = {
	"hsi_i2c3_scl",
	"hsi_i2c3_sda",
};
static const char *const hsi_spi1_csn0_i2c3_scl_groups[] = {
	"hsi_i2c3_scl",
};
static const char *const hsi_spi1_mosi_i2c3_sda_groups[] = {
	"hsi_i2c3_sda",
};
static const char *const hsi_i2c4_groups[] = {
	"hsi_i2c4_scl",
	"hsi_i2c4_sda",
};
static const char *const hsi_spi1_miso_i2c4_scl_groups[] = {
	"hsi_i2c4_scl",
};
static const char *const hsi_spi1_sclk_i2c4_sda_groups[] = {
	"hsi_i2c4_sda",
};
static const char *const hsi_i2c5_groups[] = {
	"hsi_i2c5_scl",
	"hsi_i2c5_sda",
};
static const char *const hsi_uart1_rtsn_groups[] = {
	"hsi_i2c5_scl",
};
static const char *const hsi_spi2_csn0_i2c5_scl_groups[] = {
	"hsi_i2c5_scl",
};
static const char *const hsi_uart1_ctsn_groups[] = {
	"hsi_i2c5_sda",
};
static const char *const hsi_spi2_mosi_i2c5_sda_groups[] = {
	"hsi_i2c5_sda",
};
static const char *const hsi_i2c6_groups[] = {
	"hsi_i2c6_scl",
	"hsi_i2c6_sda",
};
static const char *const hsi_uart0_rtsn_groups[] = {
	"hsi_i2c6_scl",
};
static const char *const hsi_spi2_miso_i2c6_scl_groups[] = {
	"hsi_i2c6_scl",
};
static const char *const hsi_uart0_ctsn_groups[] = {
	"hsi_i2c6_sda",
};
static const char *const hsi_spi2_sclk_i2c6_sda_groups[] = {
	"hsi_i2c6_sda",
};
static const char *const hsi_i2c7_groups[] = {
	"hsi_i2c7_scl",
	"hsi_i2c7_sda",
};
static const char *const hsi_uart5_txd_i2c7_scl_groups[] = {
	"hsi_i2c7_scl",
};
static const char *const hsi_spi2_csn1_i2c7_scl_groups[] = {
	"hsi_i2c7_scl",
};
static const char *const hsi_uart5_rxd_i2c7_sda_groups[] = {
	"hsi_i2c7_sda",
};
static const char *const hsi_spi3_csn1_i2c7_sda_groups[] = {
	"hsi_i2c7_sda",
};
static const char *const hsi_i2c8_groups[] = {
	"hsi_i2c8_scl",
	"hsi_i2c8_sda",
};
static const char *const hsi_uart6_txd_i2c8_scl_groups[] = {
	"hsi_i2c8_scl",
};
static const char *const hsi_spi3_csn0_i2c8_scl_groups[] = {
	"hsi_i2c8_scl",
};
static const char *const hsi_uart6_rxd_i2c8_sda_groups[] = {
	"hsi_i2c8_sda",
};
static const char *const hsi_spi3_mosi_i2c8_sda_groups[] = {
	"hsi_i2c8_sda",
};
static const char *const hsi_i2c9_groups[] = {
	"hsi_i2c9_scl",
	"hsi_i2c9_sda",
};
static const char *const hsi_uart7_txd_i2c9_scl_groups[] = {
	"hsi_i2c9_scl",
};
static const char *const hsi_spi3_miso_i2c9_scl_groups[] = {
	"hsi_i2c9_scl",
};
static const char *const hsi_uart7_rxd_i2c9_sda_groups[] = {
	"hsi_i2c9_sda",
};
static const char *const hsi_spi3_sclk_i2c9_sda_groups[] = {
	"hsi_i2c9_sda",
};
static const char *const hsi_pcm0_groups[] = {
	"hsi_pcm0_mclk",
	"hsi_pcm0_bclk",
	"hsi_pcm0_fsync",
	"hsi_pcm0_data0",
	"hsi_pcm0_data1",
};
static const char *const hsi_spi0_csn0_pcm0_mclk_groups[] = {
	"hsi_pcm0_mclk",
};
static const char *const hsi_spi0_csn1_pcm0_bclk_groups[] = {
	"hsi_pcm0_bclk",
};
static const char *const hsi_spi0_mosi_pcm0_fsync_groups[] = {
	"hsi_pcm0_fsync",
};
static const char *const hsi_spi0_miso_pcm0_data0_groups[] = {
	"hsi_pcm0_data0",
};
static const char *const hsi_spi0_sclk_pcm0_data1_groups[] = {
	"hsi_pcm0_data1",
};
static const char *const hsi_pcm1_groups[] = {
	"hsi_pcm1_mclk",
	"hsi_pcm1_bclk",
	"hsi_pcm1_fsync",
	"hsi_pcm1_data0",
	"hsi_pcm1_data1",
};
static const char *const hsi_uart0_txd_pcm1_bclk_groups[] = {
	"hsi_pcm1_bclk",
};
static const char *const hsi_spi1_csn0_pcm1_bclk_groups[] = {
	"hsi_pcm1_bclk",
};
static const char *const hsi_uart0_rxd_pcm1_fsync_groups[] = {
	"hsi_pcm1_fsync",
};
static const char *const hsi_spi1_mosi_pcm1_fsync_groups[] = {
	"hsi_pcm1_fsync",
};
static const char *const hsi_uart1_txd_pcm1_data0_groups[] = {
	"hsi_pcm1_data0",
};
static const char *const hsi_spi1_miso_pcm1_data0_groups[] = {
	"hsi_pcm1_data0",
};
static const char *const hsi_uart1_rxd_pcm1_data1_groups[] = {
	"hsi_pcm1_data1",
};
static const char *const hsi_spi1_sclk_pcm1_data1_groups[] = {
	"hsi_pcm1_data1",
};
static const char *const hsi_pcm2_groups[] = {
	"hsi_pcm2_mclk",
	"hsi_pcm2_bclk",
	"hsi_pcm2_fsync",
	"hsi_pcm2_data0",
	"hsi_pcm2_data1",
};
static const char *const hsi_uart1_txd_pcm2_mclk_groups[] = {
	"hsi_pcm2_mclk",
};
static const char *const hsi_bpu0_groups[] = {
	"hsi_pcm2_mclk",
};
static const char *const hsi_pcm3_groups[] = {
	"hsi_pcm3_mclk",
	"hsi_pcm3_bclk",
	"hsi_pcm3_fsync",
	"hsi_pcm3_data0",
	"hsi_pcm3_data1",
};
static const char *const hsi_uart1_rxd_pcm3_mclk_groups[] = {
	"hsi_pcm3_mclk",
};
static const char *const hsi_bpu1_groups[] = {
	"hsi_pcm3_mclk",
};
static const char *const hsi_uart4_txd_pcm2_bclk_groups[] = {
	"hsi_pcm2_bclk",
};
static const char *const hsi_spi2_csn0_pcm2_bclk_groups[] = {
	"hsi_pcm2_bclk",
};
static const char *const hsi_uart4_rxd_pcm2_fsync_groups[] = {
	"hsi_pcm2_fsync",
};
static const char *const hsi_spi2_mosi_pcm2_fsync_groups[] = {
	"hsi_pcm2_fsync",
};
static const char *const hsi_uart5_txd_pcm2_data0_groups[] = {
	"hsi_pcm2_data0",
};
static const char *const hsi_spi2_miso_pcm2_data0_groups[] = {
	"hsi_pcm2_data0",
};
static const char *const hsi_uart5_rxd_pcm2_data1_groups[] = {
	"hsi_pcm2_data1",
};
static const char *const hsi_spi2_sclk_pcm2_data1_groups[] = {
	"hsi_pcm2_data1",
};
static const char *const hsi_uart6_txd_pcm3_bclk_groups[] = {
	"hsi_pcm3_bclk",
};
static const char *const hsi_spi1_csn1_pcm3_bclk_groups[] = {
	"hsi_pcm3_bclk",
};
static const char *const hsi_uart6_rxd_pcm3_fsync_groups[] = {
	"hsi_pcm3_fsync",
};
static const char *const hsi_spi2_csn1_pcm3_fsync_groups[] = {
	"hsi_pcm3_fsync",
};
static const char *const hsi_bpu3_vsen_out0_groups[] = {
	"hsi_pcm3_data0",
};
static const char *const hsi_uart7_txd_pcm3_data0_groups[] = {
	"hsi_pcm3_data0",
};
static const char *const hsi_bpu3_vsen_out1_groups[] = {
	"hsi_pcm3_data1",
};
static const char *const hsi_uart7_rxd_pcm3_data1_groups[] = {
	"hsi_pcm3_data1",
};
static const char *const hsi_ufs_groups[] = {
	"hsi_ufs_ref_clk",
	"hsi_ufs_rst_n",
};
static const char *const hsi_clkin_26m_groups[] = {
	"hsi_clkin_26m",
};
static const char *const hsi_uart2_groups[] = {
	"hsi_uart2_txd",
	"hsi_uart2_rxd",
};
static const char *const hsi_bpu0_vsen_out0_groups[] = {
	"hsi_uart2_txd",
};
static const char *const hsi_bpu0_vsen_out1_groups[] = {
	"hsi_uart2_rxd",
};
static const char *const hsi_uart3_groups[] = {
	"hsi_uart3_txd",
	"hsi_uart3_rxd",
};
static const char *const hsi_bpu1_vsen_out0_groups[] = {
	"hsi_uart3_txd",
};
static const char *const hsi_peri_canfd2_txd_groups[] = {
	"hsi_uart3_txd",
};
static const char *const hsi_bpu1_vsen_out1_groups[] = {
	"hsi_uart3_rxd",
};
static const char *const hsi_peri_canfd2_rxd_groups[] = {
	"hsi_uart3_rxd",
};
static const char *const hsi_uart4_txd_uart4_txd_groups[] = {
	"hsi_uart4_txd",
};
static const char *const hsi_bpu2_vsen_out0_groups[] = {
	"hsi_uart4_txd",
};
static const char *const hsi_peri_canfd3_txd_groups[] = {
	"hsi_uart4_txd",
};
static const char *const hsi_uart4_rxd_uart4_rxd_groups[] = {
	"hsi_uart4_rxd",
};
static const char *const hsi_bpu2_vsen_out1_groups[] = {
	"hsi_uart4_rxd",
};
static const char *const hsi_peri_canfd3_rxd_groups[] = {
	"hsi_uart4_rxd",
};
static const char *const hsi_spi0_csn0_spi0_csn0_groups[] = {
	"hsi_spi0_csn0",
};
static const char *const hsi_peri_canfd1_txd_groups[] = {
	"hsi_spi0_csn0",
};
static const char *const hsi_spi0_csn1_spi0_csn1_groups[] = {
	"hsi_spi0_csn1",
};
static const char *const hsi_spi0_mosi_spi0_mosi_groups[] = {
	"hsi_spi0_mosi",
};
static const char *const hsi_peri_canfd1_rxd_groups[] = {
	"hsi_spi0_mosi",
};
static const char *const hsi_spi0_miso_spi0_miso_groups[] = {
	"hsi_spi0_miso",
};
static const char *const hsi_peri_canfd0_txd_groups[] = {
	"hsi_spi0_miso",
};
static const char *const hsi_spi0_sclk_spi0_sclk_groups[] = {
	"hsi_spi0_sclk",
};
static const char *const hsi_peri_canfd0_rxd_groups[] = {
	"hsi_spi0_sclk",
};
static const struct hobot_function j6p_functions_hsi[] = {
	FUNCTION(hsi_spi3_mosi_spi3_mosi),
	FUNCTION(hsi_uart0_txd_spi3_mosi),
	FUNCTION(hsi_bpu2),
	FUNCTION(hsi_gpio),
	FUNCTION(hsi_spi3_miso_spi3_miso),
	FUNCTION(hsi_uart0_rxd_spi3_miso),
	FUNCTION(hsi_bpu3),
	FUNCTION(hsi_spi3_csn0_spi3_csn0),
	FUNCTION(hsi_uart1_txd_spi3_csn0),
	FUNCTION(hsi_clk_out1),
	FUNCTION(hsi_spi3_sclk_spi3_sclk),
	FUNCTION(hsi_uart1_rxd_spi3_sclk),
	FUNCTION(hsi_clk_out2),
	FUNCTION(hsi_emac_mdc_hsi4_emac_mdc_hsi4),
	FUNCTION(hsi_sensor8_err),
	FUNCTION(hsi_emac_mdio_hsi4_emac_mdio_hsi4),
	FUNCTION(hsi_sensor9_err),
	FUNCTION(hsi_emac_mdc_hsi5_emac_mdc_hsi5),
	FUNCTION(hsi_sensor10_err),
	FUNCTION(hsi_emac_mdio_hsi5_emac_mdio_hsi5),
	FUNCTION(hsi_sensor11_err),
	FUNCTION(hsi_emac_mdc_hsi2_emac_mdc_hsi2),
	FUNCTION(hsi_sensor12_err),
	FUNCTION(hsi_emac_phy_int0),
	FUNCTION(hsi_emac_mdio_hsi2_emac_mdio_hsi2),
	FUNCTION(hsi_sensor13_err),
	FUNCTION(hsi_emac_phy_int1),
	FUNCTION(hsi_emac_mdc_hsi3_emac_mdc_hsi3),
	FUNCTION(hsi_sensor14_err),
	FUNCTION(hsi_emac_phy_int2),
	FUNCTION(hsi_emac_mdio_hsi3_emac_mdio_hsi3),
	FUNCTION(hsi_sensor15_err),
	FUNCTION(hsi_emac_0),
	FUNCTION(hsi_emac_mdc_hsi2_emac_mdc_hsi0),
	FUNCTION(hsi_emac_mdc_hsi4_emac_mdc_hsi0),
	FUNCTION(hsi_emac_mdio_hsi2_emac_mdio_hsi0),
	FUNCTION(hsi_emac_mdio_hsi4_emac_mdio_hsi0),
	FUNCTION(hsi_emac_1),
	FUNCTION(hsi_emac_mdc_hsi3_emac_mdc_hsi1),
	FUNCTION(hsi_emac_mdc_hsi5_emac_mdc_hsi1),
	FUNCTION(hsi_emac_mdio_hsi3_emac_mdio_hsi1),
	FUNCTION(hsi_emac_mdio_hsi5_emac_mdio_hsi1),
	FUNCTION(hsi_i2c0),
	FUNCTION(hsi_i2c1),
	FUNCTION(hsi_i2c2),
	FUNCTION(hsi_spi1_csn1_i2c2_scl),
	FUNCTION(hsi_spi3_csn1_i2c2_sda),
	FUNCTION(hsi_i2c3),
	FUNCTION(hsi_spi1_csn0_i2c3_scl),
	FUNCTION(hsi_spi1_mosi_i2c3_sda),
	FUNCTION(hsi_i2c4),
	FUNCTION(hsi_spi1_miso_i2c4_scl),
	FUNCTION(hsi_spi1_sclk_i2c4_sda),
	FUNCTION(hsi_i2c5),
	FUNCTION(hsi_uart1_rtsn),
	FUNCTION(hsi_spi2_csn0_i2c5_scl),
	FUNCTION(hsi_uart1_ctsn),
	FUNCTION(hsi_spi2_mosi_i2c5_sda),
	FUNCTION(hsi_i2c6),
	FUNCTION(hsi_uart0_rtsn),
	FUNCTION(hsi_spi2_miso_i2c6_scl),
	FUNCTION(hsi_uart0_ctsn),
	FUNCTION(hsi_spi2_sclk_i2c6_sda),
	FUNCTION(hsi_i2c7),
	FUNCTION(hsi_uart5_txd_i2c7_scl),
	FUNCTION(hsi_spi2_csn1_i2c7_scl),
	FUNCTION(hsi_uart5_rxd_i2c7_sda),
	FUNCTION(hsi_spi3_csn1_i2c7_sda),
	FUNCTION(hsi_i2c8),
	FUNCTION(hsi_uart6_txd_i2c8_scl),
	FUNCTION(hsi_spi3_csn0_i2c8_scl),
	FUNCTION(hsi_uart6_rxd_i2c8_sda),
	FUNCTION(hsi_spi3_mosi_i2c8_sda),
	FUNCTION(hsi_i2c9),
	FUNCTION(hsi_uart7_txd_i2c9_scl),
	FUNCTION(hsi_spi3_miso_i2c9_scl),
	FUNCTION(hsi_uart7_rxd_i2c9_sda),
	FUNCTION(hsi_spi3_sclk_i2c9_sda),
	FUNCTION(hsi_pcm0),
	FUNCTION(hsi_spi0_csn0_pcm0_mclk),
	FUNCTION(hsi_spi0_csn1_pcm0_bclk),
	FUNCTION(hsi_spi0_mosi_pcm0_fsync),
	FUNCTION(hsi_spi0_miso_pcm0_data0),
	FUNCTION(hsi_spi0_sclk_pcm0_data1),
	FUNCTION(hsi_pcm1),
	FUNCTION(hsi_uart0_txd_pcm1_bclk),
	FUNCTION(hsi_spi1_csn0_pcm1_bclk),
	FUNCTION(hsi_uart0_rxd_pcm1_fsync),
	FUNCTION(hsi_spi1_mosi_pcm1_fsync),
	FUNCTION(hsi_uart1_txd_pcm1_data0),
	FUNCTION(hsi_spi1_miso_pcm1_data0),
	FUNCTION(hsi_uart1_rxd_pcm1_data1),
	FUNCTION(hsi_spi1_sclk_pcm1_data1),
	FUNCTION(hsi_pcm2),
	FUNCTION(hsi_uart1_txd_pcm2_mclk),
	FUNCTION(hsi_bpu0),
	FUNCTION(hsi_pcm3),
	FUNCTION(hsi_uart1_rxd_pcm3_mclk),
	FUNCTION(hsi_bpu1),
	FUNCTION(hsi_uart4_txd_pcm2_bclk),
	FUNCTION(hsi_spi2_csn0_pcm2_bclk),
	FUNCTION(hsi_uart4_rxd_pcm2_fsync),
	FUNCTION(hsi_spi2_mosi_pcm2_fsync),
	FUNCTION(hsi_uart5_txd_pcm2_data0),
	FUNCTION(hsi_spi2_miso_pcm2_data0),
	FUNCTION(hsi_uart5_rxd_pcm2_data1),
	FUNCTION(hsi_spi2_sclk_pcm2_data1),
	FUNCTION(hsi_uart6_txd_pcm3_bclk),
	FUNCTION(hsi_spi1_csn1_pcm3_bclk),
	FUNCTION(hsi_uart6_rxd_pcm3_fsync),
	FUNCTION(hsi_spi2_csn1_pcm3_fsync),
	FUNCTION(hsi_bpu3_vsen_out0),
	FUNCTION(hsi_uart7_txd_pcm3_data0),
	FUNCTION(hsi_bpu3_vsen_out1),
	FUNCTION(hsi_uart7_rxd_pcm3_data1),
	FUNCTION(hsi_ufs),
	FUNCTION(hsi_clkin_26m),
	FUNCTION(hsi_uart2),
	FUNCTION(hsi_bpu0_vsen_out0),
	FUNCTION(hsi_bpu0_vsen_out1),
	FUNCTION(hsi_uart3),
	FUNCTION(hsi_bpu1_vsen_out0),
	FUNCTION(hsi_peri_canfd2_txd),
	FUNCTION(hsi_bpu1_vsen_out1),
	FUNCTION(hsi_peri_canfd2_rxd),
	FUNCTION(hsi_uart4_txd_uart4_txd),
	FUNCTION(hsi_bpu2_vsen_out0),
	FUNCTION(hsi_peri_canfd3_txd),
	FUNCTION(hsi_uart4_rxd_uart4_rxd),
	FUNCTION(hsi_bpu2_vsen_out1),
	FUNCTION(hsi_peri_canfd3_rxd),
	FUNCTION(hsi_spi0_csn0_spi0_csn0),
	FUNCTION(hsi_peri_canfd1_txd),
	FUNCTION(hsi_spi0_csn1_spi0_csn1),
	FUNCTION(hsi_spi0_mosi_spi0_mosi),
	FUNCTION(hsi_peri_canfd1_rxd),
	FUNCTION(hsi_spi0_miso_spi0_miso),
	FUNCTION(hsi_peri_canfd0_txd),
	FUNCTION(hsi_spi0_sclk_spi0_sclk),
	FUNCTION(hsi_peri_canfd0_rxd),
};
/* Define pinctrl_pin_desc for cam */
static const struct pinctrl_pin_desc j6p_pins_cam[] = {
	PINCTRL_PIN(0, "LPWM0_DOUT0"),
	PINCTRL_PIN(1, "LPWM0_DOUT1"),
	PINCTRL_PIN(2, "LPWM0_DOUT2"),
	PINCTRL_PIN(3, "LPWM0_DOUT3"),
	PINCTRL_PIN(4, "LPWM1_DOUT0"),
	PINCTRL_PIN(5, "LPWM1_DOUT1"),
	PINCTRL_PIN(6, "LPWM1_DOUT2"),
	PINCTRL_PIN(7, "LPWM1_DOUT3"),
	PINCTRL_PIN(8, "LPWM2_DOUT0"),
	PINCTRL_PIN(9, "LPWM2_DOUT1"),
	PINCTRL_PIN(10, "LPWM2_DOUT2"),
	PINCTRL_PIN(11, "LPWM2_DOUT3"),
	PINCTRL_PIN(12, "LPWM3_DOUT0"),
	PINCTRL_PIN(13, "LPWM3_DOUT1"),
	PINCTRL_PIN(14, "LPWM3_DOUT2"),
	PINCTRL_PIN(15, "LPWM3_DOUT3"),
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
DECLARE_PINS(cam_lpwm2_dout0, 8);
DECLARE_PINS(cam_lpwm2_dout1, 9);
DECLARE_PINS(cam_lpwm2_dout2, 10);
DECLARE_PINS(cam_lpwm2_dout3, 11);
DECLARE_PINS(cam_lpwm3_dout0, 12);
DECLARE_PINS(cam_lpwm3_dout1, 13);
DECLARE_PINS(cam_lpwm3_dout2, 14);
DECLARE_PINS(cam_lpwm3_dout3, 15);


/* Declare function enum for _cam */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
enum hobot_functions_cam
{
	func_cam_lpwm0,
	func_cam_gpio,
	func_cam_lpwm1,
	func_cam_lpwm2,
	func_cam_sensor0_err,
	func_cam_sensor1_err,
	func_cam_sensor2_err,
	func_cam_sensor3_err,
	func_cam_lpwm3,
	func_cam_sensor4_err,
	func_cam_sensor5_err,
	func_cam_sensor6_err,
	func_cam_sensor7_err,
	func_cam_na,
};
/* Declare pin groups for cam */
static const struct hobot_pingroup j6p_groups_cam[] = {
	PINGROUP(cam, (0), lpwm0_dout0, lpwm0, na, na, gpio, (0), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (1), lpwm0_dout1, lpwm0, na, na, gpio, (1), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (2), lpwm0_dout2, lpwm0, na, na, gpio, (2), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (3), lpwm0_dout3, lpwm0, na, na, gpio, (3), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (4), lpwm1_dout0, lpwm1, na, na, gpio, (4), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (5), lpwm1_dout1, lpwm1, na, na, gpio, (5), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (6), lpwm1_dout2, lpwm1, na, na, gpio, (6), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (7), lpwm1_dout3, lpwm1, na, na, gpio, (7), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (8), lpwm2_dout0, lpwm2, na, sensor0_err, gpio, (8), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (9), lpwm2_dout1, lpwm2, na, sensor1_err, gpio, (9), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (10), lpwm2_dout2, lpwm2, na, sensor2_err, gpio, (10), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (11), lpwm2_dout3, lpwm2, na, sensor3_err, gpio, (11), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (12), lpwm3_dout0, lpwm3, na, sensor4_err, gpio, (12), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (13), lpwm3_dout1, lpwm3, na, sensor5_err, gpio, (13), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (14), lpwm3_dout2, lpwm3, na, sensor6_err, gpio, (14), PINCONF_TYPE2, (0), (0), (0)),
	PINGROUP(cam, (15), lpwm3_dout3, lpwm3, na, sensor7_err, gpio, (15), PINCONF_TYPE2, (0), (0), (0)),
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
	"cam_lpwm2_dout0",
	"cam_lpwm2_dout1",
	"cam_lpwm2_dout2",
	"cam_lpwm2_dout3",
	"cam_lpwm3_dout0",
	"cam_lpwm3_dout1",
	"cam_lpwm3_dout2",
	"cam_lpwm3_dout3",
};
static const char *const cam_lpwm1_groups[] = {
	"cam_lpwm1_dout0",
	"cam_lpwm1_dout1",
	"cam_lpwm1_dout2",
	"cam_lpwm1_dout3",
};
static const char *const cam_lpwm2_groups[] = {
	"cam_lpwm2_dout0",
	"cam_lpwm2_dout1",
	"cam_lpwm2_dout2",
	"cam_lpwm2_dout3",
};
static const char *const cam_sensor0_err_groups[] = {
	"cam_lpwm2_dout0",
};
static const char *const cam_sensor1_err_groups[] = {
	"cam_lpwm2_dout1",
};
static const char *const cam_sensor2_err_groups[] = {
	"cam_lpwm2_dout2",
};
static const char *const cam_sensor3_err_groups[] = {
	"cam_lpwm2_dout3",
};
static const char *const cam_lpwm3_groups[] = {
	"cam_lpwm3_dout0",
	"cam_lpwm3_dout1",
	"cam_lpwm3_dout2",
	"cam_lpwm3_dout3",
};
static const char *const cam_sensor4_err_groups[] = {
	"cam_lpwm3_dout0",
};
static const char *const cam_sensor5_err_groups[] = {
	"cam_lpwm3_dout1",
};
static const char *const cam_sensor6_err_groups[] = {
	"cam_lpwm3_dout2",
};
static const char *const cam_sensor7_err_groups[] = {
	"cam_lpwm3_dout3",
};
static const struct hobot_function j6p_functions_cam[] = {
	FUNCTION(cam_lpwm0),
	FUNCTION(cam_gpio),
	FUNCTION(cam_lpwm1),
	FUNCTION(cam_lpwm2),
	FUNCTION(cam_sensor0_err),
	FUNCTION(cam_sensor1_err),
	FUNCTION(cam_sensor2_err),
	FUNCTION(cam_sensor3_err),
	FUNCTION(cam_lpwm3),
	FUNCTION(cam_sensor4_err),
	FUNCTION(cam_sensor5_err),
	FUNCTION(cam_sensor6_err),
	FUNCTION(cam_sensor7_err),
};
/* Define pinctrl_pin_desc for peri */
static const struct pinctrl_pin_desc j6p_pins_peri[] = {
	PINCTRL_PIN(0, "EMMC_CLK"),
	PINCTRL_PIN(1, "EMMC_CMD"),
	PINCTRL_PIN(2, "EMMC_DATA0"),
	PINCTRL_PIN(3, "EMMC_DATA1"),
	PINCTRL_PIN(4, "EMMC_DATA2"),
	PINCTRL_PIN(5, "EMMC_DATA3"),
	PINCTRL_PIN(6, "EMMC_DATA4"),
	PINCTRL_PIN(7, "EMMC_DATA5"),
	PINCTRL_PIN(8, "EMMC_DATA6"),
	PINCTRL_PIN(9, "EMMC_DATA7"),
	PINCTRL_PIN(10, "EMMC_DATA_STRB"),
	PINCTRL_PIN(11, "PERI_RSTN_OUT"),
	PINCTRL_PIN(12, "SD_1V8"),
	PINCTRL_PIN(13, "SD_DET_N"),
	PINCTRL_PIN(14, "SD_WPROT"),
	PINCTRL_PIN(15, "SD_BUS_POW"),
	PINCTRL_PIN(16, "SD_CLK"),
	PINCTRL_PIN(17, "SD_CMD"),
	PINCTRL_PIN(18, "SD_DATA0"),
	PINCTRL_PIN(19, "SD_DATA1"),
	PINCTRL_PIN(20, "SD_DATA2"),
	PINCTRL_PIN(21, "SD_DATA3"),
	PINCTRL_PIN(22, "SD_DATA4"),
	PINCTRL_PIN(23, "SD_DATA5"),
	PINCTRL_PIN(24, "SD_DATA6"),
	PINCTRL_PIN(25, "SD_DATA7"),
	PINCTRL_PIN(26, "SD_DATA_STRB"),
};

/* Declare pins for peri */
DECLARE_PINS(peri_emmc_clk, 0);
DECLARE_PINS(peri_emmc_cmd, 1);
DECLARE_PINS(peri_emmc_data0, 2);
DECLARE_PINS(peri_emmc_data1, 3);
DECLARE_PINS(peri_emmc_data2, 4);
DECLARE_PINS(peri_emmc_data3, 5);
DECLARE_PINS(peri_emmc_data4, 6);
DECLARE_PINS(peri_emmc_data5, 7);
DECLARE_PINS(peri_emmc_data6, 8);
DECLARE_PINS(peri_emmc_data7, 9);
DECLARE_PINS(peri_emmc_data_strb, 10);
DECLARE_PINS(peri_peri_rstn_out, 11);
DECLARE_PINS(peri_sd_1v8, 12);
DECLARE_PINS(peri_sd_det_n, 13);
DECLARE_PINS(peri_sd_wprot, 14);
DECLARE_PINS(peri_sd_bus_pow, 15);
DECLARE_PINS(peri_sd_clk, 16);
DECLARE_PINS(peri_sd_cmd, 17);
DECLARE_PINS(peri_sd_data0, 18);
DECLARE_PINS(peri_sd_data1, 19);
DECLARE_PINS(peri_sd_data2, 20);
DECLARE_PINS(peri_sd_data3, 21);
DECLARE_PINS(peri_sd_data4, 22);
DECLARE_PINS(peri_sd_data5, 23);
DECLARE_PINS(peri_sd_data6, 24);
DECLARE_PINS(peri_sd_data7, 25);
DECLARE_PINS(peri_sd_data_strb, 26);


/* Declare function enum for _peri */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
enum hobot_functions_peri
{
	func_peri_emmc,
	func_peri_gpio,
	func_peri_peri_rstn_out,
	func_peri_sd,
	func_peri_clk_out0,
	func_peri_sensor16_err,
	func_peri_sensor17_err,
	func_peri_sensor18_err,
	func_peri_sensor19_err,
	func_peri_sensor20_err,
	func_peri_sensor21_err,
	func_peri_sensor22_err,
	func_peri_sensor23_err,
	func_peri_na,
};
/* Declare pin groups for peri */
static const struct hobot_pingroup j6p_groups_peri[] = {
	PINGROUP(peri, (0), emmc_clk, emmc, na, na, gpio, (0), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (1), emmc_cmd, emmc, na, na, gpio, (1), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (2), emmc_data0, emmc, na, na, gpio, (2), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (3), emmc_data1, emmc, na, na, gpio, (3), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (4), emmc_data2, emmc, na, na, gpio, (4), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (5), emmc_data3, emmc, na, na, gpio, (5), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (6), emmc_data4, emmc, na, na, gpio, (6), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (7), emmc_data5, emmc, na, na, gpio, (7), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (8), emmc_data6, emmc, na, na, gpio, (8), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (9), emmc_data7, emmc, na, na, gpio, (9), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (10), emmc_data_strb, emmc, na, na, gpio, (10), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (11), peri_rstn_out, peri_rstn_out, na, na, gpio, (11), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (12), sd_1v8, sd, na, na, gpio, (12), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (13), sd_det_n, sd, na, na, gpio, (13), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (14), sd_wprot, sd, na, na, gpio, (14), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (15), sd_bus_pow, sd, na, na, gpio, (15), PINCONF_TYPE1, (0), (0), (0)),
	PINGROUP(peri, (16), sd_clk, sd, clk_out0, na, gpio, (16), PINCONF_TYPE1, (1), (0), (1)),
	PINGROUP(peri, (17), sd_cmd, sd, na, na, gpio, (17), PINCONF_TYPE1, (1), (0), (1)),
	PINGROUP(peri, (18), sd_data0, sd, sensor16_err, na, gpio, (18), PINCONF_TYPE1, (1), (0), (1)),
	PINGROUP(peri, (19), sd_data1, sd, sensor17_err, na, gpio, (19), PINCONF_TYPE1, (1), (0), (1)),
	PINGROUP(peri, (20), sd_data2, sd, sensor18_err, na, gpio, (20), PINCONF_TYPE1, (1), (0), (1)),
	PINGROUP(peri, (21), sd_data3, sd, sensor19_err, na, gpio, (21), PINCONF_TYPE1, (1), (0), (1)),
	PINGROUP(peri, (22), sd_data4, sd, sensor20_err, na, gpio, (22), PINCONF_TYPE1, (1), (0), (0)),
	PINGROUP(peri, (23), sd_data5, sd, sensor21_err, na, gpio, (23), PINCONF_TYPE1, (1), (0), (0)),
	PINGROUP(peri, (24), sd_data6, sd, sensor22_err, na, gpio, (24), PINCONF_TYPE1, (1), (0), (0)),
	PINGROUP(peri, (25), sd_data7, sd, sensor23_err, na, gpio, (25), PINCONF_TYPE1, (1), (0), (0)),
	PINGROUP(peri, (26), sd_data_strb, sd, na, na, gpio, (26), PINCONF_TYPE1, (1), (0), (0)),
};
static const char *const peri_emmc_groups[] = {
	"peri_emmc_clk",
	"peri_emmc_cmd",
	"peri_emmc_data0",
	"peri_emmc_data1",
	"peri_emmc_data2",
	"peri_emmc_data3",
	"peri_emmc_data4",
	"peri_emmc_data5",
	"peri_emmc_data6",
	"peri_emmc_data7",
	"peri_emmc_data_strb",
};
static const char *const peri_gpio_groups[] = {
	"peri_emmc_clk",
	"peri_emmc_cmd",
	"peri_emmc_data0",
	"peri_emmc_data1",
	"peri_emmc_data2",
	"peri_emmc_data3",
	"peri_emmc_data4",
	"peri_emmc_data5",
	"peri_emmc_data6",
	"peri_emmc_data7",
	"peri_emmc_data_strb",
	"peri_peri_rstn_out",
	"peri_sd_1v8",
	"peri_sd_det_n",
	"peri_sd_wprot",
	"peri_sd_bus_pow",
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
};
static const char *const peri_peri_rstn_out_groups[] = {
	"peri_peri_rstn_out",
};
static const char *const peri_sd_groups[] = {
	"peri_sd_1v8",
	"peri_sd_det_n",
	"peri_sd_wprot",
	"peri_sd_bus_pow",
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
};
static const char *const peri_clk_out0_groups[] = {
	"peri_sd_clk",
};
static const char *const peri_sensor16_err_groups[] = {
	"peri_sd_data0",
};
static const char *const peri_sensor17_err_groups[] = {
	"peri_sd_data1",
};
static const char *const peri_sensor18_err_groups[] = {
	"peri_sd_data2",
};
static const char *const peri_sensor19_err_groups[] = {
	"peri_sd_data3",
};
static const char *const peri_sensor20_err_groups[] = {
	"peri_sd_data4",
};
static const char *const peri_sensor21_err_groups[] = {
	"peri_sd_data5",
};
static const char *const peri_sensor22_err_groups[] = {
	"peri_sd_data6",
};
static const char *const peri_sensor23_err_groups[] = {
	"peri_sd_data7",
};
static const struct hobot_function j6p_functions_peri[] = {
	FUNCTION(peri_emmc),
	FUNCTION(peri_gpio),
	FUNCTION(peri_peri_rstn_out),
	FUNCTION(peri_sd),
	FUNCTION(peri_clk_out0),
	FUNCTION(peri_sensor16_err),
	FUNCTION(peri_sensor17_err),
	FUNCTION(peri_sensor18_err),
	FUNCTION(peri_sensor19_err),
	FUNCTION(peri_sensor20_err),
	FUNCTION(peri_sensor21_err),
	FUNCTION(peri_sensor22_err),
	FUNCTION(peri_sensor23_err),
};
static const struct hobot_pinctrl_soc_data j6p_pinctrl_data[] = {

	{
		.name = "hsi",
		.pins = j6p_pins_hsi,
		.npins = (uint32_t)ARRAY_SIZE(j6p_pins_hsi),
		.functions = j6p_functions_hsi,
		.nfunctions = (uint32_t)ARRAY_SIZE(j6p_functions_hsi),
		.groups = j6p_groups_hsi,
		.ngroups = (uint32_t)ARRAY_SIZE(j6p_groups_hsi),
		.ngpios = (uint32_t)ARRAY_SIZE(j6p_groups_hsi),
	},

	{
		.name = "cam",
		.pins = j6p_pins_cam,
		.npins = (uint32_t)ARRAY_SIZE(j6p_pins_cam),
		.functions = j6p_functions_cam,
		.nfunctions = (uint32_t)ARRAY_SIZE(j6p_functions_cam),
		.groups = j6p_groups_cam,
		.ngroups = (uint32_t)ARRAY_SIZE(j6p_groups_cam),
		.ngpios = (uint32_t)ARRAY_SIZE(j6p_groups_cam),
	},

	{
		.name = "peri",
		.pins = j6p_pins_peri,
		.npins = (uint32_t)ARRAY_SIZE(j6p_pins_peri),
		.functions = j6p_functions_peri,
		.nfunctions = (uint32_t)ARRAY_SIZE(j6p_functions_peri),
		.groups = j6p_groups_peri,
		.ngroups = (uint32_t)ARRAY_SIZE(j6p_groups_peri),
		.ngpios = (uint32_t)ARRAY_SIZE(j6p_groups_peri),
	},

};

int j6p_pinctrl_probe(struct udevice *dev){
	return hobot_pinctrl_init(dev, j6p_pinctrl_data, ARRAY_SIZE(j6p_pinctrl_data));
}

static const struct udevice_id j6p_pinctrl_ids[] = {
	{ .compatible = "horizon,j6p-pinctrl", },
	{ }
};

U_BOOT_DRIVER(j6p_hobot) = {
	.name		= "j6p_pinctrl",
	.id		= UCLASS_PINCTRL,
	.of_match	= of_match_ptr(j6p_pinctrl_ids),
	.priv_auto = sizeof(struct hobot_pinctrl),
	.ops		= &hobot_pinctrl_ops,
	.probe		= j6p_pinctrl_probe,
	.flags		= DM_FLAG_PRE_RELOC,
};

