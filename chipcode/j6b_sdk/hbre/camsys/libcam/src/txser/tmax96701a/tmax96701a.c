/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file tmax96701a.c
 *
 * @NO{S10E02C05}
 * @ASIL{B}
 */

#define pr_fmt(fmt)		"[tmax96701a]:" fmt

#include <string.h>
#include "hb_camera_error.h"
#include "hb_cam_utility.h"
#include "camera_log.h"
#include "camera_reg.h"
#include "camera_i2c.h"
#include "camera_mod_txser.h"
#include "tmax96701a.h"

// Example register settings for MAX96701A
// The format is {len, i2c_slave_addr_7bit << 1, reg_addr_H, reg_addr_L, value, ...}
// or {len, i2c_slave_addr_7bit << 1, reg_addr, value, ...} for 8-bit reg_addr
// or {0, delay_ms, ...} for delay

// MAX96701A NOP (no operation) - minimal config
static uint8_t max96701a_NOP_init_setting[] = {
    3, (MAX96701A_DEFAULT_ADDR << 1), MAX96701A_REG_MAIN_CONTROL, 0x00, // SEREN=0 (disable serialization)
};

// MAX96701A Default Video Mode (example: 12-bit data, HIBW, HVEN enabled)
// This is a placeholder; actual values depend on the camera and deserializer setup.
// Refer to datasheet page 64 for Input Data-Width Selection (Table 3)
// and Table 4 for PCLK range.
// Example: Single-input mode (DBL=0), High Bandwidth (HIBW=1), BWS=0, HVEN=1
static uint8_t max96701a_DEFAULT_VIDEO_init_setting[] = {

    // Main Control (0x04): SEREN=0 (disable serialization), 
    //                      CLINKEN=1 (Enable configuration link),
    //                      PRBSEN=0, SLEEP=0, REVCCEN=1, FWDCCEN=1
    // Auto-CLINK typically handled by attribute.
    3, (MAX96701A_DEFAULT_ADDR << 1), MAX96701A_REG_MAIN_CONTROL,
        (0U << 7) | (1U << 6) | (0U << 5) | (0U << 4) | (1U << 1) | (1U << 0),

    // Delay to allow configuration changes to take effect
    0, 10,

    // --- Spread Spectrum and Range Detection ---
    // Enable 1.5% Spread Spectrum, Automatically detect Pixel Clock Range, Automatically detect Serial-Data Rate Range
    // Register 0x02 (ss), value 0x5F (SS[2:0]=010b, RSVD=1, PRNG[1:0]=11b, SRNG[1:0]=11b)
    3, (MAX96701A_DEFAULT_ADDR << 1), MAX96701A_REG_SS, 0x5F,

    // Config (0x07): DBL=0, HIBW=1, BWS=0, ES=0, HVEN=1, PXL_CRC=0
    // This config is for 27-bit High-Bandwidth Mode (Table 3, first entry: DBL=1, BWS=1, HIBW=1)
    // For MAX96701A, typical usage might be HIBW for higher resolutions.
    // Example: DBL=0, HIBW=1, BWS=0, ES=0, HVEN=1, PXL_CRC=0
    3, (MAX96701A_DEFAULT_ADDR << 1), MAX96701A_REG_CONFIG,
        (0U << 7) | (1U << 6) | (0U << 5) | (0U << 4) | (1U << 2) | (0U << 0),

    // Config (0x07): Set to 0x84 (DBL=1, HIBW=0, BWS=0, ES=0, HVEN=1, RSVD=0, PXL_CRC=0)
    // This configuration enables double-input mode and HS/VS encoding.
    3, (MAX96701A_DEFAULT_ADDR << 1), MAX96701A_REG_CONFIG,
        (1U << 7) | // DBL = 1 (Double-Input Mode Enable)
        (0U << 6) | // HIBW = 0 (High-Bandwidth Mode Disable, selecting 24-bit mode with BWS=0)
        (0U << 5) | // BWS = 0 (Bus-Width Select - 30-bit serial packet)
        (0U << 4) | // ES = 0 (Edge Select - rising edge)
        (0U << 3) | // RSVD (Reserved, default 0)
        (1U << 2) | // HVEN = 1 (HSYNC/VSYNC Encoding Enable)
        (0U << 1) | // RSVD (Reserved, default 0)
        (0U << 0),  // PXL_CRC = 0 (Pixel CRC Type - 1-bit parity)

    // Delay to allow configuration changes to take effect
    0, 2,

    // --- Specific GPIO Configuration ---
    // Configure pin DIN11/GPIO2 as a General Purpose I/O (GPO)
    // Register 0x0E (gpio_en), value 0x04 (GPIO_EN_2 = 1)
    3, (MAX96701A_DEFAULT_ADDR << 1), MAX96701A_REG_GPIO_EN, 0x04,

    // Set the output level of DIN11/GPIO2 (and DIN10/GPIO1) to HIGH
    // Register 0x0F (gpio_out), value 0xBF (EN_SET_GPO=1, GPIO_OUT_2=1, GPIO_OUT_1=1, SET_GPO=1)
    3, (MAX96701A_DEFAULT_ADDR << 1), MAX96701A_REG_GPIO_OUT, 0xBF,

    // TODO: Add crossbar configuration here if not using default mappings
    // Crossbar settings are crucial for mapping specific DIN_ lines to the serial link.
    // E.g., for DIN0-DIN11, HS, VS to serial link
    // The exact configuration depends on the sensor and desired data lanes.
    // Refer to Tables 5 and 6 in the datasheet (pages 65-66) for crossbar mappings.

    // Main Control (0x04): SEREN=1 (enable serialization), 
    //                      CLINKEN=1 (disable configuration link),
    //                      PRBSEN=0, SLEEP=0, REVCCEN=1, FWDCCEN=1
    // Auto-CLINK typically handled by attribute.
    3, (MAX96701A_DEFAULT_ADDR << 1), MAX96701A_REG_MAIN_CONTROL,
        (1U << 7) | (0U << 6) | (0U << 5) | (0U << 4) | (1U << 1) | (1U << 0),
};

// Diagnostics for serializer would focus on PCLK detection, link status, control channel errors etc.

/**
 * @var emode_data
 * txser extra mode struct
 */
static emode_data_t emode_data[MODE_TYPE_MAX96701A_NUM] = {
    EMDATA_ADD("NOP", max96701a_NOP_init_setting),
    EMDATA_ADD("DEFAULT_VIDEO", max96701a_DEFAULT_VIDEO_init_setting),
};

/**
 * @var txser_emode
 * txser extra mode struct
 */
static const txser_emode_type_t txser_emode[MODE_TYPE_MAX96701A_NUM + 1] = { // +1 for TXSER_EMEND()
    TXSER_EMADD(MAX96701A_NOP, "0.0.1", &emode_data[MAX96701A_NOP]),
    TXSER_EMADD(MAX96701A_DEFAULT_VIDEO, "0.0.1", &emode_data[MAX96701A_DEFAULT_VIDEO]),
    TXSER_EMEND(),
};

/**
 * @var txser_dump_regs
 * txser dump registers for debug
 */
static const int32_t txser_dump_regs[] = MAX96701A_DUMP_REGS;

#if 0 //#ifdef CAM_DIAG
// Simplified diagnostic node initialization for serializer
static void node_init_serializer(txser_info_t *max96701a_info, node_info_t node)
{
    int32_t entry_num;
    uint32_t i, bit_field, m_diag_id;
    diag_node_info_t *reg_node = NULL;
    entry_num = max96701a_info->index;

    // This loop structure iterates through bits within a mask
    for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
        if ((node.mask & ((uint8_t)1u << i)) != 0) {
            // For serializer diagnostics, link ID might represent the serializer instance, not GMSL links.
            // Simplified subevent_id for now.
            m_diag_id = CAM_TXS_DIAG_ID(entry_num, max96701a_info->index, node.subtype, node.subid); // Using txser_info->index as link ID
            reg_node = cam_diag_get_nodes(1);
            if (reg_node == NULL) {
                bit_field++;
                vin_err("serializer%d %s reg_addr0x%x bit%d, get node fail\n",
                    max96701a_info->index, max96701a_info->txser_name,
                    node.reg_addr, i);
                continue;
            }
            (void)memset((void *)reg_node, 0, sizeof(diag_node_info_t));
            reg_node->diag_id = m_diag_id;
            reg_node->port_mask = 0x0F; // All ports or specific if serializer has multiple outputs
            reg_node->diag_status = 0;
            reg_node->diag_type = CAM_DIAG_REG;
            reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG8_VAL8); // MAX96701A registers are 8-bit
            reg_node->diag_info.t.reg.reg_bus = max96701a_info->bus_num;
            reg_node->diag_info.t.reg.reg_dev = max96701a_info->txser_addr;
            reg_node->diag_info.t.reg.reg_addr = node.reg_addr;
            reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;  // Bit mask for the specific bit
            reg_node->fault_clear = node.fault_clear;
            reg_node->cb_data = node.cb_data;
            reg_node->test_fault_inject = node.test_fault_inject;

            // Define how to interpret the active/fault state for serializer registers
            if (node.subtype == MAX96701A_PCLK_DETECTION) {
                reg_node->diag_info.t.reg.reg_active = (uint16_t)1u << i; // PCLK_DET set to 1 means active (detected)
                reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
            } else {
                reg_node->diag_info.t.reg.reg_active = (uint16_t)1u << i;  // 1: fault (example, adjust per specific register meaning)
                reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
            }
            cam_diag_node_register(reg_node);
            bit_field++;
        }
    }
}

static void pclk_detection_diag_init(txser_info_t *max96701a_info)
{
    node_info_t node_info;
    (void)memset((void*)&node_info, 0, sizeof(node_info_t));

    node_info.mask = MAX96701A_INPUT_STATUS_PCLKDET_MASK; // Bit 0 of 0x15 is PCLKDET
    node_info.reg_addr = MAX96701A_REG_INPUT_STATUS;
    node_info.subid = MAX96701A_PCLK_DETECTION;
    node_info.subtype = TXS_UNLOCK; // Reusing TXS_UNLOCK as a generic "status OK" type
    node_info.cb_data = (void*)max96701a_info;
    // No specific fault injection for PCLKDET for now
    node_init_serializer(max96701a_info, node_info);
}

// Placeholder for other serializer-specific diagnostics (e.g., control channel status)
static int32_t serializer_diag_nodes_init(txser_info_t *max96701a_info)
{
    int32_t ret = RET_OK;

    vin_info("serializer%d %s diag init\n",
        max96701a_info->index, max96701a_info->txser_name);

    // Enable diagnostic features on the serializer if available (e.g., 0x04 PRBSEN)
    ret = camera_reg_i2c_write_retry(max96701a_info->bus_num, max96701a_info->txser_addr,
                                     REG8_VAL8, MAX96701A_REG_MAIN_CONTROL,
                                     (1U << 7) | (1U << 1) | (1U << 0)); // Example: SEREN, REVCCEN, FWDCCEN enabled for control
    if (ret < 0) {
        cam_err("Failed to enable main control for serializer diagnostics\n");
        return ret;
    }

    pclk_detection_diag_init(max96701a_info);

    // Add other serializer-specific diagnostic initializations here
    // For example, monitoring ERRB or specific status bits if GPIOs are routed.

    vin_info("serializer%d %s diag init end\n",
        max96701a_info->index, max96701a_info->txser_name);
    return ret;
}

#endif

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief txser setting regs to write
 *
 * @param[in] bus: txser i2c bus number
 * @param[in] txser_addr: txser i2c addr
 * @param[in] pdata: setting array
 * @param[in] setting_size: setting array siz
 *
 * @return 0:Success, <0:Failure
 */
static int32_t write_register(uint32_t bus, uint32_t txser_addr, uint8_t *pdata, uint32_t setting_size)
{
    int32_t ret = RET_OK;
    uint8_t i2c_slave;
    uint16_t reg_addr, value, delay;
    int32_t i, len;

    for (i = 0; i < setting_size;) {
        len = pdata[i];
        if (len == 4) { // Assumes 16-bit register address, 8-bit value (not typical for MAX96701A)
            i2c_slave = pdata[i + 1] >> 1;
            reg_addr = (pdata[i + 2] << 8) | pdata[i + 3];
            value = pdata[i + 4];
            if (txser_addr != 0 && (i2c_slave == MAX96701A_DEFAULT_ADDR))
                i2c_slave = txser_addr;
            cam_dbg("write ser %d@0x%02x: 0x%04x=0x%02x\n",
                bus, i2c_slave, reg_addr, value);
            ret = camera_reg_i2c_write_retry(bus, i2c_slave, REG16_VAL8, reg_addr, value);
            if (ret < 0) {
                cam_err("write ser %d@0x%02x: 0x%04x=0x%02x error %d\n",
                    bus, i2c_slave, reg_addr, value, ret);
                return ret;
            }
            i = i + len + 1;
        } else if (len == 3) { // Assumes 8-bit register address, 8-bit value (common for MAX96701A)
            i2c_slave = pdata[i + 1] >> 1;
            reg_addr = pdata[i + 2];
            value = pdata[i + 3];
            if ((txser_addr != 0) && (i2c_slave == MAX96701A_DEFAULT_ADDR))
                i2c_slave = txser_addr;
            cam_dbg("write ser %d@0x%02x: 0x%02x=0x%02x\n",
                bus, i2c_slave, reg_addr, value);
            ret = camera_reg_i2c_write_retry(bus, i2c_slave, REG8_VAL8, reg_addr, value);
            if (ret < 0) {
                cam_err("write ser %d@0x%02x: 0x%02x=0x%02x error %d\n",
                    bus, i2c_slave, reg_addr, value, ret);
                return ret;
            }
            i = i + len + 1;
        } else if (len == 0) { // Delay
            delay = pdata[i + 1];
            usleep(delay * 1000);
            i = i + 2;
        } else {
            cam_err("Invalid command length %d in setting data\n", len);
            return -RET_ERROR;
        }
    }
    return ret;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief txser setting regs to modify
 *
 * @param[in] pdata: the setting regs data
 * @param[in] size: the setting regs size
 * @param[in] addr: reg addr of the target device to modify (e.g., MAX96701A_DEFAULT_ADDR)
 * @param[in] reg: register address within the target device
 * @param[in] v: value to set
 * @param[in] mask: mask for the value
 *
 * @return void
 */
static void max_setting_modify(uint8_t *pdata, uint32_t size, uint8_t addr, uint16_t reg, uint16_t v, uint16_t mask)
{
    int32_t i, len;
    uint16_t r;
    uint8_t current_val;

    mask = (mask) ? (mask) : 0xFF; // MAX96701A typically has 8-bit registers
    v &= mask;

    for (i = 0; i < size;) {
        len = pdata[i];
        if (len == 0) { // Delay entry
            i += 2;
            continue;
        }

        // Check if the current entry in pdata targets the correct slave address
        if ((pdata[i + 1] >> 1) == addr) { // pdata[i+1] is (slave_addr << 1) or slave_addr
            // Determine the register address format (8-bit or 16-bit)
            switch (len) {
            case 3: // 8-bit register address (pdata[i+2])
                r = pdata[i + 2];
                if (r == reg) {
                    current_val = pdata[i + 3];
                    current_val = (current_val & ~mask) | v;
                    pdata[i + 3] = current_val;
                    cam_dbg("modify ser(0x%02x) 0x%02x=0x%02x\n", addr, r, current_val);
                    return; // Modified, exit
                }
                break;
            case 4: // 16-bit register address (pdata[i+2] << 8 | pdata[i+3])
            case 5: // 16-bit register address + 16-bit value (not typical for MAX96701A)
                r = (pdata[i + 2] << 8) | pdata[i + 3];
                if (r == reg) {
                    current_val = pdata[i + 4];
                    current_val = (current_val & ~mask) | v;
                    pdata[i + 4] = current_val;
                    cam_dbg("modify ser(0x%02x) 0x%04x=0x%02x\n", addr, r, current_val);
                    return; // Modified, exit
                }
                break;
            default:
                break;
            }
        }
        i += (len + 1); // Move to the next entry
    }
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief txser setting regs to modify and write
 *
 * @param[in] txser_info: serializer info structure
 * @param[in] modify: flag to indicate if settings need modification
 * @param[in] pdata: pointer to the raw setting data array
 * @param[in] setting_size: size of the setting data array
 *
 * @return 0: Success, <0: Failure
 */
static int32_t max_setting_write_regs(txser_info_t *txser_info, int32_t modify, uint8_t *pdata, uint32_t setting_size)
{
    int32_t ret = RET_OK;
    uint32_t bus = txser_info->bus_num;
    uint32_t txser_addr = txser_info->txser_addr;

    if (modify) {
        // Apply serializer-specific modifications based on txser_attr
        // HIBW mode (MAX96701A_REG_CONFIG, bit 6)
        if (MAX96701A_ATTR_HIBW_ENABLE(txser_info)) {
            max_setting_modify(pdata, setting_size, MAX96701A_DEFAULT_ADDR,
                               MAX96701A_REG_CONFIG, 1U << 6, MAX96701A_CONFIG_HIBW_MASK);
        } else { // Ensure HIBW is disabled if not explicitly enabled
            max_setting_modify(pdata, setting_size, MAX96701A_DEFAULT_ADDR,
                               MAX96701A_REG_CONFIG, 0U << 6, MAX96701A_CONFIG_HIBW_MASK);
        }

        // DBL mode (MAX96701A_REG_CONFIG, bit 7)
        if (MAX96701A_ATTR_DBL_MODE_ENABLE(txser_info)) {
            max_setting_modify(pdata, setting_size, MAX96701A_DEFAULT_ADDR,
                               MAX96701A_REG_CONFIG, 1U << 7, MAX96701A_CONFIG_DBL_MASK);
        } else { // Ensure DBL is disabled if not explicitly enabled
            max_setting_modify(pdata, setting_size, MAX96701A_DEFAULT_ADDR,
                               MAX96701A_REG_CONFIG, 0U << 7, MAX96701A_CONFIG_DBL_MASK);
        }

        // HVEN mode (MAX96701A_REG_CONFIG, bit 2)
        if (MAX96701A_ATTR_DBL_MODE_ENABLE(txser_info)) {
            max_setting_modify(pdata, setting_size, MAX96701A_DEFAULT_ADDR,
                               MAX96701A_REG_CONFIG, 1U << 2, MAX96701A_CONFIG_HVEN_MASK);
        } else { // Ensure DBL is disabled if not explicitly enabled
            max_setting_modify(pdata, setting_size, MAX96701A_DEFAULT_ADDR,
                               MAX96701A_REG_CONFIG, 0U << 2, MAX96701A_CONFIG_HVEN_MASK);
        }

        
        // Spread Spectrum (MAX96701A_REG_SS, bits 7:5)
        if (MAX96701A_ATTR_SPREAD_SPECTRUM_ENABLE(txser_info)) {
            // Example: Set to 1.5% spread (0x2 << 5). Adjust as needed.
            max_setting_modify(pdata, setting_size, MAX96701A_DEFAULT_ADDR,
                               MAX96701A_REG_SS, 0x2 << 5, 0xE0); // Mask for bits 7:5
        } else { // Disable spread spectrum
            max_setting_modify(pdata, setting_size, MAX96701A_DEFAULT_ADDR,
                               MAX96701A_REG_SS, 0x0 << 5, 0xE0); // 0x0 << 5 is "Spread is off"
        }

        // PRBS Enable (MAX96701A_REG_MAIN_CONTROL, bit 5)
        if (MAX96701A_ATTR_PRBS_ENABLE(txser_info)) {
            max_setting_modify(pdata, setting_size, MAX96701A_DEFAULT_ADDR,
                               MAX96701A_REG_MAIN_CONTROL, 1U << 5, MAX96701A_MAIN_CONTROL_PRBSEN_MASK);
        } else {
            max_setting_modify(pdata, setting_size, MAX96701A_DEFAULT_ADDR,
                               MAX96701A_REG_MAIN_CONTROL, 0U << 5, MAX96701A_MAIN_CONTROL_PRBSEN_MASK);
        }
        // Add more conditional modifications for MAX96701A features here (e.g., CML level, pre-emphasis)
    }

    ret = write_register(bus, txser_addr, pdata, setting_size);

    return ret;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief max serdes reg read and check
 *
 * @param[in] bus: i2c bus number
 * @param[in] addr: i2c dev addr
 * @param[in] reg: i2c reg addr to check
 * @param[in] check_mask: reg value mask to check
 * @param[in] check_val: reg value to check
 * @param[in] err_print: 0-no print, 1-print warn, 2-print err
 *
 * @return 0:Success, <0:Failure
 */
static int32_t max_read_reg_check(uint32_t bus, uint32_t addr, uint16_t reg, uint8_t check_mask, uint8_t check_val, int32_t err_print)
{
    int32_t ret = RET_OK;
    uint8_t get_val;

    // MAX96701A uses 8-bit register addresses and 8-bit values
    get_val = camera_i2c_read_reg8_data8(bus, addr, (uint8_t)reg);
    if (get_val >= 0) {
        if ((get_val & check_mask) != check_val)
            ret = -RET_ERROR;
    } else {
        ret = get_val;
    }
    if (ret < 0) {
        if (err_print > 1)
            cam_err("max ser %d@0x%02x reg 0x%02x=0x%02x & 0x%02x != 0x%02x ret %d\n",
                bus, addr, reg, get_val, check_mask, check_val, ret);
        else if (err_print > 0)
            cam_warn("max ser %d@0x%02x reg 0x%02x=0x%02x & 0x%02x != 0x%02x ret %d\n",
                bus, addr, reg, get_val, check_mask, check_val, ret);
    }

    return ret;
}


/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief txser init operation: keep stream off after done
 *
 * @param[in] txser_info: txser module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t txser_init(txser_info_t *txser_info)
{
    int32_t ret = RET_OK;
    uint32_t index = txser_info->index;
    uint32_t bus_num = txser_info->bus_num;
    uint32_t txser_addr = txser_info->txser_addr;
    uint32_t default_txser_addr = 0, new_txser_addr = 0;
    uint8_t *pdata;
    uint32_t setting_size;
    emode_data_t *emdata;
    uint8_t reg_val; // For reading register values

    if (txser_addr == INVALID_DEV_ADDR) {
        cam_dbg("serializer%d init ignore\n", txser_info->index);
        return ret;
    }

    emdata = (emode_data_t *)TXSER_EMODE_DATA(txser_info);
    if (emdata == NULL) {
        cam_err("serializer%d i2c%d@0x%02x emdata NULL error\n",
            index, bus_num, txser_addr);
        return -RET_ERROR;
    }

    // Handle initial address change if specified
    default_txser_addr = MAX96701A_ATTR_INIT_ADDR(txser_info);
    if (default_txser_addr != 0 && default_txser_addr != txser_addr) {
        new_txser_addr = txser_info->txser_addr;
        txser_info->txser_addr = default_txser_addr; // Temporarily use default for initial communication
        txser_addr = default_txser_addr;
    }

    cam_info("serializer%d i2c%d@0x%02x init mode %d: %s\n",
        index, bus_num, txser_addr,
        txser_info->extra_mode, emdata->setting_name);

    /* Quick init check: If PCLK is already detected, skip full initialization based on attribute */
    if (MAX96701A_ATTR_QUICK_INIT_ENABLE(txser_info)) {
        ret = max_read_reg_check(bus_num, txser_addr,
                                 MAX96701A_REG_INPUT_STATUS,
                                 MAX96701A_INPUT_STATUS_PCLKDET_MASK,
                                 MAX96701A_INPUT_STATUS_PCLKDET_MASK, 0);
        if (ret == RET_OK) { // PCLK detected, assume already initialized
            cam_info("serializer%d i2c%d@0x%02x PCLK detected, quick init to ignore\n",
                index, bus_num, txser_addr);
            return ret;
        } else {
            cam_info("serializer%d i2c%d@0x%02x PCLK not detected, proceeding with full init\n",
                index, bus_num, txser_addr);
        }
    }

    /* Soft Reset */
    if (!MAX96701A_ATTR_RESET_DISABLE(txser_info)) { // true when attribute is 0/false (reset not disabled)
        cam_info("serializer%d i2c%d@0x%02x performing soft reset...\n", index, bus_num, txser_addr);
        // Soft reset (0x13, bit 7 to 1)
        ret = camera_reg_i2c_write_retry(bus_num, txser_addr, REG8_VAL8, MAX96701A_REG_PD, (1U << 7));
        if (ret < 0) {
            cam_err("serializer%d i2c%d@0x%02x soft reset (set) failed\n",
                index, bus_num, txser_addr);
            return ret;
        }

        // Wait for the soft reset to complete and the SOFT_PD bit to self-clear
        // Datasheet doesn't specify a precise time, so a small delay followed by polling is good.
        // Polling loop to check if SOFT_PD bit has cleared
        int attempts = 5; // Max polling attempts
        int delay_us = 1000; // Delay between attempts in microseconds (1ms)

        for (int i = 0; i < attempts; i++) {
            usleep(delay_us); // Wait for the bit to clear
            reg_val = camera_i2c_read_reg8_data8(bus_num, txser_addr, MAX96701A_REG_PD);
            if (reg_val < 0) {
                cam_err("serializer%d i2c%d@0x%02x soft reset (read) failed after setting\n", index, bus_num, txser_addr);
                return reg_val;
            }
            if (!((reg_val >> 7) & 0x1U)) { // Check if SOFT_PD (bit 7) is 0
                cam_info("serializer%d soft reset complete (cleared after %dms)\n", index, (i + 1) * delay_us / 1000);
                break; // Soft reset successful
            }
            if (i == attempts - 1) { // If last attempt and still not cleared
                cam_err("serializer%d i2c%d@0x%02x soft reset failed to self-clear (reg 0x%02x = 0x%02x)\n",
                    index, bus_num, txser_addr, MAX96701A_REG_PD, reg_val);
                return -RET_ERROR; // Indicate failure
            }
        }
    }

    /* Change I2C address if needed */
    if (default_txser_addr != 0 && default_txser_addr != new_txser_addr) {
        ret = camera_reg_i2c_write_retry(bus_num, default_txser_addr, REG8_VAL8, MAX96701A_REG_SERADDR, (uint8_t)(new_txser_addr << 1u));
        if (ret < 0) {
            cam_err("Change ser addr %d@0x%02x: 0x%02x=0x%02x error %d\n",
                bus_num, default_txser_addr, MAX96701A_REG_SERADDR, new_txser_addr << 1u, ret);
            return ret;
        }
        cam_info("Change serializer addr 0x%02x => 0x%02x\n", default_txser_addr, new_txser_addr);
        txser_info->txser_addr = new_txser_addr; // Update txser_info with the new address
        txser_addr = new_txser_addr;
    }

    /* Check Device ID (0x1E) */
    if (!MAX96701A_ATTR_CHECKID_ENABLE(txser_info)) {
        ret = max_read_reg_check(bus_num, txser_addr,
                                 MAX96701A_REG_DEVICE_ID, 0xFF, MAX96701A_DEV_ID, 2);
        if (ret < 0) {
            cam_err("serializer%d i2c%d@0x%02x check id failed, expected 0x%02x got 0x%02x\n",
                index, bus_num, txser_addr, MAX96701A_DEV_ID, (uint8_t)camera_i2c_read_reg8_data8(bus_num, txser_addr, MAX96701A_REG_DEVICE_ID));
            return ret;
        }
    } else {
        (void)max_read_reg_check(bus_num, txser_addr,
                                 MAX96701A_REG_DEVICE_ID, 0xFF, MAX96701A_DEV_ID, 1);
    }

    /* Write initial settings based on selected mode */
    ret = max_setting_write_regs(txser_info, 1, // 'modify' is 1 to apply common attribute-based modifications
        emdata->setting_regs, emdata->setting_size);
    if (ret < 0) {
        cam_err("serializer%d i2c%d@0x%02x init failed with mode settings\n",
            index, bus_num, txser_addr);
        return ret;
    }

    // Specific attribute-based configuration that might not be part of the mode settings
    // Example: Configuring I2C_CONFIG if an attribute is set
    if (MAX96701A_ATTR_I2C_CONFIG_ENABLE(txser_info)) {
        // Placeholder for custom I2C config.
        // For example, if you have a specific I2C master bit rate to set:
        // uint8_t i2c_config_val = (some_value << 2); // Adjust bits based on needs
        // ret = camera_reg_i2c_write_retry(bus_num, txser_addr, REG8_VAL8, MAX96701A_REG_I2C_CONFIG, i2c_config_val);
        // if (ret < 0) {
        //     cam_err("serializer%d i2c%d@0x%02x custom I2C config failed\n", index, bus_num, txser_addr);
        //     return ret;
        // }
    }

    return ret;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief txser deinit operation: restore the status befor init
 *
 * @param[in] txser_info: txser module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t txser_deinit(txser_info_t *txser_info)
{
    int32_t ret = RET_OK;

    if (txser_info->txser_addr == INVALID_DEV_ADDR) {
        cam_dbg("serializer%d deinit ignore\n", txser_info->index);
        return ret;
    }

    cam_info("serializer%d deinit\n", txser_info->index);

    // Recommended de-initialization:
    // 1. Disable serialization (SEREN=0 in MAX96701A_REG_MAIN_CONTROL)
    // 2. Put the device into sleep mode (SLEEP=1 in MAX96701A_REG_MAIN_CONTROL)
    ret = camera_reg_i2c_write_retry(txser_info->bus_num, txser_info->txser_addr,
                                     REG8_VAL8, MAX96701A_REG_MAIN_CONTROL, (0U << 7) | (1U << 4)); // SEREN=0, SLEEP=1
    if (ret < 0) {
        cam_err("serializer%d failed to deinit (disable/sleep)\n", txser_info->index);
        return ret;
    }

    return ret;
}

// Instantiate the serializer module
TXSER_MODULE_EDF(tmax96701a, txser_emode, txser_dump_regs, CAM_MODULE_FLAG_A8D8); // Use A8D8 for 8-bit addr/data
txser_module_t tmax96701a = {
    .module = TXSER_MNAME(tmax96701a),
    .init = txser_init,
    .deinit = txser_deinit,
#if 0 //#ifdef	CAM_DIAG
    .diag_nodes_init = serializer_diag_nodes_init, // Use serializer-specific diag init
#endif
};