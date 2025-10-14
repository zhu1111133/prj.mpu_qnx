//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "viper_imager_omnivision_ox08d10/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/imager_state.hpp"
#include "viper_imager_omnivision_ox08d10/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/init_setting.h"

namespace viper_imager_omnivision_ox08d10
{
namespace imager
{
namespace ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff
{
namespace
{

VFC_STATIC_ASSERT(
    ACTIVE_IMAGE_HEIGHT ==
    viper_imager_omnivision_ox08d10_ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff_ACTIVE_IMAGE_HEIGHT);
VFC_STATIC_ASSERT(
    ACTIVE_IMAGE_WIDTH ==
    viper_imager_omnivision_ox08d10_ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff_ACTIVE_IMAGE_WIDTH);
VFC_STATIC_ASSERT(
    HEADER_HEIGHT ==
    viper_imager_omnivision_ox08d10_ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff_HEADER_HEIGHT);
VFC_STATIC_ASSERT(
    FOOTER_HEIGHT ==
    viper_imager_omnivision_ox08d10_ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff_FOOTER_HEIGHT);

// helper function to construct TFixedVector with an initializer list (newer versions of vfc offer this as a
// constructor, but as this lib is intended to be used in various projects it should be comptabile with older versions)
template <typename T, vfc::int32_t N>
vfc::TFixedVector<T, N> createFixedVector(std::initializer_list<T> f_list)
{
    auto vector = vfc::TFixedVector<T, N>{};
    for (const auto& value : f_list)
    {
        vector.push_back(value);
    }
    return vector;
}

const auto compandingPwlLinear = createFixedVector<vfc::uint32_t, COmnivisionOX08D10::CCompandingPwl::CAPACITY>(
    {256U,     768U,     1792U,    3840U,    7936U,    12032U,   16128U,   20224U,    24320U,   32512U,   40704U,
     48896U,   65280U,   81664U,   98048U,   130816U,  196352U,  261888U,  524032U,   786176U,  1048320U, 1572608U,
     2096896U, 3145472U, 4194048U, 5242624U, 6291200U, 7339776U, 8388352U, 12582656U, 16776960U});

const auto compandingPwlCompanded = createFixedVector<vfc::uint32_t, COmnivisionOX08D10::CCompandingPwl::CAPACITY>(
    {256U,  320U,  384U,  448U,  512U,  576U,  640U,  704U,  768U,  832U,  896U,  960U,  1088U, 1152U, 1216U, 1344U,
     1472U, 1600U, 1856U, 2112U, 2368U, 2624U, 2880U, 3136U, 3392U, 3520U, 3648U, 3776U, 3840U, 3968U, 4095U});

const COmnivisionOX08D10::CHistogramEdgesBlock0 histogramBinEdgesHdr256{
    {0U,        64U,       128U,      192U,      256U,      320U,      384U,      448U,      512U,      576U,
     640U,      704U,      768U,      832U,      896U,      960U,      1024U,     1088U,     1152U,     1216U,
     1280U,     1344U,     1408U,     1472U,     1536U,     1600U,     1664U,     1728U,     1792U,     1856U,
     1920U,     1984U,     2048U,     2112U,     2176U,     2240U,     2304U,     2368U,     2432U,     2496U,
     2560U,     2624U,     2688U,     2752U,     2816U,     2880U,     2944U,     3008U,     3072U,     3136U,
     3200U,     3264U,     3328U,     3392U,     3456U,     3520U,     3584U,     3648U,     3712U,     3776U,
     3840U,     3904U,     3968U,     4032U,     4096U,     6080U,     8064U,     10048U,    12032U,    14016U,
     16000U,    17984U,    19968U,    21952U,    23936U,    25920U,    27904U,    29888U,    31872U,    33856U,
     35840U,    37824U,    39808U,    41792U,    43776U,    45760U,    47744U,    49728U,    51712U,    53696U,
     55680U,    57664U,    59648U,    61632U,    63616U,    65600U,    67584U,    69568U,    71552U,    73536U,
     75520U,    77504U,    79488U,    81472U,    83456U,    85440U,    87424U,    89408U,    91392U,    93376U,
     95360U,    97344U,    99328U,    101312U,   103296U,   105280U,   107264U,   109248U,   111232U,   113216U,
     115200U,   117184U,   119168U,   121152U,   123136U,   125120U,   127104U,   129088U,   131072U,   261120U,
     391168U,   521216U,   651264U,   781312U,   911360U,   1041408U,  1171456U,  1301504U,  1431552U,  1561600U,
     1691648U,  1821696U,  1951744U,  2081792U,  2211840U,  2341888U,  2471936U,  2601984U,  2732032U,  2862080U,
     2992128U,  3122176U,  3252224U,  3382272U,  3512320U,  3642368U,  3772416U,  3902464U,  4032512U,  4162560U,
     4292608U,  4422656U,  4552704U,  4682752U,  4812800U,  4942848U,  5072896U,  5202944U,  5332992U,  5463040U,
     5593088U,  5723136U,  5853184U,  5983232U,  6113280U,  6243328U,  6373376U,  6503424U,  6633472U,  6763520U,
     6893568U,  7023616U,  7153664U,  7283712U,  7413760U,  7543808U,  7673856U,  7803904U,  7933952U,  8064000U,
     8194048U,  8324096U,  8454144U,  8584192U,  8714240U,  8844288U,  8974336U,  9104384U,  9234432U,  9364480U,
     9494528U,  9624576U,  9754624U,  9884672U,  10014720U, 10144768U, 10274816U, 10404864U, 10534912U, 10664960U,
     10795008U, 10925056U, 11055104U, 11185152U, 11315200U, 11445248U, 11575296U, 11705344U, 11835392U, 11965440U,
     12095488U, 12225536U, 12355584U, 12485632U, 12615680U, 12745728U, 12875776U, 13005824U, 13135872U, 13265920U,
     13395968U, 13526016U, 13656064U, 13786112U, 13916160U, 14046208U, 14176256U, 14306304U, 14436352U, 14566400U,
     14696448U, 14826496U, 14956544U, 15086592U, 15216640U, 15346688U, 15476736U, 15606784U, 15736832U, 15866880U,
     15996928U, 16126976U, 16257024U, 16387072U, 16517120U, 16647168U, 16777216U}};
const COmnivisionOX08D10::CHistogramEdgesBlock1_4 histogramBinEdgesHdr64{
    {0U,        256U,      512U,      768U,      1024U,     1280U,     1536U,     1792U,     2048U,     2304U,
     2560U,     2816U,     3072U,     3328U,     3584U,     3840U,     4096U,     12032U,    19968U,    27904U,
     35840U,    43776U,    51712U,    59648U,    67584U,    75520U,    83456U,    91392U,    99328U,    107264U,
     115200U,   123136U,   131072U,   651264U,   1171456U,  1691648U,  2211840U,  2732032U,  3252224U,  3772416U,
     4292608U,  4812800U,  5332992U,  5853184U,  6373376U,  6893568U,  7413760U,  7933952U,  8454144U,  8974336U,
     9494528U,  10014720U, 10534912U, 11055104U, 11575296U, 12095488U, 12615680U, 13135872U, 13656064U, 14176256U,
     14696448U, 15216640U, 15736832U, 16257024U, 16777216U}};
const COmnivisionOX08D10::CHistogramEdgesBlock1_4 histogramBinEdgesLdr{
    {0U,   16U,  32U,  48U,  64U,  80U,  96U,  112U, 128U, 144U, 160U, 176U, 192U,  208U, 224U, 240U, 256U,
     272U, 288U, 304U, 320U, 336U, 352U, 368U, 384U, 400U, 416U, 432U, 448U, 464U,  480U, 496U, 512U, 528U,
     544U, 560U, 576U, 592U, 608U, 624U, 640U, 656U, 672U, 688U, 704U, 720U, 736U,  752U, 768U, 784U, 800U,
     816U, 832U, 848U, 864U, 880U, 896U, 912U, 928U, 944U, 960U, 976U, 992U, 1008U, 1024U}};

namespace config_init
{
constexpr auto         masterClockHz = vfc::CSI::si_hertz_f32_t{25e6F};
constexpr vfc::int32_t registerDelayInGroupLaunch{1};
constexpr vfc::int32_t pedestalHdr{64};
} // namespace config_init
} // namespace

COmnivisionOX08D10::CImagerState getImagerStateDefault(const COmnivisionOX08D10::CConfigInit& f_configInit)
{
    auto imagerState = COmnivisionOX08D10::CImagerState{};
    VFC_ASSERT2(vfc::isEqual(f_configInit.m_masterClockHz, config_init::masterClockHz), "invalid master clock");
    imagerState.m_systemClockHz           = vfc::CSI::si_hertz_f32_t{102083333.33333333F};
    imagerState.m_lineDurationClocks      = 2612;
    imagerState.m_frameDurationLines      = 1300;
    imagerState.m_idleTimeLines           = 49;
    imagerState.m_fineIntegrationTimeMain = 0;
    imagerState.m_fineIntegrationTimeVs   = 6;
    imagerState.m_frameRate               = vfc::CSI::si_hertz_f32_t{30.063415F};
    imagerState.m_bitdepthCompanded       = 12U;
    imagerState.m_compandingPwl           = getCompandingPwlDefault();
    imagerState.m_histogramRois           = {
        vfc::CRect{200, 793, 3440, 1038}, // AE ROI
        vfc::CRect{0, 0, 3840, 1080},
        vfc::CRect{0, 1080, 3840, 1080},
        vfc::CRect{0, 0, 3840, 2160},
        vfc::CRect{0, 0, 3840, 2160}};
    imagerState.m_histogramBitdepths   = {24U, 24U, 24U, 10U, 10U};
    imagerState.m_histogramBinEdges0   = histogramBinEdgesHdr256;
    imagerState.m_histogramBinEdges1_4 = {
        histogramBinEdgesHdr64, histogramBinEdgesHdr64, histogramBinEdgesLdr, histogramBinEdgesLdr};
    imagerState.m_coarseIntegrationTimeMain   = 430;
    imagerState.m_coarseIntegrationTimeVs     = 1;
    imagerState.m_analogGains                 = {15.5F, 1.375F, 1.0F, 1.375F};
    imagerState.m_digitalGains                = {1.0F, 1.0F, 1.625F, 1.0F};
    imagerState.m_ldrToHdrScaleFactors        = {1.0F, 50.890625F, 830.550903F, 15914.296166F};
    imagerState.m_pedestalsInLdr              = {64, 64, 64, 64};
    imagerState.m_frameCount                  = 0;
    imagerState.m_isValidContextSwitchSetting = true;
    imagerState.m_registerDelayInGroupLaunch  = f_configInit.m_registerDelayInGroupLaunch;
    imagerState.m_effectiveGroupId            = 0;
    imagerState.m_exposureControlMode         = f_configInit.m_exposureControlMode;
    imagerState.m_virtualChannelMode          = f_configInit.m_virtualChannelMode;
    imagerState.m_exposureContext             = 0;
    imagerState.m_exposureTimeMain            = vfc::CSI::si_second_f32_t{11.00238e-3F};
    imagerState.m_exposureTimeVs              = vfc::CSI::si_second_f32_t{0.03518e-3F};
    imagerState.m_temperature    = COmnivisionOX08D10::getTemperatureMax(); // use upper bound as default value
    imagerState.m_revisionNumber = COmnivisionOX08D10::ERevisionNumber::R1D;
    return imagerState;
}

COmnivisionOX08D10::CConfigInit getImagerConfigInit(
    COmnivisionOX08D10::EExposureControlMode f_exposureControlMode,
    COmnivisionOX08D10::EVirtualChannelMode  f_virtualChannelMode)
{
    auto configInit                         = COmnivisionOX08D10::CConfigInit{};
    configInit.m_masterClockHz              = config_init::masterClockHz;
    configInit.m_exposureControlMode        = f_exposureControlMode;
    configInit.m_registerDelayInGroupLaunch = config_init::registerDelayInGroupLaunch;
    configInit.m_pedestalHdr                = config_init::pedestalHdr;
    configInit.m_virtualChannelMode         = f_virtualChannelMode;
    return configInit;
}

COmnivisionOX08D10::CCompandingPwl getCompandingPwlDefault()
{
    auto compandingPwl        = COmnivisionOX08D10::CCompandingPwl{};
    compandingPwl.m_linear    = compandingPwlLinear;
    compandingPwl.m_companded = compandingPwlCompanded;
    return compandingPwl;
}

} // namespace ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff
} // namespace imager
} // namespace viper_imager_omnivision_ox08d10
