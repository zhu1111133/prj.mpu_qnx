#ifndef SERIALIZER_COMMON_CUSTOMDATA_H
#define SERIALIZER_COMMON_CUSTOMDATA_H

/** Maximum number of Deserializer Failure */
#define SERIALIZER_MAX_ERROR_TYPE            50
/** Maximum number of Deserializer Init Phase Failure */
#define SERIALIZER_MAX_INIT_FAILURE_TYPES    25

typedef int32_t SerializerInitPhaseFailureType;

typedef int32_t SerializerSMErrIndex;

typedef struct {
    int32_t junction_temperature;
}SerializerAnalogData;

/** @brief Parameter type used for GetErrorInformation() */
typedef struct {
    SerializerInitPhaseFailureType SerInitErr[SERIALIZER_MAX_INIT_FAILURE_TYPES];
    /** hold Serializer error index */
    SerializerSMErrIndex SerErrIndex[SERIALIZER_MAX_ERROR_TYPE];
    /* hold serializer analog data*/
    SerializerAnalogData AnalogData;
    int32_t reserved[16];
} SerializerErrorInfo;

#endif /* end of SERIALIZER_COMMON_CUSTOMDATA_H */
