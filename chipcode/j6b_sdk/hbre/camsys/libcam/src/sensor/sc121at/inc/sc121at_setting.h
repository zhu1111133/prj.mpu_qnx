/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef UTILITY_SENSOR_INC_SC121AT_SETTING_H_
#define UTILITY_SENSOR_INC_SC121AT_SETTING_H_


#define GENMASK(msb, lsb) \
    (((1UL << ((msb) - (lsb) + 1)) - 1) << (lsb))

// --- SC121AT Specific Register Addresses and Defines from Datasheet ---

// Sensor ID Registers (Table 1-6)
#define SC121AT_SENSOR_ID_HIGH_REG   0x3107 // Default: 8'hda
#define SC121AT_SENSOR_ID_LOW_REG    0x3108 // Default: 8'h2a
#define SC121AT_EXPECTED_ID          0xda2a // Combined ID: 8'hda (3107) and 8'h2a (3108)

// Chip Initialization - Reset/Sleep (Table 1-2, 1-3)
#define SC121AT_SLEEP_MODE_CTRL_REG  0x2100 // Bit[0]: 1=sleep disable, 0=sleep enable
#define SC121AT_SOFT_RESET_CTRL_REG  0x2103 // Bit[0]: soft reset

// =========================================================================
// MIPI INTERFACE SPECIFIC DEFINITIONS
// =========================================================================

// MIPI/LVDS Selection (Table 1-11 LVDS control registers)
#define SC121AT_MIPI_LVDS_SEL_REG           0x4b01
#define SC121AT_MIPI_LVDS_MODE_BIT          BIT(3) // 1'h0 = MIPI, 1'h1 = LVDS

// MIPI Lanes Configuration (Table 1-9 MIPI control registers)
#define SC121AT_MIPI_LANE_NUM_REG           0x3018
#define SC121AT_MIPI_LANE_NUM_MASK          GENMASK(7, 5) // Bit[7:5]: MIPI lane num-1
#define SC121AT_MIPI_LANE_NUM_1_LANE        (0x0 << 5) // 3'h0
#define SC121AT_MIPI_LANE_NUM_2_LANE        (0x1 << 5) // 3'h1
#define SC121AT_MIPI_LANE_NUM_4_LANE        (0x3 << 5) // 3'h3

// MIPI Output Data Mode (Table 1-9 MIPI control registers)
#define SC121AT_MIPI_OUTPUT_DATA_MODE_REG   0x3031
#define SC121AT_MIPI_BIT_MODE_MASK          GENMASK(4, 0) // Bit[4:0]: MIPI bit mode
#define SC121AT_MIPI_BIT_MODE_RAW_YUV422_8BIT 0x08 // 5'h8
#define SC121AT_MIPI_BIT_MODE_RAW_YUV422_10BIT 0x0a // 5'ha
#define SC121AT_MIPI_BIT_MODE_RAW12         0x0c // 5'hc
#define SC121AT_MIPI_BIT_MODE_RAW16         0x10 // 5'h10
#define SC121AT_MIPI_BIT_MODE_RAW20         0x14 // 5'h14

// MIPI Data Enable (Table 1-9 MIPI control registers)
#define SC121AT_MIPI_DATA_ENABLE_REG        0x3c00
#define SC121AT_MIPI_DATA_ENABLE_BIT        BIT(0) // 1'h0~enable

// MIPI Clock Setting (Table 1-9 MIPI control registers)
#define SC121AT_MIPI_CLK_SEL_REG            0x303f
#define SC121AT_MIPI_CLK_SEL_BIT            BIT(7) // 1'h0~select MIPI_PCLK, 1'h1~select DVP_PCLK (for MIPI, keep 0)
// =========================================================================
// GENERAL CAMERA CONTROL DEFINITIONS
// =========================================================================

// FSYNC Control (Table 1-7 DVP synchronization registers - used for general sync)
#define SC121AT_FSYNC_CTRL_REG              0x300a
#define SC121AT_FSYNC_OUTPUT_ENABLE_BIT     BIT(2) // 1=output, 0=input

// Polarity Control (Table 1-7 DVP synchronization registers)
#define SC121AT_POLARITY_CTRL_REG           0x3d08
#define SC121AT_PCLK_POLARITY_BIT           BIT(0) // 1=high active (assumed), 0=low active (assumed)
#define SC121AT_FSYNC_POLARITY_BIT          BIT(1) // 1=high active (assumed), 0=low active (assumed)
#define SC121AT_LREF_POLARITY_BIT           BIT(2) // 1=high active (assumed), 0=low active (assumed)

// Output Window (Table 2-7 Output window control registers)
#define SC121AT_OUTPUT_WINDOW_WIDTH_LSB_REG     0x3208
#define SC121AT_OUTPUT_WINDOW_WIDTH_MSB_REG     0x3209
#define SC121AT_OUTPUT_WINDOW_HEIGHT_LSB_REG    0x320a
#define SC121AT_OUTPUT_WINDOW_HEIGHT_MSB_REG    0x320b
#define SC121AT_OUTPUT_WINDOW_COL_START_LSB_REG 0x3210
#define SC121AT_OUTPUT_WINDOW_COL_START_MSB_REG 0x3211
#define SC121AT_OUTPUT_WINDOW_ROW_START_LSB_REG 0x3212
#define SC121AT_OUTPUT_WINDOW_ROW_START_MSB_REG 0x3213

// RB Rows and VTS Registers (Table 2-1 Slave mode control registers, Page 27)
#define SC121AT_RB_ROWS_LSB_REG             0x3230 // Rows Before Read control registers LSB
#define SC121AT_RB_ROWS_MSB_REG             0x3231 // Rows Before Read control registers MSB
#define SC121AT_VTS_LSB_REG                 0x320e // Frame length LSB (VTS)
#define SC121AT_VTS_MSB_REG                 0x320f // Frame length MSB (VTS)

// Slave Mode Control (Table 2-1 Slave mode control registers)
#define SC121AT_SLAVE_MODE_ENABLE_REG       0x3222 // Bit[0]: 1=slave mode, 0=master mode

// Trigger Pad Selection Registers (Table 2-1 Slave mode control registers, Page 27)
#define SC121AT_TRIGGER_PAD_SEL_HIGH_REG        0x3224 // Bit[4]: part of trigger pad select (Default 8'h82)
#define SC121AT_TRIGGER_PAD_SEL_LOW_REG         0x3035 // Bit[2:0]: part of trigger pad select (Default 8'h00)

// EFSYNC Trigger Pad Values
#define SC121AT_TRIGGER_PAD_SEL_LOW_EFSYNC_VAL  0x04 // 100 select EFSYNC for 16'h3035[2:0]

// HDR Control (Table 2-2 HDR control registers)
#define SC121AT_HDR_MODE_ENABLE_REG         0x3281
#define SC121AT_HDR_MODE_DUAL_BIT           BIT(0) // 1=dual-exposure SHDR enable
#define SC121AT_HDR_MODE_TRIPLE_BIT         BIT(1) // 1=triple-exposure SHDR enable

// Data Embedding (Table 2-8 DPC Control Registers)
#define SC121AT_DATA_EMBED_SWITCH_REG       0x3814 // Bit[6]: 1=on, 0=off
#define SC121AT_DATA_EMBED_OUTPUT_CTRL_REG  0x5989 // Bit[4]: 1=output images with embedded data, 0=without

// Mirror and Flip Control (Table 2-6 Mirror and flip control registers)
#define SC121AT_MIRROR_FLIP_CTRL_REG        0x3221
#define SC121AT_MIRROR_CTRL_MASK            GENMASK(2, 1) // Bit[2:1]: mirror control (2'b00=off, 2'b11=on)
#define SC121AT_FLIP_CTRL_MASK              GENMASK(7, 5) // Bit[7:5]: flip control (3'b000=off, 3'b111=on)
#define SC121AT_ISP_FLIP_CTRL_REG           0x5005
#define SC121AT_ISP_FLIP_CTRL_BIT           BIT(1) // Bit[1]: ISP flip control (1=on, 0=off)

// Test Mode / Color Bar (Table 2-10 Color bar test mode control registers)
#define SC121AT_COLOR_BAR_TEST_REG          0x3437
#define SC121AT_COLOR_BAR_PATTERN_CTRL_BIT  BIT(1) // 1=pattern control, 0=pattern always

#define SC121AT_FSYNC_WIDTH_REG         0x3d01 // FSYNC width, line count

#define SC121AT_TRIGGER_PAD_SEL_REG     0x3224 // Bit[4] combines with 16'h3035[2:0] to select trigger pad
#define SC121AT_GPIO_TRIGGER_SEL_REG    0x3035 // Bits[2:0]: 1xxx=FSYNC, 0000=GPIO0, 0001=GPIO1, 01xx=EFSYNC

// Mirror and Flip Control (Table 2-6)
#define SC121AT_MIRROR_FLIP_CTRL_REG    0x3221 // Bit[2:1]=Mirror, Bit[7:5]=Flip
#define SC121AT_ISP_FLIP_CTRL_REG       0x5005 // Bit[1]=ISP flip control, Bit[0]=LENC flip control

// Test Mode (Table 2-10)
#define SC121AT_COLOR_BAR_TEST_REG      0x3437 // Bit[1]: Color bar pattern control (0=pattern always)

// Temperature Sensor (Table 2-9)
#define SC121AT_TEMP_INT_REG_HIGH       0x4c10 // Integer part of temperature value (bits 7:0)
#define SC121AT_TEMP_INT_REG_LOW        0x4c11 // Integer part (bits 2:0), Decimal part (bits 1:0)

// Maximum frame rate related (from Features and Specs)
#define SC121AT_DEFAULT_WIDTH       1280 // 1280H x 960V
#define SC121AT_DEFAULT_HEIGHT      960
#define SC121AT_DEFAULT_FPS         30   // 30fps

// =========================================================================
// PROJECT-SPECIFIC TIMING & IMAGER CONSTANTS
// =========================================================================

// Timing parameters from project spec
#define SC121AT_TIMING_HTS                  3300 // HTS (Horizontal Total Size)
#define SC121AT_TIMING_H_ACTIVE             2560 // H_active (Horizontal Active Pixels)
#define SC121AT_TIMING_VTS                  1125 // VTS (Vertical Total Size)
#define SC121AT_TIMING_V_ACTIVE             960  // V_active (Vertical Active Lines)
#define SC121AT_TIMING_PCLK_MHZ             92.8125 // Pixel Clock in MHz (float, convert to int for reg writes)
#define SC121AT_TIMING_FRAME_RATE           25   // Frame rate in FPS
#define SC121AT_TIMING_P1                   16245 // Internal parameter P1
#define SC121AT_TIMING_P2                   524700 // Internal parameter P2
#define SC121AT_TIMING_A                    2560 // Internal parameter A

// Derived/Calculated Values
#define SC121AT_TIMING_Q_H_BLANKING         (SC121AT_TIMING_HTS - SC121AT_TIMING_H_ACTIVE) // 740 cycles
#define SC121AT_TIMING_V_BLANKING           (SC121AT_TIMING_VTS - SC121AT_TIMING_V_ACTIVE) // 165 lines

// Default/Project values for RB Rows (from datasheet default)
#define SC121AT_PROJECT_RB_ROWS             4 // Default from datasheet for 16'h3230/31

// --- Sensor Diag Param (Adapted for SC121AT) ---
enum sc121at_subid {
    CAMERA_SC121AT_FALSE_ALARM_ERROR = 0, // From INTR pin A6
    CAMERA_SC121AT_TEMP_ERROR,            // From Temperature sensor (Section 2.7)
    // Add other specific SC121AT diagnostic errors if identified in documentation
};

// Voltage Check Info: Datasheet lists AVDD, DVDD, DOVDD as power supply values.
// No specific *monitor* registers are detailed.
// To implement voltage diagnostics, an external PMIC or ADC would typically be used,
// or internal diagnostic registers would need to be identified.
// For now, these are placeholder values from datasheet specs, not register addresses.
#define SC121AT_AVDD_VOLTAGE_NOMINAL  2.8 // 2.8 +/- 0.1V
#define SC121AT_DVDD_VOLTAGE_NOMINAL  1.2 // 1.2 +/- 0.06V
#define SC121AT_DOVDD_VOLTAGE_NOMINAL 2.8 // 2.8 +/- 0.1V

#define SC121AT_AVDD_MAX_VOL_SPEC     (SC121AT_AVDD_VOLTAGE_NOMINAL + 0.1)
#define SC121AT_AVDD_MIN_VOL_SPEC     (SC121AT_AVDD_VOLTAGE_NOMINAL - 0.1)
#define SC121AT_DVDD_MAX_VOL_SPEC     (SC121AT_DVDD_VOLTAGE_NOMINAL + 0.06)
#define SC121AT_DVDD_MIN_VOL_SPEC     (SC121AT_DVDD_VOLTAGE_NOMINAL - 0.06)
#define SC121AT_DOVDD_MAX_VOL_SPEC    (SC121AT_DOVDD_VOLTAGE_NOMINAL + 0.1)
#define SC121AT_DOVDD_MIN_VOL_SPEC    (SC121AT_DOVDD_VOLTAGE_NOMINAL - 0.1)

// Temperature Info: From datasheet (Section 2.7)
#define SC121AT_MAX_TEMP_VALUE		105	 // Max ambient operating temperature in Celsius
#define SC121AT_MIN_TEMP_VALUE		-40	 // Min ambient operating temperature in Celsius

// --- Custom EMODE Data ---
#define SENSOR_CUSTOM_EMODE_DATA \
uint8_t ext_trig_mfp;

// --- Flash/EEPROM Address Types for Intrinsic Parameters ---
// These are generic and need to be confirmed against actual EEPROM layout.
#define FLASH_ADDR	2   // Generic base address type 0 (e.g., from 0x00000)
#define FLASH_ADDR1 1   // Generic base address type 1 (e.g., from 0x0C0000)
#define FLASH_ADDR3 3   // Generic base address type 3 (e.g., from 0x0C8000)
#define FLASH_READ	0   // Default read mode if not specified

// --- Enum for Sensor Operational Modes ---
// SC121AT datasheet describes one sensor. Different entries would be for different configurations.
enum MODE_TYPE {
    SC121AT_DEFAULT_MODE, // Standard operational mode for SC121AT
    MODE_TYPE_MAX,
    MODE_TYPE_NUM,
};

// --- Union for double precision floating point conversion ---
typedef union _eepromtrans_d
{
    double dEeepromDouble;
    unsigned char lEeepromLong[8];
} eepromtrans_d;

// --- Placeholder Addresses for Intrinsic Parameters in EEPROM/Flash ---
// These are generic and should be replaced with actual addresses from your specific EEPROM layout.
#define EFL_X_ADDR_SC121AT     (0x00) // Example: focal_u
#define EFL_Y_ADDR_SC121AT     (0x08) // Example: focal_v
#define COD_X_ADDR_SC121AT     (0x10) // Example: center_u
#define COD_Y_ADDR_SC121AT     (0x18) // Example: center_v
#define K1_ADDR_SC121AT        (0x20) // Example: k1
#define K2_ADDR_SC121AT        (0x28) // Example: k2
#define P1_ADDR_SC121AT        (0x30) // Example: p1
#define P2_ADDR_SC121AT        (0x38) // Example: p2
#define K3_ADDR_SC121AT        (0x40) // Example: k3
#define K4_ADDR_SC121AT        (0x48) // Example: k4
#define K5_ADDR_SC121AT        (0x50) // Example: k5
#define K6_ADDR_SC121AT        (0x58) // Example: k6
// Add other intrinsic parameters like version, serial number, etc., with their addresses.
#define EEPROM_MAJOR_VERSION_ADDR 0x60 // Example
#define EEPROM_MINOR_VERSION_ADDR 0x61 // Example
#define EEPROM_SERIAL_NUM_ADDR    0x70 // Example, assume 32 bytes
#define EEPROM_HFOV_ADDR          0x90 // Example
// ... and so on for other parameters (vendor_id, cam_type, image_width, image_height, etc.)


// --- SC121AT Register Setting Arrays (Placeholder content for now) ---
// IMPORTANT: These arrays need to be filled with actual register addresses and values
// based on the datasheet and desired sensor configuration.
// The values here are mostly placeholders or derived from simple interpretations.

// Stream On/Off Settings (Section 1.4.1 Power-on Sequence, 1.4.2 Power-off Sequence)
// The datasheet doesn't explicitly state "stream on/off" registers but implies it through power states and I2C settings.
// Sleep mode (0x2100) controls data output. Bit[0]: 1=disable sleep (enable data), 0=enable sleep (disable data).
uint32_t sc121at_stream_on_setting[] = {
    // Disable Sleep Mode (Section 1.4.3, Table 1-2)
    // Write 1 to 16'h2100[0] to disable sleep mode (1=sleep mode disable)
    SC121AT_SLEEP_MODE_CTRL_REG, 0x01,
};

uint32_t sc121at_stream_off_setting[] = {
    // Enable Sleep Mode (Section 1.4.3, Table 1-2)
    // Write 0 to 16'h2100[0] to enable sleep mode (0=sleep mode enable)
    SC121AT_SLEEP_MODE_CTRL_REG, 0x00,
};

// Initial Sensor Configuration Settings for MIPI Interface (2560x960@25fps, YUV422 8-bit)
// This array sets up the sensor for the specified project timing and MIPI output.
uint32_t sc121at_init_setting[] = {
    // Soft Reset
    SC121AT_SOFT_RESET_CTRL_REG, BIT(0), // 16'h2103, Bit[0]=1 (soft reset)

    // Select MIPI as Output Interface
    // Default 0x4b01 = 8'h11 (0b00010001). Bit[3] is 0. So it is MIPI by default. No change needed.
    // If we wanted to be explicit, ensure Bit[3] is 0. Default is already 0.
    SC121AT_MIPI_LVDS_SEL_REG, (0x11 & ~SC121AT_MIPI_LVDS_MODE_BIT), // Explicitly ensure MIPI is selected

    // Configure MIPI Lanes (4 lanes)
    // Default 0x3018 = 8'h3a (0b00111010). Bit[7:5] is 001 (2 lanes).
    // To set 4 lanes, set Bit[7:5] to 011 (SC121AT_MIPI_LANE_NUM_4_LANE).
    SC121AT_MIPI_LANE_NUM_REG, (0x3a & ~SC121AT_MIPI_LANE_NUM_MASK) | SC121AT_MIPI_LANE_NUM_4_LANE,

    // Configure MIPI Output Data Mode (YUV422 8-bit)
    // Default 0x3031 = 8'h0a (0b00001010). Bit[4:0] is 01010 (YUV422 10-bit).
    SC121AT_MIPI_OUTPUT_DATA_MODE_REG, (0x0a & ~SC121AT_MIPI_BIT_MODE_MASK) | SC121AT_MIPI_BIT_MODE_RAW_YUV422_8BIT,

    // Configure MIPI Clock Settings
    // Default 0x303f = 8'h01. Bit[7]=0 to select MIPI_PCLK. This is correct for MIPI.
    SC121AT_MIPI_CLK_SEL_REG, (0x01 & ~SC121AT_MIPI_CLK_SEL_BIT), // Ensure MIPI_PCLK is selected

    // Configure MIPI Data Enable (If needed, ensure it's enabled)
    // Default 0x3c00 = 8'h41. Bit[0]=1 (enable).
    SC121AT_MIPI_DATA_ENABLE_REG, (0x41 | SC121AT_MIPI_DATA_ENABLE_BIT), // Ensure MIPI data is enabled

    // Configure Output Window (2560x960, start 0,0)
    // Width: 2560 = 0x0A00
    SC121AT_OUTPUT_WINDOW_WIDTH_LSB_REG,  (SC121AT_TIMING_H_ACTIVE & 0xFF),
    SC121AT_OUTPUT_WINDOW_WIDTH_MSB_REG,  (SC121AT_TIMING_H_ACTIVE >> 8),
    // Height: 960 = 0x03C0
    SC121AT_OUTPUT_WINDOW_HEIGHT_LSB_REG, (SC121AT_TIMING_V_ACTIVE & 0xFF),
    SC121AT_OUTPUT_WINDOW_HEIGHT_MSB_REG, (SC121AT_TIMING_V_ACTIVE >> 8),
    // Column Start: 0
    SC121AT_OUTPUT_WINDOW_COL_START_LSB_REG, 0x00,
    SC121AT_OUTPUT_WINDOW_COL_START_MSB_REG, 0x00,
    // Row Start: 0
    SC121AT_OUTPUT_WINDOW_ROW_START_LSB_REG, 0x00,
    SC121AT_OUTPUT_WINDOW_ROW_START_MSB_REG, 0x00,

    // Configure Frame Rate Timing Parameters (VTS, RB Rows)
    // --- VTS (Vertical Total Size / Frame length) --- (1125 lines)
    SC121AT_VTS_LSB_REG, (SC121AT_TIMING_VTS & 0xFF),
    SC121AT_VTS_MSB_REG, (SC121AT_TIMING_VTS >> 8),

    // --- RB Rows (Rows Before Read) --- (4 rows, from datasheet default)
    SC121AT_RB_ROWS_LSB_REG, (SC121AT_PROJECT_RB_ROWS & 0xFF),
    SC121AT_RB_ROWS_MSB_REG, (SC121AT_PROJECT_RB_ROWS >> 8),

    // Configure Slave Mode for External Synchronization
    // Default 0x3222 = 8'h00. Bit[0]=0 (master mode). We need Bit[0]=1 for slave mode.
    SC121AT_SLAVE_MODE_ENABLE_REG, (0x00 | BIT(0)), // Enable slave mode

    // Select EFSYNC (Pin A2) as Trigger Input Pad (External Sync)
    // EFSYNC is inherently an input pin (Table 1-1). No 'OEN' to set for EFSYNC.
    // We need to set the Trigger Pad Selection registers.
    // 16'h3035[2:0] = 010 or 011 for EFSYNC. Let's use 010 (0x02).
    // The default 16'h3035 is 8'h00. We will modify it.
    SC121AT_TRIGGER_PAD_SEL_LOW_REG, (0x00 & ~GENMASK(2,0)) | SC121AT_TRIGGER_PAD_SEL_LOW_EFSYNC_VAL, // Set 16'h3035[2:0] to 100 (0x04)
    // 16'h3224[4] is part of the selector. Default is 8'h82 (Bit[4] is 0).
    // If '01xx select EFSYNC' means Bit[4] should be 0, then no change is needed for 16'h3224.
    // We assume the default of 0x82 (Bit[4]=0) is compatible.
    // SC121AT_TRIGGER_PAD_SEL_HIGH_REG, (0x82 & ~BIT(4)), // If Bit[4] needed to be 0 for EFSYNC

    // Configure HS and VS Polarity (High Active)
    // This affects LREF, FSYNC, PCLK polarity (16'h3d08, Table 1-7 DVP synchronization registers).
    // The FSYNC pin (D8) is NOT used as input. LREF (E4) is not necessarily related to EFSYNC.
    // EFSYNC is a separate input. Its polarity control is usually inherent or needs a specific register.
    // If the HS/VS polarity in the timing table refers to EFSYNC's expected polarity,
    // that register is not explicitly listed in the snippets.
    // For now, let's keep the DVP related FSYNC/LREF/PCLK polarity setting as before,
    // assuming it applies to the *internal* timing generation for MIPI output.
    SC121AT_POLARITY_CTRL_REG, (0x01 | SC121AT_LREF_POLARITY_BIT | SC121AT_FSYNC_POLARITY_BIT),

    // Disable HDR Mode (Project spec doesn't mention HDR, so default to disabled)
    // Default 0x3281 = 8'h02 (triple-exposure SHDR mode).
    SC121AT_HDR_MODE_ENABLE_REG, (0x02 & ~(SC121AT_HDR_MODE_TRIPLE_BIT | SC121AT_HDR_MODE_DUAL_BIT)), // Disable all HDR modes

    // Disable Data Embedding
    // Default 0x3814 = 8'h00. Bit[6]=0 (off).
    // Default 0x5989 = 8'h02. Bit[4]=0 (output images without embedded data).
    // SC121AT_DATA_EMBED_SWITCH_REG, (0x00 & ~BIT(6)), // Data Embedding function switch off
    // SC121AT_DATA_EMBED_OUTPUT_CTRL_REG, (0x02 & ~BIT(4)), // Embedded data output control off

    // Disable Mirror/Flip
    // Default 0x3221 = 8'h06. Mirror is on (Bit[2:1]=11), Flip is off (Bit[7:5]=000).
    // Set Mirror off (Bit[2:1]=00), Flip off (Bit[7:5]=000).
    SC121AT_MIRROR_FLIP_CTRL_REG, (0x06 & ~SC121AT_MIRROR_CTRL_MASK) & ~SC121AT_FLIP_CTRL_MASK, // Mirror/Flip off
    // Default 0x5005 = 8'h00. Bit[1]=0 (off).
    // SC121AT_ISP_FLIP_CTRL_REG, (0x00 & ~SC121AT_ISP_FLIP_CTRL_BIT), // ISP flip control off

    // Disable Auto Test Mode / Color Bar
    // Default 0x3437 = 8'h08. Bit[1]=0 (pattern always off).
    // SC121AT_COLOR_BAR_TEST_REG, (0x08 & ~SC121AT_COLOR_BAR_PATTERN_CTRL_BIT), // Color bar pattern control off

    // --- MIPI PHY and Lane Delays (Table 1-9, Table 1-11) ---
    // These are often critical for high-speed MIPI stability but are not specified in the project timing.
    // Default values for these might be fine, or specific tuning might be required.
    // Examples (not added to init_setting without specific need):
    // 0x3652, // MIPI Lane 0/1 delay
    // 0x3653, // MIPI Lane 2/3 delay
    // 0x3654, // MIPI Clock delay
};

// Test Pattern Mode Setting (Color Bar)
// As per Table 2-10, 16'h3437 Bit[1] for pattern control. 0=pattern always.
uint32_t sc121at_pattern_mode_setting[] = {
    SC121AT_COLOR_BAR_TEST_REG, 0x00, // Set Bit[1] to 0 for "color bar pattern always"
    // Other bits in 0x3437 default to 8'h08 (0x00 for pattern always, default is 0x08, so perhaps Bit[3]=1).
    // Let's assume the default `8'h08` means other bits are fine, and we just want to control Bit[1].
    // If the default value 8'h08 means pattern is OFF, then setting to 0x00 might actually turn it off.
    // The datasheet table is a bit ambiguous here. Let's assume 0x02 to enable Bit[1] if it means "enable pattern".
    // Or 0x08 (default) with Bit[1] = 0.
    // For now, setting 0x3437 to `0x08` (default) seems to disable the pattern.
    // If enabling is needed, try to modify bit[1] in 0x08 (i.e. 0x0A for pattern always if default is 0x08).
    // Let's assume 0x02 is to ENABLE a specific pattern, and 0x00 (default) or 0x08 is "off".
    SC121AT_COLOR_BAR_TEST_REG, 0x02, // Example: Assume 0x02 enables color bar (needs testing/clarification)
};

// Trigger Shutter Mode Setting (Slave Mode, EFSYNC/FSYNC/GPIO as Input)
// This sequence sets up the sensor to receive trigger signals from a master.
uint32_t sc121at_trigger_shutter_mode_setting[] = {
    SC121AT_SLAVE_MODE_ENABLE_REG, 0x01, // Write 1 to 16'h3222[0] to enable slave mode
    // Configure FSYNC/EFSYNC/GPIO as input for triggering.
    // Example: Use EFSYNC (Pin A2) as trigger input (01xx for 16'h3035[2:0] and 16'h3224[4] for selection)
    // Table 2-1: 16'h3224[4] combines with 16'h3035[2:0]. "01xx select EFSYNC"
    0x3035, 0x01, // Example: Set to 0x01 ('01xx' if higher bits are part of the setting)
    0x3224, 0x10, // Example: Set Bit[4] to 1 (Assuming this is the upper part of '01xx')
    SC121AT_FSYNC_CTRL_REG, 0x00, // Bit[2]: FSYNC output enable 0 (input)
    // ... any other registers to setup the trigger (e.g., polarity, debouncing)
};

// Trigger External Mode Setting (similar to shutter mode, but might have different timing/behavior)
// Assuming external trigger (EFSYNC/FSYNC/GPIO input) based on application.
uint32_t sc121at_trigger_external_mode_setting[] = {
    SC121AT_SLAVE_MODE_ENABLE_REG, 0x01, // Enable slave mode
    // Configure specific external trigger pin as input
    0x3035, 0x01, // Example: Select EFSYNC
    0x3224, 0x10, // Example: Select EFSYNC
    SC121AT_FSYNC_CTRL_REG, 0x00, // FSYNC as input
    // ... specific settings for this external trigger mode
};

// Free Running Mode Setting (Master Mode, FSYNC/EFSYNC/GPIO as Output or internal control)
// This array should configure the sensor to operate independently, generating frames internally.
uint32_t sc121at_free_running_mode_setting[] = {
    SC121AT_SLAVE_MODE_ENABLE_REG, 0x00, // Write 0 to 16'h3222[0] to enable master mode
    // Configure FSYNC/EFSYNC/GPIO as outputs or internal for timing signals.
    // Example: FSYNC as output
    SC121AT_FSYNC_CTRL_REG, 0x04, // Bit[2]: FSYNC output enable 1
    // ... any internal timing and control registers for free running mode
};

// Placeholder for HDR configuration arrays. These would be complex.
// Table 2-2 registers: 16'h3281 (HDR mode enable), 16'h4853 (HDR VC EN), etc.
uint32_t sc121at_hdr_mode_enable_setting[] = {
    0x3281, 0x02, // Enable Triple-exposure SHDR (Bit[1]=1, Bit[0]=0)
    0x4853, 0x08, // Enable HDR VC (Bit[3]=1)
    // ... specific settings for LE, ME, SE VC values (16'h4814, 16'h4850, 16'h4851)
};
uint32_t sc121at_hdr_mode_disable_setting[] = {
    0x3281, 0x00, // Disable HDR
    0x4853, 0x00, // Disable HDR VC
};


#endif  // UTILITY_SENSOR_INC_SC121AT_SETTING_H_