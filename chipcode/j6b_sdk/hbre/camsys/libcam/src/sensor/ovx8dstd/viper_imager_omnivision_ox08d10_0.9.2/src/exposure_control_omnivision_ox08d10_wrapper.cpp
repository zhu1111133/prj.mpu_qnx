//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "viper_imager_omnivision_ox08d10/exposure_control_omnivision_ox08d10_wrapper.h"

#include "viper_imager_omnivision_ox08d10/exposure_control_omnivision_ox08d10.hpp"
#include "viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10.hpp"

#include "viper_imager_common/exposure_control_base_wrapper_util.hpp"

#include "vfc/core/vfc_metaprog.hpp"

namespace
{

// as a fallback return a sensible exposure time in case the status code is ignored  by the caller
constexpr auto exposureTimeFallbackMain = vfc::CSI::si_second_f32_t{0.011F};
constexpr auto exposureTimeFallbackVs   = vfc::CSI::si_second_f32_t{0.00004F};

::viper_imager_omnivision_ox08d10_CRegister
convertRegisterFromCpp(const viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::CRegister& f_register)
{
    return {f_register.m_address, f_register.m_value};
}

::viper_imager_omnivision_ox08d10_CExposureResult convertExposureResultFromCpp(
    const viper_imager_omnivision_ox08d10::exposure::CExposureResult_OmnivisionOX08D10& f_exposureResult)
{
    // qacpp-2446: this is a C compatible struct which makes direct use of a float fundamental type necessary
    auto exposureResult                 = ::viper_imager_omnivision_ox08d10_CExposureResult{}; // PRQA S 2446
    exposureResult.m_numImagerRegisters = f_exposureResult.m_imagerRegisters.size();
    for (vfc::int32_t idx = 0; idx < f_exposureResult.m_imagerRegisters.size(); ++idx)
    {
        exposureResult.m_imagerRegisters[idx] = convertRegisterFromCpp(f_exposureResult.m_imagerRegisters[idx]);
    }
    exposureResult.m_status           = f_exposureResult.m_status;
    exposureResult.m_context          = static_cast<vfc::int32_t>(f_exposureResult.m_context);
    exposureResult.m_exposureTimeMain = f_exposureResult.m_exposureTimeMain.value();
    exposureResult.m_exposureTimeVs   = f_exposureResult.m_exposureTimeVs.value();
    return exposureResult;
}

viper_imager_omnivision_ox08d10::exposure::CExposureControlParams_OmnivisionOX08D10
convertExposureControlParamsToCpp(const ::viper_imager_omnivision_ox08d10_CExposureControlParams& f_params)
{
    auto params   = viper_imager_omnivision_ox08d10::exposure::CExposureControlParams_OmnivisionOX08D10{};
    params.m_base = viper_imager_common::exposure::convertExposureControlParamsToCpp(f_params.m_base);
    params.m_timeConstraintsMain =
        viper_imager_common::exposure::convertExposureControlParamsToCpp(f_params.m_timeConstraintsMain);
    params.m_timeConstraintsVs =
        viper_imager_common::exposure::convertExposureControlParamsToCpp(f_params.m_timeConstraintsVs);
    return params;
}

::viper_imager_omnivision_ox08d10_CExposureControlParams convertExposureControlParamsFromCpp(
    const viper_imager_omnivision_ox08d10::exposure::CExposureControlParams_OmnivisionOX08D10& f_params)
{
    // qacpp-2446: this is a C compatible struct which makes direct use of a float fundamental type necessary
    auto params   = ::viper_imager_omnivision_ox08d10_CExposureControlParams{}; // PRQA S 2446
    params.m_base = viper_imager_common::exposure::convertExposureControlParamsFromCpp(f_params.m_base);
    params.m_timeConstraintsMain =
        viper_imager_common::exposure::convertExposureControlParamsFromCpp(f_params.m_timeConstraintsMain);
    params.m_timeConstraintsVs =
        viper_imager_common::exposure::convertExposureControlParamsFromCpp(f_params.m_timeConstraintsVs);
    return params;
}

template <typename ImagerType>
bool decodeEmbeddedData(
    const uint8_t*                                             f_embeddedData_p,
    bool                                                       f_isHeaderData,
    int32_t                                                    f_embeddedDataHeight,
    int32_t                                                    f_embeddedDataMapSize,
    const viper_imager_omnivision_ox08d10_CEmbeddedDataFormat* f_embeddedDataFormat_p,
    uint8_t*                                                   f_decodedData_p)
{
    using viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10;
    if ((f_embeddedData_p == nullptr) || (f_embeddedDataFormat_p == nullptr) || (f_decodedData_p == nullptr))
    {
        return false;
    }

    const auto embeddedDataView = vfc::makeImageView<const vfc::uint8_t>(
        f_embeddedData_p, f_embeddedDataFormat_p->m_numBytesPerRow, f_embeddedDataHeight);

    const auto embeddedDataFormat =
        viper_imager_common::imager::convertEmbeddedDataFormatToCpp(*f_embeddedDataFormat_p);

    auto decodedDataView =
        vfc::TSpan<typename ImagerType::embedded_item_t>::from_pointer_and_size(f_decodedData_p, f_embeddedDataMapSize);
    if (f_isHeaderData)
    {
        const auto decoder = typename ImagerType::CEmbeddedHeaderDecoderOnDemand{embeddedDataView, embeddedDataFormat};
        if (!decoder.isEmbeddedDataSupported())
        {
            return false;
        }

        ImagerType::CEmbeddedHeaderDecoderCached::createDecodedData(
            embeddedDataView, embeddedDataFormat, decodedDataView);
    }
    else
    {
        ImagerType::CEmbeddedFooterDecoderCached::createDecodedData(
            embeddedDataView, embeddedDataFormat, decodedDataView);
    }
    return true;
}

viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::CConfigInit
convertConfigInitToCpp(const ::viper_imager_omnivision_ox08d10_CConfigInit& f_configInit)
{
    auto configInit            = viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::CConfigInit{};
    configInit.m_masterClockHz = vfc::CSI::si_hertz_f32_t{f_configInit.m_masterClockHz};
    configInit.m_exposureControlMode =
        static_cast<viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::EExposureControlMode>(
            f_configInit.m_exposureControlMode);
    configInit.m_virtualChannelMode =
        static_cast<viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::EVirtualChannelMode>(
            f_configInit.m_virtualChannelMode);
    configInit.m_registerDelayInGroupLaunch = f_configInit.m_registerDelayInGroupLaunch;
    configInit.m_pedestalHdr                = f_configInit.m_pedestalHdr;
    return configInit;
}
viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::CEmbeddedStatisticsFormat
convertEmbeddedStatisticsFormatToCpp(
    const ::viper_imager_omnivision_ox08d10_CEmbeddedStatisticsFormat& f_embeddedStatisticsFormat)
{
    auto embeddedStatisticsFormat =
        viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::CEmbeddedStatisticsFormat{};
    embeddedStatisticsFormat.m_bitOffset = f_embeddedStatisticsFormat.m_bitOffset;
    return embeddedStatisticsFormat;
}

template <typename ImagerType>
viper_imager_omnivision_ox08d10_CExposureResult viper_imager_omnivision_ox08d10_controlExposureEmbeddedHistogramHdr(
    const viper_imager_omnivision_ox08d10_CExposureControlParams* f_paramsContextA_p,
    const viper_imager_omnivision_ox08d10_CExposureControlParams* f_paramsContextB_p,
    const vfc::uint8_t*                                           f_decodedHeader_p,
    const vfc::uint8_t*                                           f_decodedFooter_p,
    const viper_imager_common_CHistogramView*                     f_histogramView_p,
    const vfc::float32_t                                          f_velocity_kph,
    const vfc::float32_t                                          f_yawRate_degps,
    const typename ImagerType::CConfigInit&                       f_configInit)
{
    using viper_imager_common::exposure::EExposureControlStatusBit;
    using viper_imager_omnivision_ox08d10::exposure::EExposureControlStatusBit_OmnivisionOX08D10;
    vfc::uint32_t status{0U};
    if (f_paramsContextA_p == nullptr)
    {
        status = viper_imager_common::exposure::setStatusBit(
            status, EExposureControlStatusBit::EXPOSURE_CONTROL_PARAMETERS_INVALID);
    }
    if (f_paramsContextB_p == nullptr)
    {
        status = viper_imager_common::exposure::setStatusBit(
            status, EExposureControlStatusBit::EXPOSURE_CONTROL_PARAMETERS_INVALID);
    }
    if (f_decodedHeader_p == nullptr)
    {
        status = viper_imager_common::exposure::setStatusBit(status, EExposureControlStatusBit::IMAGER_CONFIG_INVALID);
    }
    if (f_decodedFooter_p == nullptr)
    {
        status = viper_imager_common::exposure::setStatusBit(status, EExposureControlStatusBit::IMAGER_CONFIG_INVALID);
    }
    if (f_histogramView_p == nullptr)
    {
        status = viper_imager_common::exposure::setStatusBit(status, EExposureControlStatusBit::HISTOGRAM_INVALID);
    }
    if (status != 0U)
    {
        return viper_imager_omnivision_ox08d10_CExposureResult{
            status, 0, exposureTimeFallbackMain.value(), exposureTimeFallbackVs.value(), {}, 0};
    }

    const auto paramsA       = convertExposureControlParamsToCpp(*f_paramsContextA_p);
    const auto paramsB       = convertExposureControlParamsToCpp(*f_paramsContextB_p);
    auto       histogramView = viper_imager_common::exposure::convertHistogramViewToCpp(*f_histogramView_p);
    const auto velocity_kph  = vfc::CSI::si_kilometre_per_hour_f32_t{f_velocity_kph};
    const auto yawRate_degps = vfc::CSI::si_degree_per_second_f32_t{f_yawRate_degps};

    // setup imager
    const auto decodedDataView = vfc::TSpan<const vfc::uint8_t>::from_pointer_and_size(
        f_decodedHeader_p, ImagerType::CEmbeddedDataMapProperties::getEmbeddedHeaderMapSize());
    const auto embeddedHeaderHandler = typename ImagerType::CEmbeddedHeaderDecoderCached{decodedDataView};

    const auto imagerState = ImagerType::createState(f_configInit, embeddedHeaderHandler);
    const auto imager      = ImagerType{imagerState};

    if (histogramView.m_binEdges.begin() == nullptr)
    {
        histogramView.m_binEdges = vfc::as_span(imagerState.m_histogramBinEdges0);
    }

    const auto exposureResultCpp =
        viper_imager_omnivision_ox08d10::exposure::controlExposureHdrHistogram_OmnivisionOX08D10(
            paramsA, paramsB, imager, histogramView, velocity_kph, yawRate_degps);
    return convertExposureResultFromCpp(exposureResultCpp);
}

} // namespace

// qacpp-4143-C-Wrapper: declaration cannot be constexpr in order to be compatible with C
constexpr vfc::int32_t viper_imager_omnivision_ox08d10_IMAGE_WIDTH_MAX = // PRQA S 4143 # C-Wrapper
    viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::IMAGE_WIDTH_MAX;
constexpr vfc::int32_t viper_imager_omnivision_ox08d10_IMAGE_HEIGHT_MAX = // PRQA S 4143 # C-Wrapper
    viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::IMAGE_HEIGHT_MAX;
constexpr vfc::int32_t viper_imager_omnivision_ox08d10_HEADER_EMBEDDED_DATA_HEIGHT = // PRQA S 4143 # C-Wrapper
    viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::HEADER_EMBEDDED_DATA_HEIGHT;
constexpr vfc::int32_t viper_imager_omnivision_ox08d10_FOOTER_EMBEDDED_DATA_HEIGHT = // PRQA S 4143 # C-Wrapper
    viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::FOOTER_EMBEDDED_DATA_HEIGHT;
constexpr int32_t viper_imager_omnivision_ox08d10_FOOTER_EMBEDDED_STATISTICS_HEIGHT = // PRQA S 4143 # C-Wrapper
    viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::FOOTER_EMBEDDED_STATISTICS_HEIGHT;
constexpr vfc::int32_t viper_imager_omnivision_ox08d10_HDR_EMBEDDED_HISTOGRAM_NUM_BIN = // PRQA S 4143 # C-Wrapper
    viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0;
constexpr int32_t viper_imager_omnivision_ox08d10_HDR_EMBEDDED_HISTOGRAM_INDEX = // PRQA S 4143 # C-Wrapper
    viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::HDR_EMBEDDED_HISTOGRAM_INDEX;

VFC_STATIC_ASSERT(
    viper_imager_omnivision_ox08d10_NUM_ITEMS_DECODED_EMBEDDED_HEADER ==
    viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::CEmbeddedDataMapProperties::
        getEmbeddedHeaderMapSize());
VFC_STATIC_ASSERT(
    viper_imager_omnivision_ox08d10_NUM_ITEMS_DECODED_EMBEDDED_FOOTER ==
    viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::CEmbeddedDataMapProperties::
        getEmbeddedFooterMapSize());
VFC_STATIC_ASSERT(
    viper_imager_omnivision_ox08d10_NUM_ITEMS_DECODED_EMBEDDED_STATISTICS ==
    viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0);
VFC_STATIC_ASSERT(
    viper_imager_omnivision_ox08d10_EXPOSURE_CONTROL_NUM_REGISTERS_MAX ==
    viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_MAX);

viper_imager_omnivision_ox08d10_CExposureControlParams
viper_imager_omnivision_ox08d10_getDefaultExposureControlParams_ContextA(void)
{
    return convertExposureControlParamsFromCpp(
        viper_imager_omnivision_ox08d10::exposure::getDefaultExposureControlParams_OmnivisionOX08D10(
            viper_imager_omnivision_ox08d10::exposure::EContext::ContextA));
}

viper_imager_omnivision_ox08d10_CExposureControlParams
viper_imager_omnivision_ox08d10_getDefaultExposureControlParams_ContextB(void)
{
    return convertExposureControlParamsFromCpp(
        viper_imager_omnivision_ox08d10::exposure::getDefaultExposureControlParams_OmnivisionOX08D10(
            viper_imager_omnivision_ox08d10::exposure::EContext::ContextB));
}

int32_t viper_imager_omnivision_ox08d10_getNumItemsDecodedEmbeddedHeader(void)
{
    return viper_imager_omnivision_ox08d10_NUM_ITEMS_DECODED_EMBEDDED_HEADER;
}

int32_t viper_imager_omnivision_ox08d10_getNumItemsDecodedEmbeddedFooter(void)
{
    return viper_imager_omnivision_ox08d10_NUM_ITEMS_DECODED_EMBEDDED_FOOTER;
}

int32_t viper_imager_omnivision_ox08d10_getNumItemsDecodedEmbeddedStatistics(void)
{
    return viper_imager_omnivision_ox08d10_NUM_ITEMS_DECODED_EMBEDDED_STATISTICS;
}

int32_t viper_imager_omnivision_ox08d10_getNumRegistersMaxForI2cExposureControl(void)
{
    return viper_imager_omnivision_ox08d10_EXPOSURE_CONTROL_NUM_REGISTERS_MAX;
}

bool viper_imager_omnivision_ox08d10_decodeEmbeddedHeader(
    const uint8_t*                                             f_embeddedHeader_p,
    const viper_imager_omnivision_ox08d10_CEmbeddedDataFormat* f_embeddedDataFormat_p,
    uint8_t*                                                   f_decodedHeader_p)
{
    return decodeEmbeddedData<viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10>(
        f_embeddedHeader_p,
        true,
        viper_imager_omnivision_ox08d10_HEADER_EMBEDDED_DATA_HEIGHT,
        viper_imager_omnivision_ox08d10_NUM_ITEMS_DECODED_EMBEDDED_HEADER,
        f_embeddedDataFormat_p,
        f_decodedHeader_p);
}

bool viper_imager_omnivision_ox08d10_decodeEmbeddedFooter(
    const uint8_t*                                             f_embeddedFooter_p,
    const viper_imager_omnivision_ox08d10_CEmbeddedDataFormat* f_embeddedDataFormat_p,
    uint8_t*                                                   f_decodedFooter_p)
{
    return decodeEmbeddedData<viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10>(
        f_embeddedFooter_p,
        false,
        viper_imager_omnivision_ox08d10_FOOTER_EMBEDDED_DATA_HEIGHT,
        viper_imager_omnivision_ox08d10_NUM_ITEMS_DECODED_EMBEDDED_FOOTER,
        f_embeddedDataFormat_p,
        f_decodedFooter_p);
}

bool viper_imager_omnivision_ox08d10_decodeEmbeddedStatistics(
    const uint16_t*                                                  f_embeddedStatistics_p,
    const viper_imager_omnivision_ox08d10_CEmbeddedStatisticsFormat* f_embeddedStatisticsFormat_p,
    const int32_t                                                    f_histogramIndex,
    uint32_t*                                                        f_decodedEmbeddedHistogram_p)
{
    using viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10;
    if ((f_embeddedStatisticsFormat_p == nullptr) || (f_embeddedStatistics_p == nullptr) ||
        (f_decodedEmbeddedHistogram_p == nullptr))
    {
        return false;
    }
    const auto embeddedStatisticsView = vfc::makeImageView<const vfc::uint16_t>(
        f_embeddedStatistics_p,
        COmnivisionOX08D10::IMAGE_WIDTH_MAX,
        COmnivisionOX08D10::FOOTER_EMBEDDED_STATISTICS_HEIGHT);
    const int32_t numEmbeddedHistogramBins{
        (f_histogramIndex == 0) ? COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0
                                : COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK1_4};
    auto decodedEmbeddedHistogram =
        vfc::TSpan<vfc::uint32_t>::from_pointer_and_size(f_decodedEmbeddedHistogram_p, numEmbeddedHistogramBins);
    const auto embeddedStatisticsFormat = convertEmbeddedStatisticsFormatToCpp(*f_embeddedStatisticsFormat_p);
    return COmnivisionOX08D10::decodeEmbeddedStatistics(
        embeddedStatisticsView, embeddedStatisticsFormat, f_histogramIndex, decodedEmbeddedHistogram);
}

viper_imager_omnivision_ox08d10_CExposureResult viper_imager_omnivision_ox08d10_controlExposureEmbeddedHistogramHdr(
    const viper_imager_omnivision_ox08d10_CExposureControlParams* f_paramsContextA_p,
    const viper_imager_omnivision_ox08d10_CExposureControlParams* f_paramsContextB_p,
    const vfc::uint8_t*                                           f_decodedHeader_p,
    const vfc::uint8_t*                                           f_decodedFooter_p,
    const viper_imager_common_CHistogramView*                     f_histogramView_p,
    const vfc::float32_t                                          f_velocity_kph,
    const vfc::float32_t                                          f_yawRate_degps,
    const viper_imager_omnivision_ox08d10_CConfigInit*            f_configInit_p)
{
    if (f_configInit_p == nullptr)
    {
        const auto status = viper_imager_common::exposure::setStatusBit(
            0U, viper_imager_common::exposure::EExposureControlStatusBit::IMAGER_CONFIG_INVALID);
        return {status, 0, exposureTimeFallbackMain.value(), exposureTimeFallbackVs.value(), {}, 0};
    }
    const auto configInitCpp  = convertConfigInitToCpp(*f_configInit_p);
    const auto exposureResult = viper_imager_omnivision_ox08d10_controlExposureEmbeddedHistogramHdr<
        viper_imager_omnivision_ox08d10::imager::COmnivisionOX08D10>(
        f_paramsContextA_p,
        f_paramsContextB_p,
        f_decodedHeader_p,
        f_decodedFooter_p,
        f_histogramView_p,
        f_velocity_kph,
        f_yawRate_degps,
        configInitCpp);
    return exposureResult;
}
