//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef IMAGER_OMNIVISION_OX08D10_HPP_INCLUDED
#define IMAGER_OMNIVISION_OX08D10_HPP_INCLUDED

#include "viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10_embedded_data_map.hpp"
#include "viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10_register_map.hpp"

#include "viper_imager_common/emva1288_model.hpp"
#include "viper_imager_common/imager_base.hpp"
#include "viper_imager_common/imager_embedded_data_format.hpp"

#include "vfc/container/vfc_carray.hpp"
#include "vfc/container/vfc_fixedvector.hpp"
#include "vfc/container/vfc_span.hpp"
#include "vfc/core/vfc_rect.hpp"
#include "vfc/core/vfc_siunits_convenienttypes.hpp"
#include "vfc/core/vfc_tuple.hpp"
#include "vfc/core/vfc_types.hpp"
#include "vfc/image/vfc_imageview.hpp"

namespace viper_imager_omnivision_ox08d10
{
namespace imager
{

/// @brief Omnivision OX08D10
class COmnivisionOX08D10 : public viper_imager_common::imager::CImagerBase // PRQA S 2203 # Tool issue, see CDF-1449
{
public:
    enum class ESubexposure : vfc::int32_t
    {
        HCG   = 0,
        LCG   = 1,
        LOFIC = 2,
        VS    = 3,
        // for convenience
        FIRST = 0,
        LAST  = 3,
    };

    /// @brief imager revision and its corresponding code
    enum class ERevisionNumber : vfc::uint8_t
    {
        R1A = 0x03U,
        R1B = 0x13U, // R1C has same value
        R1D = 0x23U,
    };

    static constexpr vfc::int32_t NUM_EXPOSURES{4};

    static constexpr vfc::uint32_t                              BITDEPTH{24U};
    static constexpr vfc::TCArray<vfc::uint32_t, NUM_EXPOSURES> BITDEPTH_SUBEXPOSURES{{10U, 10U, 12U, 10U}};

    static constexpr vfc::int32_t IMAGE_WIDTH_MAX{3840};
    static constexpr vfc::int32_t IMAGE_HEIGHT_MAX{2160};
    static constexpr vfc::int32_t HEADER_EMBEDDED_DATA_HEIGHT{2};
    static constexpr vfc::int32_t FOOTER_EMBEDDED_DATA_HEIGHT{2};
    static constexpr vfc::int32_t FOOTER_EMBEDDED_STATISTICS_HEIGHT{2};

    static constexpr vfc::int32_t NUM_EMBEDDED_HISTOGRAMS{5};
    static constexpr vfc::int32_t NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0{256};
    static constexpr vfc::int32_t NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK1_4{64};
    static constexpr vfc::int32_t HDR_EMBEDDED_HISTOGRAM_INDEX{0};

    static constexpr vfc::int32_t NUM_EMBEDDED_HISTOGRAM_CHANNELS{4};

    enum class ECompandingMode : vfc::int32_t
    {
        COMPANDING_BITDEPTH_12 = 0,
        COMPANDING_BITDEPTH_14 = 1,
        COMPANDING_BITDEPTH_16 = 2,
        COMPANDING_BITDEPTH_20 = 3,
    };

    enum class EPwlIndex : vfc::int32_t
    {
        PWL0 = 0, // used for all the output modes
        PWL1 = 1, // only used for the second ROI in dual ROI mode
    };

    static constexpr vfc::int32_t COMPANDING_PWL_CAPACITY{33};
    using CCompandingPwl = TCompandingPwl<COMPANDING_PWL_CAPACITY>;

    using CHistogramEdgesBlock0   = vfc::TCArray<vfc::uint32_t, NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0 + 1>;
    using CHistogramEdgesBlock1_4 = vfc::TCArray<vfc::uint32_t, NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK1_4 + 1>;

    static constexpr vfc::CSI::si_second_f32_t IDLE_TIME_SEC_SUGGESTED{0.001251F};

    static constexpr vfc::int32_t                           NUM_GROUPS{8}; // group 4, 5 not counted
    static constexpr vfc::TCArray<vfc::int32_t, NUM_GROUPS> CONFIGURABLE_GROUP_IDS{{0, 1, 2, 3, 6, 7, 8, 9}};

    static constexpr vfc::int32_t                                              NUM_GROUPS_FOR_CONTEXT_SWITCH{4};
    static constexpr vfc::TCArray<vfc::int32_t, NUM_GROUPS_FOR_CONTEXT_SWITCH> GROUP_IDS_FOR_CONTEXT_SWITCH{
        {0, 1, 2, 3}};

    // under current setting:
    //  BIMODAL: group 0, 2 for exposure context 0; group 1,3 for exposure context 1
    //  MONOMODAL_SHORT_FRAME: all 4 groups 0, 1, 2, 3 are assigned for exposure context 0, with less motion blur
    //  MONOMODAL_LONG_FRAME: all 4 groups 0, 1, 2, 3 are assigned for exposure context 1, with LFM capable
    enum class EExposureControlMode : vfc::int32_t
    {
        BIMODAL               = 0,
        MONOMODAL_SHORT_FRAME = 1,
        MONOMODAL_LONG_FRAME  = 2,
    };
    static constexpr vfc::int32_t NUM_FRAMES_PER_GROUP{1};
    static constexpr vfc::uint8_t ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET{0xFFU};
    static constexpr vfc::int32_t CONTEXT_SWITCH_SETTING_ERROR_RET{-1};

    enum class EVirtualChannelMode : vfc::int32_t
    {
        ONE = 1,
        TWO = 2,
    };

    // maximum coarse integration time depends on the values read from registers
    static constexpr vfc::int32_t MIN_COARSE_INTEGRATION_TIME_MAIN{1};
    static constexpr vfc::int32_t MAX_COARSE_INTEGRATION_TIME_VS{3};
    // the minimal coarse integration time for VS is recommended to be 1 from OVT, although 0 is allowed in the
    // datasheet, https://rb-tracker.bosch.com/tracker08/browse/OVP-3436
    static constexpr vfc::int32_t MIN_COARSE_INTEGRATION_TIME_VS{1};

    enum class EGroupHoldControlMode : vfc::uint8_t
    {
        HOLD_START              = 0x0U,
        HOLD_END                = 0x1U,
        MANUAL_LAUNCH_H_BLANK   = 0x6U,
        MANUAL_LAUNCH_V_BLANK   = 0xAU,
        MANUAL_LAUNCH_IMMEDIATE = 0xEU,
    };

    enum class ERoundingMode : vfc::int32_t
    {
        ROUND = 0,
        CEIL  = 1,
    };

    // TODO byte swap should be added when necessary
    struct CEmbeddedStatisticsFormat
    {
        vfc::uint32_t m_bitOffset;
    };

    /// @brief collection of the PLL values for calculation of system clock
    struct CPllParams
    {
        vfc::int32_t m_pll2Predivp;
        vfc::int32_t m_pll2Prediv;
        vfc::int32_t m_pll2Divp;
        vfc::int32_t m_pll2Plldiv;
        vfc::int32_t m_pll2DivsysPre;
        vfc::int32_t m_pll2Divsys;
        vfc::int32_t m_pll2SelBakDivs;
    };

    using CEmbeddedDataFormat = viper_imager_common::imager::CEmbeddedDataFormat;

    using CEmbeddedDataMapProperties = imager::CEmbeddedDataMapProperties;

    using embedded_item_t = vfc::uint8_t;

    /// @brief embedded header base class
    class CEmbeddedHeaderBase
    {
    public:
        embedded_item_t getItem(EHeaderMapIndex f_headerMapIndex) const
        {
            return getDecoder().decode(f_headerMapIndex);
        }

        void getItems(EHeaderMapIndex f_headerMapIndex, vfc::TSpan<embedded_item_t>& f_outputSpan_r) const
        {
            return getDecoder().decodeSpan(f_headerMapIndex, f_outputSpan_r);
        }

        ERevisionNumber getRevisionNumber() const
        {
            return static_cast<ERevisionNumber>(getItem(EHeaderMapIndex::SC_CTRL_2A));
        }

        vfc::int32_t getEmbeddedDataMapVersion() const
        {
            return static_cast<vfc::int32_t>(getItem(EHeaderMapIndex::EXT_SPARE_REG3));
        }

        vfc::uint32_t getEmbeddedDataCustomPrefix() const
        {
            return (static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::EXT_SPARE_REG0)) << 16U) |
                   (static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::EXT_SPARE_REG1)) << 8U) |
                   static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::EXT_SPARE_REG2));
        }

        bool isEmbeddedDataSupported() const
        {
            // should we add the sensor ID to embedded data map to check here?
            return (getEmbeddedDataCustomPrefix() == EMBEDDED_DATA_CUSTOM_PREFIX) &&
                   (getEmbeddedDataMapVersion() == EMBEDDED_DATA_MAP_VERSION) &&
                   (getRevisionNumber() == ERevisionNumber::R1D);
        }

        vfc::int32_t getCoarseIntegrationTime(ESubexposure f_subexposure) const;

        vfc::int32_t getFineIntegrationTime(ESubexposure f_subexposure) const;

        /// @brief calculate exposure time in seconds
        static vfc::CSI::si_second_f32_t calcExposureTimeSeconds(
            const vfc::int32_t             f_lineDurationClocks,
            const vfc::int32_t             f_coarseIntegrationTime,
            const vfc::int32_t             f_fineIntegrationTime,
            const vfc::CSI::si_hertz_f32_t f_systemClockHz);

        vfc::CSI::si_second_f32_t
        getExposureTime(ESubexposure f_subexposure, vfc::CSI::si_hertz_f32_t f_system_clock) const;

        vfc::float32_t                              getAnalogGain(ESubexposure f_subexposure) const;
        vfc::TCArray<vfc::float32_t, NUM_EXPOSURES> getAnalogGains() const;
        vfc::float32_t                              getDigitalGain(ESubexposure f_subexposure) const;
        vfc::TCArray<vfc::float32_t, NUM_EXPOSURES> getDigitalGains() const;
        vfc::float32_t                              getConversionGainScale(ESubexposure f_subexposure) const;
        vfc::TCArray<vfc::float32_t, NUM_EXPOSURES> getConversionGainScales() const;

        enum class EEffectiveRatioIndex : vfc::int32_t
        {
            LOFIC_VS  = 0,
            LCG_LOFIC = 1,
            HCG_LCG   = 2,
        };
        /// @brief return the effective exposure ratio between neighboring subexposures, as described in
        /// EEffectiveRatioIndex
        vfc::float32_t getEffectiveRatioStepwise(EEffectiveRatioIndex f_effectiveRatioIdx) const;

        vfc::TCArray<vfc::float32_t, NUM_EXPOSURES> getLdrToHdrScaleFactors() const;

        vfc::int32_t  getSystemClock() const;
        vfc::int32_t  getLineDurationClocks() const;
        vfc::int32_t  getFrameDurationLines() const;
        vfc::uint32_t getFrameCount() const;

        /// @brief return the current group id, of which the parameters will be applied to the image
        /// be aware that where is a delay before these parameters take effect in image acquisition.
        vfc::int32_t getCurrentGroupID() const
        {
            return getItem(EHeaderMapIndex::GRP_HOLD_CTRL_49);
        }

        // group hold and exposure context switch
        bool         isGroupLaunchAutomated() const;
        bool         isGroupLaunchRepeated() const;
        vfc::int32_t getNumberOfFramesStayingInGroup(const vfc::int32_t f_groupId) const;
        bool         isValidContextSwitchSetting() const;
        /// @brief return effective group id that is applied to the current image in the auto repeated group launch.
        /// In the auto repeated group launch mode, there is a delay between the 'current group', whose parameters
        /// are currently launched and the effect group, whose parameters are applied to the current image
        /// return CONTEXT_SWITCH_SETTING_ERROR_RET when the context switch setting is invalid
        vfc::int32_t getEffectiveGroupId(const vfc::int32_t f_registerDelayInGroupLaunch) const;

        vfc::CSI::si_kelvin_f32_t getTemperature() const;

        CPllParams getPllParams() const;

        // companding
        bool                 isPwlEnabled(const EPwlIndex f_pwlIdx) const;
        ECompandingMode      getCompandingMode(const EPwlIndex f_pwlIdx) const;
        static vfc::uint32_t calcCompandedBitdepth(const ECompandingMode f_compandingMode);
        vfc::uint32_t        getCompandedBitdepth(const EPwlIndex f_pwlIdx) const;
        bool                 getCompandingPwlPoints(
                            const EPwlIndex           f_pwlIdx,
                            vfc::TSpan<vfc::uint32_t> f_dxPoints_r,
                            vfc::TSpan<vfc::uint32_t> f_dyPoints_r) const;
        static CCompandingPwl calcCompandingPwl(
            const vfc::TSpan<const vfc::uint32_t>& f_encodedPwlPointsX,
            const vfc::TSpan<const vfc::uint32_t>& f_encodedPwlPointsY,
            const vfc::uint32_t                    f_bitdepthCompanded);
        CCompandingPwl getCompandingPwl(const EPwlIndex f_pwlIdx) const;

        // histograms
        vfc::TCArray<vfc::uint32_t, NUM_EMBEDDED_HISTOGRAMS> getHistogramBayerMasks() const;
        vfc::CRect                                           getHistogramRoi(const vfc::int32_t f_histogramIndex) const;
        vfc::TCArray<vfc::CRect, NUM_EMBEDDED_HISTOGRAMS>    getHistogramRois() const;
        vfc::uint32_t getHistogramBitdepth(const vfc::int32_t f_histogramIndex) const;
        void calcHistogramBinEdges(const vfc::int32_t f_histogramIndex, vfc::TSpan<vfc::uint32_t> f_histogramBinEdges_r)
            const;
        vfc::int32_t                              getBlackLevelTarget(ESubexposure f_subexposure) const;
        vfc::TCArray<vfc::int32_t, NUM_EXPOSURES> getBlackLevelTargets() const;

    private:
        virtual const viper_imager_common::imager::TEmbeddedDataDecoderBase<embedded_item_t, EHeaderMapIndex>&
        getDecoder() const& = 0;
        virtual const viper_imager_common::imager::TEmbeddedDataDecoderBase<embedded_item_t, EHeaderMapIndex>&
        getDecoder() const&& = delete; // PRQA S 2135 # Tool issue
    };

    class CEmbeddedFooterBase
    {
    public:
        embedded_item_t getItem(EFooterMapIndex f_footerMapIndex) const
        {
            return getDecoder().decode(f_footerMapIndex);
        }

        void getItems(EFooterMapIndex f_footerMapIndex, vfc::TSpan<embedded_item_t>& f_outputSpan_r) const
        {
            return getDecoder().decodeSpan(f_footerMapIndex, f_outputSpan_r);
        }

    private:
        virtual const viper_imager_common::imager::TEmbeddedDataDecoderBase<embedded_item_t, EFooterMapIndex>&
        getDecoder() const& = 0;
        virtual const viper_imager_common::imager::TEmbeddedDataDecoderBase<embedded_item_t, EFooterMapIndex>&
        getDecoder() const&& = delete; // PRQA S 2135 # Tool issue
    };

    /// @brief configuration/initialization constants
    /// @details configuration of the imager which cannot be deduced from the embedded data
    // refactoring could be done to move some of them out here
    // https://rb-tracker.bosch.com/tracker08/browse/OVP-4296
    struct CConfigInit
    {
        vfc::CSI::si_hertz_f32_t m_masterClockHz;
        EExposureControlMode     m_exposureControlMode;
        EVirtualChannelMode      m_virtualChannelMode;
        vfc::int32_t             m_registerDelayInGroupLaunch;
        vfc::int32_t             m_pedestalHdr;
    };

    /// @brief configuration/initialization and cached constants
    /// @details configuration of the imager which cannot be deduced from the embedded data, as well as data that does
    ///          not change during runtime (to reduce decoding effort)
    // TODO More parameters should be included in the future. Currently only the necessary parameters for the simply
    // exposure control are included.
    struct CImagerState
    {
        vfc::CSI::si_hertz_f32_t                                           m_masterClockHz;
        vfc::CSI::si_hertz_f32_t                                           m_systemClockHz;
        vfc::int32_t                                                       m_lineDurationClocks;
        vfc::int32_t                                                       m_frameDurationLines;
        vfc::int32_t                                                       m_idleTimeLines;
        vfc::int32_t                                                       m_fineIntegrationTimeMain;
        vfc::int32_t                                                       m_fineIntegrationTimeVs;
        vfc::CSI::si_hertz_f32_t                                           m_frameRate;
        vfc::uint32_t                                                      m_bitdepthCompanded;
        CCompandingPwl                                                     m_compandingPwl;
        vfc::TCArray<vfc::CRect, NUM_EMBEDDED_HISTOGRAMS>                  m_histogramRois;
        vfc::TCArray<vfc::uint32_t, NUM_EMBEDDED_HISTOGRAMS>               m_histogramBitdepths;
        vfc::TCArray<vfc::uint32_t, NUM_EMBEDDED_HISTOGRAMS>               m_histogramBayerMasks;
        CHistogramEdgesBlock0                                              m_histogramBinEdges0;
        vfc::TCArray<CHistogramEdgesBlock1_4, NUM_EMBEDDED_HISTOGRAMS - 1> m_histogramBinEdges1_4;
        vfc::int32_t                                                       m_coarseIntegrationTimeMain;
        vfc::int32_t                                                       m_coarseIntegrationTimeVs;
        vfc::TCArray<vfc::float32_t, NUM_EXPOSURES>                        m_analogGains;
        vfc::TCArray<vfc::float32_t, NUM_EXPOSURES>                        m_digitalGains;
        vfc::TCArray<vfc::float32_t, NUM_EXPOSURES>                        m_ldrToHdrScaleFactors;
        vfc::TCArray<vfc::int32_t, NUM_EXPOSURES>                          m_pedestalsInLdr;
        vfc::int32_t                                                       m_pedestalHdr;
        vfc::uint32_t                                                      m_frameCount;
        // TODO the following context switch related parameters are actually not a part of imager setting
        // refactoring could be done to move them out of imager_state
        // https://rb-tracker.bosch.com/tracker08/browse/OVP-4296
        bool                      m_isValidContextSwitchSetting;
        vfc::int32_t              m_registerDelayInGroupLaunch;
        vfc::int32_t              m_effectiveGroupId;
        EExposureControlMode      m_exposureControlMode;
        EVirtualChannelMode       m_virtualChannelMode;
        vfc::int32_t              m_exposureContext;
        vfc::CSI::si_second_f32_t m_exposureTimeMain;
        vfc::CSI::si_second_f32_t m_exposureTimeVs;
        vfc::CSI::si_kelvin_f32_t m_temperature;
        ERevisionNumber           m_revisionNumber;
    };

    /// @brief create state from initialization data and embedded data
    static CImagerState
    createState(const CConfigInit& f_configInit, const CEmbeddedHeaderBase& f_embeddedHeaderHandler);

    /// @brief update "static" state (i.e. settings not changing during runtime) from embedded data
    static void updateStaticState(CImagerState& f_state_r, const CEmbeddedHeaderBase& f_embeddedHeaderHandler);

    /// @brief update "dynamic" state (i.e. settings changing during runtime) from embedded data
    /// @details this method should be called on a frame by frame basis
    static void updateDynamicState(CImagerState& f_state_r, const CEmbeddedHeaderBase& f_embeddedHeaderHandler);

    explicit COmnivisionOX08D10(const CImagerState& f_imagerState)
        : CImagerBase{}
        , m_imagerState{f_imagerState}
    {
    }

    virtual ~COmnivisionOX08D10() = default;

    const CImagerState& state() const
    {
        return m_imagerState;
    }

    // imager register encoding
    struct CRegister
    {
        vfc::uint16_t m_address;
        vfc::uint8_t  m_value;
    };

    /// @brief Sequences of registers with fixed order, they are used to initialize the addresses of exposure control
    /// sequence
    static constexpr vfc::TCArray<ERegisterAddress, 11> EXPOSURE_CONTROL_REGISTER_ADDRESSES_ONE_VIRTUAL_CHANNEL{
        {ERegisterAddress::GRP_HOLD_CTRL_8,
         ERegisterAddress::EGC_HCG_CTRL_01,
         ERegisterAddress::EGC_HCG_CTRL_02,
         ERegisterAddress::EGC_VS_CTRL_01,
         ERegisterAddress::EGC_VS_CTRL_02,
         ERegisterAddress::GRP_HOLD_CTRL_8,
         ERegisterAddress::EXT_SPARE_REG7,
         ERegisterAddress::EXT_SPARE_REG8,
         ERegisterAddress::EXT_SPARE_REG9,
         ERegisterAddress::EXT_SPARE_REG12,
         ERegisterAddress::EXT_SPARE_REG13}};
    static constexpr vfc::int32_t EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL =
        EXPOSURE_CONTROL_REGISTER_ADDRESSES_ONE_VIRTUAL_CHANNEL.ArraySize;

    static constexpr vfc::TCArray<ERegisterAddress, 12> EXPOSURE_CONTROL_REGISTER_ADDRESSES_TWO_VIRTUAL_CHANNELS{
        {ERegisterAddress::GRP_HOLD_CTRL_8,
         ERegisterAddress::EGC_HCG_CTRL_01,
         ERegisterAddress::EGC_HCG_CTRL_02,
         ERegisterAddress::EGC_VS_CTRL_01,
         ERegisterAddress::EGC_VS_CTRL_02,
         ERegisterAddress::MIPI_CTRL13, // virtual channel selection
         ERegisterAddress::GRP_HOLD_CTRL_8,
         ERegisterAddress::EXT_SPARE_REG7,
         ERegisterAddress::EXT_SPARE_REG8,
         ERegisterAddress::EXT_SPARE_REG9,
         ERegisterAddress::EXT_SPARE_REG12,
         ERegisterAddress::EXT_SPARE_REG13}};
    static constexpr vfc::int32_t EXPOSURE_CONTROL_NUM_REGISTERS_TWO_VIRTUAL_CHANNELS =
        EXPOSURE_CONTROL_REGISTER_ADDRESSES_TWO_VIRTUAL_CHANNELS.ArraySize;

    static constexpr vfc::int32_t EXPOSURE_CONTROL_NUM_REGISTERS_MAX = 12;

    vfc::int32_t                       getNumControlledRegistersExposureControl() const;
    vfc::TSpan<const ERegisterAddress> getControlledRegisterAddressesExposureControl() const;

    /// @brief generate register sequence to update exposure control parameters for a given group.
    bool i2cEncodeExposureControl(
        const vfc::CSI::si_second_f32_t       f_exposureTimeMain,
        const vfc::CSI::si_second_f32_t       f_exposureTimeVs,
        const vfc::int32_t                    f_groupId,
        vfc::CSI::si_kilometre_per_hour_f32_t f_velocity_kph,
        vfc::CSI::si_degree_per_second_f32_t  f_yawRate_degps,
        vfc::TSpan<CRegister>&                f_encodedRegisters_r) const;

    /// @brief fille exposure control register sequence with values matching to the registers
    /// @details do not use directly, use i2cEncodeExposureControl!
    bool i2cEncodeExposureControlRegisterValues(
        const vfc::CSI::si_second_f32_t       f_exposureTimeMain,
        const vfc::CSI::si_second_f32_t       f_exposureTimeVs,
        const vfc::int32_t                    f_groupId,
        vfc::CSI::si_kilometre_per_hour_f32_t f_velocity_kph,
        vfc::CSI::si_degree_per_second_f32_t  f_yawRate_degps,
        vfc::TSpan<CRegister>&                f_encodedRegisters_r) const;

    // frame scheme / timing

    vfc::CSI::si_hertz_f32_t getFrameRate() const
    {
        return state().m_frameRate;
    }

    vfc::uint32_t getFrameCount() const
    {
        return state().m_frameCount;
    }

    static vfc::CSI::si_hertz_f32_t calcFrameRate(
        vfc::CSI::si_hertz_f32_t f_systemClockHz,
        vfc::int32_t             f_lineDurationClocks,
        vfc::int32_t             f_frameDurationLines);

    /// @brief calculate system clock via pll parameters
    static vfc::CSI::si_hertz_f32_t
    calcSystemClock(const vfc::CSI::si_hertz_f32_t f_masterClockHz, const CPllParams& f_params);

    vfc::CSI::si_hertz_f32_t getSystemClock() const
    {
        return state().m_systemClockHz;
    }

    // getters for the exposure settings
    vfc::int32_t getNumSubexposures() const override
    {
        return NUM_EXPOSURES;
    }

    vfc::CSI::si_second_f32_t getExposureTime(ESubexposure f_subexposure) const
    {
        if (f_subexposure == ESubexposure::VS)
        {
            return state().m_exposureTimeVs;
        }
        return state().m_exposureTimeMain;
    }

    vfc::CSI::si_second_f32_t getExposureTime(vfc::int32_t f_subexposureIdx) const override
    {
        return getExposureTime(static_cast<ESubexposure>(f_subexposureIdx));
    }

    vfc::CSI::si_second_f32_t getExposureTimeMain() const
    {
        return getExposureTime(ESubexposure::HCG);
    }

    vfc::CSI::si_second_f32_t getExposureTimeVs() const
    {
        return getExposureTime(ESubexposure::VS);
    }

    vfc::CSI::si_kelvin_f32_t getTemperature() const
    {
        return state().m_temperature;
    }

    ERevisionNumber getRevisionNumber() const
    {
        return state().m_revisionNumber;
    }

    static vfc::CSI::si_kelvin_f32_t getTemperatureMax();

    vfc::TCArray<vfc::float32_t, NUM_EXPOSURES> getAnalogGains() const
    {
        return state().m_analogGains;
    }

    vfc::TCArray<vfc::float32_t, NUM_EXPOSURES> getDigitalGains() const
    {
        return state().m_digitalGains;
    }

    vfc::TCArray<vfc::int32_t, NUM_EXPOSURES> getPedestalsInLdr() const
    {
        return state().m_pedestalsInLdr;
    }

    vfc::int32_t getPedestalInLdr(ESubexposure f_subexposure) const
    {
        return state().m_pedestalsInLdr[static_cast<vfc::int32_t>(f_subexposure)];
    }

    vfc::TCArray<vfc::float32_t, NUM_EXPOSURES> getLdrToHdrScaleFactors() const
    {
        return state().m_ldrToHdrScaleFactors;
    }

    vfc::float32_t getLdrToHdrScaleFactor(ESubexposure f_subexposure) const
    {
        return state().m_ldrToHdrScaleFactors[static_cast<vfc::int32_t>(f_subexposure)];
    }

    vfc::uint32_t getBitDepthCompanded() const
    {
        return state().m_bitdepthCompanded;
    }

    CCompandingPwl getCompandingPwl() const
    {
        return state().m_compandingPwl;
    }

    static vfc::float32_t
    calcSystemGain(ESubexposure f_subexposure, vfc::float32_t f_analogGain, vfc::float32_t f_digitalGain);

    vfc::float32_t getSystemGain(ESubexposure f_subexposure) const;

    // exposure time calculations
    /// @brief get maximal integration time for the main exposure in lines
    static vfc::int32_t
    getCoarseIntegrationTimeMainMax(const vfc::int32_t f_frameDurationLines, const vfc::int32_t f_idleTimeLines);

    vfc::CSI::si_second_f32_t calcExposureTimeMain(const vfc::int32_t f_coarseIntegrationTimeMain) const;
    vfc::CSI::si_second_f32_t calcExposureTimeVs(const vfc::int32_t f_coarseIntegrationTimeVs) const;
    vfc::CSI::si_second_f32_t getExposureTimeVsMinSeconds() const
    {
        return calcExposureTimeVs(MIN_COARSE_INTEGRATION_TIME_VS);
    }

    vfc::CSI::si_second_f32_t getExposureTimeVsMaxSeconds() const
    {
        return calcExposureTimeVs(MAX_COARSE_INTEGRATION_TIME_VS);
    }

    vfc::int32_t calcCoarseIntegrationTime(
        const vfc::CSI::si_second_f32_t f_exposureTime,
        const vfc::int32_t              f_fineIntegrationTime,
        const vfc::int32_t              f_coarseIntegrationTimeMin,
        const vfc::int32_t              f_coarseIntegrationTimeMax,
        const ERoundingMode             f_roundingMode) const;

    vfc::int32_t calcCoarseIntegrationTimeMain(
        const vfc::CSI::si_second_f32_t f_exposureTime,
        const ERoundingMode             f_roundingMode = ERoundingMode::ROUND) const
    {
        return calcCoarseIntegrationTime(
            f_exposureTime,
            state().m_fineIntegrationTimeMain,
            MIN_COARSE_INTEGRATION_TIME_MAIN,
            getCoarseIntegrationTimeMainMax(state().m_frameDurationLines, state().m_idleTimeLines),
            f_roundingMode);
    }

    vfc::int32_t calcCoarseIntegrationTimeVs(
        const vfc::CSI::si_second_f32_t f_exposureTime,
        const ERoundingMode             f_roundingMode = ERoundingMode::ROUND) const
    {
        return calcCoarseIntegrationTime(
            f_exposureTime,
            state().m_fineIntegrationTimeVs,
            MIN_COARSE_INTEGRATION_TIME_VS,
            MAX_COARSE_INTEGRATION_TIME_VS,
            f_roundingMode);
    }

    // exposure context control
    bool isValidContextSwitchSetting() const
    {
        return state().m_isValidContextSwitchSetting;
    }

    vfc::int32_t getEffectiveGroupId() const
    {
        return state().m_effectiveGroupId;
    }

    vfc::int32_t getExposureContext() const override
    {
        return state().m_exposureContext;
    };

    static bool isValidGroupId(const vfc::int32_t f_groupId);
    static bool checkIsContextSwitchGroupId(const vfc::int32_t f_groupId);
    /// @brief return exposure context index, given group id and exposure control mode
    /// @return exposure context 0 or 1, CONTEXT_SWITCH_SETTING_ERROR_RET for invalid group id
    static vfc::int32_t
    calcExposureContext(const EExposureControlMode f_exposureControlMode, const vfc::int32_t f_groupID);

    /// @brief encode group control mode
    /// return encoded group control mode if the input group id is valid
    /// otherwise return error code ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET
    static vfc::uint8_t
    encodeGroupHoldControlMode(const EGroupHoldControlMode f_groupControlMode, const vfc::int32_t f_groupId);

    // histogram
    static vfc::int32_t calcHistogramNumPixels(const vfc::CRect& f_roi, const vfc::uint32_t f_histogramMask);

    vfc::int32_t getHistogramNumPixels(const vfc::int32_t f_histogramIndex) const
    {
        return calcHistogramNumPixels(
            state().m_histogramRois[f_histogramIndex], state().m_histogramBayerMasks[f_histogramIndex]);
    }

    vfc::CRect getHistogramRoi(const vfc::int32_t f_histogramIndex) const
    {
        return state().m_histogramRois[f_histogramIndex];
    }

    vfc::TCArray<vfc::CRect, NUM_EMBEDDED_HISTOGRAMS> getHistogramRois() const
    {
        return state().m_histogramRois;
    }

    vfc::uint32_t getHistogramBitdepth(const vfc::int32_t f_histogramIndex) const
    {
        return state().m_histogramBitdepths[f_histogramIndex];
    }

    // TODO add function to calculate the histogram from active pixels, see OVP-2357

    /// @brief decode the histogram for a given histogram index from embedded statistics
    // TODO current no byte swap is considered
    static bool decodeEmbeddedStatistics(
        const vfc::TImageView<const vfc::uint16_t>& f_embeddedStatistics,
        const CEmbeddedStatisticsFormat&            f_embeddedStatisticsFormat,
        const vfc::int32_t                          f_histogramIndex,
        vfc::TSpan<vfc::uint32_t>&                  f_decodedEmbeddedHistogram_r);

    /// @brief decode the mean value for a given histogram index from embedded statistics
    static vfc::uint32_t decodeEmbeddedStatisticsMean(
        const vfc::TImageView<const vfc::uint16_t>& f_embeddedStatistics,
        const CEmbeddedStatisticsFormat&            f_embeddedStatisticsFormat,
        const vfc::int32_t                          f_histogramIndex);

    // Noise estimation
    viper_imager_common::imager::emva1288::CParameters getEmva1288Parameters(ESubexposure f_subexposure) const;

    vfc::int32_t getHdrPedestal() const override
    {
        return state().m_pedestalHdr;
    };

    bool isHdrPedestalPreCompanding() const override
    {
        return true;
    }

    vfc::float32_t calcLdrToHdrScaleFactorLast(
        vfc::CSI::si_second_f32_t f_exposureTimeMain,
        vfc::CSI::si_second_f32_t f_exposureTimeVs) const;
    vfc::int32_t calcSaturationValueHdrNoClipping(
        vfc::CSI::si_second_f32_t f_exposureTimeMain,
        vfc::CSI::si_second_f32_t f_exposureTimeVs) const;
    vfc::int32_t calcSaturationValueHdr(
        vfc::CSI::si_second_f32_t f_exposureTimeMain,
        vfc::CSI::si_second_f32_t f_exposureTimeVs) const;
    vfc::int32_t getSaturationValueHdr() const override;
    vfc::int32_t getSaturationValueLdr(vfc::int32_t f_subexposureIdx) const override;
    vfc::float32_t
    calcNoiseLdr(ESubexposure f_subexposure, vfc::int32_t f_ldrValue, vfc::CSI::si_second_f32_t f_exposureTime) const;
    vfc::float32_t calcNoiseLdr(
        vfc::int32_t              f_subexposureIdx,
        vfc::int32_t              f_ldrValue,
        vfc::CSI::si_second_f32_t f_exposureTime) const override;
    vfc::float32_t
    calcNoiseHdrFirstSubexposure(vfc::int32_t f_hdrValue, vfc::CSI::si_second_f32_t f_exposureTimeFirst) const override;
    vfc::float32_t
    calcNoiseHdrLastSubexposure(vfc::int32_t f_hdrValue, vfc::CSI::si_second_f32_t f_exposureTimeLast) const override;

    // luminance calculation
    /// @brief get illuminance sensitivity [e-/(lx*s)]
    static vfc::float32_t getIlluminanceSensitivity(ESubexposure f_subexposure);
    vfc::CSI::si_lux_f32_t
    calcLin2LuxFactorLdr(ESubexposure f_subexposure, vfc::CSI::si_second_f32_t f_exposureTime) const;
    vfc::CSI::si_lux_f32_t getLin2LuxFactorHdr() const override;
    vfc::CSI::si_lux_f32_t
    calcIlluminanceHdr(vfc::int32_t f_hdrValue, vfc::CSI::si_lux_f32_t f_lin2luxFactor) const override;

    //////////////////////////////////////////////////////////////////////////
    // embedded header
    class CEmbeddedHeaderDecoderOnDemand
        : public CEmbeddedHeaderBase,
          public viper_imager_common::imager::TEmbeddedDataDecoderOnDemand<embedded_item_t, EHeaderMapIndex>
    {
    public:
        using base_t = viper_imager_common::imager::TEmbeddedDataDecoderOnDemand<embedded_item_t, EHeaderMapIndex>;

        CEmbeddedHeaderDecoderOnDemand(vfc::TImageView<const vfc::uint8_t> f_view, CEmbeddedDataFormat f_dataFormat)
            : CEmbeddedHeaderBase{}
            , base_t{CEmbeddedDataMapProperties::getEmbeddedHeaderMap(), 0, f_view, f_dataFormat}
        {
        }

    private:
        const CEmbeddedHeaderDecoderOnDemand& getDecoder() const&& override = delete; // PRQA S 2139 # R1
        const CEmbeddedHeaderDecoderOnDemand& getDecoder() const& override            // PRQA S 2139 # R1
        {
            return *this;
        }
    };

    class CEmbeddedHeaderDecoderCached
        : public CEmbeddedHeaderBase,
          public viper_imager_common::imager::TEmbeddedDataDecoderCached<embedded_item_t, EHeaderMapIndex>
    {
    public:
        using base_t = viper_imager_common::imager::TEmbeddedDataDecoderCached<embedded_item_t, EHeaderMapIndex>;

        using base_t::base_t;

        static void createDecodedData(
            const vfc::TImageView<const vfc::uint8_t>& f_view,
            const CEmbeddedDataFormat&                 f_dataFormat,
            vfc::TSpan<embedded_item_t>&               f_decodedData_r)
        {
            base_t::createDecodedData(
                CEmbeddedDataMapProperties::getEmbeddedHeaderMap(), 0, f_view, f_dataFormat, f_decodedData_r);
        }

    private:
        const CEmbeddedHeaderDecoderCached& getDecoder() const&& override = delete; // PRQA S 2139 # R1
        const CEmbeddedHeaderDecoderCached& getDecoder() const& override            // PRQA S 2139 # R1
        {
            return *this;
        }
    };

    ////////////////////////////////////////////////////////////////////////////
    // embedded footer

    class CEmbeddedFooterDecoderOnDemand
        : public CEmbeddedFooterBase,
          public viper_imager_common::imager::TEmbeddedDataDecoderOnDemand<embedded_item_t, EFooterMapIndex>
    {
    public:
        using base_t = viper_imager_common::imager::TEmbeddedDataDecoderOnDemand<embedded_item_t, EFooterMapIndex>;

        CEmbeddedFooterDecoderOnDemand(vfc::TImageView<const vfc::uint8_t> f_view, CEmbeddedDataFormat f_dataFormat)
            : CEmbeddedFooterBase{}
            , base_t{CEmbeddedDataMapProperties::getEmbeddedFooterMap(), 0, f_view, f_dataFormat}
        {
        }

    private:
        const CEmbeddedFooterDecoderOnDemand& getDecoder() const&& override = delete; // PRQA S 2139 # R1
        const CEmbeddedFooterDecoderOnDemand& getDecoder() const& override            // PRQA S 2139 # R1
        {
            return *this;
        }
    };

    class CEmbeddedFooterDecoderCached
        : public CEmbeddedFooterBase,
          public viper_imager_common::imager::TEmbeddedDataDecoderCached<embedded_item_t, EFooterMapIndex>
    {
    public:
        using base_t = viper_imager_common::imager::TEmbeddedDataDecoderCached<embedded_item_t, EFooterMapIndex>;

        using base_t::base_t;

        static void createDecodedData(
            const vfc::TImageView<const vfc::uint8_t>& f_view,
            const CEmbeddedDataFormat&                 f_dataFormat,
            vfc::TSpan<embedded_item_t>&               f_decodedData_r)
        {
            base_t::createDecodedData(
                CEmbeddedDataMapProperties::getEmbeddedFooterMap(), 0, f_view, f_dataFormat, f_decodedData_r);
        }

    private:
        const CEmbeddedFooterDecoderCached& getDecoder() const&& override = delete; // PRQA S 2139 # R1
        const CEmbeddedFooterDecoderCached& getDecoder() const& override            // PRQA S 2139 # R1
        {
            return *this;
        }
    };

protected:
    const CImagerState& m_imagerState;
};

} // namespace imager
} // namespace viper_imager_omnivision_ox08d10

#endif
