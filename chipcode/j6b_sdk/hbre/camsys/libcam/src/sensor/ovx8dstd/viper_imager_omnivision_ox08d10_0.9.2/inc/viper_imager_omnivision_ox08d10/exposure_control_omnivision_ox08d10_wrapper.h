//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

// C wrapper of C++ interface

#ifndef EXPOSURE_CONTROL_OMNIVISION_OX08D10_WRAPPER_H_INCLUDED
#define EXPOSURE_CONTROL_OMNIVISION_OX08D10_WRAPPER_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

#include "viper_imager_common/exposure_control_base_wrapper.h"

#include <stdbool.h>
#include <stdint.h>

    // exposure control parameterization

    typedef struct
    {
        viper_imager_common_CExposureControlParamsBase            m_base;
        viper_imager_common_CExposureControlParamsTimeConstraints m_timeConstraintsMain;
        viper_imager_common_CExposureControlParamsTimeConstraints m_timeConstraintsVs;
    } viper_imager_omnivision_ox08d10_CExposureControlParams;

    viper_imager_omnivision_ox08d10_CExposureControlParams
    viper_imager_omnivision_ox08d10_getDefaultExposureControlParams_ContextA(void);
    viper_imager_omnivision_ox08d10_CExposureControlParams
    viper_imager_omnivision_ox08d10_getDefaultExposureControlParams_ContextB(void);

    // imager parameterization

    typedef struct
    {
        float   m_masterClockHz;
        int32_t m_exposureControlMode;
        int32_t m_virtualChannelMode;
        int32_t m_registerDelayInGroupLaunch;
        int32_t m_pedestalHdr;
    } viper_imager_omnivision_ox08d10_CConfigInit;

    typedef struct
    {
        uint32_t m_bitOffset;
    } viper_imager_omnivision_ox08d10_CEmbeddedStatisticsFormat;

    // embedded data decoding
    typedef viper_imager_common_CEmbeddedDataFormat viper_imager_omnivision_ox08d10_CEmbeddedDataFormat;

    extern const int32_t viper_imager_omnivision_ox08d10_IMAGE_WIDTH_MAX;
    extern const int32_t viper_imager_omnivision_ox08d10_IMAGE_HEIGHT_MAX;
    extern const int32_t viper_imager_omnivision_ox08d10_HEADER_EMBEDDED_DATA_HEIGHT;
    extern const int32_t viper_imager_omnivision_ox08d10_FOOTER_EMBEDDED_DATA_HEIGHT;
    extern const int32_t viper_imager_omnivision_ox08d10_FOOTER_EMBEDDED_STATISTICS_HEIGHT;
    extern const int32_t viper_imager_omnivision_ox08d10_HDR_EMBEDDED_HISTOGRAM_NUM_BIN;
    extern const int32_t viper_imager_omnivision_ox08d10_HDR_EMBEDDED_HISTOGRAM_INDEX;

    enum
    {
        viper_imager_omnivision_ox08d10_NUM_ITEMS_DECODED_EMBEDDED_HEADER     = 845,
        viper_imager_omnivision_ox08d10_NUM_ITEMS_DECODED_EMBEDDED_FOOTER     = 0,
        viper_imager_omnivision_ox08d10_NUM_ITEMS_DECODED_EMBEDDED_STATISTICS = 256,
        viper_imager_omnivision_ox08d10_EXPOSURE_CONTROL_NUM_REGISTERS_MAX    = 12,
    };

    int32_t viper_imager_omnivision_ox08d10_getNumItemsDecodedEmbeddedHeader(void);
    int32_t viper_imager_omnivision_ox08d10_getNumItemsDecodedEmbeddedFooter(void);
    int32_t viper_imager_omnivision_ox08d10_getNumItemsDecodedEmbeddedStatistics(void);
    int32_t viper_imager_omnivision_ox08d10_getNumRegistersMaxForI2cExposureControl(void);

    bool viper_imager_omnivision_ox08d10_decodeEmbeddedHeader(
        const uint8_t*                                             f_embeddedHeader_p,
        const viper_imager_omnivision_ox08d10_CEmbeddedDataFormat* f_embeddedDataFormat_p,
        uint8_t*                                                   f_decodedHeader_p);

    bool viper_imager_omnivision_ox08d10_decodeEmbeddedFooter(
        const uint8_t*                                             f_embeddedFooter_p,
        const viper_imager_omnivision_ox08d10_CEmbeddedDataFormat* f_embeddedDataFormat_p,
        uint8_t*                                                   f_decodedFooter_p);

    bool viper_imager_omnivision_ox08d10_decodeEmbeddedStatistics(
        const uint16_t*                                                  f_embeddedStatistics_p,
        const viper_imager_omnivision_ox08d10_CEmbeddedStatisticsFormat* f_embeddedStatisticsFormat,
        const int32_t                                                    f_histogramIndex,
        uint32_t*                                                        f_decodedEmbeddedHistogram_p);

    // exposure control
    typedef struct
    {
        uint16_t m_address;
        uint8_t  m_value;
    } viper_imager_omnivision_ox08d10_CRegister;
    typedef struct
    {
        uint32_t m_status;
        int32_t  m_context;
        float    m_exposureTimeMain;
        float    m_exposureTimeVs;
        viper_imager_omnivision_ox08d10_CRegister
                m_imagerRegisters[viper_imager_omnivision_ox08d10_EXPOSURE_CONTROL_NUM_REGISTERS_MAX];
        int32_t m_numImagerRegisters;
    } viper_imager_omnivision_ox08d10_CExposureResult;

    viper_imager_omnivision_ox08d10_CExposureResult viper_imager_omnivision_ox08d10_controlExposureEmbeddedHistogramHdr(
        const viper_imager_omnivision_ox08d10_CExposureControlParams* f_paramsContextA_p,
        const viper_imager_omnivision_ox08d10_CExposureControlParams* f_paramsContextB_p,
        const uint8_t*                                                f_decodedHeader_p,
        const uint8_t*                                                f_decodedFooter_p,
        const viper_imager_common_CHistogramView*                     f_histogramView_p,
        const float                                                   f_velocity_kph,
        const float                                                   f_yawRate_degps,
        const viper_imager_omnivision_ox08d10_CConfigInit*            f_configInit);

#ifdef __cplusplus
}
#endif

#endif
