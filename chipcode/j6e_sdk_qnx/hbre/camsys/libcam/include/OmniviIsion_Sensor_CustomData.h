#ifndef OMNIVISION_SENSOR_CUSTOMDATA_H
#define OMNIVISION_SENSOR_CUSTOMDATA_H

#include "Sensor_Common_CustomData.h"

/** @brief enumerations of Sensor Initialization phase Failure types */
typedef enum {
    SENSOR_INIT_ERROR_INVALID,                 /*!< Invalid Initialization phase error */
    SENSOR_OTP_CRC_ERR,                        /*!< OTP CRC error */
    SENSOR_ROM_CRC_ERR,                        /*!< ROM CRC error */
    SENSOR_MBIST_ERR,                          /*!< memory BIST error */
    SENSOR_I2C_READBACK_INIT_ERROR,            /*!<Sensor Internal register readback ERROR*/
    SENSOR_CPU_WATCHDOG_INIT_ERROR,            /*!< CPU WATCH DOG ERROR */
    SENSOR_ROM_BIST_ERR,                       /*!< ROM built in self-test error */
    SENSOR_CLOCK_MONITOR_INIT_ERROR,           /*!< Clock monitor */
    SENSOR_PLL_MONITOR_INIT_ERROR,             /*!< PLL LOCK monitor */
    SENSOR_SPI_FIRMWARE_CRC_INIT_ERROR,             /*!< SPI firmware check */
    SENSOR_BOOT_STATUS_CHECK_ERROR,            /*!< Boot status check*/
    /*!< number of Initialization phase errors */
    SENSOR_MAX_INIT_FAILURE_TYPES = SENSOR_INIT_ERROR_MAX
} OvSensorInitPhaseErrInfo;

/**
 * @brief Safety mechanism type for Sensor.
 */
typedef enum {

    /* Invalid SM */
    SENSOR_ERROR_INVALID,
    /*Sensor Errb Fault */
    SENSOR_ERRB_ERROR,
    /*Fault ASSERT, Fault output fault*/
    SENSOR_ERROR,
    /*Sensor Internal register readback ERROR*/
    SENSOR_I2C_READBACK_ERROR,
    /*Online Pixel test Fault*/
    SENSOR_ONLINE_PIXEL_ERROR,
    /*Analog test pattern row Fault*/
    SENSOR_ANALOG_TEST_PATTERN_ROW_ERROR,
    /*Column-lD Fault*/
    SENSOR_COLUMN_ID_ERROR,
    /*ROW-lD Fault*/
    SENSOR_ROW_ID_ERROR,
    /*X-decoder checke Fault*/
    SENSOR_X_DECODER_CHECKER_ERROR,
    /*Voltage Monitor Fault*/
    SENSOR_VOLTAGE_MONITOR_ERROR,
    /*Digital SYNC Check Fault*/
    SENSOR_DIGITAL_SYNC_CHECK_ERROR,
    /*Digital test pattern rows checker Fault*/
    SENSOR_DIGITAL_ROW_CHECKER_ERROR,
    /*BLC Checker Fault*/
    SENSOR_BLC_CHECKER_ERROR,
    /*PLL CLOCK Monitor Checker Fault*/
    SENSOR_PLL_MONITOR_ERROR,
    /*PLL CLOCK UnLock state Fault*/
    SENSOR_PLL_UNLOCK_ERROR,
    /*VFIFO CRC Fault*/
    SENSOR_VFIFO_CRC_ERROR,
    /*Group CRC Fault*/
    SENSOR_GRF_ERROR,
    /*Temperature Sensor Fault*/
    SENSOR_TEMPERATURE_SENSOR_ERROR,
    /*Sensor EMB CRC ERROR*/
    SENSOR_EMB_CRC_ERROR,
    /*Sensor Temperture Over ERROR*/
    SENSOR_TEMPERATURE_OVER_ERROR,
    /*Sensor SCCB CRC ERROR*/
    SENSOR_SCCB_CRC_ERROR,
    /*Sensor I2C NACK ERROR*/
    SENSOR_I2C_NACK_ERROR,
    /*Sensor Array row control check ERROR*/
    SENSOR_ARRAY_ROW_CONTROL_CHECK_ERROR,
    /*Sensor cpu watchdog check ERROR*/
    SENSOR_CPU_WATCHDOG_ERROR,
    /*Sensor Program flow Control ERROR*/
    SENSOR_PROGRAM_FLOW_CTRL_ERROR,
    /*Sensor Stack monitor ERROR*/
    SENSOR_STACK_MONITOR_ERROR,
    /*Sensor Latency check ERROR*/
    SENSOR_LATENCE_CHECK_ERROR,
    /*Sensor Frame rate check ERROR*/
    SENSOR_FRAME_RATE_CHECK_ERROR,
    /*Sensor Host command check ERROR*/
    SENSOR_CMD_CHECK_ERROR,
    /*Sensor Oline Register crc check ERROR*/
    SENSOR_ONLINE_REGISTER_CRC_CHECK_ERROR,
    /*Sensor Default Register crc check ERROR*/
    SENSOR_DEFAULT_REGISTER_CRC_CHECK_ERROR,
    /*Sensor signal integrity checker ERROR*/
    SENSOR_SIGNAL_INTEGRITY_CHECK_ERROR,
    /*Sensor Embedded data internal ERROR*/
    SENSOR_EMB_INTERNAL_ERROR,
    /*Sensor MIPI PHY ERROR*/
    SENSOR_MIPI_PHY_ERROR,
    /*Sensor SOFTWARE SELF CHECK ERROR*/
    SENSOR_SOFTWARE_SELF_CHECK_ERROR,
    /*Sensor Clock monitor ERROR*/
    SENSOR_CLOCK_MONITOR_ERROR,
    /*Sensor ROM EDC ERROR*/
    SENSOR_ROM_EDC_ERROR,
    /*Sensor SRAM CRC/EDC ERROR*/
    SENSOR_SRAM_CRC_EDC_ERROR,
    /*Voltage Sensor selftest ERROR*/
    SENSOR_VOLTAGE_SENSOR_BIST_ERROR,
    /*OSD Checker ERROR*/
    SENSOR_OSD_CHECKER_ERROR,
    /* Max Sensor Error number */
    SENSOR_LIST_MAX_NUM = SENSOR_ERROR_MAX
} OVSensorErr;

#endif /* end of OMNIVISION_SENSOR_CUSTOMDATA_H */
