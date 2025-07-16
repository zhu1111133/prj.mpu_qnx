#ifndef SENSOR_COMMON_CUSTOMDATA_H
#define SENSOR_COMMON_CUSTOMDATA_H

#define SENSOR_INIT_ERROR_MAX 50
#define SENSOR_ERROR_MAX 50

typedef int32_t SensorErr;
typedef int32_t SensorInitPhaseErrInfo;

typedef struct {
    int32_t sensor_temperature;
    int32_t sensor2_temperature;
    /*OV: voltage[0]:dvdd_voltage   voltage[1]:dovdd_voltage   voltage[2]:avdd_voltage*/
    /*SONY: voltage[0]:vddh_voltage   voltage[1]:vddm_voltage   voltage[2]:vddl_voltage*/
    float voltage[3];
    int32_t reserved[16];
}SensorAnalogData;

/** @brief Parameter type used for GetErrorInformation() */
typedef struct {
    /** hold Sensor error */
    SensorErr SensError[SENSOR_ERROR_MAX];
    /* hold Sensor analog data*/
    SensorAnalogData AnalogData;
    SensorInitPhaseErrInfo InitPhaseErrInfo[SENSOR_INIT_ERROR_MAX];
    int32_t reserved[16];
} SensorErrorInfo;


#endif /* end of SENSOR_COMMON_CUSTOMDATA_H */
