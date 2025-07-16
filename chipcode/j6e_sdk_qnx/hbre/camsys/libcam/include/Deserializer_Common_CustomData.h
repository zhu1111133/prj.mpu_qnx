#ifndef DESERIALIZER_COMMON_CUSTOMDATA_H
#define DESERIALIZER_COMMON_CUSTOMDATA_H

/** Maximum number of supported links */
#define DESERIALIZER_MAX_NUM_LINK                 4U
/** Maximum number of supported video pipelines */
#define DESERIALIZER_NUM_VIDEO_PIPELINES          4U
/** Maximum number of Deserializer Failure */
#define DESERIALIZER_GOBAL_FAILURE_MAX            50
/** Maximum number of Deserializer Links Failure */
#define DESERIALIZER_LINK_FAILURE_MAX             20
/** Maximum number of Deserializer Pipes Failure */
#define DESERIALIZER_PIPE_FAILURE_MAX             20
/** Maximum number of Deserializer Init Phase Failure */
#define DESERIALIZER_INIT_FAILURE_MAX             50

typedef int32_t GlobalFailureTypeDeserializer;
typedef int32_t PipelineFailureTypeDeserializer;
typedef int32_t LinkFailureTypeDeserializer;
typedef int32_t InitPhaseFailureTypeDeserializer;


/** @brief Parameter type used for GetErrorInformation() */
typedef struct {
    /** hold global failure types */
    GlobalFailureTypeDeserializer globalFailureType[DESERIALIZER_GOBAL_FAILURE_MAX];

    /** Output param, hold pipeline failure types */
    PipelineFailureTypeDeserializer pipelineFailureType[DESERIALIZER_NUM_VIDEO_PIPELINES][DESERIALIZER_PIPE_FAILURE_MAX];

    /** Output param, hold link failure types */
    LinkFailureTypeDeserializer linkFailureType[DESERIALIZER_MAX_NUM_LINK][DESERIALIZER_LINK_FAILURE_MAX];

    /** Output param, hold deserializer Initialization phase **/
    InitPhaseFailureTypeDeserializer InitPhaseFailureType[DESERIALIZER_INIT_FAILURE_MAX];
} ErrorStatusDeserializer;

#endif /* end of DESERIALIZER_COMMON_CUSTOMDATA_H */
