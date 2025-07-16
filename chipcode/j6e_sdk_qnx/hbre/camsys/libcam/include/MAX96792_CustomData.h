#ifndef MAX96792_CUSTOMDATA_H
#define MAX96792_CUSTOMDATA_H

#include "Deserializer_Common_CustomData.h"

/** @brief enumerations of deserializer Global Failure types GMSL non-link based global errors*/
typedef enum {
    MAX96792_GLOBAL_ERROR_INVALID,      /*!< Invalid global error */
    MAX96792_GLOBAL_ERR,                /*!< ERRB */
    MAX96792_GLOBAL_CMU_UNLOCK_ERR,     /*!< Clock Multiplier Unlocked error */
    MAX96792_GLOBAL_CSIDPLL0_UNLOCK,         /*!< CSIPLL0 UNLOCK*/
    MAX96792_GLOBAL_CSIDPLL1_UNLOCK,         /*!< CSIPLL1 UNLOCK*/
    MAX96792_GLOBAL_CSIDPLL2_UNLOCK,         /*!< CSIPLL2 UNLOCK*/
    MAX96792_GLOBAL_CSIDPLL3_UNLOCK,         /*!< CSIPLL3 UNLOCK*/
    MAX96792_GLOBAL_FRAME_SYNC,         /*!< Frame Sync error */
    MAX96792_GLOBAL_REMOTE_SIDE,        /*!< Remote Side error */
    MAX96792_GLOBAL_VID_PRBS,           /*!< Video PRBS error */
    MAX96792_GLOBAL_VID_LINE_CRC,       /*!< Video Line CRC error */
    MAX96792_GLOBAL_MEM_ECC1,           /*!< Memory ECC single bit error */
    MAX96792_GLOBAL_MEM_ECC2,           /*!< Memory ECC double bit error */
    MAX96792_GLOBAL_FSYNC_SYNC_LOSS,    /*!< FSYNC sync loss error */
    MAX96792_GLOBAL_FSYNC_STATUS,       /*!< FSYNC status */
    MAX96792_GLOBAL_VREG_OV_STATUS,   /*!< VREG OV FLAG */
    MAX96792_GLOBAL_VTERM_OV_FLAG,      /*!< VTERM OV FLAG*/
    MAX96792_GLOBAL_VDD18_OV_FLAG,      /*!< VDD18 OV FLAG*/
    MAX96792_GLOBAL_VDD_OV_FLAG,      /*!< VDD OV FLAG */
    MAX96792_GLOBAL_VDDBAD_INT_FLAG,         /*!< VDDBAD INT FLAG*/
    MAX96792_GLOBAL_PORZ_INT_FLAG,           /*!< PORZ INT FLAG */
    MAX96792_GLOBAL_VDDCMP_INT_FLAG,           /*!< VDDCMP INT FLAG*/
    MAX96792_GLOBAL_I2C_COMMS_ERROR,    /*!< Max96724 I2C Communication failed*/
    MAX96792_GLOBAL_I2C_CRC_ERROR,    /*!< Max96724 I2C CRC verify failed*/
    MAX96792_GLOBAL_CFG_REG_CRC_ERROR,  /*Configuration register CRC Error*/
   /*!< number of global failure errors */
    MAX96792_MAX_GLOBAL_FAILURE_TYPES = DESERIALIZER_GOBAL_FAILURE_MAX
} GlobalFailureTypeMAX96792;

/** @brief enumerations of deserializer Link Failure types */
typedef enum {
    /* DO NOT re-order w/o checking */
    MAX96792_GMSL_LINK_ERROR_INVALID,           /*!< Invalid GMSL2 Link error */

    /* GMSL2 link based errors (cnt:7) */
    MAX96792_GMSL2_LINK_UNLOCK_ERR,             /*!< GMSL2 Link Unlock error */
    MAX96792_GMSL2_LINK_DEC_ERR,                /*!< GMSL2 Decoder error */
    MAX96792_GMSL2_LINK_IDLE_ERR,               /*!< GMSL2 Link Idle error */
    MAX96792_GMSL2_LINK_EOM_ERR,                /*!< GMSL2 Link EOM error */
    MAX96792_GMSL2_LINK_ARQ_RETRANS_ERR,        /*!< GMSL2 Link ARQ Retransmission error */
    MAX96792_GMSL2_LINK_MAX_RETRANS_ERR,        /*!< GMSL2 Link Max Retransmission error */
    MAX96792_GMSL2_LINK_VIDEO_PXL_CRC_ERR,      /*!< GMSL2 Video Pixel CRC error */
    MAX96792_GMSL2_LINK_LINE_FAULT,             /*!< GMSL2 Link Line Fault*/
   /*!< number of link based errors */
    MAX96792_MAX_LINK_BASED_FAILURE_TYPES = DESERIALIZER_LINK_FAILURE_MAX
} LinkFailureTypeMAX96792;

/** @brief enumerations of deserializer Line Failure types */
typedef enum {
    MAX96792_PIPELINE_ERROR_INVALID,            /*!< Invalid pipeline error */

    /* GMSL pipeline based errors (cnt:6) */
    MAX96792_PIPELINE_LMO_OVERFLOW_ERR,         /*!< Line Memory Overflow Error */
    MAX96792_PIPELINE_CMD_OVERFLOW_ERR,         /*!< Command Overflow Error */
    MAX96792_PIPELINE_MEM_ERR,                  /*!< Memory Error */
    MAX96792_PIPELINE_VID_SEQ_ERR,              /*!< Video Pipeline Sequence Error */
    MAX96792_PIPELINE_LCRC_ERR,                 /*!< Video line CRC Error */
    MAX96792_PIPELINE_SEQ_ERR,                  /*!< Video Rx Error */
    /*!< number of pipeline errors */
    MAX96792_MAX_PIPELINE_FAILURE_TYPES = DESERIALIZER_PIPE_FAILURE_MAX
} PipelineFailureTypeMAX96792;

/** @brief enumerations of deserializer Initialization phase Failure types */
typedef enum {
    MAX96792_INIT_ERROR_INVALID,            /*!< Invalid Initialization phase error */

    MAX96792_LOCK_PIN_OPEN_DETECT_ERR,         /*!< Lock pin open detect error */
    MAX96792_ERRB_PIN_OPEN_DETECT_ERR,         /*!< ERRB pin open detect error */
    MAX96792_SIOA_ERR_PIN_OPEN_DETECT_ERR,     /*!< SIOA ERR pin open detect error */
    MAX96792_SIOB_ERR_PIN_OPEN_DETECT_ERR,     /*!< SIOB ERR pin open detect error */
    MAX96792_SIOC_ERR_PIN_OPEN_DETECT_ERR,     /*!< SIOC ERR pin open detect error */
    MAX96792_SIOD_ERR_PIN_OPEN_DETECT_ERR,     /*!< SIOD ERR pin open detect error */

    MAX96792_VREG_OV_STATUS,   /*!< VTERM latched low and less than 1v */
    MAX96792_VTERM_OV_FLAG,      /*!< VDD_sw Over Voltage flag */
    MAX96792_VDD18_OV_FLAG,      /*!< VDD_sw Over Under Voltage flag */
    MAX96792_VDD_OV_FLAG,      /*!< VDD Bad */
    MAX96792_VDDBAD_INT_FLAG,         /*!< CMP Status */
    MAX96792_PORZ_INT_FLAG,           /*!< VTERM Under Voltage */
    MAX96792_VDDCMP_INT_FLAG,           /*!< VTERM Over Voltage */
    MAX96792_EFUSE_CRC,          /*!< Efuse CRC error */
    MAX96792_LBIST_ERROR,        /*Logic BIST Error*/
    MAX96792_MBIST_ERROR,        /*Memory BIST Error*/
    MAX96792_CFG_REG_CRC_ERROR,  /*Configuration register CRC Error*/
    MAX96792_MEM_ECC_ERROR,      /*Memory BIST Error*/

    MAX96792_GMSL2_LINKA_DEC_ERR,                /*!< GMSL2 LINKA Decoder error */
    MAX96792_GMSL2_LINKB_DEC_ERR,                /*!< GMSL2 LINKB Decoder error */

    MAX96792_GMSL2_LINKA_IDLE_ERR,               /*!< GMSL2 LINKA Idle error */
    MAX96792_GMSL2_LINKB_IDLE_ERR,               /*!< GMSL2 LINKB Idle error */

    MAX96792_GMSL2_LINKA_ARQ_RETRANS_ERR,        /*!< GMSL2 Link A ARQ Retransmission error */
    MAX96792_GMSL2_LINKA_MAX_RETRANS_ERR,        /*!< GMSL2 Link A Max Retransmission error */

    MAX96792_GMSL2_LINKB_ARQ_RETRANS_ERR,        /*!< GMSL2 Link B ARQ Retransmission error */
    MAX96792_GMSL2_LINKB_MAX_RETRANS_ERR,        /*!< GMSL2 Link B Max Retransmission error */

    MAX96792_FSYNC_PIN_OPEN_DETECT_ERR,          /*!< Fsync pin open detect error */
    /*!< number of Initialization phase errors */
    MAX96792_MAX_INIT_FAILURE_TYPES = DESERIALIZER_INIT_FAILURE_MAX
} InitPhaseFailureTypeMAX96792;

#endif /* end of MAX96792_CUSTOMDATA_H */
