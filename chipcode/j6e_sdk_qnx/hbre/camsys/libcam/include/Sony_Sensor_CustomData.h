#ifndef SONY_SONY_SENSOR_CUSTOMDATA_H
#define SONY_SONY_SENSOR_CUSTOMDATA_H

#include "Sensor_Common_CustomData.h"

/** @brief enumerations of Sensor Initialization phase Failure types */
typedef enum {
    SONY_SENSOR_INIT_ERROR_INVALID,                 /*!< Invalid Initialization phase error */
    SONY_SENSOR_INIT_OTP_CRC_ERR,                        /*!< OTP CRC error */
    SONY_SENSOR_INIT_ROM_ECC_ERR,                        /*!< ROM CRC error */
    SONY_SENSOR_INIT_LBIST_ERR,                          /*!< Logic BIST error */
    SONY_SENSOR_INIT_MBIST_ERR,                          /*!< Memroy BIST error */
    SONY_SENSOR_INIT_CLOCK_MONITOR_ERROR,                /*!< CLOCK MONITOR ERROR */
    SONY_SENSOR_INIT_SEQUENCE_MONITOR_ERROR,             /*!< Sequence monitor error */
    SONY_SENSOR_INIT_SYNC_MONITOR_ERROR,                  /*!< Sync Monitor */
    SONY_SENSOR_INIT_TEMPERATURE_ERROR,                   /*!< Dual Temperature Sensor error */
    SONY_SENSOR_INIT_DUAL_LOCK_STEP_ERROR,                /*!< Dual lock step error */
    SONY_SENSOR_INIT_SRAM_ECC_ERROR,                      /*!< SRAM CRC ECC */
    SONY_SENSOR_INIT_REGISTER_MONITOR_ERROR,              /*!< Register Monitor ERROR */
    SONY_SENSOR_INIT_INTERNAL_BUS_MONITOR_ERROR,          /*!< Internal Bus ERROR */
    SONY_SENSOR_INIT_POWER_MONITOR_ERROR,                 /*!< Power Monitor ERROR  */
    SONY_SENSOR_INIT_WATCHDOG_TIMER_ERROR,                /*!< WatchDog timer ERROR */
    SONY_SENSOR_INIT_FLASH_CHECK_ERROR,                   /*!< Flash check ERROR */
    SONY_SENSOR_INIT_CTRL_FLOW_ERROR,                     /*!< Ctrl Flow ERROR */
    SONY_SENSOR_INIT_DMAC_MONITOR_ERROR,                  /*!< DMAC Monitor ERROR */
    SONY_SENSOR_INIT_MEMORY_PROTECTION_ERROR,             /*!< Memory Protection ERROR*/
    SONY_SENSOR_INIT_DATA_RANGE_ERROR,                    /*!< Data Range ERROR*/

    /*!< number of Initialization phase errors */
    SONY_SENSOR_MAX_INIT_FAILURE_TYPES = SENSOR_INIT_ERROR_MAX
} SonySensorInitPhaseErrInfo;

/**
 * @brief Safety mechanism type for Sensor.
 */
typedef enum {

    /* Invalid SM */
    SONY_SENSOR_ERROR_INVALID,
    /*Fault ASSERT*/
    SONY_SENSOR_ERROR,
    /*Sensor CLOCK MONITOR ERROR */
    SONY_SENSOR_CLOCK_MONITOR_ERROR,
    /*SENSOR SEQUENCE MONITOR ERROR */
    SONY_SENSOR_SEQUENCE_MONITOR_ERROR,
    /*SENSOR SYNC MONITOR ERROR*/
    SONY_SENSOR_SYNC_MONITOR_ERROR,
    /*SENSOR TEMPERATURE ERROR*/
    SONY_SENSOR_TEMPERATURE_ERROR,
    /*SENSOR SRAM CRC ERROR*/
    SONY_SENSOR_SRAM_ECC_ERROR,
    /*SENSOR ROM ECC ERROR*/
    SONY_SENSOR_ROM_ECC_ERROR,
    /*!< SENSOR Analog BIST error */
    SONY_SENSOR_ABIST_ERR,
    /*SENSOR DATA PATH TEST ERROR*/
    SONY_SENSOR_DATA_PATH_TEST_ERROR,
    /*SENSOR REGISTER MONITOR ERROR*/
    SONY_SENSOR_REGISTER_MONITOR_ERROR,
    /*SENSOR DUAL LOCK STEP*/
    SONY_SENSOR_DUAL_LOCK_STEP_ERROR,
    /*sesnro internal bus monitor error*/
    SONY_SENSOR_INTERNAL_BUS_MONITOR_ERROR,
    /*Sensor ROW COLUM ID check error*/
    SONY_SENSOR_ROW_COLUM_ID_CHECK_ERROR,
    /*Sensor Power monitor error*/
    SONY_SENSOR_POWER_MONITOR_ERROR,
    /*Sensor watch dog timer error*/
    SONY_SENSOR_WATCHDOG_TIMER_ERROR,
    /*Sensor Flash check error*/
    SONY_SENSOR_FLASH_CHECK_ERROR,
    /*Sensor Control flow error*/
    SONY_SENSOR_CTRL_FLOW_ERROR,
    /*Sensor DMAC Monitor error*/
    SONY_SENSOR_DMAC_MONITOR_ERROR,
    /*Sensor Power Switch monitor error*/
    SONY_SENSOR_POWER_SWITCH_MONITOR_ERROR,
    /*Sensor CCC Peeling check error*/
    SONY_SENSOR_CCC_PEELING_CHECK_ERROR,
    /*Sensor Memory protection error*/
    SONY_SENSOR_MEMORY_PROTECTION_ERROR,
    /*Sensor Application lock ERROR*/
    SONY_SENSOR_APPLICATION_LOCK_ERROR,
    /*Sensor data range error*/
    SONY_SENSOR_DATA_RANGE_ERROR,
    /*Sensor Fsync monitor ERROR*/
    SONY_SENSOR_FSYNC_MONITOR_ERROR,
    /*Sensor I2C NACK ERROR*/
    SONY_SENSOR_I2C_NACK_ERROR,
    /*Sensor I2C CRC ERROR*/
    SONY_SENSOR_I2C_CRC_ERROR,
    /* Max Sensor Error number */
    SONY_SENSOR_LIST_MAX_NUM = SENSOR_ERROR_MAX
} SonySensorErr;

typedef enum {
    SM_STATE_1E4C,
    SM_STATE_1E4D,
    SM_STATE_1E4E,
    SM_STATE_1E4F,
    SM_STATE_1E50,
    SM_STATE_1E51,
    SM_STATE_MAX
} SmStateRegList_e;

typedef enum {
    /* errinfo */
    E61,
    E62,
    E63,
    E64,
    E65,
    E66,
    /* voltage */
    E89,
    E90,
    E91,
    E92,
    E93,
    E94,
    /* temperature */
    E53,
    E54,
    E55,
    E56,
    EID_MAX
} EmbIDList_e;


#endif /* end of SONY_SONY_SENSOR_CUSTOMDATA_H */
