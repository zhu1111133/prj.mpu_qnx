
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

/* Define pins for PGtop*/
static const struct pinctrl_pin_desc j6p_pins_top[] = {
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
    PINCTRL_PIN(16, "EMAC_MDC_HSI0"),
    PINCTRL_PIN(17, "EMAC_MDIO_HSI0"),
    PINCTRL_PIN(18, "EMAC_MDC_HSI1"),
    PINCTRL_PIN(19, "EMAC_MDIO_HSI1"),
    PINCTRL_PIN(20, "I2C0_SCL"),
    PINCTRL_PIN(21, "I2C0_SDA"),
    PINCTRL_PIN(22, "I2C1_SCL"),
    PINCTRL_PIN(23, "I2C1_SDA"),
    PINCTRL_PIN(24, "I2C2_SCL"),
    PINCTRL_PIN(25, "I2C2_SDA"),
    PINCTRL_PIN(26, "I2C3_SCL"),
    PINCTRL_PIN(27, "I2C3_SDA"),
    PINCTRL_PIN(28, "I2C4_SCL"),
    PINCTRL_PIN(29, "I2C4_SDA"),
    PINCTRL_PIN(30, "I2C5_SCL"),
    PINCTRL_PIN(31, "I2C5_SDA"),
    PINCTRL_PIN(32, "I2C6_SCL"),
    PINCTRL_PIN(33, "I2C6_SDA"),
    PINCTRL_PIN(34, "I2C7_SCL"),
    PINCTRL_PIN(35, "I2C7_SDA"),
    PINCTRL_PIN(36, "I2C8_SCL"),
    PINCTRL_PIN(37, "I2C8_SDA"),
    PINCTRL_PIN(38, "I2C9_SCL"),
    PINCTRL_PIN(39, "I2C9_SDA"),
    PINCTRL_PIN(40, "SENSOR0_ERR"),
    PINCTRL_PIN(41, "SENSOR1_ERR"),
    PINCTRL_PIN(42, "SENSOR2_ERR"),
    PINCTRL_PIN(43, "SENSOR3_ERR"),
    PINCTRL_PIN(44, "SENSOR4_ERR"),
    PINCTRL_PIN(45, "SENSOR5_ERR"),
    PINCTRL_PIN(46, "SENSOR6_ERR"),
    PINCTRL_PIN(47, "SENSOR7_ERR"),
    PINCTRL_PIN(48, "SENSOR8_ERR"),
    PINCTRL_PIN(49, "SENSOR9_ERR"),
    PINCTRL_PIN(50, "SENSOR10_ERR"),
    PINCTRL_PIN(51, "SENSOR11_ERR"),
    PINCTRL_PIN(52, "SENSOR12_ERR"),
    PINCTRL_PIN(53, "SENSOR13_ERR"),
    PINCTRL_PIN(54, "SENSOR14_ERR"),
    PINCTRL_PIN(55, "SENSOR15_ERR"),
    PINCTRL_PIN(56, "UFS_REF_CLK"),
    PINCTRL_PIN(57, "UFS_RST_N"),
    PINCTRL_PIN(58, "CLK_OUT0"),
    PINCTRL_PIN(59, "CLK_OUT1"),
    PINCTRL_PIN(60, "CLK_OUT2"),
    PINCTRL_PIN(61, "SPI0_CSN0"),
    PINCTRL_PIN(62, "SPI0_CSN1"),
    PINCTRL_PIN(63, "SPI0_MOSI"),
    PINCTRL_PIN(64, "SPI0_MISO"),
    PINCTRL_PIN(65, "SPI0_SCLK"),
    PINCTRL_PIN(66, "SD_1V8"),
    PINCTRL_PIN(67, "SD_DET_N"),
    PINCTRL_PIN(68, "SD_WPROT"),
    PINCTRL_PIN(69, "SD_BUS_POW"),
    PINCTRL_PIN(70, "EMMC_DATA4"),
    PINCTRL_PIN(71, "EMMC_DATA5"),
    PINCTRL_PIN(72, "EMMC_DATA6"),
    PINCTRL_PIN(73, "EMMC_DATA7"),
    PINCTRL_PIN(74, "EMMC_DATA_STRB"),
    PINCTRL_PIN(75, "PERI_RSTN_OUT"),
    PINCTRL_PIN(76, "SD_CLK"),
    PINCTRL_PIN(77, "SD_CMD"),
    PINCTRL_PIN(78, "SD_DATA0"),
    PINCTRL_PIN(79, "SD_DATA1"),
    PINCTRL_PIN(80, "SD_DATA2"),
    PINCTRL_PIN(81, "SD_DATA3"),
    PINCTRL_PIN(82, "SD_DATA4"),
    PINCTRL_PIN(83, "SD_DATA5"),
    PINCTRL_PIN(84, "SD_DATA6"),
    PINCTRL_PIN(85, "SD_DATA7"),
    PINCTRL_PIN(86, "SD_DATA_STRB"),
    PINCTRL_PIN(87, "EMMC_CLK"),
    PINCTRL_PIN(88, "EMMC_CMD"),
    PINCTRL_PIN(89, "EMMC_DATA0"),
    PINCTRL_PIN(90, "EMMC_DATA1"),
    PINCTRL_PIN(91, "EMMC_DATA2"),
    PINCTRL_PIN(92, "EMMC_DATA3"),
    PINCTRL_PIN(93, "PCM0_MCLK"),
    PINCTRL_PIN(94, "PCM0_BCLK"),
    PINCTRL_PIN(95, "PCM0_FSYNC"),
    PINCTRL_PIN(96, "PCM0_DATA0"),
    PINCTRL_PIN(97, "PCM0_DATA1"),
    PINCTRL_PIN(98, "PCM1_MCLK"),
    PINCTRL_PIN(99, "PCM1_BCLK"),
    PINCTRL_PIN(100, "PCM1_FSYNC"),
    PINCTRL_PIN(101, "PCM1_DATA0"),
    PINCTRL_PIN(102, "PCM1_DATA1"),
    PINCTRL_PIN(103, "PCM2_BCLK"),
    PINCTRL_PIN(104, "PCM2_FSYNC"),
    PINCTRL_PIN(105, "PCM2_DATA0"),
    PINCTRL_PIN(106, "PCM2_DATA1"),
    PINCTRL_PIN(107, "PCM3_BCLK"),
    PINCTRL_PIN(108, "PCM3_FSYNC"),
    PINCTRL_PIN(109, "PCM3_DATA0"),
    PINCTRL_PIN(110, "PCM3_DATA1"),
    PINCTRL_PIN(111, "UART2_TXD"),
    PINCTRL_PIN(112, "UART2_RXD"),
    PINCTRL_PIN(113, "UART3_TXD"),
    PINCTRL_PIN(114, "UART3_RXD"),
    PINCTRL_PIN(115, "UART4_TXD"),
    PINCTRL_PIN(116, "UART4_RXD"),
};

/* Declare pins for PGtop_*/
DECLARE_PINS(top_lpwm0_dout0, 0);
DECLARE_PINS(top_lpwm0_dout1, 1);
DECLARE_PINS(top_lpwm0_dout2, 2);
DECLARE_PINS(top_lpwm0_dout3, 3);
DECLARE_PINS(top_lpwm1_dout0, 4);
DECLARE_PINS(top_lpwm1_dout1, 5);
DECLARE_PINS(top_lpwm1_dout2, 6);
DECLARE_PINS(top_lpwm1_dout3, 7);
DECLARE_PINS(top_lpwm2_dout0, 8);
DECLARE_PINS(top_lpwm2_dout1, 9);
DECLARE_PINS(top_lpwm2_dout2, 10);
DECLARE_PINS(top_lpwm2_dout3, 11);
DECLARE_PINS(top_lpwm3_dout0, 12);
DECLARE_PINS(top_lpwm3_dout1, 13);
DECLARE_PINS(top_lpwm3_dout2, 14);
DECLARE_PINS(top_lpwm3_dout3, 15);
DECLARE_PINS(top_emac_mdc_hsi0, 16);
DECLARE_PINS(top_emac_mdio_hsi0, 17);
DECLARE_PINS(top_emac_mdc_hsi1, 18);
DECLARE_PINS(top_emac_mdio_hsi1, 19);
DECLARE_PINS(top_i2c0_scl, 20);
DECLARE_PINS(top_i2c0_sda, 21);
DECLARE_PINS(top_i2c1_scl, 22);
DECLARE_PINS(top_i2c1_sda, 23);
DECLARE_PINS(top_i2c2_scl, 24);
DECLARE_PINS(top_i2c2_sda, 25);
DECLARE_PINS(top_i2c3_scl, 26);
DECLARE_PINS(top_i2c3_sda, 27);
DECLARE_PINS(top_i2c4_scl, 28);
DECLARE_PINS(top_i2c4_sda, 29);
DECLARE_PINS(top_i2c5_scl, 30);
DECLARE_PINS(top_i2c5_sda, 31);
DECLARE_PINS(top_i2c6_scl, 32);
DECLARE_PINS(top_i2c6_sda, 33);
DECLARE_PINS(top_i2c7_scl, 34);
DECLARE_PINS(top_i2c7_sda, 35);
DECLARE_PINS(top_i2c8_scl, 36);
DECLARE_PINS(top_i2c8_sda, 37);
DECLARE_PINS(top_i2c9_scl, 38);
DECLARE_PINS(top_i2c9_sda, 39);
DECLARE_PINS(top_sensor0_err, 40);
DECLARE_PINS(top_sensor1_err, 41);
DECLARE_PINS(top_sensor2_err, 42);
DECLARE_PINS(top_sensor3_err, 43);
DECLARE_PINS(top_sensor4_err, 44);
DECLARE_PINS(top_sensor5_err, 45);
DECLARE_PINS(top_sensor6_err, 46);
DECLARE_PINS(top_sensor7_err, 47);
DECLARE_PINS(top_sensor8_err, 48);
DECLARE_PINS(top_sensor9_err, 49);
DECLARE_PINS(top_sensor10_err, 50);
DECLARE_PINS(top_sensor11_err, 51);
DECLARE_PINS(top_sensor12_err, 52);
DECLARE_PINS(top_sensor13_err, 53);
DECLARE_PINS(top_sensor14_err, 54);
DECLARE_PINS(top_sensor15_err, 55);
DECLARE_PINS(top_ufs_ref_clk, 56);
DECLARE_PINS(top_ufs_rst_n, 57);
DECLARE_PINS(top_clk_out0, 58);
DECLARE_PINS(top_clk_out1, 59);
DECLARE_PINS(top_clk_out2, 60);
DECLARE_PINS(top_spi0_csn0, 61);
DECLARE_PINS(top_spi0_csn1, 62);
DECLARE_PINS(top_spi0_mosi, 63);
DECLARE_PINS(top_spi0_miso, 64);
DECLARE_PINS(top_spi0_sclk, 65);
DECLARE_PINS(top_sd_1v8, 66);
DECLARE_PINS(top_sd_det_n, 67);
DECLARE_PINS(top_sd_wprot, 68);
DECLARE_PINS(top_sd_bus_pow, 69);
DECLARE_PINS(top_emmc_data4, 70);
DECLARE_PINS(top_emmc_data5, 71);
DECLARE_PINS(top_emmc_data6, 72);
DECLARE_PINS(top_emmc_data7, 73);
DECLARE_PINS(top_emmc_data_strb, 74);
DECLARE_PINS(top_peri_rstn_out, 75);
DECLARE_PINS(top_sd_clk, 76);
DECLARE_PINS(top_sd_cmd, 77);
DECLARE_PINS(top_sd_data0, 78);
DECLARE_PINS(top_sd_data1, 79);
DECLARE_PINS(top_sd_data2, 80);
DECLARE_PINS(top_sd_data3, 81);
DECLARE_PINS(top_sd_data4, 82);
DECLARE_PINS(top_sd_data5, 83);
DECLARE_PINS(top_sd_data6, 84);
DECLARE_PINS(top_sd_data7, 85);
DECLARE_PINS(top_sd_data_strb, 86);
DECLARE_PINS(top_emmc_clk, 87);
DECLARE_PINS(top_emmc_cmd, 88);
DECLARE_PINS(top_emmc_data0, 89);
DECLARE_PINS(top_emmc_data1, 90);
DECLARE_PINS(top_emmc_data2, 91);
DECLARE_PINS(top_emmc_data3, 92);
DECLARE_PINS(top_pcm0_mclk, 93);
DECLARE_PINS(top_pcm0_bclk, 94);
DECLARE_PINS(top_pcm0_fsync, 95);
DECLARE_PINS(top_pcm0_data0, 96);
DECLARE_PINS(top_pcm0_data1, 97);
DECLARE_PINS(top_pcm1_mclk, 98);
DECLARE_PINS(top_pcm1_bclk, 99);
DECLARE_PINS(top_pcm1_fsync, 100);
DECLARE_PINS(top_pcm1_data0, 101);
DECLARE_PINS(top_pcm1_data1, 102);
DECLARE_PINS(top_pcm2_bclk, 103);
DECLARE_PINS(top_pcm2_fsync, 104);
DECLARE_PINS(top_pcm2_data0, 105);
DECLARE_PINS(top_pcm2_data1, 106);
DECLARE_PINS(top_pcm3_bclk, 107);
DECLARE_PINS(top_pcm3_fsync, 108);
DECLARE_PINS(top_pcm3_data0, 109);
DECLARE_PINS(top_pcm3_data1, 110);
DECLARE_PINS(top_uart2_txd, 111);
DECLARE_PINS(top_uart2_rxd, 112);
DECLARE_PINS(top_uart3_txd, 113);
DECLARE_PINS(top_uart3_rxd, 114);
DECLARE_PINS(top_uart4_txd, 115);
DECLARE_PINS(top_uart4_rxd, 116);


enum hobot_functions_top{
	func_top_lpwm0,
	func_top_gpio,
	func_top_lpwm1,
	func_top_lpwm2,
	func_top_lpwm3,
	func_top_uart1_txd,
	func_top_uart1_rxd,
	func_top_emac,
	func_top_i2c0,
	func_top_i2c1,
	func_top_i2c2,
	func_top_i2c3,
	func_top_i2c4,
	func_top_i2c5,
	func_top_i2c6,
	func_top_i2c7,
	func_top_i2c8,
	func_top_uart0_txd,
	func_top_uart0_rxd,
	func_top_i2c9,
	func_top_uart0_rtsn,
	func_top_uart0_ctsn,
	func_top_sensor0_err,
	func_top_sensor1,
	func_top_sensor2_err,
	func_top_sensor3_err,
	func_top_sensor4_err,
	func_top_sensor5_err,
	func_top_sensor6_err,
	func_top_sensor7_err,
	func_top_sensor8_err,
	func_top_sensor9_err,
	func_top_sensor10_err,
	func_top_sensor11_err,
	func_top_sensor12_err,
	func_top_sensor13_err,
	func_top_sensor14_err,
	func_top_pcie0_clkreq,
	func_top_sensor15_err,
	func_top_pcie1_clkreq,
	func_top_ufs,
	func_top_clk,
	func_top_bpu0,
	func_top_uart1_rtsn,
	func_top_bpu1,
	func_top_uart1_ctsn,
	func_top_bpu2,
	func_top_spi0,
	func_top_peri_canfd1_txd,
	func_top_peri_canfd3_txd,
	func_top_peri_canfd1_rxd,
	func_top_peri_canfd0_txd,
	func_top_peri_canfd0_rxd,
	func_top_sd,
	func_top_spi1_csn0,
	func_top_uart6_txd,
	func_top_spi1_sclk,
	func_top_uart6_rxd,
	func_top_spi1_mosi,
	func_top_peri_canfd2_txd,
	func_top_spi1_miso,
	func_top_peri_canfd2_rxd,
	func_top_emmc,
	func_top_peri_rstn_out,
	func_top_spi1_csn1,
	func_top_spi2_csn0,
	func_top_spi2_csn1,
	func_top_spi2_mosi,
	func_top_spi2_miso,
	func_top_spi2_sclk,
	func_top_spi3_csn1,
	func_top_peri_canfd3_rxd,
	func_top_spi3_csn0,
	func_top_uart5_txd,
	func_top_spi3_mosi,
	func_top_uart5_rxd,
	func_top_spi3_miso,
	func_top_uart7_rxd,
	func_top_spi3_sclk,
	func_top_uart7_txd,
	func_top_pcm0,
	func_top_pcm2,
	func_top_pcm1,
	func_top_pcm3,
	func_top_emac_1,
	func_top_uart2,
	func_top_bpu0_vsen_out0,
	func_top_emac_2,
	func_top_bpu0_vsen_out1,
	func_top_uart3,
	func_top_bpu1_vsen_out0,
	func_top_bpu1_vsen_out1,
	func_top_uart4,
	func_top_bpu2_vsen_out0,
	func_top_bpu2_vsen_out1,
	func_top_na,
};
static const struct hobot_pingroup j6p_groups_top[] = {
    PINGROUP(top, (0), lpwm0_dout0, lpwm0, na, na, gpio, (0), (PINCONF_TYPE0)),
    PINGROUP(top, (1), lpwm0_dout1, lpwm0, na, na, gpio, (1), (PINCONF_TYPE0)),
    PINGROUP(top, (2), lpwm0_dout2, lpwm0, na, na, gpio, (2), (PINCONF_TYPE0)),
    PINGROUP(top, (3), lpwm0_dout3, lpwm0, na, na, gpio, (3), (PINCONF_TYPE0)),
    PINGROUP(top, (4), lpwm1_dout0, lpwm1, na, na, gpio, (4), (PINCONF_TYPE0)),
    PINGROUP(top, (5), lpwm1_dout1, lpwm1, na, na, gpio, (5), (PINCONF_TYPE0)),
    PINGROUP(top, (6), lpwm1_dout2, lpwm1, na, na, gpio, (6), (PINCONF_TYPE0)),
    PINGROUP(top, (7), lpwm1_dout3, lpwm1, na, na, gpio, (7), (PINCONF_TYPE0)),
    PINGROUP(top, (8), lpwm2_dout0, lpwm2, na, na, gpio, (8), (PINCONF_TYPE0)),
    PINGROUP(top, (9), lpwm2_dout1, lpwm2, na, na, gpio, (9), (PINCONF_TYPE0)),
    PINGROUP(top, (10), lpwm2_dout2, lpwm2, na, na, gpio, (10), (PINCONF_TYPE0)),
    PINGROUP(top, (11), lpwm2_dout3, lpwm2, na, na, gpio, (11), (PINCONF_TYPE0)),
    PINGROUP(top, (12), lpwm3_dout0, lpwm3, na, na, gpio, (12), (PINCONF_TYPE0)),
    PINGROUP(top, (13), lpwm3_dout1, lpwm3, na, na, gpio, (13), (PINCONF_TYPE0)),
    PINGROUP(top, (14), lpwm3_dout2, lpwm3, uart1_txd, na, gpio, (14), (PINCONF_TYPE0)),
    PINGROUP(top, (15), lpwm3_dout3, lpwm3, uart1_rxd, na, gpio, (15), (PINCONF_TYPE0)),
    PINGROUP(top, (16), emac_mdc_hsi0, emac, na, na, gpio, (16), (PINCONF_TYPE0)),
    PINGROUP(top, (17), emac_mdio_hsi0, emac, na, na, gpio, (17), (PINCONF_TYPE0)),
    PINGROUP(top, (18), emac_mdc_hsi1, emac, na, na, gpio, (18), (PINCONF_TYPE0)),
    PINGROUP(top, (19), emac_mdio_hsi1, emac, na, na, gpio, (19), (PINCONF_TYPE0)),
    PINGROUP(top, (20), i2c0_scl, i2c0, na, na, gpio, (20), (PINCONF_TYPE0)),
    PINGROUP(top, (21), i2c0_sda, i2c0, na, na, gpio, (21), (PINCONF_TYPE0)),
    PINGROUP(top, (22), i2c1_scl, i2c1, na, na, gpio, (22), (PINCONF_TYPE0)),
    PINGROUP(top, (23), i2c1_sda, i2c1, na, na, gpio, (23), (PINCONF_TYPE0)),
    PINGROUP(top, (24), i2c2_scl, i2c2, na, na, gpio, (24), (PINCONF_TYPE0)),
    PINGROUP(top, (25), i2c2_sda, i2c2, na, na, gpio, (25), (PINCONF_TYPE0)),
    PINGROUP(top, (26), i2c3_scl, i2c3, na, na, gpio, (26), (PINCONF_TYPE0)),
    PINGROUP(top, (27), i2c3_sda, i2c3, na, na, gpio, (27), (PINCONF_TYPE0)),
    PINGROUP(top, (28), i2c4_scl, i2c4, na, na, gpio, (28), (PINCONF_TYPE0)),
    PINGROUP(top, (29), i2c4_sda, i2c4, na, na, gpio, (29), (PINCONF_TYPE0)),
    PINGROUP(top, (30), i2c5_scl, i2c5, na, na, gpio, (30), (PINCONF_TYPE0)),
    PINGROUP(top, (31), i2c5_sda, i2c5, na, na, gpio, (31), (PINCONF_TYPE0)),
    PINGROUP(top, (32), i2c6_scl, i2c6, na, na, gpio, (32), (PINCONF_TYPE0)),
    PINGROUP(top, (33), i2c6_sda, i2c6, na, na, gpio, (33), (PINCONF_TYPE0)),
    PINGROUP(top, (34), i2c7_scl, i2c7, na, na, gpio, (34), (PINCONF_TYPE0)),
    PINGROUP(top, (35), i2c7_sda, i2c7, na, na, gpio, (35), (PINCONF_TYPE0)),
    PINGROUP(top, (36), i2c8_scl, i2c8, uart0_txd, na, gpio, (36), (PINCONF_TYPE0)),
    PINGROUP(top, (37), i2c8_sda, i2c8, uart0_rxd, na, gpio, (37), (PINCONF_TYPE0)),
    PINGROUP(top, (38), i2c9_scl, i2c9, uart0_rtsn, na, gpio, (38), (PINCONF_TYPE0)),
    PINGROUP(top, (39), i2c9_sda, i2c9, uart0_ctsn, na, gpio, (39), (PINCONF_TYPE0)),
    PINGROUP(top, (40), sensor0_err, sensor0_err, na, na, gpio, (40), (PINCONF_TYPE0)),
    PINGROUP(top, (41), sensor1_err, sensor1, na, na, gpio, (41), (PINCONF_TYPE0)),
    PINGROUP(top, (42), sensor2_err, sensor2_err, na, na, gpio, (42), (PINCONF_TYPE0)),
    PINGROUP(top, (43), sensor3_err, sensor3_err, na, na, gpio, (43), (PINCONF_TYPE0)),
    PINGROUP(top, (44), sensor4_err, sensor4_err, na, na, gpio, (44), (PINCONF_TYPE0)),
    PINGROUP(top, (45), sensor5_err, sensor5_err, na, na, gpio, (45), (PINCONF_TYPE0)),
    PINGROUP(top, (46), sensor6_err, sensor6_err, na, na, gpio, (46), (PINCONF_TYPE0)),
    PINGROUP(top, (47), sensor7_err, sensor7_err, na, na, gpio, (47), (PINCONF_TYPE0)),
    PINGROUP(top, (48), sensor8_err, sensor8_err, na, na, gpio, (48), (PINCONF_TYPE0)),
    PINGROUP(top, (49), sensor9_err, sensor9_err, na, na, gpio, (49), (PINCONF_TYPE0)),
    PINGROUP(top, (50), sensor10_err, sensor10_err, na, na, gpio, (50), (PINCONF_TYPE0)),
    PINGROUP(top, (51), sensor11_err, sensor11_err, na, na, gpio, (51), (PINCONF_TYPE0)),
    PINGROUP(top, (52), sensor12_err, sensor12_err, na, na, gpio, (52), (PINCONF_TYPE0)),
    PINGROUP(top, (53), sensor13_err, sensor13_err, na, na, gpio, (53), (PINCONF_TYPE0)),
    PINGROUP(top, (54), sensor14_err, sensor14_err, na, pcie0_clkreq, gpio, (54), (PINCONF_TYPE0)),
    PINGROUP(top, (55), sensor15_err, sensor15_err, na, pcie1_clkreq, gpio, (55), (PINCONF_TYPE0)),
    PINGROUP(top, (56), ufs_ref_clk, ufs, na, na, gpio, (56), (PINCONF_TYPE0)),
    PINGROUP(top, (57), ufs_rst_n, ufs, na, na, gpio, (57), (PINCONF_TYPE0)),
    PINGROUP(top, (58), clk_out0, clk, na, bpu0, gpio, (58), (PINCONF_TYPE0)),
    PINGROUP(top, (59), clk_out1, clk, uart1_rtsn, bpu1, gpio, (59), (PINCONF_TYPE0)),
    PINGROUP(top, (60), clk_out2, clk, uart1_ctsn, bpu2, gpio, (60), (PINCONF_TYPE0)),
    PINGROUP(top, (61), spi0_csn0, spi0, na, peri_canfd1_txd, gpio, (62), (PINCONF_TYPE0)),
    PINGROUP(top, (62), spi0_csn1, spi0, na, peri_canfd3_txd, gpio, (63), (PINCONF_TYPE0)),
    PINGROUP(top, (63), spi0_mosi, spi0, na, peri_canfd1_rxd, gpio, (64), (PINCONF_TYPE0)),
    PINGROUP(top, (64), spi0_miso, spi0, na, peri_canfd0_txd, gpio, (65), (PINCONF_TYPE0)),
    PINGROUP(top, (65), spi0_sclk, spi0, na, peri_canfd0_rxd, gpio, (66), (PINCONF_TYPE0)),
    PINGROUP(top, (66), sd_1v8, sd, spi1_csn0, uart6_txd, gpio, (67), (PINCONF_TYPE0)),
    PINGROUP(top, (67), sd_det_n, sd, spi1_sclk, uart6_rxd, gpio, (68), (PINCONF_TYPE0)),
    PINGROUP(top, (68), sd_wprot, sd, spi1_mosi, peri_canfd2_txd, gpio, (69), (PINCONF_TYPE0)),
    PINGROUP(top, (69), sd_bus_pow, sd, spi1_miso, peri_canfd2_rxd, gpio, (70), (PINCONF_TYPE0)),
    PINGROUP(top, (70), emmc_data4, emmc, na, na, gpio, (71), (PINCONF_TYPE0)),
    PINGROUP(top, (71), emmc_data5, emmc, na, na, gpio, (72), (PINCONF_TYPE0)),
    PINGROUP(top, (72), emmc_data6, emmc, na, na, gpio, (73), (PINCONF_TYPE0)),
    PINGROUP(top, (73), emmc_data7, emmc, na, na, gpio, (74), (PINCONF_TYPE0)),
    PINGROUP(top, (74), emmc_data_strb, emmc, na, na, gpio, (75), (PINCONF_TYPE0)),
    PINGROUP(top, (75), peri_rstn_out, peri_rstn_out, na, na, gpio, (76), (PINCONF_TYPE0)),
    PINGROUP(top, (76), sd_clk, sd, spi1_csn1, na, gpio, (77), (PINCONF_TYPE0)),
    PINGROUP(top, (77), sd_cmd, sd, spi2_csn0, na, gpio, (78), (PINCONF_TYPE0)),
    PINGROUP(top, (78), sd_data0, sd, spi2_csn1, na, gpio, (79), (PINCONF_TYPE0)),
    PINGROUP(top, (79), sd_data1, sd, spi2_mosi, na, gpio, (80), (PINCONF_TYPE0)),
    PINGROUP(top, (80), sd_data2, sd, spi2_miso, na, gpio, (81), (PINCONF_TYPE0)),
    PINGROUP(top, (81), sd_data3, sd, spi2_sclk, na, gpio, (82), (PINCONF_TYPE0)),
    PINGROUP(top, (82), sd_data4, sd, spi3_csn1, peri_canfd3_rxd, gpio, (83), (PINCONF_TYPE0)),
    PINGROUP(top, (83), sd_data5, sd, spi3_csn0, uart5_txd, gpio, (84), (PINCONF_TYPE0)),
    PINGROUP(top, (84), sd_data6, sd, spi3_mosi, uart5_rxd, gpio, (85), (PINCONF_TYPE0)),
    PINGROUP(top, (85), sd_data7, sd, spi3_miso, uart7_rxd, gpio, (86), (PINCONF_TYPE0)),
    PINGROUP(top, (86), sd_data_strb, sd, spi3_sclk, uart7_txd, gpio, (87), (PINCONF_TYPE0)),
    PINGROUP(top, (87), emmc_clk, emmc, na, na, gpio, (88), (PINCONF_TYPE0)),
    PINGROUP(top, (88), emmc_cmd, emmc, na, na, gpio, (89), (PINCONF_TYPE0)),
    PINGROUP(top, (89), emmc_data0, emmc, na, na, gpio, (90), (PINCONF_TYPE0)),
    PINGROUP(top, (90), emmc_data1, emmc, na, na, gpio, (91), (PINCONF_TYPE0)),
    PINGROUP(top, (91), emmc_data2, emmc, na, na, gpio, (92), (PINCONF_TYPE0)),
    PINGROUP(top, (92), emmc_data3, emmc, na, na, gpio, (93), (PINCONF_TYPE0)),
    PINGROUP(top, (93), pcm0_mclk, pcm0, pcm2, na, gpio, (94), (PINCONF_TYPE0)),
    PINGROUP(top, (94), pcm0_bclk, pcm0, na, na, gpio, (95), (PINCONF_TYPE0)),
    PINGROUP(top, (95), pcm0_fsync, pcm0, na, na, gpio, (96), (PINCONF_TYPE0)),
    PINGROUP(top, (96), pcm0_data0, pcm0, na, na, gpio, (97), (PINCONF_TYPE0)),
    PINGROUP(top, (97), pcm0_data1, pcm0, na, na, gpio, (98), (PINCONF_TYPE0)),
    PINGROUP(top, (98), pcm1_mclk, pcm1, pcm3, na, gpio, (99), (PINCONF_TYPE0)),
    PINGROUP(top, (99), pcm1_bclk, pcm1, na, na, gpio, (100), (PINCONF_TYPE0)),
    PINGROUP(top, (100), pcm1_fsync, pcm1, na, na, gpio, (101), (PINCONF_TYPE0)),
    PINGROUP(top, (101), pcm1_data0, pcm1, na, na, gpio, (102), (PINCONF_TYPE0)),
    PINGROUP(top, (102), pcm1_data1, pcm1, na, na, gpio, (103), (PINCONF_TYPE0)),
    PINGROUP(top, (103), pcm2_bclk, pcm2, emac_1, na, gpio, (104), (PINCONF_TYPE0)),
    PINGROUP(top, (104), pcm2_fsync, pcm2, emac_1, na, gpio, (105), (PINCONF_TYPE0)),
    PINGROUP(top, (105), pcm2_data0, pcm2, emac_1, na, gpio, (106), (PINCONF_TYPE0)),
    PINGROUP(top, (106), pcm2_data1, pcm2, emac_1, na, gpio, (107), (PINCONF_TYPE0)),
    PINGROUP(top, (107), pcm3_bclk, pcm3, emac_1, na, gpio, (108), (PINCONF_TYPE0)),
    PINGROUP(top, (108), pcm3_fsync, pcm3, emac_1, na, gpio, (109), (PINCONF_TYPE0)),
    PINGROUP(top, (109), pcm3_data0, pcm3, emac_1, na, gpio, (110), (PINCONF_TYPE0)),
    PINGROUP(top, (110), pcm3_data1, pcm3, emac_1, na, gpio, (111), (PINCONF_TYPE0)),
    PINGROUP(top, (111), uart2_txd, uart2, bpu0_vsen_out0, emac_2, gpio, (112), (PINCONF_TYPE0)),
    PINGROUP(top, (112), uart2_rxd, uart2, bpu0_vsen_out1, emac_2, gpio, (113), (PINCONF_TYPE0)),
    PINGROUP(top, (113), uart3_txd, uart3, bpu1_vsen_out0, emac_2, gpio, (114), (PINCONF_TYPE0)),
    PINGROUP(top, (114), uart3_rxd, uart3, bpu1_vsen_out1, emac_2, gpio, (115), (PINCONF_TYPE0)),
    PINGROUP(top, (115), uart4_txd, uart4, bpu2_vsen_out0, na, gpio, (116), (PINCONF_TYPE0)),
    PINGROUP(top, (116), uart4_rxd, uart4, bpu2_vsen_out1, na, gpio, (117), (PINCONF_TYPE0)),
};
static const char *const top_lpwm0_groups[] = {
	"lpwm0_dout0",
	"lpwm0_dout1",
	"lpwm0_dout2",
	"lpwm0_dout3",
};
static const char *const top_gpio_groups[] = {
	"lpwm0_dout0",
	"lpwm0_dout1",
	"lpwm0_dout2",
	"lpwm0_dout3",
	"lpwm1_dout0",
	"lpwm1_dout1",
	"lpwm1_dout2",
	"lpwm1_dout3",
	"lpwm2_dout0",
	"lpwm2_dout1",
	"lpwm2_dout2",
	"lpwm2_dout3",
	"lpwm3_dout0",
	"lpwm3_dout1",
	"lpwm3_dout2",
	"lpwm3_dout3",
	"emac_mdc_hsi0",
	"emac_mdio_hsi0",
	"emac_mdc_hsi1",
	"emac_mdio_hsi1",
	"i2c0_scl",
	"i2c0_sda",
	"i2c1_scl",
	"i2c1_sda",
	"i2c2_scl",
	"i2c2_sda",
	"i2c3_scl",
	"i2c3_sda",
	"i2c4_scl",
	"i2c4_sda",
	"i2c5_scl",
	"i2c5_sda",
	"i2c6_scl",
	"i2c6_sda",
	"i2c7_scl",
	"i2c7_sda",
	"i2c8_scl",
	"i2c8_sda",
	"i2c9_scl",
	"i2c9_sda",
	"sensor0_err",
	"sensor1_err",
	"sensor2_err",
	"sensor3_err",
	"sensor4_err",
	"sensor5_err",
	"sensor6_err",
	"sensor7_err",
	"sensor8_err",
	"sensor9_err",
	"sensor10_err",
	"sensor11_err",
	"sensor12_err",
	"sensor13_err",
	"sensor14_err",
	"sensor15_err",
	"ufs_ref_clk",
	"ufs_rst_n",
	"clk_out0",
	"clk_out1",
	"clk_out2",
	"spi0_csn0",
	"spi0_csn1",
	"spi0_mosi",
	"spi0_miso",
	"spi0_sclk",
	"sd_1v8",
	"sd_det_n",
	"sd_wprot",
	"sd_bus_pow",
	"emmc_data4",
	"emmc_data5",
	"emmc_data6",
	"emmc_data7",
	"emmc_data_strb",
	"peri_rstn_out",
	"sd_clk",
	"sd_cmd",
	"sd_data0",
	"sd_data1",
	"sd_data2",
	"sd_data3",
	"sd_data4",
	"sd_data5",
	"sd_data6",
	"sd_data7",
	"sd_data_strb",
	"emmc_clk",
	"emmc_cmd",
	"emmc_data0",
	"emmc_data1",
	"emmc_data2",
	"emmc_data3",
	"pcm0_mclk",
	"pcm0_bclk",
	"pcm0_fsync",
	"pcm0_data0",
	"pcm0_data1",
	"pcm1_mclk",
	"pcm1_bclk",
	"pcm1_fsync",
	"pcm1_data0",
	"pcm1_data1",
	"pcm2_bclk",
	"pcm2_fsync",
	"pcm2_data0",
	"pcm2_data1",
	"pcm3_bclk",
	"pcm3_fsync",
	"pcm3_data0",
	"pcm3_data1",
	"uart2_txd",
	"uart2_rxd",
	"uart3_txd",
	"uart3_rxd",
	"uart4_txd",
	"uart4_rxd",
};
static const char *const top_lpwm1_groups[] = {
	"lpwm1_dout0",
	"lpwm1_dout1",
	"lpwm1_dout2",
	"lpwm1_dout3",
};
static const char *const top_lpwm2_groups[] = {
	"lpwm2_dout0",
	"lpwm2_dout1",
	"lpwm2_dout2",
	"lpwm2_dout3",
};
static const char *const top_lpwm3_groups[] = {
	"lpwm3_dout0",
	"lpwm3_dout1",
	"lpwm3_dout2",
	"lpwm3_dout3",
};
static const char *const top_uart1_txd_groups[] = {
	"lpwm3_dout2",
};
static const char *const top_uart1_rxd_groups[] = {
	"lpwm3_dout3",
};
static const char *const top_emac_groups[] = {
	"emac_mdc_hsi0",
	"emac_mdio_hsi0",
	"emac_mdc_hsi1",
	"emac_mdio_hsi1",
};
static const char *const top_i2c0_groups[] = {
	"i2c0_scl",
	"i2c0_sda",
};
static const char *const top_i2c1_groups[] = {
	"i2c1_scl",
	"i2c1_sda",
};
static const char *const top_i2c2_groups[] = {
	"i2c2_scl",
	"i2c2_sda",
};
static const char *const top_i2c3_groups[] = {
	"i2c3_scl",
	"i2c3_sda",
};
static const char *const top_i2c4_groups[] = {
	"i2c4_scl",
	"i2c4_sda",
};
static const char *const top_i2c5_groups[] = {
	"i2c5_scl",
	"i2c5_sda",
};
static const char *const top_i2c6_groups[] = {
	"i2c6_scl",
	"i2c6_sda",
};
static const char *const top_i2c7_groups[] = {
	"i2c7_scl",
	"i2c7_sda",
};
static const char *const top_i2c8_groups[] = {
	"i2c8_scl",
	"i2c8_sda",
};
static const char *const top_uart0_txd_groups[] = {
	"i2c8_scl",
};
static const char *const top_uart0_rxd_groups[] = {
	"i2c8_sda",
};
static const char *const top_i2c9_groups[] = {
	"i2c9_scl",
	"i2c9_sda",
};
static const char *const top_uart0_rtsn_groups[] = {
	"i2c9_scl",
};
static const char *const top_uart0_ctsn_groups[] = {
	"i2c9_sda",
};
static const char *const top_sensor0_err_groups[] = {
	"sensor0_err",
};
static const char *const top_sensor1_groups[] = {
	"sensor1_err",
};
static const char *const top_sensor2_err_groups[] = {
	"sensor2_err",
};
static const char *const top_sensor3_err_groups[] = {
	"sensor3_err",
};
static const char *const top_sensor4_err_groups[] = {
	"sensor4_err",
};
static const char *const top_sensor5_err_groups[] = {
	"sensor5_err",
};
static const char *const top_sensor6_err_groups[] = {
	"sensor6_err",
};
static const char *const top_sensor7_err_groups[] = {
	"sensor7_err",
};
static const char *const top_sensor8_err_groups[] = {
	"sensor8_err",
};
static const char *const top_sensor9_err_groups[] = {
	"sensor9_err",
};
static const char *const top_sensor10_err_groups[] = {
	"sensor10_err",
};
static const char *const top_sensor11_err_groups[] = {
	"sensor11_err",
};
static const char *const top_sensor12_err_groups[] = {
	"sensor12_err",
};
static const char *const top_sensor13_err_groups[] = {
	"sensor13_err",
};
static const char *const top_sensor14_err_groups[] = {
	"sensor14_err",
};
static const char *const top_pcie0_clkreq_groups[] = {
	"sensor14_err",
};
static const char *const top_sensor15_err_groups[] = {
	"sensor15_err",
};
static const char *const top_pcie1_clkreq_groups[] = {
	"sensor15_err",
};
static const char *const top_ufs_groups[] = {
	"ufs_ref_clk",
	"ufs_rst_n",
};
static const char *const top_clk_groups[] = {
	"clk_out0",
	"clk_out1",
	"clk_out2",
};
static const char *const top_bpu0_groups[] = {
	"clk_out0",
};
static const char *const top_uart1_rtsn_groups[] = {
	"clk_out1",
};
static const char *const top_bpu1_groups[] = {
	"clk_out1",
};
static const char *const top_uart1_ctsn_groups[] = {
	"clk_out2",
};
static const char *const top_bpu2_groups[] = {
	"clk_out2",
};
static const char *const top_spi0_groups[] = {
	"spi0_csn0",
	"spi0_csn1",
	"spi0_mosi",
	"spi0_miso",
	"spi0_sclk",
};
static const char *const top_peri_canfd1_txd_groups[] = {
	"spi0_csn0",
};
static const char *const top_peri_canfd3_txd_groups[] = {
	"spi0_csn1",
};
static const char *const top_peri_canfd1_rxd_groups[] = {
	"spi0_mosi",
};
static const char *const top_peri_canfd0_txd_groups[] = {
	"spi0_miso",
};
static const char *const top_peri_canfd0_rxd_groups[] = {
	"spi0_sclk",
};
static const char *const top_sd_groups[] = {
	"sd_1v8",
	"sd_det_n",
	"sd_wprot",
	"sd_bus_pow",
	"sd_clk",
	"sd_cmd",
	"sd_data0",
	"sd_data1",
	"sd_data2",
	"sd_data3",
	"sd_data4",
	"sd_data5",
	"sd_data6",
	"sd_data7",
	"sd_data_strb",
};
static const char *const top_spi1_csn0_groups[] = {
	"sd_1v8",
};
static const char *const top_uart6_txd_groups[] = {
	"sd_1v8",
};
static const char *const top_spi1_sclk_groups[] = {
	"sd_det_n",
};
static const char *const top_uart6_rxd_groups[] = {
	"sd_det_n",
};
static const char *const top_spi1_mosi_groups[] = {
	"sd_wprot",
};
static const char *const top_peri_canfd2_txd_groups[] = {
	"sd_wprot",
};
static const char *const top_spi1_miso_groups[] = {
	"sd_bus_pow",
};
static const char *const top_peri_canfd2_rxd_groups[] = {
	"sd_bus_pow",
};
static const char *const top_emmc_groups[] = {
	"emmc_data4",
	"emmc_data5",
	"emmc_data6",
	"emmc_data7",
	"emmc_data_strb",
	"emmc_clk",
	"emmc_cmd",
	"emmc_data0",
	"emmc_data1",
	"emmc_data2",
	"emmc_data3",
};
static const char *const top_peri_rstn_out_groups[] = {
	"peri_rstn_out",
};
static const char *const top_spi1_csn1_groups[] = {
	"sd_clk",
};
static const char *const top_spi2_csn0_groups[] = {
	"sd_cmd",
};
static const char *const top_spi2_csn1_groups[] = {
	"sd_data0",
};
static const char *const top_spi2_mosi_groups[] = {
	"sd_data1",
};
static const char *const top_spi2_miso_groups[] = {
	"sd_data2",
};
static const char *const top_spi2_sclk_groups[] = {
	"sd_data3",
};
static const char *const top_spi3_csn1_groups[] = {
	"sd_data4",
};
static const char *const top_peri_canfd3_rxd_groups[] = {
	"sd_data4",
};
static const char *const top_spi3_csn0_groups[] = {
	"sd_data5",
};
static const char *const top_uart5_txd_groups[] = {
	"sd_data5",
};
static const char *const top_spi3_mosi_groups[] = {
	"sd_data6",
};
static const char *const top_uart5_rxd_groups[] = {
	"sd_data6",
};
static const char *const top_spi3_miso_groups[] = {
	"sd_data7",
};
static const char *const top_uart7_rxd_groups[] = {
	"sd_data7",
};
static const char *const top_spi3_sclk_groups[] = {
	"sd_data_strb",
};
static const char *const top_uart7_txd_groups[] = {
	"sd_data_strb",
};
static const char *const top_pcm0_groups[] = {
	"pcm0_mclk",
	"pcm0_bclk",
	"pcm0_fsync",
	"pcm0_data0",
	"pcm0_data1",
};
static const char *const top_pcm2_groups[] = {
	"pcm0_mclk",
	"pcm2_bclk",
	"pcm2_fsync",
	"pcm2_data0",
	"pcm2_data1",
};
static const char *const top_pcm1_groups[] = {
	"pcm1_mclk",
	"pcm1_bclk",
	"pcm1_fsync",
	"pcm1_data0",
	"pcm1_data1",
};
static const char *const top_pcm3_groups[] = {
	"pcm1_mclk",
	"pcm3_bclk",
	"pcm3_fsync",
	"pcm3_data0",
	"pcm3_data1",
};
static const char *const top_emac_1_groups[] = {
	"pcm2_bclk",
	"pcm2_fsync",
	"pcm2_data0",
	"pcm2_data1",
	"pcm3_bclk",
	"pcm3_fsync",
	"pcm3_data0",
	"pcm3_data1",
};
static const char *const top_uart2_groups[] = {
	"uart2_txd",
	"uart2_rxd",
};
static const char *const top_bpu0_vsen_out0_groups[] = {
	"uart2_txd",
};
static const char *const top_emac_2_groups[] = {
	"uart2_txd",
	"uart2_rxd",
	"uart3_txd",
	"uart3_rxd",
};
static const char *const top_bpu0_vsen_out1_groups[] = {
	"uart2_rxd",
};
static const char *const top_uart3_groups[] = {
	"uart3_txd",
	"uart3_rxd",
};
static const char *const top_bpu1_vsen_out0_groups[] = {
	"uart3_txd",
};
static const char *const top_bpu1_vsen_out1_groups[] = {
	"uart3_rxd",
};
static const char *const top_uart4_groups[] = {
	"uart4_txd",
	"uart4_rxd",
};
static const char *const top_bpu2_vsen_out0_groups[] = {
	"uart4_txd",
};
static const char *const top_bpu2_vsen_out1_groups[] = {
	"uart4_rxd",
};
static const struct hobot_function j6p_functions_top[] = {
    FUNCTION(top_lpwm0),
    FUNCTION(top_gpio),
    FUNCTION(top_lpwm1),
    FUNCTION(top_lpwm2),
    FUNCTION(top_lpwm3),
    FUNCTION(top_uart1_txd),
    FUNCTION(top_uart1_rxd),
    FUNCTION(top_emac),
    FUNCTION(top_i2c0),
    FUNCTION(top_i2c1),
    FUNCTION(top_i2c2),
    FUNCTION(top_i2c3),
    FUNCTION(top_i2c4),
    FUNCTION(top_i2c5),
    FUNCTION(top_i2c6),
    FUNCTION(top_i2c7),
    FUNCTION(top_i2c8),
    FUNCTION(top_uart0_txd),
    FUNCTION(top_uart0_rxd),
    FUNCTION(top_i2c9),
    FUNCTION(top_uart0_rtsn),
    FUNCTION(top_uart0_ctsn),
    FUNCTION(top_sensor0_err),
    FUNCTION(top_sensor1),
    FUNCTION(top_sensor2_err),
    FUNCTION(top_sensor3_err),
    FUNCTION(top_sensor4_err),
    FUNCTION(top_sensor5_err),
    FUNCTION(top_sensor6_err),
    FUNCTION(top_sensor7_err),
    FUNCTION(top_sensor8_err),
    FUNCTION(top_sensor9_err),
    FUNCTION(top_sensor10_err),
    FUNCTION(top_sensor11_err),
    FUNCTION(top_sensor12_err),
    FUNCTION(top_sensor13_err),
    FUNCTION(top_sensor14_err),
    FUNCTION(top_pcie0_clkreq),
    FUNCTION(top_sensor15_err),
    FUNCTION(top_pcie1_clkreq),
    FUNCTION(top_ufs),
    FUNCTION(top_clk),
    FUNCTION(top_bpu0),
    FUNCTION(top_uart1_rtsn),
    FUNCTION(top_bpu1),
    FUNCTION(top_uart1_ctsn),
    FUNCTION(top_bpu2),
    FUNCTION(top_spi0),
    FUNCTION(top_peri_canfd1_txd),
    FUNCTION(top_peri_canfd3_txd),
    FUNCTION(top_peri_canfd1_rxd),
    FUNCTION(top_peri_canfd0_txd),
    FUNCTION(top_peri_canfd0_rxd),
    FUNCTION(top_sd),
    FUNCTION(top_spi1_csn0),
    FUNCTION(top_uart6_txd),
    FUNCTION(top_spi1_sclk),
    FUNCTION(top_uart6_rxd),
    FUNCTION(top_spi1_mosi),
    FUNCTION(top_peri_canfd2_txd),
    FUNCTION(top_spi1_miso),
    FUNCTION(top_peri_canfd2_rxd),
    FUNCTION(top_emmc),
    FUNCTION(top_peri_rstn_out),
    FUNCTION(top_spi1_csn1),
    FUNCTION(top_spi2_csn0),
    FUNCTION(top_spi2_csn1),
    FUNCTION(top_spi2_mosi),
    FUNCTION(top_spi2_miso),
    FUNCTION(top_spi2_sclk),
    FUNCTION(top_spi3_csn1),
    FUNCTION(top_peri_canfd3_rxd),
    FUNCTION(top_spi3_csn0),
    FUNCTION(top_uart5_txd),
    FUNCTION(top_spi3_mosi),
    FUNCTION(top_uart5_rxd),
    FUNCTION(top_spi3_miso),
    FUNCTION(top_uart7_rxd),
    FUNCTION(top_spi3_sclk),
    FUNCTION(top_uart7_txd),
    FUNCTION(top_pcm0),
    FUNCTION(top_pcm2),
    FUNCTION(top_pcm1),
    FUNCTION(top_pcm3),
    FUNCTION(top_emac_1),
    FUNCTION(top_uart2),
    FUNCTION(top_bpu0_vsen_out0),
    FUNCTION(top_emac_2),
    FUNCTION(top_bpu0_vsen_out1),
    FUNCTION(top_uart3),
    FUNCTION(top_bpu1_vsen_out0),
    FUNCTION(top_bpu1_vsen_out1),
    FUNCTION(top_uart4),
    FUNCTION(top_bpu2_vsen_out0),
    FUNCTION(top_bpu2_vsen_out1),
};
static struct hobot_pinctrl_soc_data j6p_pinctrl_data[] = {

    {
        .pins = j6p_pins_top,
        .npins = (uint32_t)ARRAY_SIZE(j6p_pins_top),
        .functions = j6p_functions_top,
        .nfunctions = (uint32_t)ARRAY_SIZE(j6p_functions_top),
        .groups = j6p_groups_top,
        .ngroups = (uint32_t)ARRAY_SIZE(j6p_groups_top),
        .ngpios = (uint32_t)ARRAY_SIZE(j6p_groups_top),
    },

};

int j6p_pinctrl_probe(struct udevice *dev){
    int32_t ret = 0;
	int32_t i;

	for (i = 0; i < (uint32_t)ARRAY_SIZE(j6p_pinctrl_data); i++)
	{
		ret = hobot_pinctrl_init(dev, &j6p_pinctrl_data[i]);
		if (ret != 0) {
			return ret;
		}
	}
	return ret;
}

static const struct udevice_id j6p_pinctrl_ids[] = {
	{ .compatible = "horizon,j6p-pinctrl" },
	{ }
};

U_BOOT_DRIVER(j6p_pinctrl) = {
	.name		= "j6p_pinctrl",
	.id		= UCLASS_PINCTRL,
	.of_match	= j6p_pinctrl_ids,
	.priv_auto	= sizeof(struct hobot_pinctrl),
	.ops		= &hobot_pinctrl_ops,
	.probe		= j6p_pinctrl_probe,
	.flags		= DM_FLAG_PRE_RELOC,
};

