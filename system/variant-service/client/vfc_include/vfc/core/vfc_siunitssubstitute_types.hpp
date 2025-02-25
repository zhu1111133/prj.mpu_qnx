//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2008 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy or use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  P R O J E C T   I N F O R M A T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc
//  Target system(s):
//       Compiler(s): c++ std conformal
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: ves3kor
//  Department:
//=============================================================================
//  F I L E   C O N T E N T S   A N D   R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @brief This is a brief description.
/// @par Synopsis:
///     This is the detailed description.
///
/// @par Revision History:
///     $Source: vfc_siunitssubstitute_types.hpp $
///     $Revision: 1.4 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2012/12/18 08:27:32MEZ $
///     $Locker:  $
///     $Name:  $
///     $State: in_work $
///
/// @par Review Information:
/// - Reviewed version:
/// - Type (use 'X' to mark):
///     - [ ] Formal Review
///     - [ ] Walkthrough
///     - [ ] Inspection
/// - State including date (DD.MM.YYYY)
///     - [--.--.----] Preparation
///     - [--.--.----] Review audit
///     - [--.--.----] Integration of findings
///     - [--.--.----] Test
///     - [--.--.----] Verification of integration of findings
///     - [--.--.----] Review release
/// - Responsible:
/// - Review-Document:
//=============================================================================

#ifndef VFC_SIUNITS_TYPES_HPP_INCLUDED
#define VFC_SIUNITS_TYPES_HPP_INCLUDED

#include "vfc/core/vfc_siunits.hpp"

namespace vfc
{
    struct CSubstituteInfoType
    {
        using self_unit_type = CSubstituteInfoType;
        using base_unit_type = CSubstituteInfoType;

        struct CSubstitute
        {
        };

        using CDummyUnitType = vfc::TSIType<CSubstitute>;


        enum
        {
            SIUnit = 0,
        };

        enum
        {
            SIFundamental = 1,
        };

        using length_unit_type = CDummyUnitType;
        using mass_unit_type = CDummyUnitType;
        using time_unit_type = CDummyUnitType;
        using current_unit_type = CDummyUnitType;
        using temperature_unit_type = CDummyUnitType;
        using amountofsubstance_unit_type = CDummyUnitType;
        using luminousintensity_unit_type = CDummyUnitType;
        using angle_unit_type = CDummyUnitType;
        using unit_type = vfc::CBasicType;

        static const vfc::int32_t LengthPrefixVal = vfc::BaseUnit;
        static const vfc::int32_t LengthPowerVal = 0;

        static const vfc::int32_t MassPrefixVal = vfc::BaseUnit;
        static const vfc::int32_t MassPowerVal = 0;

        static const vfc::int32_t TimePrefixVal = vfc::BaseUnit;
        static const vfc::int32_t TimePowerVal = 0;

        static const vfc::int32_t CurrentPrefixVal = vfc::BaseUnit;
        static const vfc::int32_t CurrentPowerVal = 0;

        static const vfc::int32_t TemperaturePrefixVal = vfc::BaseUnit;
        static const vfc::int32_t TemperaturePowerVal = 0;

        static const vfc::int32_t AmountOfSubstancePrefixVal = vfc::BaseUnit;
        static const vfc::int32_t AmountOfSubstancePowerVal = 0;

        static const vfc::int32_t LuminousIntensityPrefixVal = vfc::BaseUnit;
        static const vfc::int32_t LuminousIntensityPowerVal = 0;

        static const vfc::int32_t AnglePrefixVal = vfc::BaseUnit;
        static const vfc::int32_t AnglePowerVal = 0;
    };

    struct SSubstituteRBInfoType
    {

        using self_unit_type = SSubstituteRBInfoType;
        using base_unit_type = SSubstituteRBInfoType;

        struct CSubstitutePixel
        {
        };

        struct CSubstitutePercentage
        {
        };

        using CDummyUnitPixelType = vfc::TSIType<CSubstitutePixel>;
        using CDummyUnitPercentageType = vfc::TSIType<CSubstitutePercentage>;

        enum
        {
            SIUnit = 0,
        };

        enum
        {
            SIFundamental = 1,
        };

        using pixel_unit_type = CDummyUnitPixelType;
        using percentage_unit_type = CDummyUnitPercentageType;
        using unit_type = vfc::CBasicType;

        static const vfc::int32_t PixelPrefixVal = vfc::BaseUnit;
        static const vfc::int32_t PixelPowerVal = 0;
        static const vfc::int32_t PercentagePrefixVal = vfc::BaseUnit;
        static const vfc::int32_t PercentagePowerVal = 0;

    };

    template<>
    struct TSIUnitMultiplicationPromote<CSubstituteInfoType, CSubstituteInfoType>
    {
        using unit_info_type = CSubstituteInfoType;
    };

    template<>
    struct TSIUnitRBMultiplicationPromote<SSubstituteRBInfoType, SSubstituteRBInfoType>
    {
        using unit_info_type = SSubstituteRBInfoType;
    };


    /// @tparam ValueType The base data type of the si unit type
    /// @tparam UserType Defines a specific UserType SIUnit
    /// @tparam CnvertPolicyType Defines the convert policy type
    template<class ValueType, class UserType = vfc::CDefaultType,
                                template<class, class, class> class ConvertPolicyType = vfc::TNoConvert>
    struct TSIUnitType
    {
        ///////////////////////////////////////////////
        ///////////////// length /////////////////////
        ///////////////////////////////////////////////

        // power = 1

        using si_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_kilo_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_mega_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_giga_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_tera_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_deci_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_centi_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_milli_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_micro_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_nano_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        // power = 2

        using si_square_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_square_kilo_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_cubic_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_cubic_kilo_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_metre_per_cubic_second_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_metre_second_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_cubic_deci_metre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_litre_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;


        ///////////////////////////////////////////////
        ///////////////// time /////////////////////
        ///////////////////////////////////////////////

        // power = 1

        using si_second_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_minute_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_hour_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_milli_second_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_micro_second_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        // 1 / s
        using si_per_second_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        //  1 / hr
        using si_per_hour_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        //  1 / s2
        using si_per_square_second_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        //  1 / hr2
        using si_per_square_hour_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_day_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_week_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_month_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_year_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;
        ///////////////////////////////////////////////
        ///////////////// Degree /////////////////////
        ///////////////////////////////////////////////

        using si_degree_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_degree_per_second_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_radian_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;


        ///////////////////////////////////////////////
        ///////////////// Mass /////////////////////
        ///////////////////////////////////////////////

        using si_gram_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_kilo_gram_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        ///////////////////////////////////////////////
        ///////////////// temperature /////////////////////
        ///////////////////////////////////////////////

        //  temperature based
        using si_kelvin_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        ///////////////////////////////////////////////
        ///////////////// ampere /////////////////////
        ///////////////////////////////////////////////

        using si_ampere_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_kilo_ampere_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_mega_ampere_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_giga_ampere_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_tera_ampere_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_deci_ampere_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_centi_ampere_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_milli_ampere_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_micro_ampere_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_nano_ampere_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        // 1 / A
        using si_per_ampere_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;


        ///////////////////////////////////////////////
        ///////////////// candela /////////////////////
        ///////////////////////////////////////////////

        using si_candela_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_kilo_candela_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_mega_candela_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_giga_candela_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_tera_candela_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_deci_candela_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_centi_candela_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_milli_candela_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_micro_candela_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_nano_candela_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        // 1 / cd
        using si_per_candela_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;


        ///////////////////////////////////////////////////////////////////////////
        //////////////////// Commonly used types //////////////////////////////////
        ///////////////////////////////////////////////////////////////////////////

        // Hz
        using si_hertz_t  = si_per_second_t;

        using si_joule_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_watt_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_kilo_watt_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;


        using si_bar_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_milli_bar_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_force_of_gravity_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;


        using si_lux_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_kilo_gram_metre_per_square_second_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        // newton metre
        using si_newton_metre_t  = si_joule_t;

        //Newton = mass * acceleration
        //Newton = Kg * m/s2
        using si_newton_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        //KiloNewton  = Kilo*Kilo gram*metre/s2
        //KiloNewton  = Mega gram*metre/s2
        //KiloNewton  = Mg * m/s2

        using si_kilo_newton_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        //  velocity
        using si_metre_per_second_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_kilometre_per_hour_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        //  acceleration
        using si_metre_per_square_second_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        using si_kilometre_per_square_hour_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        // wave number
        using si_wavenumber_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;

        // nil type
        using si_nil_t = vfc::TSIUnits<ValueType, CSubstituteInfoType, SSubstituteRBInfoType, UserType, ConvertPolicyType>;
    };

    /// @tparam UserType Defines a specific UserType SIUnit
    /// @tparam CnvertPolicyType Defines the convert policy type
    template<class UserType = vfc::CDefaultType,
                                        template<class, class, class> class ConvertPolicyType = vfc::TNoConvert>
    class TSIUnitType_i32 : public TSIUnitType<vfc::int32_t, UserType, ConvertPolicyType>
    {

    };

    /// @tparam UserType Defines a specific UserType SIUnit
    /// @tparam CnvertPolicyType Defines the convert policy type
    template<class UserType = vfc::CDefaultType,
                                        template<class, class, class> class ConvertPolicyType = vfc::TNoConvert>
    class TSIUnitType_f32 : public TSIUnitType<vfc::float32_t, UserType, ConvertPolicyType>
    {

    };

#ifdef VFC_ENABLE_FLOAT64_TYPE
    /// @tparam UserType Defines a specific UserType SIUnit
    /// @tparam CnvertPolicyType Defines the convert policy type
    template<class UserType = vfc::CDefaultType,
                                        template<class, class, class> class ConvertPolicyType = vfc::TNoConvert>
    class TSIUnitType_f64 : public TSIUnitType<vfc::float64_t, UserType, ConvertPolicyType>
    {

    };
#endif //VFC_ENABLE_FLOAT64_TYPE

}

#endif //VFC_SIUNITSSUBSTITUTE_TYPES_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_siunitssubstitute_types.hpp  $
//  Revision 1.4 2012/12/18 08:27:32MEZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - Replace tabs by 4 spaces (mantis 4199)
//  Revision 1.3 2012/02/22 10:33:40MEZ Gaurav Jain (RBEI/ESD1) (gaj2kor)
//  - Include guard is replaced to avoid the compilation error by the inclusion of vfc_siunits_types.hpp and vfc_siunitssubstitute_types.hpp in vfc_core_all. (mantis : 3489)
//  Revision 1.2 2010/09/13 20:13:51IST Jaeger Thomas (CC/EPV2) (JAT2HI)
//  - si units: add support for units used in Volkswagen AG DBC files (mantis3370)
//  Revision 1.1 2010/08/11 21:27:08IST Jaeger Thomas (CC/EPV2) (JAT2HI)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs2/appl_sw/versatile/pc_ivs2_vfc/devl/include/vfc/core/core.pj
//  Revision 1.3 2010/06/02 13:34:08MESZ Gaurav Jain (RBEI/ESB2) (gaj2kor)
//  -Introduction of RB Types as new template parameter. (Mantis :0003259)
//  Revision 1.2 2009/05/29 16:07:43GMT+05:30 Dhananjay N (RBEI/EAC1) (dhn1kor)
//  - change all spelling  meter to metre.(matis:2747)
//  Revision 1.1 2009/01/23 16:03:11IST Dilip Krishna (RBEI/EAC1) (dkn2kor)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/proposals/vfc_siunits/vfc_siunits.pj
//=============================================================================

