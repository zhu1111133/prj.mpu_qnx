/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file sc121at.c
 *
 * @NO{S10E02C04}
 * @ASIL{B}
 */

#define pr_fmt(fmt)		"[sc121at]:" fmt

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "hb_i2c.h"
#include "hb_camera_error.h"

#include "cam_common.h"
#include "camera_log.h"

#include "camera_mod_sensor.h"
#include "camera_mod_deserial_data.h"

#include "./serial/max_serial.h"

#define SENSOR_CUSTOM_EMODE_DATA 	int32_t custom_data

#include "camera_mod_sensor_emdata.h"

/**
 * enum MODE_TYPE
 * sensor extra_mode type index with flag char and attr
 * @NO{S10E02C04}
 */
// sensor: M,G to be defined
// serial: todo
enum MODE_TYPE {
	VENDOR_M24F195D4G3_S0R8T2,
	MODE_TYPE_MAX,
	MODE_TYPE_NUM,
};
typedef struct
{
    uint16_t   regAddr;
    uint8_t    regData;
    uint32_t   delay;       // Delay in micro seconds after command execution. A value of 0 will skip the delay
} rb_i2c_reg_t;

#define REG_ARR_SIZE(arr) sizeof(arr) / sizeof(rb_i2c_reg_t)

typedef enum {
	I2C_ADDR_WIDTH_8 = 0,
	I2C_ADDR_WIDTH_16 = 1,
} i2c_addr_width_e;

static int32_t read_i2c_config(int32_t f_bus, int32_t f_i2c_addr, rb_i2c_reg_t* f_config, uint32_t f_size);
static int32_t write_i2c_config(int32_t f_bus, int32_t f_i2c_addr, const rb_i2c_reg_t* f_config, uint32_t f_size, i2c_addr_width_e f_addr_width);

/**
 * @var emode_data
 * the private data array for different extra_mode
 */
static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[VENDOR_M24F195D4G3_S0R8T2] = {
		.serial_addr = 0x40,	// serial i2c addr
		.sensor_addr = 0x30,	// sensor i2c addr
		.eeprom_addr = 0x50,	// eeprom i2c addr
	},
};

/**
 * @var sensor_emode
 * the extra_mode type struct array for different camera modules
 */
static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(VENDOR_M24F195D4G3_S0R8T2, "0.0.1", "lib_sc121at_calib.so", "0.0.0.1", &emode_data[VENDOR_M24F195D4G3_S0R8T2]),
	SENSOR_EMEND(),
};

static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;

	return ret;
};

/**
 * @var sensor_config_index_funcs
 * the config_index bit mask funcs array for different function
 */
static const sensor_config_func sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_TEST_PATTERN] = sensor_config_index_test_pattern,
};


static int32_t read_i2c_config(int32_t f_bus, int32_t f_i2c_addr, rb_i2c_reg_t* f_config, uint32_t f_size)
{
	int32_t ret = RET_OK;

	for(uint32_t idx = 0; idx < f_size; idx++)
	{
		ret = camera_i2c_read_reg16_data8(f_bus, f_i2c_addr, f_config[idx].regAddr);
		if (ret < 0) {
			vin_err("read_i2c_config error - idx:%d bus:%d, sensor_addr:0x%.2x reg:0x%.4xx\n", idx,
				f_bus, f_i2c_addr, f_config[idx].regAddr);
			return ret;
		}
		else
		{
			f_config[idx].regData = ret;
		}

		if (f_config[idx].delay > 0) {
			camera_sys_usleep(f_config[idx].delay);
		}
	}

	return ret >= 0 ? RET_OK : ret;
}

static int32_t write_i2c_config(int32_t f_bus, int32_t f_i2c_addr, const rb_i2c_reg_t* f_config, uint32_t f_size, i2c_addr_width_e f_addr_width)
{
	int32_t ret = RET_OK;

	for(uint32_t idx = 0; idx < f_size; idx++)
	{
		if (f_addr_width == I2C_ADDR_WIDTH_8)
		{
			ret = camera_i2c_write_reg8_data8(f_bus, f_i2c_addr, (uint8_t)f_config[idx].regAddr, f_config[idx].regData);
		}
		else
		{
			ret = camera_i2c_write_reg16_data8(f_bus, f_i2c_addr, f_config[idx].regAddr, f_config[idx].regData);
		}

		if (ret < 0) {
			vin_err("write_i2c_config error - idx:%d bus:%d, sensor_addr:0x%.2x reg:0x%.4x value:0x%.2x\n", idx,
				f_bus, f_i2c_addr, f_config[idx].regAddr, f_config[idx].regData);
			return ret;
		}

		if (f_config[idx].delay > 0) {
			camera_sys_usleep(f_config[idx].delay);
		}
	}

	return ret;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor init operation: keep stream off after done
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_init(sensor_info_t *sensor_info)
{
	const uint32_t bus = sensor_info->bus_num;
	const deserial_info_t *deserial_if = sensor_info->deserial_info;

	const uint8_t def_serial_addr = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->serial_addr;
	const uint8_t def_sensor_addr = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->sensor_addr;
	const uint8_t def_eeprom_addr = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->eeprom_addr;
	const uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	const uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
	const uint8_t eeprom_addr = sensor_info->eeprom_addr & SHIFT_8BIT;

	int32_t ret = RET_OK;
	uint8_t val;

	cam_info("sensor%d i2c%d@0x%02x init DENYS as %d\n", sensor_info->port,
		sensor_info->bus_num, sensor_info->sensor_addr, sensor_info->dev_port);

	// unfortunetly we cannot use any max_serial fucntions or max96724 fucntions here,
	// due to lack of GMSL1 support and hardcoded logic for GMSL2 links.
	// so we will just let the init of deserializer to be done, to configure SoC specific
	// pipe and d-phy. and here we will do all the link related work from scratch here.

	// technically we should set HIM mode, but it set by default due to HW design.

	// val = camera_i2c_read_reg16_data8(bus, (uint8_t)deserial_if->deserial_addr, 0x0006);
	// val &= ~(1 << (4 + sensor_info->deserial_port)); // clear upper bit based on link index
	// ret = camera_i2c_write_reg16_data8(bus, (uint8_t)deserial_if->deserial_addr, 0x0006, val);
	// if (ret < 0) {
	// 	cam_err("sensor%d deserial i2c%d@0x%02x link reg 0x06 set fail\n", sensor_info->port,
	// 		sensor_info->bus_num, deserial_if->deserial_addr);
	// 	return ret;
	// }
	// else
	// {
	// 	cam_info("sensor%d deserial i2c%d@0x%02x link reg 0x06 -> 0x%x\n", sensor_info->port,
	// 		sensor_info->bus_num, deserial_if->deserial_addr, val);
	// }

	const rb_i2c_reg_t deser_init_link0[] = {
#if 0
		{ 0x0013, 0x40, 50000 }, // hard reset deserializer
		{ 0x040B, 0x00 },        // disable mipi output
		{ 0x0006, 0x00 },        // Disable all links

		// { 0x0B06, 0xEF },        // Set deserializer link A: HIM Mode Enable, (DIN12/DIN13 for HS/VS)
		// { 0x0C06, 0xEF },
		// { 0x0D06, 0xEF },
		// { 0x0E06, 0xEF },

		// { 0x0B0F, 0x01 },        // disable HS/VS processing
		// { 0x0C0F, 0x01 },
		// { 0x0D0F, 0x01 },
		// { 0x0E0F, 0x01 },

		// { 0x0B07, 0x84 },        // use double rate mode
		// { 0x0C07, 0x84 },
		// { 0x0D07, 0x84 },
		// { 0x0E07, 0x84 },

		// set up mipi
		{ 0x08a0, 0x04 },
		{ 0x08a3, 0xe4 },
		{ 0x08a4, 0xe4 },
		{ 0x090a, 0x50 },
		{ 0x094a, 0xd0 },
		{ 0x098a, 0xd0 },
		{ 0x09ca, 0x50 },
		{ 0x0903, 0x00 },
		{ 0x0943, 0x00 },
		{ 0x0983, 0x00 },
		{ 0x09c3, 0x00 },
		{ 0x1c00, 0xf4 },
		{ 0x1d00, 0xf4 },
		{ 0x1e00, 0xf4 },
		{ 0x1f00, 0xf4 },

		{ 0x041b, 0x2c },
		{ 0x041e, 0x2c },
		{ 0x1c00, 0xf5 },
		{ 0x1d00, 0xf5 },
		{ 0x1e00, 0xf5 },
		{ 0x1f00, 0xf5 },
		{ 0x00f0, 0x62 },
		{ 0x00f1, 0xea },

		{ 0x090b, 0x0f },
		{ 0x092d, 0x55 },
		{ 0x090d, 0x1e },
		{ 0x090e, 0x1e },
		{ 0x090f, 0x00 },
		{ 0x0910, 0x00 },
		{ 0x0911, 0x01 },
		{ 0x0912, 0x01 },
		{ 0x0913, 0x12 },
		{ 0x0914, 0x12 },
		{ 0x00f4, 0x01 },
		{ 0x08a5, 0x08 },

		// { 0x041A, 0xF0 },        // select yuv mux for all pipes

		// { 0x040B, 0x40 },       //BPP for pipe lane 0 set as 1E(YUV422), maybe 0x80 ????
		// { 0x040C, 0x00 },       //VC for pipe line 0/1 set as 0 and
		// { 0x040D, 0x00 },       //VC for pipe line 2/3 set as 0 and
		// { 0x040E, 0x5E },       //dt for pipe line 0/1 set as YUV422
		// { 0x040F, 0x7E },       //dt for pipe line 1/2 set as YUV422
		// { 0x0410, 0x7A },       //dt for pipe line 2/3 set as YUV422
		// { 0x0411, 0x48 },       //BPP for pipe line 1/2 set as 1E(YUV422)
		// { 0x0412, 0x20 },       //BPP for pipe line 2/3 set as 1E(YUV422)

		// { 0x0415, 0xEC},        //enable softwareoverride VC/DT/BPP for pipeline 0/1 2c? or ea?
		// { 0x0418, 0xEC},        //enable softwareoverride vcdtbpp for pipeline 2/3

        // { 0x090B, 0x07},        //enable 3 mappings for pipeline 0
        // { 0x092D, 0x55},        // map to destination controller 1
        // { 0x090D, 0x1E},        //source data type (1E) and VC(0)
        // { 0x090E, 0x1E},        //destination dt(1E) and vc(0)
        // { 0x090F, 0x00},        //source dt(00,frame start) and vc(0)
        // { 0x0910, 0x00},        //destination dt(00,frame start) and vc(0)
        // { 0x0911, 0x01},        //source dt(01,frame end) and vc(0)
        // { 0x0912, 0x01},        //destination dt(01,frame end) and vc(0)

        // { 0x094B, 0x07},        //enable 3 mappings for pipeline 1
        // { 0x096D, 0x55},        // CSI2 controller 1
        // { 0x094D, 0x1E},        //SOURCE VC=0
        // { 0x094E, 0x5E},        //DES: VC=1
        // { 0x094F, 0x00},        //Source VC=0
        // { 0x0950, 0x40},        //DES: VC=1
        // { 0x0951, 0x01},        //Source VC=1
        // { 0x0952, 0x41},

        // { 0x098B, 0x07},        //enable 3 mappings for pipeline 2
        // { 0x09AD, 0x55},        // CSI2 controller 1
        // { 0x098D, 0x1E},        //source dt=yuv422 and vc=0
        // { 0x098E, 0x9E},        //DES DT=YUV422 AND VC=1
        // { 0x098F, 0x00},        //SOURCE DT AND VC
        // { 0x0990, 0x80},        //DES DT AND VC
        // { 0x0991, 0x01},        //SOURCE DT AND VC
        // { 0x0992, 0x81},        //DES DT AND VC

        // { 0x09CB, 0x07},        //enable 3 mappings for pipeline 3
        // { 0x09ED, 0x55},        // CSI2 controller 1
        // { 0x09CD, 0x1E},        //source dt and vc
        // { 0x09CE, 0xDE},        //des dt and vc
        // { 0x09CF, 0x00},        //source dt and vc
        // { 0x09D0, 0xC0},        //des dt and vc
        // { 0x09D1, 0x01},        //source dt and vc
        // { 0x09D2, 0xC1},        //des dt and vc

		// { 0x00F4, 0x1F},         // use default to all pipes

		{ 0x04A0, 0x04 },        // Internal FSYNC manual mode
		{ 0x04A2, 0x00, 10000 }, // Turn off auto master link selection
		{ 0x04AA, 0x00 },        // Disable overlap window (Default in rev D/E)
		{ 0x04AB, 0x00 },
		{ 0x04AF, 0x40 }, // use 25MHz XTAL; AUTO_FS_LINKS = 0, FS_USE_XTAL = 1, FS_LINK_x[3:0] = 0, GMSL1
		{ 0x04A7, 0x0F }, // Set FSYNC period to 25M/25 clock cycles. PCLK = 25MHz. Sync freq = 25Hz
		{ 0x04A6, 0x42 },
		{ 0x04A5, 0x40 },

		{ 0x0B08, 0x71 }, // Enable FSYNC transmission to serializer. Select GPI_1 (MAX96712 MFP2)
		{ 0x0C08, 0x71 },
		{ 0x0D08, 0x71 },
		{ 0x0E08, 0x71 },

		// { 0x0018, 0xF, 50000 },   // one shot reset


		{ 0x0003, 0x01, 10000 }, // Enable Configuration link

 		{ 0x0B06, 0xEE },	// HVSRC for MAX96701
 		{ 0x0B07, 0x84 },	// DBL, HVEN
 		{ 0x0B0F, 0x01 },	// DE_EN=0
 		{ 0x0B96, 0x1B },	// DATATYPE=0x03, CONV_GMSL1_EN=1
 		{ 0x0BA7, 0x45 },	// Shift_GMSL1_HVD = 1
 		{ 0x0006, 0x01 },	// GMSL2_A=0, LINK_EN_A=1
 		{ 0x0018, 0x01 },	// RESET_ONESHOT_A=1

 		{ 0x040B, 0x40 },	// soft_bpp_0=0x08, CSI_OUT_EN=0
 		{ 0x040E, 0x1E },	// soft_dt_0=0x1E
 		{ 0x0415, 0x6c },	// override_bpp_vc_dt_0=1, phy0_csi_tx_dpll_predef_freq=200Mbps
 		{ 0x0418, 0x2c },	// phy1_csi_tx_dpll_predef_freq=200Mbps
 		{ 0x041A, 0x10 },	// yuv_8_10_mux_mode=1

		// { 0x08A0, 0x04 },	// 2x4 mode,
		// { 0x08A3, 0xE4 },	//
		// { 0x08A4, 0xE4 },	//

		// { 0x090A, 0xC0 },
		// { 0x094A, 0xC0 },	// 4-lane PortA
		// { 0x098A, 0xC0 },
		// { 0x09CA, 0xC0 },

 		{ 0x090B, 0x07 },	// Enable MAP2,1,0
 		{ 0x092D, 0x15 },	// Route to Ctrl1
 		{ 0x090D, 0x1E },	// YUV422-8bit
 		{ 0x090E, 0x1E },	// YUV422-8bit
 		{ 0x090F, 0x00 },	// FS
 		{ 0x0910, 0x00 },	// FS
 		{ 0x0911, 0x01 },	// FE
 		{ 0x0912, 0x01 },	// FE
#endif
    { 0x0013, 0x40, 100000 }, // reset all, sleep 100ms

    { 0x0010, 0x11 }, // 3Gbps mode
    { 0x0011, 0x11 }, // 3Gbps mode

    { 0x0018, 0xff, 100000 }, // reset all links
    { 0x0005, 0xe0, 15000 }, // GMSL2 link lock reg???
    { 0x040B, 0x40, 15000 }, // 0x8: Data types = 0x2A, 0x10-12, 0x31-37

    // { 0x0017, 0x14 }, // 96712 only reg, not in datasheet
    // { 0x0019, 0x94 }, // 96712 only reg not in datasheet

    // { 0x06C2, 0x10, 15000 }, // 96712 reserved not in datasheet

    // 96712 reserved! not in datasheet
    // { 0x14D1, 0x03 },
    // { 0x15D1, 0x03 },
    // { 0x16D1, 0x03 },
    // { 0x17D1, 0x03, 15000 },
    // // sleep 15ms

    { 0x0B06, 0xEF }, // LINK A, HVSRC auto, HIM
    { 0x0C06, 0xEF }, // LINK B, HVSRC auto, HIM
    { 0x0D06, 0xEF }, // LINK C, HVSRC auto, HIM
    { 0x0E06, 0xEF }, // LINK D, HVSRC auto, HIM

// sleep 15ms?

    { 0x0006, 0x0F }, // enable all links, TODO
    // overriden later { 0x0418, 0x2f }, // default, PHY1
    // overriden later { 0x041b, 0x2f }, // default, PHY2

    // { 0x1d00, 0xf5, 15000 }, // 96712, reserved, reset pll config
    // { 0x1e00, 0xf5, 15000 }, // 96712, reserved, reset pll config

    { 0x08a2, 0xf0 }, // change t_lpx timing
    { 0x08a9, 0xc8 }, // replicate phy1 to phy2
    { 0x0003, 0xaa }, // default value
    { 0x0018, 0x0F }, // reset one shot all links

    { 0x00f0, 0x05 }, // Video Pipe0: PHY B, Pipe Y; Pipe1: PHY A Pipe X
    { 0x00f1, 0xaf }, // Pipe2: PHY D Pipe U, Pipe3: PHY C, Pipe Z
    { 0x00f4, 0x1f }, // default, enable all pipes
    // MAX96712 cross setting A
    { 0x01C0, 0x07 },
    { 0x01C1, 0x06 },
    { 0x01C2, 0x05 },
    { 0x01C3, 0x04 },
    { 0x01C4, 0x03 },
    { 0x01C5, 0x02 },
    { 0x01C6, 0x01 },
    { 0x01C7, 0x00, 15000 },

    // MAX96712 cross setting B
    { 0x01E0, 0x07 },
    { 0x01E1, 0x06 },
    { 0x01E2, 0x05 },
    { 0x01E3, 0x04 },
    { 0x01E4, 0x03 },
    { 0x01E5, 0x02 },
    { 0x01E6, 0x01 },
    { 0x01E7, 0x00, 15000 },

    // MAX96712 cross setting C
    { 0x0200, 0x07 },
    { 0x0201, 0x06 },
    { 0x0202, 0x05 },
    { 0x0203, 0x04 },
    { 0x0204, 0x03 },
    { 0x0205, 0x02 },
    { 0x0206, 0x01 },
    { 0x0207, 0x00, 15000 },

    // MAX96712 cross setting D
    { 0x0220, 0x07 },
    { 0x0221, 0x06 },
    { 0x0222, 0x05 },
    { 0x0223, 0x04 },
    { 0x0224, 0x03 },
    { 0x0225, 0x02 },
    { 0x0226, 0x01 },
    { 0x0227, 0x00, 15000 },

    { 0x0B0F, 0x01 }, // DE_EN=0
    { 0x0C0F, 0x01 }, // DE_EN=0
    { 0x0D0F, 0x01 }, // DE_EN=0
    { 0x0E0F, 0x01 }, // DE_EN=0

// sleep?
    { 0x041A, 0xF0 }, // yuv_8_10_mux_mode=1 for all pipes
// sleep?!

    { 0x040B, 0x40 }, // soft_bpp_0=0x08, CSI_OUT_EN=0
    { 0x040C, 0x00 },       //VC for pipe line 0/1 set as 0 and
    { 0x040D, 0x00 },       //VC for pipe line 2/3 set as 0 and
    { 0x040E, 0x5E },       //dt for pipe line 0/1 set as YUV422
    { 0x040F, 0x7E },       //dt for pipe line 1/2 set as YUV422
    { 0x0410, 0x7A },       //dt for pipe line 2/3 set as YUV422
    { 0x0411, 0x48 },       //BPP for pipe line 1/2 set as 1E(YUV422)
    { 0x0412, 0x20 },       //BPP for pipe line 2/3 set as 1E(YUV422)


//// MAX96724 Setup

    // { 0x090A, 0xC0 }, // 4-lane PortA
    // { 0x094A, 0xC0 }, // 4-lane PortB
    // { 0x098A, 0xC0 }, // 4-lane PortC
    // { 0x09CA, 0xC0 }, // 4-lane PortD

		{ 0x08A0, 0x04 }, // default, 2x4 mode
		{ 0x08A3, 0xE4 }, // default, 2x4 mode
		{ 0x08A4, 0xE4 }, // default, 2x4 mode

		// set up mipi
		{ 0x090a, 0x50 }, // 4-lane PortA
		{ 0x094a, 0xd0 }, // default value, Port B
		{ 0x098a, 0xd0 }, // default value, Port C
		{ 0x09ca, 0x50 }, // 4-lane PortD

		{ 0x0903, 0x00 },
		{ 0x0943, 0x00 },
		{ 0x0983, 0x00 },
		{ 0x09c3, 0x00 },

    	{ 0x0415, 0xEC }, // override bpp vc dt pipe0 and pipe1 phy0_csi_tx_dpll_predef_freq=1200
    	{ 0x0418, 0xEC }, // override bpp vc dt pipe2 and pipe3 phy0_csi_tx_dpll_predef_freq=1200
		{ 0x041b, 0x2c }, // mipi clock phy1
		{ 0x041e, 0x2c }, // mipi clock phy2

		// { 0x00f0, 0x62 },
		// { 0x00f1, 0xea },

		// { 0x090b, 0x0f },
		// { 0x092d, 0x55 },
		// { 0x090d, 0x1e },
		// { 0x090e, 0x1e },
		// { 0x090f, 0x00 },
		// { 0x0910, 0x00 },
		// { 0x0911, 0x01 },
		// { 0x0912, 0x01 },
		// { 0x0913, 0x12 },
		// { 0x0914, 0x12 },
		// { 0x00f4, 0x01 },

		{ 0x08a5, 0x08 },

    { 0x090B, 0x0F }, // enable 4 mappings, why 4 mappings?
    { 0x092D, 0x55 }, // map to destination controller 1
    { 0x090D, 0x1E }, // source data type (1E) and VC(0)
    { 0x090E, 0x1E }, // destination dt(1E) and vc(0)
    { 0x090F, 0x00 }, // source dt(00,frame start) and vc(0)
    { 0x0910, 0x00 }, // destination dt(00,frame start) and vc(0)
    { 0x0911, 0x01 }, // source dt(01,frame end) and vc(0)
    { 0x0912, 0x01 }, // destination dt(01,frame end) and vc(0)

    { 0x094B, 0x0F },
    { 0x096D, 0x55 },
    { 0x094D, 0x1E },
    { 0x094E, 0x1E },
    { 0x094F, 0x00 },
    { 0x0950, 0x00 },
    { 0x0951, 0x01 },
    { 0x0952, 0x01 },

    { 0x098B, 0x0F },
    { 0x09AD, 0x55 },
    { 0x098D, 0x1E },
    { 0x098E, 0x1E },
    { 0x098F, 0x00 },
    { 0x0990, 0x00 },
    { 0x0991, 0x01 },
    { 0x0992, 0x01 },

    { 0x09CB, 0x0F },
    { 0x09ED, 0x55 },
    { 0x09CD, 0x1E },
    { 0x09CE, 0x1E },
    { 0x09CF, 0x00 },
    { 0x09D0, 0x00 },
    { 0x09D1, 0x01 },
    { 0x09D2, 0x01 },
// sleep?!

    { 0x0B07, 0x84 }, // DBL, HVEN
    { 0x0C07, 0x84 },
    { 0x0D07, 0x84 },
    { 0x0E07, 0x84 },

    // { 0x0001, 0xCC }, // default c0, rest rSVC, force I2C ???

    { 0x0B96, 0x1B }, // DATATYPE=0x03, CONV_GMSL1_EN=1
    { 0x0C96, 0x1B },
    { 0x0d96, 0x1B },
    { 0x0e96, 0x1B },

    { 0x04A2, 0x00 }, // Turn off auto master link selection

    // Set FSYNC period to 25M/25 clock cycles. PCLK = 25MHz. Sync freq = 25Hz
    { 0x04A7, 0x0F },
    { 0x04A6, 0x42 },
    { 0x04A5, 0x40 },

    // default values in max96724f
    { 0x04A8, 0x00 },
    { 0x04A9, 0x00 },
    { 0x04AA, 0x00 },
    { 0x04AB, 0x00 },

    { 0x04AF, 0x4F }, // use 25MHz XTAL; AUTO_FS_LINKS = 0, FS_USE_XTAL = 1, FS_LINK_x[3:0] = 1, GMSL1
    { 0x04A0, 0x14 }, // FSYNC_MODE=on, use gpio, EN_VS_GEN=1

    { 0x0B08, 0x10 }, // enable FSync transmit, gpi_0, crc 1 bit
    { 0x0C08, 0x10 }, // enable FSync transmit, gpi_0, crc 1 bit
    { 0x0D08, 0x10 }, // enable FSync transmit, gpi_0, crc 1 bit
    { 0x0E08, 0x10 }, // enable FSync transmit, gpi_0, crc 1 bit
    // sleep???

    // gpio tx enable? what is the reason?
    // gpio3
    { 0x0309, 0x83 }, // GPIO3: enable GPIO_TX_EN, GMLS2 only???
    { 0x030A, 0x83 }, // GPIO3: pull down, open drain
    // gpio0 B
    { 0x0341, 0x23 },
    { 0x0377, 0x23 },
    // gpio0 D
    { 0x03AD, 0x23 },

    { 0x0006, 0x01 }, // enable link(s)

 		{ 0x040B, 0x42 },	// soft_bpp_0 = 0x08, CSI_OUT_EN = 1

		{ 0x0018, 0xF, 50000 },   // one shot reset

	};
	ret = write_i2c_config(bus, deserial_if->deserial_addr, deser_init_link0, REG_ARR_SIZE(deser_init_link0), I2C_ADDR_WIDTH_16);
	if (ret < 0) {
		vin_err("write deser_init_link0 error\n");
		return ret;
	}

	vin_info("sensor%d serializer going to sleep\n", sensor_info->port);

	usleep(100*1000);

	// 1. check for lock
	// 2. readback serializer addre
	// 3. remap serializer address
	// 4. setup remapping

	const rb_i2c_reg_t ser_init[] = {
		{ 0x04, 0x47, 10000 }, // Enable Configuration link
		// { 0x02, 0x5F, 10000 }, // Enable default 1.5% spread setting
		// { 0x07, 0x84, 2000 },  // Enable DBL, HVEN
		// { 0x0e, 0x04 }, // GPIO_EN_2
		// { 0x0f, 0xbf }, // enable setting gpio
		// { 0x04, 0x87 }

		// crossbar
		{ 0x20, 0x07 },
		{ 0x21, 0x06 },
		{ 0x22, 0x05 },
		{ 0x23, 0x04 },
		{ 0x24, 0x03 },
		{ 0x25, 0x02 },
		{ 0x26, 0x01 },
		{ 0x27, 0x00 },

		// crossbar
		{ 0x30, 0x17 },
		{ 0x31, 0x16 },
		{ 0x32, 0x15 },
		{ 0x33, 0x14 },
		{ 0x34, 0x13 },
		{ 0x35, 0x12 },
		{ 0x36, 0x11 },
		{ 0x37, 0x10 },

		// VS period
		{ 0x47, 0x2A },
		{ 0x48, 0x00 },

		{ 0x67, 0xc4 }, // DBL Align at each rising edge of HS
		{ 0x0e, 0x04 }, // GPIO_EN_2
		{ 0x0f, 0x3E }, // use default value

		{ 0x07, 0x84 }, // Enable DBL, HVEN, default setting
		{ 0x3F, 0x0C }, // crossbar HS
		{ 0x40, 0x0D }, // crossbar VS
		{ 0x67, 0xC4 }, // see above

		{ 0x04, 0x87 }  // Enable video link
	};
	ret = write_i2c_config(bus, def_serial_addr, ser_init, REG_ARR_SIZE(ser_init), I2C_ADDR_WIDTH_8);
	if (ret < 0) {
		vin_err("write ser_init error\n");
		return ret;
	}
	else
	{
		vin_info("sensor%d serializer i2c%d@0x%02x in it BOSCH done\n", sensor_info->port,
			bus, def_serial_addr);
	}

	/* 1.power on*/
	// ret = sensor_poweron(sensor_info);
	// if (ret < 0) {
	// 	cam_err("%d : sensor_poweron %s fail\n", __LINE__, sensor_info->sensor_name);
	// 	return ret;
	// }

	/* 2. sensor mode config */
	// ret = max_serial_init(sensor_info);
	// if (ret < 0) {
	// 	cam_err("max serial init error\n");
	// 	return ret;
	// }

	/* 3. sensor mode config */
	// ret = sensor_mode_config_init(sensor_info);
	// if (ret < 0) {
	// 	cam_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
	// 	return ret;
	// }

	/* 4. config_index_init */
	// ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);
	// if (ret < 0) {
	// 	cam_err("sensor config_index do init fail!!!\n");
	// 	return ret;
	// }

	cam_info("sc121at serializer init done\n");

	return ret;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor start operation: stream on
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_start(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;

	// const uint32_t bus = sensor_info->bus_num;
	// const deserial_info_t *deserial_if = sensor_info->deserial_info;

	// const uint8_t def_serial_addr = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->serial_addr;

	cam_info("sensor%d start\n", sensor_info->port);

	// ret = camera_i2c_read_reg8_data8(bus, (uint8_t)def_serial_addr, 0x04);
	// cam_err("sensor%d serializer i2c%d@0x%02x link reg 0x04 value: 0x%x\n", sensor_info->port, bus, def_serial_addr, ret);


	// ret = camera_i2c_write_reg8_data8(bus, (uint8_t)def_serial_addr, 0x04, 0x87);
	// if (ret < 0) {
	// 	cam_err("sensor%d serializer i2c%d@0x%02x link reg 0x04 set fail\n", sensor_info->port,
	// 		bus, def_serial_addr);
	// 	return ret;
	// }

	return ret;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor stop operation: stream off
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_stop(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	const uint32_t bus = sensor_info->bus_num;
	const deserial_info_t *deserial_if = sensor_info->deserial_info;

	const uint8_t def_serial_addr = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->serial_addr;


	cam_info("sensor%d stop\n", sensor_info->port);

	// ret = camera_i2c_write_reg8_data8(bus, (uint8_t)def_serial_addr, 0x04, 0x47);
	// if (ret < 0) {
	// 	cam_err("sensor%d serializer i2c%d@0x%02x link reg 0x04 set fail\n", sensor_info->port,
	// 		bus, def_serial_addr);
	// 	return ret;
	// }

	return ret;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor deinit operation: restore the status befor init
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	cam_info("sensor%d deinit as %d\n", sensor_info->port, sensor_info->dev_port);

	return ret;
}

SENSOR_MODULE_EC(sc121at, sensor_emode, sensor_config_index_funcs);
sensor_module_t sc121at = {
	.module = SENSOR_MNAME(sc121at),
	.init = sensor_init,
	.start = sensor_start,
	.stop = sensor_stop,
	.deinit = sensor_deinit,
};
