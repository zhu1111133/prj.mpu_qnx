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
///     $Source: vfc_siunits_types.hpp $
///     $Revision: 1.11 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2016/07/06 07:29:29MESZ $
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

    //=============================================================================
    //Base quantity length
    //=============================================================================
    using info_nano_metre_t = TUnitInfoType<
        CLengthType, Nano, 1,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_micro_metre_t = TUnitInfoType<
        CLengthType, Micro, 1,                    //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_milli_metre_t = TUnitInfoType<
        CLengthType, Milli, 1,                    //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_centi_metre_t = TUnitInfoType<
        CLengthType, Centi, 1,                    //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_deci_metre_t = TUnitInfoType<
        CLengthType, Deci, 1,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_metre_t = TUnitInfoType<
        CLengthType, BaseUnit, 1,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_kilo_metre_t = TUnitInfoType<
        CLengthType, Kilo, 1,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_mega_metre_t = TUnitInfoType<
        CLengthType, Mega, 1,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_giga_metre_t = TUnitInfoType<
        CLengthType, Giga, 1,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_tera_metre_t = TUnitInfoType<
        CLengthType, Tera, 1,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_per_metre_t = TUnitInfoType<
        CLengthType, BaseUnit, -1,                //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_per_metre_second_t = TUnitInfoType<
        CLengthType, BaseUnit, -1,                //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, -1,                  //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_per_square_metre_t = TUnitInfoType<
        CLengthType, BaseUnit, -2,                //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_per_square_metre_second_t = TUnitInfoType<
        CLengthType, BaseUnit, -2,                //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, -1,                  //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_square_metre_per_square_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 2,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, -2,                  //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_metre_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 1,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 1,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_square_metre_per_quad_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 2,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType,  sitime::Second, -4,           //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_square_metre_per_cubic_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 2,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType,  sitime::Second, -3,           //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_square_metre_per_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 2,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType,  sitime::Second, -1,           //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    struct CMileType
    {
        using si_base_unit_type = CLength;
        enum
        {
            ConversionRational = 0,
            FloatingOffset = 0,
            Num = 201168,
            Den = 125,
            Offset = 0,
        };


        //=============================================================================
        /// @tparam ValueType  the type holding metre information
        /// @param f_value_r  the value in metre to be converted to mile
        //=============================================================================
        template<class ValueType>
        inline static void doMultiply(ValueType& f_value_r)
        {
            f_value_r *= static_cast<ValueType>(1609.344);
        }

        //=============================================================================
        /// @tparam ValueType  the type holding mile information
        /// @param f_value_r  the value in miles to be converted to metre
        //=============================================================================
        template<class ValueType>
        inline static void doDivide(ValueType& f_value_r)
        {
            f_value_r /= static_cast<ValueType>(1609.344);
        }
    };

    using info_mile_t = TUnitInfoType<
        CMileType, BaseUnit, 1,                   //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;



    //=============================================================================
    //Base quantity area
    //=============================================================================
    using info_square_metre_t = TUnitInfoType<
        CLengthType, BaseUnit, 2,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    //=============================================================================
    //Base quantity volume
    //=============================================================================
    using info_cubic_metre_t = TUnitInfoType<
        CLengthType, BaseUnit, 3,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    // KiliMtr 2
    using info_square_kilo_metre_t = TUnitInfoType<
        CLengthType, Kilo, 2,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    // KiliMtr 3
    using info_cubic_kilo_metre_t = TUnitInfoType<
        CLengthType, Kilo, 3,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    //cubic decimetre = litre
    using info_cubic_deci_metre_t = TUnitInfoType<
        CLengthType, Deci, 3,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    // litre = dm ^ 3
    using info_litre_t = TUnitInfoType<
        CLengthType, Deci, 3,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    //=============================================================================
    //Base quantity time
    //=============================================================================

    using info_nano_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::NanoSecond, 1,         //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_micro_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::MicroSecond, 1,        //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_milli_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::MilliSecond, 1,        //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Second, 1,             //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_square_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Second, 2,             //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_minute_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Minute, 1,             //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_hour_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Hour, 1,               //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_day_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Day, 1,                //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_week_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Week, 1,               //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_month_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Month, 1,              //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_year_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Year, 1,               //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    //=============================================================================
    //Base quantity 1/time - hertz
    //=============================================================================

    using info_per_nano_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::NanoSecond, -1,        //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_per_micro_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::MicroSecond, -1,       //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_per_milli_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::MilliSecond, -1,       //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_per_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Second, -1,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_per_square_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Second, -2,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_per_minute_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Minute, -1,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_per_hour_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Hour, -1,              //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_per_square_hour_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Hour, -2,              //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    //=============================================================================
    //Base quantity angle
    //=============================================================================
    struct CSIDegreeType
    {
        using si_base_unit_type = CAngle;

        enum
        {
            ConversionRational = 0,
            FloatingOffset = 0,
        };

        // Good numerical approximation for Pi. The 355/113 approximation gives 7digits of precision which covers the float32 type (3.141593).
        // For float64 16digits are required, the value should be 3.141592653589793 (245850922 / 78256779)
        // Unfortunately 78256779 * 180 overflows, the smallest value possible is then 1725033 which gives only 13digits of precision (5419351 / 1725033)
        static const int32_t Num = 355;
        static const int32_t Den = (113 * 180);
        static const int32_t Offset = 0;

        //=============================================================================
        /// @tparam ValueType  the type holding degree information
        /// @param f_value_r  the value in degree to be converted to radian
        //=============================================================================
        template<class ValueType>
        inline static void doMultiply(ValueType& f_value_r)
        {
            // degree to radian conversion of non float types is not supported due to extreme rounding errors
            VFC_STATIC_ASSERT(TIsFloating<ValueType>::value);
            f_value_r *= static_cast<ValueType>(typedDegree2Radian<ValueType>());
        }

        //=============================================================================
        /// @tparam ValueType  the type holding radian information
        /// @param f_value_r  the value in radian to be converted to metre
        //=============================================================================
        template<class ValueType>
        inline static void doDivide(ValueType& f_value_r)
        {
            // radian to degree conversion of non float types is not supported due to extreme rounding errors
            VFC_STATIC_ASSERT(TIsFloating<ValueType>::value);
            f_value_r /= static_cast<ValueType>(typedDegree2Radian<ValueType>());
        }
    };

    using info_radian_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 1,                  //Angle
        CBasicType>;

    using info_degree_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CSIDegreeType, BaseUnit, 1,               //Angle
        CBasicType>;


   using info_degree_per_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, -1,                  //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CSIDegreeType, BaseUnit, 1,               //Angle
        CBasicType>;


    using info_square_radian_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 2,                  //Angle
        CBasicType>;

    using info_per_radian_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, -1,                 //Angle
        CBasicType>;

    using info_per_square_radian_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, -2,                 //Angle
        CBasicType>;

    using info_radian_per_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, -1,                  //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 1,                  //Angle
        CBasicType>;

    using info_radian_per_square_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, -2,                  //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 1,                  //Angle
        CBasicType>;

    using info_square_radian_per_square_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, -2,                  //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 2,                  //Angle
        CBasicType>;

    //=============================================================================
    //Base quantity mass
    //=============================================================================
    using info_gram_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 1,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_kilo_gram_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, Kilo, 1,                       //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_ton_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, Mega, 1,                       //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_milli_gram_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, Milli, 1,                      //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_micro_gram_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, Micro, 1,                      //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    //=============================================================================
    //Base quantity temperature
    //=============================================================================
    struct CCelsiusType
    {
        using si_base_unit_type = CTemperature;

        enum
        {
            ConversionRational = 1,
            FloatingOffset = 0,
        };

        static const int32_t Num = 1;
        static const int32_t Den = 1;
        static const int32_t Offset = 273;
    };

    using info_kelvin_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 1,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_celsius_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CCelsiusType, BaseUnit, 1,                //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    //=============================================================================
    //Base quantity Ampere
    //=============================================================================

    using info_nano_ampere_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, Nano, 1,                    //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_micro_ampere_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, Micro, 1,                   //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_milli_ampere_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, Milli, 1,                   //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_centi_ampere_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, Centi, 1,                   //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_deci_ampere_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, Deci, 1,                    //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_ampere_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 1,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_kilo_ampere_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, Kilo, 1,                    //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_mega_ampere_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, Mega, 1,                    //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_giga_ampere_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, Giga, 1,                    //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_tera_ampere_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, Tera, 1,                    //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_per_ampere_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, -1,               //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    //=============================================================================
    //Base quantity Candela ( cd )
    //=============================================================================

    using info_nano_candela_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, Nano, 1,          //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_micro_candela_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, Micro, 1,         //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_milli_candela_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, Milli, 1,         //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_centi_candela_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, Centi, 1,         //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_deci_candela_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, Deci, 1,          //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_candela_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 1,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_kilo_candela_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, Kilo, 1,          //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_mega_candela_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, Mega, 1,          //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_giga_candela_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, Giga, 1,          //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_tera_candela_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, Tera, 1,          //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;




    // 1 / cd
    using info_per_candela_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, -1,     //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    //Newton = mass * acceleration
    //Newton = Kg * m/s2
    using info_kilo_gram_metre_per_square_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 1,                 //Length
        CMassType, Kilo, 1,                       //Mass
        CTimeType, sitime::Second, -2,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    //Newton = mass * acceleration
    //Newton = Kg * m/s2
   using info_newton_t = TUnitInfoType<
        CLengthType, BaseUnit, 1,                 //Length
        CMassType, Kilo, 1,                       //Mass
        CTimeType, sitime::Second, -2,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

   // same as newton
   using info_force_of_gravity_t = TUnitInfoType<
        CLengthType, BaseUnit, 1,                 //Length
        CMassType, Kilo, 1,                       //Mass
        CTimeType, sitime::Second, -2,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    // Kilo Newton = 10^3 Kg m/s2  = Mg.m/s2
    using info_kilo_newton_t = TUnitInfoType<
        CLengthType, BaseUnit, 1,                 //Length
        CMassType, Mega, 1,                       //Mass
        CTimeType, sitime::Second, -2,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    // joule ( KG * (m2/s2) ) == N M
    using info_joule_t = TUnitInfoType<
        CLengthType, BaseUnit, 2,                 //Length
        CMassType, Kilo, 1,                       //Mass
        CTimeType, sitime::Second, -2,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;
    // J = Nm
    using info_newton_metre_t = info_joule_t;

    // watt = Joule/second = N m / s
    // watt = Kg * m2 / s3
    using info_watt_t = TUnitInfoType<
        CLengthType, BaseUnit, 2,                 //Length
        CMassType, Kilo, 1,                       //Mass
        CTimeType, sitime::Second, -3,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    // kilowatt = kilo* Kg * m2 / s3
    // kilowatt = Mg * m2 / s3
    using info_kilo_watt_t = TUnitInfoType<
        CLengthType, BaseUnit, 2,                 //Length
        CMassType, Mega, 1,                       //Mass
        CTimeType, sitime::Second, -3,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    //pascal=force/area= kg / (m s2)
    using info_pascal_t = TUnitInfoType<
        CLengthType, BaseUnit, -1,                //Length
        CMassType, Kilo, 1,                       //Mass
        CTimeType, BaseUnit, -2,                  //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    // kilopascal = kilo * kg / (m s^2)
    // kilopascal = Mg / (m s^2)
    using info_kilo_pascal_t = TUnitInfoType<
        CLengthType, BaseUnit, -1,                //Length
        CMassType, Mega, 1,                       //Mass
        CTimeType, BaseUnit, -2,                  //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    //10^5Kg/(m.s^2) = 10^9g/(dm.s^2) = Bar
    using info_bar_t = TUnitInfoType<
        CLengthType, Deca, -1,                    //Length
        CMassType, Giga, 1,                       //Mass
        CTimeType, BaseUnit, -2,                  //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    // bar = 10^9g/(dm.s^2)
    // milli bar = 10^-3*bar = 10^6g/(dm.s^2)
    using info_milli_bar_t = TUnitInfoType<
        CLengthType, Deca, -1,                    //Length
        CMassType, Mega, 1,                       //Mass
        CTimeType, BaseUnit, -2,                  //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    // 1 lx = 1 lm*m-2 = 1 cd* sr*m-2
    // sr = steradian
    // The steradian is dimensionless because 1 sr = m2*m-2 = 1
    // assumed steradian = 1
    // http://en.wikipedia.org/wiki/Lux
    // http://en.wikipedia.org/wiki/Steradian

    using info_lux_t = TUnitInfoType<
        CLengthType, BaseUnit, -2,                //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 1,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    // Volt = (kg * m^2)/(A * s^3)
    using info_volt_t = TUnitInfoType<
        CLengthType, BaseUnit, 2,                 //Length
        CMassType, Kilo, 1,                       //Mass
        CTimeType, BaseUnit, -3,                  //Time
        CCurrentType, BaseUnit, -1,               //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_metre_per_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 1,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Second, -1,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_kilometre_per_hour_t = TUnitInfoType<
        CLengthType, Kilo, 1,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Hour, -1,              //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    using info_miles_per_hour_t = TUnitInfoType<
        CMileType, BaseUnit, 1,                   //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Hour, -1,              //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;


    using info_metre_per_square_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 1,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Second, -2,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

   using info_kilometre_per_square_hour_t = TUnitInfoType<
        CLengthType, Kilo, 1,                     //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Hour, -2,              //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

   using info_metre_per_cubic_second_t = TUnitInfoType<
        CLengthType, BaseUnit, 1,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, sitime::Second, -3,            //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    //=============================================================================
    //Base quantity slope
    //=============================================================================
    using info_slope_t = TUnitInfoType<
        CLengthType, BaseUnit, 0,                 //Length
        CMassType, BaseUnit, 0,                   //Mass
        CTimeType, BaseUnit, 0,                   //Time
        CCurrentType, BaseUnit, 0,                //Current
        CTemperatureType, BaseUnit, 0,            //Temperature
        CAmountOfSubstanceType, BaseUnit, 0,      //AmountOfSubstance
        CLuminousIntensityType, BaseUnit, 0,      //LuminousIntensity
        CAngleType, BaseUnit, 0,                  //Angle
        CBasicType>;

    // the word scalar should to be more intuitive for most developers
    using info_scalar_t = info_slope_t;

    //=============================================================================
    //Base quantity pixel
    //=============================================================================
    using info_pixel_t = TRBInfoType<
        CPixelType, BaseUnit, 1,              //Pixel
        CPercentageType, BaseUnit, 0,         //Percentage
        CBasicType>                            ;

    using info_square_pixel_t = TRBInfoType<
        CPixelType, BaseUnit, 2,              //Pixel
        CPercentageType, BaseUnit, 0,         //Percentage
        CBasicType>                            ;

    using info_per_pixel_t = TRBInfoType<
        CPixelType, BaseUnit, -1,             //Pixel
        CPercentageType, BaseUnit, 0,         //Percentage
        CBasicType>                            ;

    using info_per_square_pixel_t = TRBInfoType<
        CPixelType, BaseUnit, -2,             //Pixel
        CPercentageType, BaseUnit, 0,         //Percentage
        CBasicType>                            ;

    using info_percentage_t = TRBInfoType<
        CPixelType, BaseUnit, 0,              //Pixel
        CPercentageType, BaseUnit, 1,         //Percentage
        CBasicType>                            ;


}


namespace vfc
{   // open namespace vfc

    //============================================================
    //SIUnits common typedefs
    /// @tparam ValueType  the type used to store the SI unit information
    /// @tparam UserType  custom type definable by the user
    /// @tparam ConvertPolicyType  template template argument for converting different SIUnits
    //============================================================

    template<class ValueType, class UserType = CDefaultType,
                                    template<class, class, class> class ConvertPolicyType = TConvert>
    struct TSIUnitType
    {

        ///////////////////////////////////////////////
        ///////////////// length /////////////////////
        ///////////////////////////////////////////////

        // power = 1

        using si_metre_t = TSIUnits<ValueType, info_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_kilo_metre_t = TSIUnits<ValueType, info_kilo_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_mega_metre_t = TSIUnits<ValueType, info_mega_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_giga_metre_t = TSIUnits<ValueType, info_giga_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_tera_metre_t = TSIUnits<ValueType, info_tera_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_deci_metre_t = TSIUnits<ValueType, info_deci_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_centi_metre_t = TSIUnits<ValueType, info_centi_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_milli_metre_t = TSIUnits<ValueType, info_milli_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_micro_metre_t = TSIUnits<ValueType, info_micro_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_nano_metre_t = TSIUnits<ValueType, info_nano_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_metre_second_t = TSIUnits<ValueType, info_metre_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_mile_t = TSIUnits<ValueType, info_mile_t, info_rbnil_type, UserType, ConvertPolicyType>;

      // power = 2

        using si_square_metre_t = TSIUnits<ValueType, info_square_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_square_kilo_metre_t = TSIUnits<ValueType, info_square_kilo_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_cubic_metre_t = TSIUnits<ValueType, info_cubic_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_cubic_kilo_metre_t = TSIUnits<ValueType, info_cubic_kilo_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_cubic_deci_metre_t = TSIUnits<ValueType, info_cubic_deci_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        //litre = cubic decimetre
        using si_litre_t = TSIUnits<ValueType, info_litre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_square_metre_per_square_second_t = TSIUnits<ValueType, info_square_metre_per_square_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_square_metre_per_cubic_second_t = TSIUnits<ValueType, info_square_metre_per_cubic_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_square_metre_per_quad_second_t = TSIUnits<ValueType, info_square_metre_per_quad_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_square_metre_per_second_t = TSIUnits<ValueType, info_square_metre_per_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_per_metre_second_t = TSIUnits<ValueType, info_per_metre_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_per_square_metre_t = TSIUnits<ValueType, info_per_square_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_per_square_metre_second_t = TSIUnits<ValueType, info_per_square_metre_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_per_metre_t = TSIUnits<ValueType, info_per_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;

        ///////////////////////////////////////////////
        ///////////////// time /////////////////////
        ///////////////////////////////////////////////

        // power = 1

        using si_second_t = TSIUnits<ValueType, info_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_minute_t = TSIUnits<ValueType, info_minute_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_hour_t = TSIUnits<ValueType, info_hour_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_milli_second_t = TSIUnits<ValueType, info_milli_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_micro_second_t = TSIUnits<ValueType, info_micro_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_nano_second_t = TSIUnits<ValueType, info_nano_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        // 1 / s
        using si_per_second_t = TSIUnits<ValueType, info_per_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        //  1 / hr
        using si_per_hour_t = TSIUnits<ValueType, info_per_hour_t, info_rbnil_type, UserType, ConvertPolicyType>;


        //  1 / s2
        using si_per_square_second_t = TSIUnits<ValueType, info_per_square_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        //  s2
        using si_square_second_t = TSIUnits<ValueType, info_square_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        //  1 / hr2
        using si_per_square_hour_t = TSIUnits<ValueType, info_per_square_hour_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_day_t = TSIUnits<ValueType, info_day_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_week_t = TSIUnits<ValueType, info_week_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_month_t = TSIUnits<ValueType, info_month_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_year_t = TSIUnits<ValueType, info_year_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_per_minute_t = TSIUnits<ValueType, info_per_minute_t, info_rbnil_type, UserType, ConvertPolicyType>;


        ///////////////////////////////////////////////
        ///////////////// Degree /////////////////////
        ///////////////////////////////////////////////

        using si_degree_t = TSIUnits<ValueType, info_degree_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_degree_per_second_t = TSIUnits<ValueType, info_degree_per_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_radian_t = TSIUnits<ValueType, info_radian_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_square_radian_t = TSIUnits<ValueType, info_square_radian_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_per_square_radian_t = TSIUnits<ValueType, info_per_square_radian_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_per_radian_t = TSIUnits<ValueType, info_per_radian_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_radian_per_second_t = TSIUnits<ValueType, info_radian_per_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_radian_per_square_second_t = TSIUnits<ValueType, info_radian_per_square_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_square_radian_per_square_second_t = TSIUnits<ValueType, info_square_radian_per_square_second_t, info_rbnil_type, UserType, ConvertPolicyType>;


        ///////////////////////////////////////////////
        ///////////////// Mass /////////////////////
        ///////////////////////////////////////////////

        using si_gram_t = TSIUnits<ValueType, info_gram_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_kilo_gram_t = TSIUnits<ValueType, info_kilo_gram_t, info_rbnil_type, UserType, ConvertPolicyType>;

        ///////////////////////////////////////////////
        ///////////////// temperature /////////////////////
        ///////////////////////////////////////////////

        //  temperature based
        using si_kelvin_t = TSIUnits<ValueType, info_kelvin_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_celsius_t = TSIUnits<ValueType, info_celsius_t, info_rbnil_type, UserType, ConvertPolicyType>;

        ///////////////////////////////////////////////
        ///////////////// ampere /////////////////////
        ///////////////////////////////////////////////

        using si_ampere_t = TSIUnits<ValueType, info_ampere_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_kilo_ampere_t = TSIUnits<ValueType, info_kilo_ampere_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_mega_ampere_t = TSIUnits<ValueType, info_mega_ampere_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_giga_ampere_t = TSIUnits<ValueType, info_giga_ampere_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_tera_ampere_t = TSIUnits<ValueType, info_tera_ampere_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_deci_ampere_t = TSIUnits<ValueType, info_deci_ampere_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_centi_ampere_t = TSIUnits<ValueType, info_centi_ampere_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_milli_ampere_t = TSIUnits<ValueType, info_milli_ampere_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_micro_ampere_t = TSIUnits<ValueType, info_micro_ampere_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_nano_ampere_t = TSIUnits<ValueType, info_nano_ampere_t, info_rbnil_type, UserType, ConvertPolicyType>;

        // 1 / A
        using si_per_ampere_t = TSIUnits<ValueType, info_per_ampere_t, info_rbnil_type, UserType, ConvertPolicyType>;


        ///////////////////////////////////////////////
        ///////////////// candela /////////////////////
        ///////////////////////////////////////////////

        using si_candela_t = TSIUnits<ValueType, info_candela_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_kilo_candela_t = TSIUnits<ValueType, info_kilo_candela_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_mega_candela_t = TSIUnits<ValueType, info_mega_candela_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_giga_candela_t = TSIUnits<ValueType, info_giga_candela_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_tera_candela_t = TSIUnits<ValueType, info_tera_candela_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_deci_candela_t = TSIUnits<ValueType, info_deci_candela_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_centi_candela_t = TSIUnits<ValueType, info_centi_candela_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_milli_candela_t = TSIUnits<ValueType, info_milli_candela_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_micro_candela_t = TSIUnits<ValueType, info_micro_candela_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_nano_candela_t = TSIUnits<ValueType, info_nano_candela_t, info_rbnil_type, UserType, ConvertPolicyType>;

        // 1 / cd
        using si_per_candela_t = TSIUnits<ValueType, info_per_candela_t, info_rbnil_type, UserType, ConvertPolicyType>;


        ///////////////////////////////////////////////////////////////////////////
        //////////////////// Commonly used types //////////////////////////////////
        ///////////////////////////////////////////////////////////////////////////

        // Hz
        using si_hertz_t  = si_per_second_t;

        // rpm
        using si_revolutions_per_minute_t = si_per_minute_t;

        using si_kilo_gram_metre_per_square_second_t = TSIUnits<ValueType, info_kilo_gram_metre_per_square_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_newton_t = TSIUnits<ValueType, info_newton_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_force_of_gravity_t = TSIUnits<ValueType, info_force_of_gravity_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_kilo_newton_t = TSIUnits<ValueType, info_kilo_newton_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_joule_t = TSIUnits<ValueType, info_joule_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_watt_t = TSIUnits<ValueType, info_watt_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_kilo_watt_t = TSIUnits<ValueType, info_kilo_watt_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_bar_t = TSIUnits<ValueType, info_bar_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_milli_bar_t = TSIUnits<ValueType, info_milli_bar_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_pascal_t = TSIUnits<ValueType, info_pascal_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_kilo_pascal_t = TSIUnits<ValueType, info_kilo_pascal_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_lux_t = TSIUnits<ValueType, info_lux_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_volt_t = TSIUnits<ValueType, info_volt_t, info_rbnil_type, UserType, ConvertPolicyType>;

        // newton metre
        using si_newton_metre_t  = si_joule_t;

        //  velocity
        using si_metre_per_second_t = TSIUnits<ValueType, info_metre_per_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_kilometre_per_hour_t = TSIUnits<ValueType, info_kilometre_per_hour_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_miles_per_hour_t = TSIUnits<ValueType, info_miles_per_hour_t, info_rbnil_type, UserType, ConvertPolicyType>;

        //  acceleration
        using si_metre_per_square_second_t = TSIUnits<ValueType, info_metre_per_square_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        using si_kilometre_per_square_hour_t = TSIUnits<ValueType, info_kilometre_per_square_hour_t, info_rbnil_type, UserType, ConvertPolicyType>;

        //metre_per_cubic_second
        using si_metre_per_cubic_second_t = TSIUnits<ValueType, info_metre_per_cubic_second_t, info_rbnil_type, UserType, ConvertPolicyType>;

        // wave number
        using si_wavenumber_t = TSIUnits<ValueType, info_per_metre_t, info_rbnil_type, UserType, ConvertPolicyType>;


        ///////////////////////////////////////////////
        ///////////////// slope /////////////////////
        ///////////////////////////////////////////////

        using si_slope_t = TSIUnits<ValueType, info_slope_t, info_rbnil_type, UserType, ConvertPolicyType>;

        // the word scalar should to be more intuitive for most developers
        using si_scalar_t = si_slope_t;

        ///////////////////////////////////////////////
        ///////////////// pixel /////////////////////
        ///////////////////////////////////////////////

        using si_pixel_t = TSIUnits<ValueType, info_nil_type, info_pixel_t, UserType, ConvertPolicyType>;

        using si_square_pixel_t = TSIUnits<ValueType, info_nil_type, info_square_pixel_t, UserType, ConvertPolicyType>;

        using si_per_pixel_t = TSIUnits<ValueType, info_nil_type, info_per_pixel_t, UserType, ConvertPolicyType>;

        using si_per_square_pixel_t = TSIUnits<ValueType, info_nil_type, info_per_square_pixel_t, UserType, ConvertPolicyType>;

        using si_pixel_per_radian_t = TSIUnits<ValueType, info_per_radian_t, info_pixel_t, UserType, ConvertPolicyType>;

        using si_percent_t = TSIUnits<ValueType, info_nil_type, info_percentage_t, UserType, ConvertPolicyType>;

        using si_percent_per_second_t = TSIUnits<ValueType, info_per_second_t, info_percentage_t, UserType, ConvertPolicyType>;

        using si_percent_of_force_of_gravity_t = TSIUnits<ValueType, info_force_of_gravity_t, info_percentage_t, UserType, ConvertPolicyType>;

        // nil type
        using si_nil_t = TSIUnits<ValueType, info_nil_type, info_rbnil_type, UserType, ConvertPolicyType>;
    };

    //=========================================================================
    // TSIUnitType_i32
    //-------------------------------------------------------------------------
    /// Specialization of trait to identify the type promotion for SIunits.
    //=========================================================================
    template < class UserType = CDefaultType,
                                    template<class , class, class> class ConvertPolicyType = TConvert>
    class TSIUnitType_i32 : public TSIUnitType<int32_t, UserType, ConvertPolicyType>
    {

    };

    //=========================================================================
    // TSIUnitType_f32
    //-------------------------------------------------------------------------
    /// Specialization of trait to identify the type promotion for SIunits.
    //=========================================================================
    template <class UserType = CDefaultType,
                                    template<class , class, class> class ConvertPolicyType = TConvert>
    class TSIUnitType_f32 : public TSIUnitType<float32_t, UserType, ConvertPolicyType>
    {

    };

#ifdef VFC_ENABLE_FLOAT64_TYPE
    template <class UserType = CDefaultType,
                                    template<class , class, class> class ConvertPolicyType = TConvert>
    class TSIUnitType_f64 : public TSIUnitType<float64_t, UserType, ConvertPolicyType>
    {

    };
#endif //VFC_ENABLE_FLOAT64_TYPE

    //=========================================================================
    // TRectAreaTypeTraits
    //-------------------------------------------------------------------------
    /// Specialization of trait to identify the type promotion for SIunits.
    /// @author gaj2kor
    /// @ingroup vfc_group_core_types
    //=========================================================================
    template <  class ValueType,
                class UnitInfoType,
                class RBInfoType,
                class UserType,
                template<class, class, class> class ConvertPolicyType>
    struct TRectAreaTypeTraits<
    TSIUnits<ValueType,UnitInfoType,RBInfoType,UserType,ConvertPolicyType>
    >
    {
        VFC_STATIC_ASSERT(!(TIsUnsignedArithmetic<ValueType>::value));

        using area_type = typename TSIUnits<
                                ValueType,UnitInfoType,
                                RBInfoType,UserType,ConvertPolicyType>::sqr_promoted_type;

    };

}// closed namespace vfc

#endif //VFC_SIUNITS_TYPES_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_siunits_types.hpp  $
//  Revision 1.11 2016/07/06 07:29:29MESZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - Add SI units for miles and miles per hour (mantis0005173)
//  Revision 1.10 2014/09/19 15:56:27MESZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - vfc_siunits: correct the Degree/Radian handling (mantis0004533)
//  Revision 1.9 2014/01/28 11:50:29MEZ Jaeger Thomas (CC-DA/EPV2) (JAT2HI)
//  - vfc_siunits: replace tabs by 4 spaces (mantis0004394)
//  Revision 1.8 2013/11/08 14:19:21MEZ Jaeger Thomas (CC-DA/EPV2) (JAT2HI)
//  -  Provide SIUnits convenience types in more than just float32 (mantis4186)
//  Revision 1.7 2013/05/15 09:55:26MESZ Jaeger Thomas (CC-DA/EPV2) (JAT2HI)
//  - add two more si unit conventient types metre_pixel, radian_per_square_second (mantis4174)
//  Revision 1.6 2013/05/15 08:41:11MESZ Jaeger Thomas (CC-DA/EPV2) (JAT2HI)
//  - add further si unit types per_square_metre_second, per_metre_second (mantis4249)
//  Revision 1.5 2012/12/18 08:27:32MEZ Jaeger Thomas (CC/EPV2) (JAT2HI)
//  - Replace tabs by 4 spaces (mantis 4199)
//  Revision 1.4 2012/10/24 15:52:11IST Sudhakar Nannapaneni (RBEI/ESD1) (SNU5KOR)
//  -Added support for the new module TRect under core (mantis3349)
//  Revision 1.3 2012/08/17 11:53:09IST Gaurav Jain (RBEI/ESD1) (gaj2kor)
//  - Added info_square_second_t in vfc_siunits_types.hpp. (mantis 4162)
//  Revision 1.2 2010/09/13 20:13:53IST Jaeger Thomas (CC/EPV2) (JAT2HI)
//  - si units: add support for units used in Volkswagen AG DBC files (mantis3370)
//  Revision 1.1 2010/08/11 21:27:08IST Jaeger Thomas (CC/EPV2) (JAT2HI)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs2/appl_sw/versatile/pc_ivs2_vfc/devl/include/vfc/core/core.pj
//  Revision 1.11 2010/06/02 13:34:06MESZ Gaurav Jain (RBEI/ESB2) (gaj2kor)
//  -Introduction of RB Types as new template parameter. (Mantis :0003259)
//  Revision 1.10 2010/03/12 19:17:24GMT+05:30 Jaeger Thomas (CC/ESV2) (JAT2HI)
//  - fixed compiler warning (mantis3253)
//  Revision 1.9 2010/03/11 06:23:23CET Gaurav Jain (RBEI/EAC1) (gaj2kor)
//  -Inclusion of new SIUnits UserType (like "pixel", "coord system").
//  Revision 1.8 2009/07/31 18:41:50GMT+05:30 Gaurav Jain (RBEI/EAC1) (gaj2kor)
//  -Support for different offsets in the siunits implementation, for units like temperature Kelvin and Celsius. (mantis 2975)
//  Revision 1.7 2009/05/29 16:07:46GMT+05:30 Dhananjay N (RBEI/EAC1) (dhn1kor)
//  - change all spelling  meter to metre.(matis:2747)
//  Revision 1.6 2009/01/23 16:01:22IST Dilip Krishna (RBEI/EAC1) (dkn2kor)
//  - interface fixed with default template parameters
//  Revision 1.5 2008/12/30 09:14:26IST Dilip Krishna (RBEI/EAC1) (dkn2kor)
//  - compilation problem due to policy type in gcc corrected
//  Revision 1.4 2008/12/11 17:01:12IST Dilip Krishna (RBEI/EAE6) (dkn2kor)
//  - major redesign to accomodate the conversion between different types
//  Revision 1.3 2008/09/22 18:51:08IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  - added the convenience typedefs with "open" user type(Mantis :- 0002352)
//  Revision 1.2 2008/09/17 11:17:44IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  -add convenience typedefs for siunits_types (mantis:- 0002322)
//  -add support for electric current (A) (mantis:- 2328)
//  -add support for Candela (mantis:- 2340)
//  Revision 1.1 2008/08/20 18:24:53IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/proposals/vfc_siunits/vfc_siunits.pj
//=============================================================================

