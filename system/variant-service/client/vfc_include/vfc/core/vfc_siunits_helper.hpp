/// @copyright Copyright (C) 2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Infrastructure for SI unit functionality
/// Original Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI)

#ifndef RB_VFC_SIUNITS_HELPER_HPP_INCLUDED
#define RB_VFC_SIUNITS_HELPER_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"           // vfc::int64_t
#include "vfc/core/vfc_static_assert.hpp"   // VFC_STATIC_ASSERT
#include "vfc/core/vfc_math.hpp"            // G_DEG2RAD
#include "vfc/core/vfc_metaprog.hpp"        // TIf

namespace vfc
{

    namespace intern
    {
        /// helper function for comparing values from different (typed) enums in assertions.
        /// Conversion from typed enums is performed on function call.
        constexpr inline bool isSameVal(int64_t val1, int64_t val2)
        {
            return (val1 == val2);
        }
    }

    /// Domains for units. Covers SI units and RB extensions.
    /// Used a parameter for helpers like @sa domainUnit_t and @sa domainPower_t
    enum class EUnitDomain : int32_t
    {
        Length,
        Mass,
        Time,
        Current,
        Temperature,
        AmountOfSubstance,
        LuminousIntensity,
        Angle,
        // RB extensions
        Pixel,
        Percentage,
        // Meta/Base type
        Unit
    };

    /// Info class for collecting infos regarding one domain.
    /// @tparam UnitTypeParam domain specific unit type, usually TSIType<>
    /// @tparam PrefixValueParam prefix (scaling) value
    /// @tparam PowerValueParam integer exponent of corresponding unit
    template<class UnitTypeParam, int32_t PrefixValueParam, int32_t PowerValueParam>
    struct TDomainInfos
    {
        using UnitType = UnitTypeParam;
        using PrefixValue = TIntegralConstant<int32_t, PrefixValueParam>;
        using PowerValue  = TIntegralConstant<int32_t, PowerValueParam>;
    };

    /// Base template for extracting domain specific information from
    /// TUnitInfoType and TRBInfoType. This must be a proper template class as
    /// we need partial specialization.
    template<EUnitDomain domain, class UnitInfoType>
    struct TDomainInfosExtractor;

    /// shorthand alias for accessing extracted domain infos
    template<EUnitDomain domain, class UnitInfoType>
    using domainInfos_t = TDomainInfosExtractor<domain, UnitInfoType>;

    /// shorthand alias for domain type (no need for typename)
    template<EUnitDomain domain, class UnitInfoType>
    using domainUnit_t = typename domainInfos_t<domain, UnitInfoType>::UnitType;

    /// shorthand alias to access domain power. @note the TIntegralConstant
    /// member is returned, use domainPower_t<domain,InfoType>::value to access
    /// the value.
    template<EUnitDomain domain, class UnitInfoType>
    using domainPower_t = typename domainInfos_t<domain, UnitInfoType>::PowerValue;

    enum ESiPrefix : vfc::int32_t
    {
        Yocto = -24,
        Zepto = -21,
        Atto = -18,
        Femto = -15,
        Pico = -12,
        Nano = -9,
        Micro = -6,
        Milli = -3,
        Centi = -2,
        Deci = -1,
        Nil = 0,
        BaseUnit = 0,
        Deca = 1,
        Hecto = 2,
        Kilo = 3,
        Mega = 6,
        Giga = 9,
        Tera = 12,
        Peta = 15,
        Exa = 18,
        Zetta = 21,
        Yotta = 24,
    };

    using integer_type = vfc::int64_t;

    struct CHasZero
    {
    };

    struct CHasOne
    {
    };

    template<integer_type InputValue, class TrailingValueType>
    struct TCountTrailingZerosIntern
    {
        enum
        {
            ZeroCount = 0,
        };
    };

    template<integer_type InputValue>
    struct TCountTrailingZerosIntern<InputValue, CHasZero>
    {
        enum
        {
            ZeroCount = 1 + TCountTrailingZerosIntern<(InputValue >> 1),
            typename vfc::TIf<(((InputValue >> 1) & 0x1)==0), CHasZero, CHasOne>::type>::ZeroCount,
        };
    };

    //=============================================================================
    //    TCountTrailingZeros<>
    //-----------------------------------------------------------------------------
    /// Template Metaprogram for counting the trailing zeroes of an integer value
    /// at compile time
    /// @tparam InputValue  the integral value of which the trailing zeroes will be counted
    //=============================================================================
    template<integer_type InputValue>
    struct TCountTrailingZeros
    {
        enum
        {
            ZeroCount = TCountTrailingZerosIntern<InputValue,
            typename vfc::TIf<((InputValue & 0x1)==0), CHasZero, CHasOne>::type>::ZeroCount,
        };
    };

    //=============================================================================
    //    TIsDivisible<>
    //-----------------------------------------------------------------------------
    /// Template Metaprogram for checking if a fraction is divisible by a given divisor
    /// @tparam NumValue  the numerator as integral value
    /// @tparam DenValue  the denominator as integral value
    /// @tparam DivisorValue  the divisor for which is checked if the numerator and denominator is divisible
    //=============================================================================
    template<integer_type NumValue, integer_type DenValue, integer_type DivisorValue>
    struct TIsDivisible
    {
        enum
        {
            NumIsDivisible = ((NumValue % DivisorValue) == 0) ? 1 : 0,
        };

        enum
        {
            DenIsDivisible = ((DenValue % DivisorValue) == 0) ? 1 : 0,
        };

        enum
        {
            IsDivisible = (static_cast<bool>(NumIsDivisible) && static_cast<bool>(DenIsDivisible)) ? 1 : 0,
        };

        using type = typename vfc::TIf<(IsDivisible==1), vfc::true_t, vfc::false_t>::type;
    };

    //=============================================================================
    //    TIsMultPowAng<>
    //-----------------------------------------------------------------------------
    /// Template Metaprogram for checking if a fraction is divisible by a given divisor
    /// Checks if the angle unit type must disappear after multiplication
    /// ex: [m] * [rad] = [m]; [1/m] * [1/rad] = [1/m]; [rad] * [1/s] = [rad/s]; [s] * [1/rad] = [s/rad];
    /// The power of any unit must have the opposite sign than the power of the angle, so that the angle unit stays
    /// if (a * b <= 0) then they have opposite signs
    /// @tparam UnitInfo1Type - First SIUnit type
    /// @tparam UnitInfo2Type - Second SIUnit type
    //=============================================================================
    template<class UnitInfo1Type, class UnitInfo2Type>
    struct TIsMultPowAng
    {
        enum {
            value = (
                        (( (UnitInfo1Type::LengthPowerVal + UnitInfo2Type::LengthPowerVal) *
                            (UnitInfo1Type::AnglePowerVal + UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::MassPowerVal + UnitInfo2Type::MassPowerVal) *
                            (UnitInfo1Type::AnglePowerVal + UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::TimePowerVal + UnitInfo2Type::TimePowerVal) *
                            (UnitInfo1Type::AnglePowerVal + UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::CurrentPowerVal + UnitInfo2Type::CurrentPowerVal) *
                            (UnitInfo1Type::AnglePowerVal + UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::TemperaturePowerVal + UnitInfo2Type::TemperaturePowerVal) *
                            (UnitInfo1Type::AnglePowerVal + UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::AmountOfSubstancePowerVal + UnitInfo2Type::AmountOfSubstancePowerVal) *
                            (UnitInfo1Type::AnglePowerVal + UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::LuminousIntensityPowerVal + UnitInfo2Type::LuminousIntensityPowerVal) *
                            (UnitInfo1Type::AnglePowerVal + UnitInfo2Type::AnglePowerVal) ) <= 0 )
            )
        };
    };

    // Checks if the angle unit type must disappear after division
    // ex: [s] / [rad] = [s/rad]; [rad] / [s] = [rad/s]; [rad] / [1/m] = [m]; [m] / [1/rad] = [m];
    // The power of any unit must have the opposite sign than the power of the angle, so that the angle unit stays
    // if (a * b <= 0) then they have opposite signs
    ///
    ///
    ///@tparam UnitInfo1Type - First SIUnit type
    ///@tparam UnitInfo2Type - Second SIUnit type
    ///
    template<class UnitInfo1Type, class UnitInfo2Type>
    struct TIsDivPowAng
    {
        enum {
            value = (
                        (( (UnitInfo1Type::LengthPowerVal - UnitInfo2Type::LengthPowerVal) *
                            (UnitInfo1Type::AnglePowerVal - UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::MassPowerVal - UnitInfo2Type::MassPowerVal) *
                            (UnitInfo1Type::AnglePowerVal - UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::TimePowerVal - UnitInfo2Type::TimePowerVal) *
                            (UnitInfo1Type::AnglePowerVal - UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::CurrentPowerVal - UnitInfo2Type::CurrentPowerVal) *
                            (UnitInfo1Type::AnglePowerVal - UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::TemperaturePowerVal - UnitInfo2Type::TemperaturePowerVal) *
                            (UnitInfo1Type::AnglePowerVal - UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::AmountOfSubstancePowerVal - UnitInfo2Type::AmountOfSubstancePowerVal) *
                            (UnitInfo1Type::AnglePowerVal - UnitInfo2Type::AnglePowerVal) ) <= 0 ) &&
                        (( (UnitInfo1Type::LuminousIntensityPowerVal - UnitInfo2Type::LuminousIntensityPowerVal) *
                            (UnitInfo1Type::AnglePowerVal - UnitInfo2Type::AnglePowerVal) ) <= 0 )
            )
        };
    };

    // Checks if the unit has only negative powers
    ///
    ///
    ///@tparam UnitInfoType - SIUnit type
    ///
    template<class UnitInfoType>
    struct TIsNegativePower
    {
        enum {
            value = (
                        ( UnitInfoType::LengthPowerVal <= 0 ) &&
                        ( UnitInfoType::MassPowerVal <= 0 ) &&
                        ( UnitInfoType::TimePowerVal <= 0 ) &&
                        ( UnitInfoType::CurrentPowerVal <= 0 ) &&
                        ( UnitInfoType::TemperaturePowerVal <= 0 ) &&
                        ( UnitInfoType::AmountOfSubstancePowerVal <= 0 ) &&
                        ( UnitInfoType::LuminousIntensityPowerVal <= 0) &&
                        ( UnitInfoType::AnglePowerVal <= 0 )
            )
        };
    };

    // Checks if the unit is a valid angle dominant unit (ex: deg, rad/s, rad/m...)
    ///
    ///
    ///@tparam UnitInfoType - SIUnit type
    ///
    template<class UnitInfoType>
    struct TIsValidAngleDominant
    {
        enum {
            value = (
                        ( UnitInfoType::AnglePowerVal > 0 ) &&
                        ( UnitInfoType::LengthPowerVal <= 0 ) &&
                        ( UnitInfoType::MassPowerVal <= 0 ) &&
                        ( UnitInfoType::TimePowerVal <= 0 ) &&
                        ( UnitInfoType::CurrentPowerVal <= 0 ) &&
                        ( UnitInfoType::TemperaturePowerVal <= 0 ) &&
                        ( UnitInfoType::AmountOfSubstancePowerVal <= 0 ) &&
                        ( UnitInfoType::LuminousIntensityPrefixVal <= 0 )
            )
        };
    };

    ///
    ///
    ///@tparam NumValue - the numerator as integral value
    ///@tparam DenValue - the denominator as integral value
    ///@tparam DivisorValue - the divisor for which is checked if the numerator and denominator is divisible
    ///
    template<integer_type NumValue, integer_type DenValue, integer_type DivisorValue,
    class BooleanType = vfc::false_t>
    struct TFactoriseWithValueIntern
    {
        static const integer_type Num = NumValue;
        static const integer_type Den = DenValue;
    };

    ///
    ///
    ///@tparam NumValue - the numerator as integral value
    ///@tparam DenValue - the denominator as integral value
    ///@tparam DivisorValue - the divisor for which is checked if the numerator and denominator is divisible
    ///
    template<integer_type NumValue, integer_type DenValue, integer_type DivisorValue>
    struct TFactoriseWithValueIntern<NumValue, DenValue, DivisorValue, vfc::true_t>
    {
        static const integer_type Num = TFactoriseWithValueIntern<
            NumValue/DivisorValue, DenValue/DivisorValue, DivisorValue,
            typename TIsDivisible<NumValue/DivisorValue, DenValue/DivisorValue, DivisorValue>::type>::Num;

        static const integer_type Den = TFactoriseWithValueIntern<
            NumValue/DivisorValue, DenValue/DivisorValue, DivisorValue,
            typename TIsDivisible<NumValue/DivisorValue, DenValue/DivisorValue, DivisorValue>::type>::Den;

    };

    ///
    ///
    ///@tparam NumValue - the numerator as integral value
    ///@tparam DenValue - the denominator as integral value
    ///@tparam DivisorValue - the divisor for which is checked if the numerator and denominator is divisible
    ///
    template<integer_type NumValue, integer_type DenValue, integer_type DivisorValue>
    struct TFactorizeWithValue
    {
        static const integer_type Num = TFactoriseWithValueIntern<NumValue, DenValue, DivisorValue,
            typename TIsDivisible<NumValue, DenValue, DivisorValue>::type>::Num;

        static const integer_type Den = TFactoriseWithValueIntern<NumValue, DenValue, DivisorValue,
            typename TIsDivisible<NumValue, DenValue, DivisorValue>::type>::Den;

    };

    ///
    ///
    ///@tparam NumValue - the numerator as integral value
    ///@tparam DenValue - the denominator as integral value
    ///
    template<integer_type NumValue, integer_type DenValue>
    struct TFactorize
    {
        static const vfc::int32_t NumShrValue = TCountTrailingZeros<NumValue>::ZeroCount;
        static const vfc::int32_t DenShrValue = TCountTrailingZeros<DenValue>::ZeroCount;

        static const vfc::int32_t ShrValue = (NumShrValue < DenShrValue)? NumShrValue : DenShrValue;

        static const integer_type Num =
            ((TFactorizeWithValue<NumValue, DenValue, 5>::Num) >> ShrValue);
        static const integer_type Den =
            ((TFactorizeWithValue<NumValue, DenValue, 5>::Den) >> ShrValue);

    };

    ///
    ///
    ///@tparam ValueType - SiUnit type
    ///
    template<class ValueType>
    struct TMaxValue
    {

    };

    template<>
    struct TMaxValue<vfc::int32_t>
    {
        static const vfc::int32_t value = 0x7FFFFFFFL;
    };

    template<>
    struct TMaxValue<vfc::int64_t>
    {
        static const vfc::int64_t value = 0x7FFFFFFFFFFFFFFFLL;
    };
    ///
    ///
    ///@tparam Input1Value - First value to multiply
    ///@tparam Input2Value - Second value to multiply
    ///
    template<integer_type Input1Value, integer_type Input2Value>
    struct TMultiply
    {
        //Overflow due to multiply. Value too big.
        VFC_STATIC_ASSERT((Input1Value < (TMaxValue<integer_type>::value / Input2Value)));

        static const integer_type Value = (Input1Value * Input2Value);
    };

    ///
    ///
    ///@tparam Num1Value - numinator to factorize
    ///@tparam Den1Value - denominator to factorize
    ///@tparam Num2Value - numinator to factorize
    ///@tparam Den2Value - denominator to factorize
    ///@tparam Num3Value - numinator
    ///@tparam Den3Value - denominator to factorize
    ///@tparam Num4Value - numinator to factorize
    ///@tparam Den4Value - denominator to factorize
    ///@tparam Num5Value - numinator to factorize
    ///@tparam Den5Value - denominator to factorize
    ///@tparam Num6Value - numinator to factorize
    ///@tparam Den6Value - denominator to factorize
    ///@tparam Num7Value - numinator to factorize
    ///@tparam Den7Value - denominator to factorize
    ///@tparam Num8Value - numinator to factorize
    ///@tparam Den8Value - denominator to factorize
    ///@tparam Num9Value - numinator to factorize
    ///@tparam Den9Value - denominator to factorize
    ///@tparam Num10Value - numinator to factorize
    ///@tparam Den10Value - denominator to factorize
    ///@tparam Num11Value - numinator to factorize
    ///@tparam Den11Value - denominator to factorize
    ///
    template<
        integer_type Num1Value, integer_type Den1Value,
        integer_type Num2Value = 1, integer_type Den2Value = 1,
        integer_type Num3Value = 1, integer_type Den3Value = 1,
        integer_type Num4Value = 1, integer_type Den4Value = 1,
        integer_type Num5Value = 1, integer_type Den5Value = 1,
        integer_type Num6Value = 1, integer_type Den6Value = 1,
        integer_type Num7Value = 1, integer_type Den7Value = 1,
        integer_type Num8Value = 1, integer_type Den8Value = 1,
        integer_type Num9Value = 1, integer_type Den9Value = 1,
        integer_type Num10Value = 1, integer_type Den10Value = 1,
        integer_type Num11Value = 1, integer_type Den11Value = 1>
    struct TFactorizeInputs
    {
        //Factorizing Num1Value, Den1Value, Num2Value, Den2Value
        static const integer_type Num2 = TFactorize<
            TMultiply<TFactorize<Num1Value, Den2Value>::Num,
            TFactorize<Num2Value, Den1Value>::Num>::Value,
            TMultiply<TFactorize<Num1Value, Den2Value>::Den,
            TFactorize<Num2Value, Den1Value>::Den>::Value>::Num;
        static const integer_type Den2 = TFactorize<
            TMultiply<TFactorize<Num1Value, Den2Value>::Num,
            TFactorize<Num2Value, Den1Value>::Num>::Value,
            TMultiply<TFactorize<Num1Value, Den2Value>::Den,
            TFactorize<Num2Value, Den1Value>::Den>::Value>::Den;

        //Factorizing Num2, Den2, Num3Value, Den3Value
        static const integer_type Num3 = TFactorize<
            TMultiply<TFactorize<Num2, Den3Value>::Num,
            TFactorize<Num3Value, Den2>::Num>::Value,
            TMultiply<TFactorize<Num2, Den3Value>::Den,
            TFactorize<Num3Value, Den2>::Den>::Value>::Num;
        static const integer_type Den3 = TFactorize<
            TMultiply<TFactorize<Num2, Den3Value>::Num,
            TFactorize<Num3Value, Den2>::Num>::Value,
            TMultiply<TFactorize<Num2, Den3Value>::Den,
            TFactorize<Num3Value, Den2>::Den>::Value>::Den;

        //Factorizing Num3, Den3, Num4Value, Den4Value
        static const integer_type Num4 = TFactorize<
            TMultiply<TFactorize<Num3, Den4Value>::Num,
            TFactorize<Num4Value, Den3>::Num>::Value,
            TMultiply<TFactorize<Num3, Den4Value>::Den,
            TFactorize<Num4Value, Den3>::Den>::Value>::Num;
        static const integer_type Den4 = TFactorize<
            TMultiply<TFactorize<Num3, Den4Value>::Num,
            TFactorize<Num4Value, Den3>::Num>::Value,
            TMultiply<TFactorize<Num3, Den4Value>::Den,
            TFactorize<Num4Value, Den3>::Den>::Value>::Den;

        //Factorizing Num4, Den4, Num5Value, Den5Value
        static const integer_type Num5 = TFactorize<
            TMultiply<TFactorize<Num4, Den5Value>::Num,
            TFactorize<Num5Value, Den4>::Num>::Value,
            TMultiply<TFactorize<Num4, Den5Value>::Den,
            TFactorize<Num5Value, Den4>::Den>::Value>::Num;
        static const integer_type Den5 = TFactorize<
            TMultiply<TFactorize<Num4, Den5Value>::Num,
            TFactorize<Num5Value, Den4>::Num>::Value,
            TMultiply<TFactorize<Num4, Den5Value>::Den,
            TFactorize<Num5Value, Den4>::Den>::Value>::Den;

        //Factorizing Num5, Den5, Num6Value, Den6Value
        static const integer_type Num6 = TFactorize<
            TMultiply<TFactorize<Num5, Den6Value>::Num,
            TFactorize<Num6Value, Den5>::Num>::Value,
            TMultiply<TFactorize<Num5, Den6Value>::Den,
            TFactorize<Num6Value, Den5>::Den>::Value>::Num;
        static const integer_type Den6 = TFactorize<
            TMultiply<TFactorize<Num5, Den6Value>::Num,
            TFactorize<Num6Value, Den5>::Num>::Value,
            TMultiply<TFactorize<Num5, Den6Value>::Den,
            TFactorize<Num6Value, Den5>::Den>::Value>::Den;

        //Factorizing Num6, Den6, Num7Value, Den7Value
        static const integer_type Num7 = TFactorize<
            TMultiply<TFactorize<Num6, Den7Value>::Num,
            TFactorize<Num7Value, Den6>::Num>::Value,
            TMultiply<TFactorize<Num6, Den7Value>::Den,
            TFactorize<Num7Value, Den6>::Den>::Value>::Num;
        static const integer_type Den7 = TFactorize<
            TMultiply<TFactorize<Num6, Den7Value>::Num,
            TFactorize<Num7Value, Den6>::Num>::Value,
            TMultiply<TFactorize<Num6, Den7Value>::Den,
            TFactorize<Num7Value, Den6>::Den>::Value>::Den;

        //Factorizing Num7, Den7, Num8Value, Den8Value
        static const integer_type Num8 = TFactorize<
            TMultiply<TFactorize<Num7, Den8Value>::Num,
            TFactorize<Num8Value, Den7>::Num>::Value,
            TMultiply<TFactorize<Num7, Den8Value>::Den,
            TFactorize<Num8Value, Den7>::Den>::Value>::Num;
        static const integer_type Den8 = TFactorize<
            TMultiply<TFactorize<Num7, Den8Value>::Num,
            TFactorize<Num8Value, Den7>::Num>::Value,
            TMultiply<TFactorize<Num7, Den8Value>::Den,
            TFactorize<Num8Value, Den7>::Den>::Value>::Den;

        //Factorizing Num8, Den8, Num9Value, Den9Value
        static const integer_type Num9 = TFactorize<
            TMultiply<TFactorize<Num8, Den9Value>::Num,
            TFactorize<Num9Value, Den8>::Num>::Value,
            TMultiply<TFactorize<Num8, Den9Value>::Den,
            TFactorize<Num9Value, Den8>::Den>::Value>::Num;
        static const integer_type Den9 = TFactorize<
            TMultiply<TFactorize<Num8, Den9Value>::Num,
            TFactorize<Num9Value, Den8>::Num>::Value,
            TMultiply<TFactorize<Num8, Den9Value>::Den,
            TFactorize<Num9Value, Den8>::Den>::Value>::Den;

        //Factorizing Num9, Den9, Num10Value, Den10Value
        static const integer_type Num10 = TFactorize<
            TMultiply<TFactorize<Num9, Den10Value>::Num,
            TFactorize<Num10Value, Den9>::Num>::Value,
            TMultiply<TFactorize<Num9, Den10Value>::Den,
            TFactorize<Num10Value, Den9>::Den>::Value>::Num;
        static const integer_type Den10 = TFactorize<
            TMultiply<TFactorize<Num9, Den10Value>::Num,
            TFactorize<Num10Value, Den9>::Num>::Value,
            TMultiply<TFactorize<Num9, Den10Value>::Den,
            TFactorize<Num10Value, Den9>::Den>::Value>::Den;

        //Factorizing Num10, Den10, Num11Value, Den11Value
        static const integer_type Num = TFactorize<
            TMultiply<TFactorize<Num10, Den11Value>::Num,
            TFactorize<Num11Value, Den10>::Num>::Value,
            TMultiply<TFactorize<Num10, Den11Value>::Den,
            TFactorize<Num11Value, Den10>::Den>::Value>::Num;
        static const integer_type Den = TFactorize<
            TMultiply<TFactorize<Num10, Den11Value>::Num,
            TFactorize<Num11Value, Den10>::Num>::Value,
            TMultiply<TFactorize<Num10, Den11Value>::Den,
            TFactorize<Num11Value, Den10>::Den>::Value>::Den;
    };

    struct CBasicType
    {
        struct CCompound
        {
        };

        using si_base_unit_type = CCompound;

        enum
        {
            ConversionRational = 1,
            FloatingOffset = 0,
        };

        static const integer_type Num = 1;
        static const integer_type Den = 1;
        static const integer_type Offset = 0;
    };

    /// TFractionPower - compile-time power calculation for fractional values
    /// For a fraction (a/b) and an integer n compute
    /// (a/b)^n = (a^n/b^n) if n is positive or
    /// (a/b)^n = (b/a)^(-n) = (b^(-n)/a^(-n)) if n is negative (hence -n is positive)
    ///
    /// @tparam[integer_type] NumeratorValue - numerator of input fraction
    /// @tparam[integer_type] DenominatorValue - denominator of input fraction
    /// @tparam[integer_type] PowerValue - exponent power
    /// @tparam[bool] IsPowerPositive - Selection for overloads
    /// @return Resulting fraction is returned in Numerator/Denominator
    template<integer_type NumeratorValue, integer_type DenominatorValue,
        vfc::int32_t PowerValue, bool IsPowerPositive = ((PowerValue >= 0) ?  true : false)>
    struct TFractionPower;

    /// specialization for positive and zero powers
    template<integer_type NumeratorValue, integer_type DenominatorValue, vfc::int32_t PowerValue>
    struct TFractionPower<NumeratorValue, DenominatorValue, PowerValue, true>
    {
        static const integer_type Numerator   = TPower<NumeratorValue,   PowerValue>::value_ui64;
        static const integer_type Denominator = TPower<DenominatorValue, PowerValue>::value_ui64;
    };

    /// specialization for negative powers
    template<integer_type NumeratorValue, integer_type DenominatorValue,
        vfc::int32_t PowerValue>
    struct TFractionPower<NumeratorValue, DenominatorValue, PowerValue, false>
    {
        static const integer_type Numerator   = TPower<DenominatorValue, (-PowerValue)>::value_ui64;
        static const integer_type Denominator = TPower<NumeratorValue,   (-PowerValue)>::value_ui64;
    };

    namespace sitime
    {
        const vfc::uint32_t WeekInDays = 7;
        const vfc::uint32_t MonthInDays = 30;
        const vfc::uint32_t YearInDays = 365;
        const vfc::uint32_t YearInMonths = 12;

        enum ESiTimePrefix : vfc::int32_t
        {
            NanoSecond  = -9,
            MicroSecond = -6,
            MilliSecond = -3,
            Second      = 0,
            Minute      = 60,
            Hour        = 3600,
            Day         = 3600*24,
            Week        = 3600*24*WeekInDays,
            Month       = 3600*24*MonthInDays,
            Year        = 3600*24*YearInDays,
        };

        ///
        ///
        ///@tparam InUnitScaleValue - Value to scale in SIUnit
        ///@tparam OutScaleValue - Output value for conversion
        ///@tparam enable - meta programming parameter used to eliminate ambiguities
        ///
        template<vfc::int32_t InUnitScaleValue, vfc::int32_t OutScaleValue, typename enable = void>
        struct TTimeConvertUnroll
        {
        public:
            static const integer_type YValue =
                InUnitScaleValue - OutScaleValue;

            static const integer_type ConvertFactorNum =
                TPower<10, YValue>::value_ui64;

            static const integer_type ConvertFactorDen = 1;
        };

        template<vfc::int32_t Value>
        struct TTimeConvertUnroll<Value, Value>
        {
        public:
              static const integer_type ConvertFactorNum = 1;
              static const integer_type ConvertFactorDen = 1;
        };

        template<>
        struct TTimeConvertUnroll<Year,Month>
        {
            static const integer_type ConvertFactorNum = YearInMonths;
            static const integer_type ConvertFactorDen = 1;
        };

        template<>
        struct TTimeConvertUnroll<Year, Week>
        {
            static const integer_type ConvertFactorNum = YearInDays;
            static const integer_type ConvertFactorDen = WeekInDays;
        };

        template<vfc::int32_t val1, vfc::int32_t val2>
        using enableIfNotSame_t = typename TEnableIf<val1!=val2,void>::type;

        template<vfc::int32_t OutScaleValue>
        struct TTimeConvertUnroll<Year, OutScaleValue, enableIfNotSame_t<Year,OutScaleValue>>
        {
            static const integer_type ConvertFactorNum =
                Year/Day * TTimeConvertUnroll<Day, OutScaleValue>::ConvertFactorNum;

            static const integer_type ConvertFactorDen =
                1 * TTimeConvertUnroll<Day, OutScaleValue>::ConvertFactorDen;
        };

        template<>
        struct TTimeConvertUnroll<Month, Week>
        {
            static const integer_type ConvertFactorNum = MonthInDays;
            static const integer_type ConvertFactorDen = WeekInDays;
        };

        template<vfc::int32_t OutScaleValue>
        struct TTimeConvertUnroll<Month, OutScaleValue, enableIfNotSame_t<Month,OutScaleValue>>
        {
            static const integer_type ConvertFactorNum =
                (Month / Day) * TTimeConvertUnroll<Day, OutScaleValue>::ConvertFactorNum;

            static const integer_type ConvertFactorDen =
                1 * TTimeConvertUnroll<Day, OutScaleValue>::ConvertFactorDen;
        };

        template<vfc::int32_t OutScaleValue>
        struct TTimeConvertUnroll<Week, OutScaleValue, enableIfNotSame_t<Week,OutScaleValue>>
        {
            static const integer_type ConvertFactorNum =
                (Week / Day) * TTimeConvertUnroll<Day, OutScaleValue>::ConvertFactorNum;


            static const integer_type ConvertFactorDen =
                1 * TTimeConvertUnroll<Day, OutScaleValue>::ConvertFactorDen;
        };

        template<vfc::int32_t OutScaleValue>
        struct TTimeConvertUnroll<Day, OutScaleValue, enableIfNotSame_t<Day,OutScaleValue>>
        {
            static const integer_type ConvertFactorNum =
                (Day / Hour) * TTimeConvertUnroll<Hour, OutScaleValue>::ConvertFactorNum;

            static const integer_type ConvertFactorDen =
                1 * TTimeConvertUnroll<Hour, OutScaleValue>::ConvertFactorDen;
        };

        template<>
        struct TTimeConvertUnroll<Hour, Minute>
        {
            static const integer_type ConvertFactorNum = Hour / Minute;
            static const integer_type ConvertFactorDen = 1;
        };

        template<vfc::int32_t OutScaleValue>
        struct TTimeConvertUnroll<Hour, OutScaleValue, enableIfNotSame_t<Hour,OutScaleValue>>
        {
        public:
            static const integer_type ConvertFactorNum =
                Hour * TTimeConvertUnroll<Second, OutScaleValue>::ConvertFactorNum;

            static const integer_type ConvertFactorDen =
                1 * TTimeConvertUnroll<Second, OutScaleValue>::ConvertFactorDen;
        };


        template<vfc::int32_t OutScaleValue>
        struct TTimeConvertUnroll<Minute, OutScaleValue, enableIfNotSame_t<Minute,OutScaleValue>>
        {
            static const integer_type ConvertFactorNum =
                Minute * TTimeConvertUnroll<Second, OutScaleValue>::ConvertFactorNum;

            static const integer_type ConvertFactorDen =
                1 * TTimeConvertUnroll<Second, OutScaleValue>::ConvertFactorDen;
        };

        ///
        ///@tparam PowerValue - value of pow to convert
        ///@tparam InUnitPrefixValue - SiUnit input value to convert
        ///@tparam OutUnitPrefixValue - SiUnit output value of conversion
        ///
        template<vfc::int32_t PowerValue, vfc::int32_t InUnitPrefixValue, vfc::int32_t OutUnitPrefixValue>
        class TConvertTime
        {
        private:

            static const vfc::int32_t InUnitPrefixValueInternal =
                (InUnitPrefixValue > OutUnitPrefixValue) ? InUnitPrefixValue : OutUnitPrefixValue;

            static const vfc::int32_t OutUnitPrefixValueInternal =
                (InUnitPrefixValue > OutUnitPrefixValue) ? OutUnitPrefixValue : InUnitPrefixValue;

            static const integer_type ConvertFactorNum =
                sitime::TTimeConvertUnroll<InUnitPrefixValueInternal,
                OutUnitPrefixValueInternal>::ConvertFactorNum;

            static const integer_type ConvertFactorDen =
                sitime::TTimeConvertUnroll<InUnitPrefixValueInternal,
                OutUnitPrefixValueInternal>::ConvertFactorDen;

            static const integer_type NumeratorInternal =
                (OutUnitPrefixValue > InUnitPrefixValue) ? ConvertFactorDen : ConvertFactorNum;

            static const integer_type DenominatorInternal =
                (OutUnitPrefixValue < InUnitPrefixValue) ? ConvertFactorDen : ConvertFactorNum;

        public:
            static const integer_type Num =
                TFractionPower<NumeratorInternal, DenominatorInternal, PowerValue>::Numerator;

            static const integer_type Den =
                TFractionPower<NumeratorInternal, DenominatorInternal, PowerValue>::Denominator;

            static const integer_type Offset = 0;
        };


    }

    ///
    ///
    ///@tparam InputValue - type of input value to execute function on
    ///
    template<integer_type InputValue>
    class TNumDenPower
    {
    public:
        static const integer_type Num = (InputValue > 0)? InputValue : 0;
        static const integer_type Den = (InputValue > 0)? 0 : -InputValue;
    };

    ///
    ///
    ///@tparam SourceType - source type to convert
    ///@tparam DestinationType - destination type for conversion
    ///
    template<class SourceType, class DestinationType>
    struct TBasicTypeConvert
    {

        using self_type = TBasicTypeConvert<SourceType, DestinationType>;

        static const integer_type Num = SourceType::Num * DestinationType::Den;
        static const integer_type Den = SourceType::Den * DestinationType::Num;

        enum
        {
            DoMultiplyCondCheck = SourceType::ConversionRational,
            DoDivideCondCheck = DestinationType::ConversionRational,
            DoOffsetAdditionCondCheck = SourceType::FloatingOffset,
            DoOffsetSubtractionCondCheck = DestinationType::FloatingOffset,
        };

        template<class ValueType>
        inline static void performConversion(ValueType& f_value_r)
        {
            self_type::doMultiply(f_value_r,
                typename vfc::TIf<(DoMultiplyCondCheck==1), vfc::false_t, vfc::true_t>::type());
            self_type::doDivide(f_value_r,
                typename vfc::TIf<(DoDivideCondCheck==1), vfc::false_t, vfc::true_t>::type());
        }

        template<class ValueType, int32_t ExponentPowerValue>
        inline static void performConversionWithPower(ValueType& f_value_r)
        {
            performConversionWithPowerCases<ValueType, ExponentPowerValue>(f_value_r,
                    typename TIf<(0==ExponentPowerValue), true_t, false_t>::type(), // isZero
                    typename TIf<(0<=ExponentPowerValue), true_t, false_t>::type()  // positive
            );
        }

        /// overload for non-zero positive exponent values
        template<class ValueType, int32_t ExponentPowerValue>
        inline static void performConversionWithPowerCases(ValueType& f_value_r, false_t, true_t)
        {
            self_type::performConversion(f_value_r);
            performConversionWithPowerCases<ValueType, ExponentPowerValue-1>(f_value_r,
                    typename TIf<(0==ExponentPowerValue-1), true_t, false_t>::type(), // isZero
                    true_t() // still positive or zero
            );
        }

        /// overload for non-zero negative exponent values
        template<class ValueType, int32_t ExponentPowerValue>
        inline static void performConversionWithPowerCases(ValueType& f_value_r, false_t, false_t)
        {
            ValueType l_inverse = ValueType(1); // PRQA S 3082 # Technical debt L2 id=00c152ee6c9cbcad40f1-9345f556d66f3677
            performConversionWithPowerCases<ValueType, -ExponentPowerValue>(l_inverse,
                false_t(),  // isZero == false, because only sign changes and was positive before
                true_t()    // now positive, as it was negative before
            );
            VFC_ASSERT2(notZero(l_inverse), "invalid inversion factor with negative power");
            f_value_r /= l_inverse;
        }

        /// overload for zero exponent value
        template<class ValueType, int32_t ExponentPowerValue, typename TrueOrFalse>
        inline static void performConversionWithPowerCases(ValueType& , true_t, TrueOrFalse)
        {
            //intentionally left blank
        }

        template<class ValueType>
        inline static void performOffsetConversion(ValueType& f_value_r)
        {
            self_type::doOffsetAddition(f_value_r,
                typename vfc::TIf<(DoOffsetAdditionCondCheck==1), vfc::true_t, vfc::false_t>::type());
            self_type::doOffsetSubtraction(f_value_r,
                typename vfc::TIf<(DoOffsetSubtractionCondCheck==1), vfc::true_t, vfc::false_t>::type());
        }


        template<class ValueType>
        inline static void doMultiply(ValueType& f_value_r, vfc::true_t)
        {
            SourceType::doMultiply(f_value_r);
        }

        template<class ValueType>
        inline static void doMultiply(ValueType&, vfc::false_t)
        {
            //intentionally left blank
        }

        template<class ValueType>
        inline static void doDivide(ValueType& f_value_r, vfc::true_t)
        {
            DestinationType::doDivide(f_value_r);
        }

        template<class ValueType>
        inline static void doDivide(ValueType&, vfc::false_t)
        {
            //intentionally left blank
        }

        template<class ValueType>
        inline static void doOffsetAddition(ValueType& f_value_r, vfc::true_t)
        {
            SourceType::doOffsetAddition(f_value_r);
        }

        template<class ValueType>
        inline static void doOffsetAddition(ValueType&, vfc::false_t)
        {
            //intentionally left blank
        }
        template<class ValueType>
        inline static void doOffsetSubtraction(ValueType& f_value_r, vfc::true_t)
        {
            DestinationType::doOffsetSubtraction(f_value_r);
        }

        template<class ValueType>
        inline static void doOffsetSubtraction(ValueType&, vfc::false_t)
        {
            //intentionally left blank
        }
    };

    ///
    ///
    ///@tparam SourceType - Source type for conversion
    ///@tparam DestinationType - destination type for conversion
    ///
    template<class SourceType, class DestinationType>
    struct TComplexConvert
    {
        using self_type = TComplexConvert<SourceType, DestinationType>;

        static const integer_type Num = SourceType::Num * DestinationType::Den;
        static const integer_type Den = SourceType::Den * DestinationType::Num;

        enum
        {
            DoConvCondCheck = ((self_type::Num != 1) || (self_type::Den != 1))? 1 : 0,
        };

        template<class ValueType>
        inline static void performConversion(ValueType& f_value_r)
        {
            self_type::performConversion(f_value_r,
                typename vfc::TIf<(DoConvCondCheck==1), vfc::true_t, vfc::false_t>::type());
        }

        template<class ValueType, int32_t ExponentPowerValue>
        inline static void performConversionWithPower(ValueType& f_value_r)
        {
            performConversionWithPowerCases<ValueType, ExponentPowerValue>(f_value_r,
                    typename TIf<(0==ExponentPowerValue), true_t, false_t>::type(), // isZero
                    typename TIf<(0<=ExponentPowerValue), true_t, false_t>::type()  // positive
            );
        }

        /// overload for non-zero positive exponent values
        template<class ValueType, int32_t ExponentPowerValue>
        inline static void performConversionWithPowerCases(ValueType& f_value_r, false_t, true_t)
        {
            self_type::performConversion(f_value_r);
            performConversionWithPowerCases<ValueType, ExponentPowerValue-1>(f_value_r,
                    typename TIf<(0==ExponentPowerValue-1), true_t, false_t>::type(), // isZero
                    true_t() // still positive or zero
            );
        }

        /// overload for non-zero negative exponent values
        template<class ValueType, int32_t ExponentPowerValue>
        inline static void performConversionWithPowerCases(ValueType& f_value_r, false_t, false_t)
        {
            ValueType l_inverse = ValueType(1);
            performConversionWithPowerCases<ValueType, -ExponentPowerValue>(l_inverse,
                false_t(),  // isZero == false, because only sign changes and was positive before
                true_t()    // now positive, as it was negative before
            );
            VFC_ASSERT2(notZero(l_inverse), "invalid inversion factor with negative power");
            f_value_r /= l_inverse;
        }

        /// overload for zero exponent value
        template<class ValueType, int32_t ExponentPowerValue, typename TrueOrFalse>
        inline static void performConversionWithPowerCases(ValueType& , true_t, TrueOrFalse)
        {
            //intentionally left blank
        }

        template<class ValueType>
        inline static void performConversion(ValueType& f_value_r, vfc::true_t)
        {
            DestinationType::performConversion(f_value_r);
        }

        template<class ValueType>
        inline static void performConversion(ValueType&, vfc::false_t)
        {
            //intentionally left blank
        }
    };

    struct CIntegralType
    {
    };

    struct CFloatingType
    {
    };

    ///
    ///@tparam Unit1Type - SiUnit type for conversion
    ///@tparam Unit2Type - SiUnit type for conversion
    ///@tparam ExponentPowerValue - value of the exponent
    ///@tparam TConvertClass - class for conversion
    ///@tparam DataType - data type that is used for conversion
    ///
    template<class Unit1Type, class Unit2Type, int32_t ExponentPowerValue,
             template<class , class> class TConvertClass, class DataType>
    struct TUnitConversion
    {
        using self_type = TUnitConversion<Unit1Type, Unit2Type, ExponentPowerValue, TConvertClass, DataType>;

        //Note if the conversion is irrational, the Num & Den will be 1
        enum
        {
            ConversionRational = (static_cast<bool>(Unit1Type::ConversionRational)
                                        && static_cast<bool>(Unit2Type::ConversionRational))? 1 : 0,
            FloatingOffset = (static_cast<bool>(Unit1Type::FloatingOffset)
                                        || static_cast<bool>(Unit2Type::FloatingOffset))? 1 : 0,
        };

        static const integer_type NumExp1 = (self_type::ConversionRational == 1)?
            TConvertClass<Unit1Type, Unit2Type>::Num : 1;

        static const integer_type DenExp1 = (self_type::ConversionRational == 1)?
            TConvertClass<Unit1Type, Unit2Type>::Den : 1;

        using Fraction_t = TFractionPower<NumExp1, DenExp1, ExponentPowerValue>;

        static const integer_type Num = Fraction_t::Numerator;
        static const integer_type Den = Fraction_t::Denominator;

        template<class ValueType>
        inline static void performConversion(ValueType& f_value_r)
        {
            self_type::performConversion(f_value_r,
                typename vfc::TIf<(ConversionRational==1), vfc::false_t, vfc::true_t>::type());

            self_type::performOffsetConversion(f_value_r,
                typename vfc::TIf<(FloatingOffset==1 && ExponentPowerValue!=0), vfc::true_t, vfc::false_t>::type());
        }

        template<class ValueType>
        inline static void performConversion(ValueType& f_value_r, vfc::true_t)
        {
            //comes here only if there is an irrational conversion
            TConvertClass<Unit1Type, Unit2Type>::template performConversionWithPower<ValueType, ExponentPowerValue>(f_value_r);
        }

        template<class ValueType>
        inline static void performConversion(ValueType&, vfc::false_t)
        {
            //intentionally left blank
        }

        template<class ValueType>
        inline static void performOffsetConversion(ValueType& f_value_r, vfc::true_t)
        {
            //comes here only if there is an offset conversion
            TConvertClass<Unit1Type, Unit2Type>::performOffsetConversion(f_value_r);
        }

        template<class ValueType>
        inline static void performOffsetConversion(ValueType&, vfc::false_t)
        {
            //intentionally left blank
        }

    };

    template<class Unit1Type, class Unit2Type, int32_t ExponentPowerValue,
             template<class , class> class TConvertClass>
    struct TUnitConversion<Unit1Type, Unit2Type, ExponentPowerValue, TConvertClass, CIntegralType>
    {
        VFC_STATIC_ASSERT((vfc::TIsSameType<typename Unit1Type::si_base_unit_type,
            typename Unit2Type::si_base_unit_type>::value!=0));

        static const integer_type NumExp1 = TConvertClass<Unit1Type, Unit2Type>::Num;
        static const integer_type DenExp1 = TConvertClass<Unit1Type, Unit2Type>::Den;

        using Fraction_t = TFractionPower<NumExp1, DenExp1, ExponentPowerValue>;

        static const integer_type Num = Fraction_t::Numerator;
        static const integer_type Den = Fraction_t::Denominator;
    };

    ///
    ///
    ///@tparam UnitInfo1Type - SiUnit type for conversion
    ///@tparam UnitInfo2Type - SiUnit type for conversion
    ///@tparam DataType - data type for conversion
    ///
    template<class UnitInfo1Type, class UnitInfo2Type, class DataType>
    struct TNoConvert
    {
        //Conversion from one type to another conversion is illegal when using TNoConvert
        static_assert(intern::isSameVal(UnitInfo1Type::LengthPrefixVal, UnitInfo2Type::LengthPrefixVal),
            "Length prefix conversion illegal when using TNoConvert");
        static_assert(intern::isSameVal(UnitInfo1Type::MassPrefixVal, UnitInfo2Type::MassPrefixVal),
            "Mass prefix conversion illegal when using TNoConvert");
        static_assert(intern::isSameVal(UnitInfo1Type::TimePrefixVal, UnitInfo2Type::TimePrefixVal),
            "Time prefix conversion illegal when using TNoConvert");
        static_assert(intern::isSameVal(UnitInfo1Type::CurrentPrefixVal, UnitInfo2Type::CurrentPrefixVal),
            "Current prefix conversion illegal when using TNoConvert");
        static_assert(intern::isSameVal(UnitInfo1Type::TemperaturePrefixVal, UnitInfo2Type::TemperaturePrefixVal),
            "Temperature prefix conversion illegal when using TNoConvert");
        static_assert(intern::isSameVal(UnitInfo1Type::AmountOfSubstancePrefixVal, UnitInfo2Type::AmountOfSubstancePrefixVal),
            "AmountOfSubstance prefix conversion illegal when using TNoConvert");
        static_assert(intern::isSameVal(UnitInfo1Type::LuminousIntensityPrefixVal, UnitInfo2Type::LuminousIntensityPrefixVal),
            "LuminousIntensity prefix conversion illegal when using TNoConvert");
        static_assert(intern::isSameVal(UnitInfo1Type::AnglePrefixVal, UnitInfo2Type::AnglePrefixVal),
            "Angle prefix conversion illegal when using TNoConvert");

        template<class ValueType>
        inline static void performValueConversion(ValueType&)
        {

        }
    };

    ///
    ///
    ///@tparam Unit1Type - SiUnit type for conversion
    ///@tparam Unit2Type - SiUnit type for conversion
    ///@tparam DataType - data type for conversion
    ///
    template<class Unit1Type, class Unit2Type, class DataType>
    class TDeduceOffset
    {
    public:
        //base type for both siunits should be same
        VFC_STATIC_ASSERT((vfc::TIsSameType<typename Unit1Type::si_base_unit_type,
            typename Unit2Type::si_base_unit_type>::value==1));

        //check for the integer data type
        enum {
            IntegerDataType = vfc::TIsSameType<DataType, CIntegralType>::value,
        };

        //calculation of integer offset
        static const integer_type Offset =((IntegerDataType == 1) ?
            //if siunit type is integer, then calculate the difference of integer Offset
            (Unit1Type::Offset - Unit2Type::Offset) :
        //else check if both offsets are float, then resultant integer offset is zero
        (((Unit1Type::FloatingOffset == 1 ) && (Unit2Type::FloatingOffset == 1 )) ? 0 :
            //else check if unit1type's offset is float, then make it zero, and take the difference
            ((Unit1Type::FloatingOffset == 1 ) ? (0 - Unit2Type::Offset) :
            //else check if unit2type's offset is float, then make it zero, and take the difference
            ((Unit2Type::FloatingOffset == 1 ) ? (Unit1Type::Offset - 0) :
            //else calculate the difference of both integer Offset
            (Unit1Type::Offset - Unit2Type::Offset)) )));
    };
    ///
    ///
    ///@tparam UnitInfo1Type - SiUnit type for conversion
    ///@tparam UnitInfo2Type - SiUnit type for conversion
    ///@tparam DataType - data type for conversion
    ///
    template<class UnitInfo1Type, class UnitInfo2Type, class DataType>
    class TSumOffsets
    {
        template<EUnitDomain domain>
        using deduceOffset = TIntegralConstant<int32_t, domainPower_t<domain, UnitInfo1Type>::value == 0 ? 0 :
                                TDeduceOffset<domainUnit_t<domain, UnitInfo1Type>,
                                              domainUnit_t<domain, UnitInfo2Type>, DataType>::Offset>;
    public:
        //Summation of all integer offset
        static const integer_type Offset = (
            deduceOffset<EUnitDomain::Length>::value +
            deduceOffset<EUnitDomain::Mass>::value +
            deduceOffset<EUnitDomain::Time>::value +
            deduceOffset<EUnitDomain::Current>::value +
            deduceOffset<EUnitDomain::Temperature>::value +
            deduceOffset<EUnitDomain::AmountOfSubstance>::value +
            deduceOffset<EUnitDomain::LuminousIntensity>::value +
            deduceOffset<EUnitDomain::Angle>::value +
            deduceOffset<EUnitDomain::Unit>::value);
    };

    ///
    ///
    ///@tparam UnitInfo1Type - SiUnit type for conversion
    ///@tparam UnitInfo2Type - SiUnit type for conversion
    ///
    template<class UnitInfo1Type, class UnitInfo2Type>
    class TSICompatibleCheck
    {
    public:
        static void check()
        {
            //static asserts for verifying if the powers match
            static_assert(intern::isSameVal(UnitInfo1Type::LengthPowerVal, UnitInfo2Type::LengthPowerVal),
                "Power mismatch in Length domain");
            static_assert(intern::isSameVal(UnitInfo1Type::TimePowerVal, UnitInfo2Type::TimePowerVal),
                "Power mismatch in Time domain");
            static_assert(intern::isSameVal(UnitInfo1Type::MassPowerVal, UnitInfo2Type::MassPowerVal),
                "Power mismatch in Mass domain");
            static_assert(intern::isSameVal(UnitInfo1Type::CurrentPowerVal, UnitInfo2Type::CurrentPowerVal),
                "Power mismatch in Current domain");
            static_assert(intern::isSameVal(UnitInfo1Type::TemperaturePowerVal, UnitInfo2Type::TemperaturePowerVal),
                "Power mismatch in Temperature domain");
            static_assert(intern::isSameVal(UnitInfo1Type::AmountOfSubstancePowerVal,UnitInfo2Type::AmountOfSubstancePowerVal),
                "Power mismatch in AmountOfSubstance domain");
            static_assert(intern::isSameVal(UnitInfo1Type::LuminousIntensityPowerVal,UnitInfo2Type::LuminousIntensityPowerVal),
                "Power mismatch in LuminousIntensity domain");
            static_assert(intern::isSameVal(UnitInfo1Type::AnglePowerVal, UnitInfo2Type::AnglePowerVal),
                "Power mismatch in Angle domain");
        }
    };

    ///
    ///
    ///@tparam UnitInfo1Type - SiUnit type for conversion
    ///@tparam UnitInfo2Type - SiUnit type for conversion
    ///@tparam DataType - data type for conversion
    ///
    template<class UnitInfo1Type, class UnitInfo2Type, class DataType>
    class TConvert
    {
    public:

        /// @dspec{3138}     The SW component "vfc" shall convert the given value from one given unit
        ///                  to another given unit.
        /// @dsphinx{TConvert - performValueConversion(), FUNC_SW_VFC_SI_UNITS_CONVERT, closed, REQ_SW_VFC_SI_UNITS}
        /// @note            The value is converted from UnitInfo1Type to UnitInfo2Type.
        /// @param f_value_r Value to be converted
        template<class ValueType>
        inline static void performValueConversion(ValueType& f_value_r)
        {
            self_type::performValueConversionIntern(f_value_r, DataType());
        }

    private:

        using Check_t = TSICompatibleCheck<UnitInfo1Type, UnitInfo2Type>;
        enum
        {
            IsChecked = sizeof(TSICompatibleCheck<UnitInfo1Type, UnitInfo2Type>),
        };

        using self_type = TConvert<UnitInfo1Type, UnitInfo2Type, DataType>;

        // the GHS compiler generates excessive debug infos for static const entries,
        // using enums helps to reduce elf size by significant amounts.
#if defined(VFC_COMPILER_GHS)
        enum : integer_type
        {
            ResultantLength = UnitInfo1Type::LengthPrefixVal - UnitInfo2Type::LengthPrefixVal,
            ResultantMass = UnitInfo1Type::MassPrefixVal - UnitInfo2Type::MassPrefixVal,
            ResultantCurrent = UnitInfo1Type::CurrentPrefixVal - UnitInfo2Type::CurrentPrefixVal,
            ResultantTemperature = UnitInfo1Type::TemperaturePrefixVal - UnitInfo2Type::TemperaturePrefixVal,
            ResultantAmountOfSubstance = UnitInfo1Type::AmountOfSubstancePrefixVal - UnitInfo2Type::AmountOfSubstancePrefixVal,
            ResultantLuminousIntensity = UnitInfo1Type::LuminousIntensityPrefixVal - UnitInfo2Type::LuminousIntensityPrefixVal,
            ResultantAngle = UnitInfo1Type::AnglePrefixVal - UnitInfo2Type::AnglePrefixVal,
            PowerValue =
                (self_type::ResultantLength * UnitInfo1Type::LengthPowerVal) +
                (self_type::ResultantMass * UnitInfo1Type::MassPowerVal) +
                (self_type::ResultantCurrent * UnitInfo1Type::CurrentPowerVal) +
                (self_type::ResultantTemperature * UnitInfo1Type::TemperaturePowerVal) +
                (self_type::ResultantAmountOfSubstance * UnitInfo1Type::AmountOfSubstancePowerVal) +
                (self_type::ResultantLuminousIntensity * UnitInfo1Type::LuminousIntensityPowerVal) +
                (self_type::ResultantAngle * UnitInfo1Type::AnglePowerVal),
            Offset = TSumOffsets<UnitInfo1Type, UnitInfo2Type, DataType>::Offset
        };
#else
        static const integer_type ResultantLength = UnitInfo1Type::LengthPrefixVal -
            UnitInfo2Type::LengthPrefixVal;

        static const integer_type ResultantMass = UnitInfo1Type::MassPrefixVal -
            UnitInfo2Type::MassPrefixVal;

        static const integer_type ResultantCurrent = UnitInfo1Type::CurrentPrefixVal -
            UnitInfo2Type::CurrentPrefixVal;

        static const integer_type ResultantTemperature = UnitInfo1Type::TemperaturePrefixVal -
            UnitInfo2Type::TemperaturePrefixVal;

        static const integer_type ResultantAmountOfSubstance = UnitInfo1Type::AmountOfSubstancePrefixVal -
            UnitInfo2Type::AmountOfSubstancePrefixVal;

        static const integer_type ResultantLuminousIntensity = UnitInfo1Type::LuminousIntensityPrefixVal -
            UnitInfo2Type::LuminousIntensityPrefixVal;

        static const integer_type ResultantAngle = UnitInfo1Type::AnglePrefixVal -
            UnitInfo2Type::AnglePrefixVal;

        // Note: TimePowerVal is missing as it is handled by TConvertTime
        static const integer_type PowerValue =
            (self_type::ResultantLength * UnitInfo1Type::LengthPowerVal) +
            (self_type::ResultantMass * UnitInfo1Type::MassPowerVal) +
            (self_type::ResultantCurrent * UnitInfo1Type::CurrentPowerVal) +
            (self_type::ResultantTemperature * UnitInfo1Type::TemperaturePowerVal) +
            (self_type::ResultantAmountOfSubstance * UnitInfo1Type::AmountOfSubstancePowerVal) +
            (self_type::ResultantLuminousIntensity * UnitInfo1Type::LuminousIntensityPowerVal) +
            (self_type::ResultantAngle * UnitInfo1Type::AnglePowerVal);

        static const integer_type Offset =
            TSumOffsets<UnitInfo1Type, UnitInfo2Type, DataType>::Offset;
#endif //VFC_COMPILER_GHS

        using LengthConversion_t = TUnitConversion<typename UnitInfo1Type::length_unit_type, typename UnitInfo2Type::length_unit_type, UnitInfo1Type::LengthPowerVal, TBasicTypeConvert, DataType>;
        using MassConversion_t = TUnitConversion<typename UnitInfo1Type::mass_unit_type, typename UnitInfo2Type::mass_unit_type, UnitInfo1Type::MassPowerVal, TBasicTypeConvert, DataType>;
        using TimeConversion_t = TUnitConversion<typename UnitInfo1Type::time_unit_type, typename UnitInfo2Type::time_unit_type, UnitInfo1Type::TimePowerVal, TBasicTypeConvert, DataType>;
        using CurrentConversion_t = TUnitConversion<typename UnitInfo1Type::current_unit_type, typename UnitInfo2Type::current_unit_type, UnitInfo1Type::CurrentPowerVal, TBasicTypeConvert, DataType>;
        using TemperatureConversion_t = TUnitConversion<typename UnitInfo1Type::temperature_unit_type, typename UnitInfo2Type::temperature_unit_type, UnitInfo1Type::TemperaturePowerVal, TBasicTypeConvert, DataType>;
        using AmountOfSubstanceConversion_t = TUnitConversion<typename UnitInfo1Type::amountofsubstance_unit_type, typename UnitInfo2Type::amountofsubstance_unit_type, UnitInfo1Type::AmountOfSubstancePowerVal, TBasicTypeConvert, DataType>;
        using LuminousIntensityConversion_t = TUnitConversion<typename UnitInfo1Type::luminousintensity_unit_type, typename UnitInfo2Type::luminousintensity_unit_type, UnitInfo1Type::LuminousIntensityPowerVal, TBasicTypeConvert, DataType>;
        using AngleConversion_t = TUnitConversion<typename UnitInfo1Type::angle_unit_type, typename UnitInfo2Type::angle_unit_type, UnitInfo1Type::AnglePowerVal, TBasicTypeConvert, DataType>;
        using TimeSpecialConversion_t = sitime::TConvertTime<UnitInfo1Type::TimePowerVal, UnitInfo1Type::TimePrefixVal, UnitInfo2Type::TimePrefixVal>;
        using ComplexConversion_t = TUnitConversion<typename UnitInfo1Type::unit_type, typename UnitInfo2Type::unit_type, 1, TComplexConvert, DataType>;

        // multiply and factorize all occuring constant integer factors from the conversions
        using Factorized_t = TFactorizeInputs<
            LengthConversion_t::Num, LengthConversion_t::Den,
            MassConversion_t::Num, MassConversion_t::Den,
            TimeConversion_t::Num, TimeConversion_t::Den,
            CurrentConversion_t::Num, CurrentConversion_t::Den,
            TemperatureConversion_t::Num, TemperatureConversion_t::Den,
            AmountOfSubstanceConversion_t::Num, AmountOfSubstanceConversion_t::Den,
            LuminousIntensityConversion_t::Num, LuminousIntensityConversion_t::Den,
            AngleConversion_t::Num, AngleConversion_t::Den,
            TimeSpecialConversion_t::Num, TimeSpecialConversion_t::Den, // handles minute/hour/day
            // summary power factors
            TPower<10, TNumDenPower<self_type::PowerValue>::Num>::value_ui64,
            TPower<10, TNumDenPower<self_type::PowerValue>::Den>::value_ui64,
            ComplexConversion_t::Num, ComplexConversion_t::Den>;

        // the GHS compiler generates excessive debug infos for static const entries,
        // using enums helps to reduce elf size by significant amounts.
#if defined(VFC_COMPILER_GHS)
        enum : integer_type
        {
            Num = Factorized_t::Num,
            Den = Factorized_t::Den
        };
#else
        static const integer_type Num = Factorized_t::Num;
        static const integer_type Den = Factorized_t::Den;
#endif // VFC_COMPILER_GHS

        //verify & assert if types involve both Offset & FACTORIZATION calculation.
        //example Kilogram/Celsius to Gram/Kelvin
        VFC_STATIC_ASSERT(!((Offset != 0) && ((Num!=1) || (Den!=1))));

        //for integers
        template<class ValueType>
        inline static void performValueConversionIntern(ValueType& f_value_r, CIntegralType)
        {
            //function to perform factorization calculation
            performValueIntegralConversionIntern(f_value_r,
                typename vfc::TInt2Boolean<(self_type::Num==self_type::Den)>::type());
            //function to perform offset calculation
            performValueIntegralOffsetIntern(f_value_r,
                typename vfc::TInt2Boolean<(self_type::Offset==0)>::type());
        }

        template<class ValueType>
        inline static void performValueIntegralOffsetIntern(ValueType&,
            vfc::true_t)
        {
            //intentionally left blank
        }

        template<class ValueType>
        inline static void performValueIntegralOffsetIntern(ValueType& f_value_r,
            vfc::false_t)
        {
            f_value_r += Offset;
        }


        //for integers
        template<class ValueType>
        inline static void performValueIntegralConversionIntern(ValueType&,
            vfc::true_t)
        {
            //intentionally left blank
        }

        //for integers
        template<class ValueType>
        inline static void performValueIntegralConversionIntern(ValueType& f_value_r,
            vfc::false_t)
        {
            //verify & assert if there is an overflow
            static_assert(numeric_limits<ValueType>::is_specialized,
                "value type must have proper specialization of numeric limits");

            VFC_ASSERT((vfc::abs(f_value_r) < ((vfc::numeric_limits<ValueType>::max)() /
                static_cast<ValueType>(Num))));

            doMultiplyNum(f_value_r,
                typename vfc::TInt2Boolean<(self_type::Num!=1)>::type());

            doDivideDen(f_value_r,
                typename vfc::TInt2Boolean<(self_type::Den!=1)>::type());

        }

        template<class ValueType>
        inline static void doMultiplyNum(ValueType& f_value_r,
            vfc::true_t)
        {
            f_value_r *= static_cast<ValueType>(self_type::Num);
        }

        template<class ValueType>
        inline static void doMultiplyNum(ValueType&,
            vfc::false_t)
        {
            //intentionally left blank
        }

        template<class ValueType>
        inline static void doDivideDen(ValueType& f_value_r,
            vfc::true_t)
        {
            f_value_r /= static_cast<ValueType>(self_type::Den);
        }

        template<class ValueType>
        inline static void doDivideDen(ValueType&,
            vfc::false_t)
        {
            //intentionally left blank
        }

        //for floating
        template<class ValueType>
        inline static void performValueConversionIntern(ValueType& f_value_r, CFloatingType)
        {
            //function to perform factorization calculation
            performValueFloatingConversionIntern(f_value_r,
                typename vfc::TInt2Boolean<(self_type::Num==self_type::Den)>::type());

            //function to perform offset calculation
            performValueFloatingOffsetIntern(f_value_r,
                typename vfc::TInt2Boolean<(self_type::Offset==0)>::type());

        }

        //for integers
        template<class ValueType>
        inline static void performValueFloatingConversionIntern(ValueType& f_value_r,
            vfc::true_t)
        {
            self_type::performVaraiantConversion(f_value_r);
            self_type::performComplexConversion(f_value_r);
        }

        //for integers
        template<class ValueType>
        inline static void performValueFloatingConversionIntern(ValueType& f_value_r,
            vfc::false_t)
        {
            const integer_type num = self_type::Num;
            const integer_type den = self_type::Den;

            f_value_r *= (static_cast<ValueType>(num) / // PRQA S 2427 # Tool issue, see CDF-1532 // PRQA S 2446 # Tool issue, see CDF-1530
                static_cast<ValueType>(den)); // PRQA S 2427 # Tool issue, see CDF-1532 // PRQA S 2446 # Tool issue, see CDF-1530
            self_type::performVaraiantConversion(f_value_r);
            self_type::performComplexConversion(f_value_r);
        }

        template<class ValueType>
        inline static void performValueFloatingOffsetIntern(ValueType&,
            vfc::true_t)
        {
            //intentionally left blank
        }

        template<class ValueType>
        inline static void performValueFloatingOffsetIntern(ValueType& f_value_r,
            vfc::false_t)
        {
            f_value_r += static_cast<ValueType>(Offset); // PRQA S 2446 # Tool issue, see CDF-1530
        }

        template<class ValueType>
        inline static void performVaraiantConversion(ValueType& f_value_r)
        {
            LengthConversion_t::performConversion(f_value_r);
            MassConversion_t::performConversion(f_value_r);
            TimeConversion_t::performConversion(f_value_r);
            CurrentConversion_t::performConversion(f_value_r);
            TemperatureConversion_t::performConversion(f_value_r);
            AmountOfSubstanceConversion_t::performConversion(f_value_r);
            LuminousIntensityConversion_t::performConversion(f_value_r);
            AngleConversion_t::performConversion(f_value_r);
        }

        template<class ValueType>
        inline static void performComplexConversion(ValueType& f_value_r)
        {
            ComplexConversion_t::performConversion(f_value_r);
        }

    };
    ///
    ///
    ///@tparam RBInfo1Type - RB special class type
    ///@tparam RBInfo2Type - RB special class type
    ///@tparam DataType - data type for conversion
    ///
    template<class RBInfo1Type, class RBInfo2Type, class DataType>
    class TRBConvert
    {
    public:

        using self_type = TRBConvert<RBInfo1Type, RBInfo2Type, DataType>;

        //static asserts for verifying if the powers match
        static_assert(intern::isSameVal(RBInfo1Type::PixelPowerVal, RBInfo2Type::PixelPowerVal),
            "Power mismatch in Pixel domain");
        static_assert(intern::isSameVal(RBInfo1Type::PercentagePowerVal, RBInfo2Type::PercentagePowerVal),
            "Power mismatch in Percentage domain");

        // the GHS compiler generates excessive debug infos for static const entries,
        // using enums helps to reduce elf size by significant amounts.
#if defined(VFC_COMPILER_GHS)
        enum : integer_type
        {
            ResultantPixel =
                RBInfo1Type::PixelPrefixVal - RBInfo2Type::PixelPrefixVal,
            ResultantPercentage =
                RBInfo1Type::PercentagePrefixVal - RBInfo2Type::PercentagePrefixVal,
            PowerValue =(self_type::ResultantPixel * RBInfo1Type::PixelPowerVal)
                + (self_type::ResultantPercentage * RBInfo1Type::PercentagePowerVal),
        };
#else
        static const integer_type ResultantPixel = RBInfo1Type::PixelPrefixVal -
            RBInfo2Type::PixelPrefixVal;

        static const integer_type ResultantPercentage = RBInfo1Type::PercentagePrefixVal -
            RBInfo2Type::PercentagePrefixVal;

        static const integer_type PowerValue =(self_type::ResultantPixel * RBInfo1Type::PixelPowerVal)
            + (self_type::ResultantPercentage * RBInfo1Type::PercentagePowerVal);

#endif // VFC_COMPILER_GHS

        template<class ValueType>
        inline static void performValueConversion(ValueType&)
        {
        }

    };

    ///
    ///
    ///@tparam LengthUnitType - unit type for length
    ///@tparam LengthPrefixValue - value for the length prefix
    ///@tparam LengthPowerValue - value for the length power
    ///@tparam MassUnitType - unit type for mass
    ///@tparam MassPrefixValue - value for the mass prefix
    ///@tparam MassPowerValue - value for the mass power
    ///@tparam TimeUnitType - unit type for time
    ///@tparam TimePrefixValue - value for the time prefix
    ///@tparam TimePowerValue - value for the time power
    ///@tparam CurrentUnitType - unit type for current
    ///@tparam CurrentPrefixValue - value for current prefix
    ///@tparam CurrentPowerValue - value for current power
    ///@tparam TemperatureUnitType - unit type for temperature
    ///@tparam TemperaturePrefixValue - value for temperature prefix
    ///@tparam TemperaturePowerValue - value for temperature power
    ///@tparam AmountOfSubstanceUnitType - unit type for the amount of substance
    ///@tparam AmountOfSubstancePrefixValue - value for the amount of substance prefix
    ///@tparam AmountOfSubstancePowerValue - value for the amount of substance power
    ///@tparam LuminousIntensityUnitType - unit type for the luminous intensity
    ///@tparam LuminousIntensityPrefixValue - value for the luminous intensity prefix
    ///@tparam LuminousIntensityPowerValue - value for the luminous intensity power
    ///@tparam AngleUnitType - unit type for the angle
    ///@tparam AnglePrefixValue - value for the angle prefix
    ///@tparam AnglePowerValue - value for the angle power
    ///@tparam CBasicType - Basic type
    ///
    template<
        class           LengthUnitType,
            vfc::int32_t    LengthPrefixValue,
            vfc::int32_t    LengthPowerValue,
        class           MassUnitType,
            vfc::int32_t    MassPrefixValue,
            vfc::int32_t    MassPowerValue,
        class           TimeUnitType,
            vfc::int32_t    TimePrefixValue,
            vfc::int32_t    TimePowerValue,
        class           CurrentUnitType,
            vfc::int32_t    CurrentPrefixValue,
            vfc::int32_t    CurrentPowerValue,
        class           TemperatureUnitType,
            vfc::int32_t    TemperaturePrefixValue,
            vfc::int32_t    TemperaturePowerValue,
        class           AmountOfSubstanceUnitType,
            vfc::int32_t    AmountOfSubstancePrefixValue,
            vfc::int32_t    AmountOfSubstancePowerValue,
        class           LuminousIntensityUnitType,
            vfc::int32_t    LuminousIntensityPrefixValue,
            vfc::int32_t    LuminousIntensityPowerValue,
        class           AngleUnitType,
            vfc::int32_t    AnglePrefixValue,
            vfc::int32_t    AnglePowerValue,
        class           UnitType = CBasicType
    >
    class TUnitInfoType
    {
    public:

        using self_unit_type = TUnitInfoType<
            LengthUnitType, LengthPrefixValue, LengthPowerValue,
            MassUnitType, MassPrefixValue, MassPowerValue,
            TimeUnitType, TimePrefixValue, TimePowerValue,
            CurrentUnitType, CurrentPrefixValue, CurrentPowerValue,
            TemperatureUnitType, TemperaturePrefixValue, TemperaturePowerValue,
            AmountOfSubstanceUnitType, AmountOfSubstancePrefixValue, AmountOfSubstancePowerValue,
            LuminousIntensityUnitType, LuminousIntensityPrefixValue, LuminousIntensityPowerValue,
            AngleUnitType, AnglePrefixValue, AnglePowerValue>;

        using base_unit_type = TUnitInfoType<
            LengthUnitType, LengthPrefixValue, LengthPowerValue,
            MassUnitType, MassPrefixValue, MassPowerValue,
            TimeUnitType, TimePrefixValue, TimePowerValue,
            CurrentUnitType, CurrentPrefixValue, CurrentPowerValue,
            TemperatureUnitType, TemperaturePrefixValue, TemperaturePowerValue,
            AmountOfSubstanceUnitType, AmountOfSubstancePrefixValue, AmountOfSubstancePowerValue,
            LuminousIntensityUnitType, LuminousIntensityPrefixValue, LuminousIntensityPowerValue,
            AngleUnitType, AnglePrefixValue, AnglePowerValue, UnitType>;

        enum
        {
            SIUnit = 1,
        };

        enum
        {
            SIFundamental = vfc::TIsSameType<self_unit_type, base_unit_type>::value,
        };

        using length_unit_type = LengthUnitType;
        using mass_unit_type = MassUnitType;
        using time_unit_type = TimeUnitType;
        using current_unit_type = CurrentUnitType;
        using temperature_unit_type = TemperatureUnitType;
        using amountofsubstance_unit_type = AmountOfSubstanceUnitType;
        using luminousintensity_unit_type = LuminousIntensityUnitType;
        using angle_unit_type = AngleUnitType;

        using unit_type = UnitType;

        // the GHS compiler generates excessive debug infos for static const entries,
        // using enums helps to reduce elf size by significant amounts.
#if defined(VFC_COMPILER_GHS)
        enum : vfc::int32_t
        {
            LengthPrefixVal = LengthPrefixValue,
            LengthPowerVal = LengthPowerValue,
            MassPrefixVal = MassPrefixValue,
            MassPowerVal = MassPowerValue,
            TimePrefixVal = TimePrefixValue,
            TimePowerVal = TimePowerValue,
            CurrentPrefixVal = CurrentPrefixValue,
            CurrentPowerVal = CurrentPowerValue,
            TemperaturePrefixVal = TemperaturePrefixValue,
            TemperaturePowerVal = TemperaturePowerValue,
            AmountOfSubstancePrefixVal = AmountOfSubstancePrefixValue,
            AmountOfSubstancePowerVal = AmountOfSubstancePowerValue,
            LuminousIntensityPrefixVal = LuminousIntensityPrefixValue,
            LuminousIntensityPowerVal = LuminousIntensityPowerValue,
            AnglePrefixVal = AnglePrefixValue,
            AnglePowerVal = AnglePowerValue,
        };
#else
        static const vfc::int32_t LengthPrefixVal = LengthPrefixValue;
        static const vfc::int32_t LengthPowerVal = LengthPowerValue;

        static const vfc::int32_t MassPrefixVal = MassPrefixValue;
        static const vfc::int32_t MassPowerVal = MassPowerValue;

        static const vfc::int32_t TimePrefixVal = TimePrefixValue;
        static const vfc::int32_t TimePowerVal = TimePowerValue;

        static const vfc::int32_t CurrentPrefixVal = CurrentPrefixValue;
        static const vfc::int32_t CurrentPowerVal = CurrentPowerValue;

        static const vfc::int32_t TemperaturePrefixVal = TemperaturePrefixValue;
        static const vfc::int32_t TemperaturePowerVal = TemperaturePowerValue;

        static const vfc::int32_t AmountOfSubstancePrefixVal = AmountOfSubstancePrefixValue;
        static const vfc::int32_t AmountOfSubstancePowerVal = AmountOfSubstancePowerValue;

        static const vfc::int32_t LuminousIntensityPrefixVal = LuminousIntensityPrefixValue;
        static const vfc::int32_t LuminousIntensityPowerVal = LuminousIntensityPowerValue;

        static const vfc::int32_t AnglePrefixVal = AnglePrefixValue;
        static const vfc::int32_t AnglePowerVal = AnglePowerValue;
#endif // VFC_COMPILER_GHS

    };

    // partial specializations of TDomainInfosExtractor for all SI domains

    template<class UnitInfoType>
    struct TDomainInfosExtractor<EUnitDomain::Length, UnitInfoType>
    : TDomainInfos<typename UnitInfoType::length_unit_type,
                   UnitInfoType::LengthPrefixVal,
                   UnitInfoType::LengthPowerVal>
    {
    };

    template<class UnitInfoType>
    struct TDomainInfosExtractor<EUnitDomain::Mass, UnitInfoType>
    : TDomainInfos<typename UnitInfoType::mass_unit_type,
                   UnitInfoType::MassPrefixVal,
                   UnitInfoType::MassPowerVal>
    {
    };

    template<class UnitInfoType>
    struct TDomainInfosExtractor<EUnitDomain::Time, UnitInfoType>
    : TDomainInfos<typename UnitInfoType::time_unit_type,
                   UnitInfoType::TimePrefixVal,
                   UnitInfoType::TimePowerVal>
    {
    };

    template<class UnitInfoType>
    struct TDomainInfosExtractor<EUnitDomain::Current, UnitInfoType>
    : TDomainInfos<typename UnitInfoType::current_unit_type,
                   UnitInfoType::CurrentPrefixVal,
                   UnitInfoType::CurrentPowerVal>
    {
    };

    template<class UnitInfoType>
    struct TDomainInfosExtractor<EUnitDomain::Temperature, UnitInfoType>
    : TDomainInfos<typename UnitInfoType::temperature_unit_type,
                   UnitInfoType::TemperaturePrefixVal,
                   UnitInfoType::TemperaturePowerVal>
    {
    };

    template<class UnitInfoType>
    struct TDomainInfosExtractor<EUnitDomain::AmountOfSubstance, UnitInfoType>
    : TDomainInfos<typename UnitInfoType::amountofsubstance_unit_type,
                   UnitInfoType::AmountOfSubstancePrefixVal,
                   UnitInfoType::AmountOfSubstancePowerVal>
    {
    };

    template<class UnitInfoType>
    struct TDomainInfosExtractor<EUnitDomain::LuminousIntensity, UnitInfoType>
    : TDomainInfos<typename UnitInfoType::luminousintensity_unit_type,
                   UnitInfoType::LuminousIntensityPrefixVal,
                   UnitInfoType::LuminousIntensityPowerVal>
    {
    };

    template<class UnitInfoType>
    struct TDomainInfosExtractor<EUnitDomain::Angle, UnitInfoType>
    : TDomainInfos<typename UnitInfoType::angle_unit_type,
                   UnitInfoType::AnglePrefixVal,
                   UnitInfoType::AnglePowerVal>
    {
    };

    template<class UnitInfoType>
    struct TDomainInfosExtractor<EUnitDomain::Unit, UnitInfoType>
    : TDomainInfos<typename UnitInfoType::unit_type, 0, 0>
    {
    };

    class CPercentage { };

    ///
    ///
    ///@tparam PixelUnitType - Pixel unit type
    ///@tparam PixelPrefixValue - prefix for pixel value
    ///@tparam PixelPowerValue - pixel power value
    ///@tparam PercentageUnitType - percentage unit type
    ///@tparam PercentagePrefixValue - percentage prefix value
    ///@tparam PercentagePowerValue - percentage power value
    ///@tparam CBasicType - basic type
    ///
    template<
        class           PixelUnitType,
            vfc::int32_t    PixelPrefixValue,
            vfc::int32_t    PixelPowerValue,
        class           PercentageUnitType,
            vfc::int32_t    PercentagePrefixValue,
            vfc::int32_t    PercentagePowerValue,
        class           UnitType = CBasicType
    >
    class TRBInfoType
    {
    public:
        using self_unit_type = TRBInfoType<
            PixelUnitType, PixelPrefixValue, PixelPowerValue,
            PercentageUnitType,PercentagePrefixValue,PercentagePowerValue>;

        using base_unit_type = TRBInfoType<
            PixelUnitType, PixelPrefixValue, PixelPowerValue,
            PercentageUnitType,PercentagePrefixValue,PercentagePowerValue, UnitType>;

        enum
        {
            SIUnit = 1,
        };

        enum
        {
            SIFundamental = vfc::TIsSameType<self_unit_type, base_unit_type>::value,
        };

        using pixel_unit_type = PixelUnitType;
        using percentage_unit_type = PercentageUnitType;
        using unit_type = UnitType;

        // the GHS compiler generates excessive debug infos for static const entries,
        // using enums helps to reduce elf size by significant amounts.
#if defined(VFC_COMPILER_GHS)
        enum : vfc::int32_t
        {
            PixelPrefixVal = PixelPrefixValue,
            PixelPowerVal = PixelPowerValue,
            PercentagePrefixVal = PercentagePrefixValue,
            PercentagePowerVal = PercentagePowerValue,
        };
#else
        static const vfc::int32_t PixelPrefixVal = PixelPrefixValue;
        static const vfc::int32_t PixelPowerVal = PixelPowerValue;
        static const vfc::int32_t PercentagePrefixVal = PercentagePrefixValue;
        static const vfc::int32_t PercentagePowerVal = PercentagePowerValue;
#endif // VFC_COMPILER_GHS
    };

    // partial specializations of TDomainInfosExtractor for all RB domains

    template<class UnitInfoType>
    struct TDomainInfosExtractor<EUnitDomain::Pixel, UnitInfoType>
    : TDomainInfos<typename UnitInfoType::pixel_unit_type,
                   UnitInfoType::PixelPrefixVal,
                   UnitInfoType::PixelPowerVal>
    {
    };

    template<class UnitInfoType>
    struct TDomainInfosExtractor<EUnitDomain::Percentage, UnitInfoType>
    : TDomainInfos<typename UnitInfoType::percentage_unit_type,
                   UnitInfoType::PercentagePrefixVal,
                   UnitInfoType::PercentagePowerVal>
    {
    };

    struct CBar
    {
        enum
        {
            ConversionRational = 1,
            FloatingOffset = 0,
        };

        static const integer_type Num = 10000;
        static const integer_type Den = 1;
        static const integer_type Offset = 0;
    };

    struct CGForce
    {
        enum
        {
            ConversionRational = 1,
            FloatingOffset = 0,
        };

        static const integer_type Num = 981;
        static const integer_type Den = 100;
        static const integer_type Offset = 0;
    };

    // si-unit operation sine and cosine must use unit promotion
    ///
    ///
    ///@tparam RBInfoType - information about the unitinfotype
    ///
    template<class RBInfoType>
    struct TSIUnitRBSinCosPromote
    {
        using unit_info_type = vfc::TRBInfoType<
            typename RBInfoType::pixel_unit_type,
            RBInfoType::PixelPrefixVal,
            (RBInfoType::PixelPowerVal),
            typename RBInfoType::percentage_unit_type,
             RBInfoType::PercentagePrefixVal,
            (RBInfoType::PercentagePowerVal),
            typename RBInfoType::unit_type>;
    };

    // si-unit operation sine and cosine must use unit promotion
    ///
    ///
    ///@tparam UnitInfo1Type - information about the unitinfotype
    ///
    template<class UnitInfo1Type>
    struct TSIUnitSinCosPromote
    {
        using unit_info_type = vfc::TUnitInfoType<
            typename UnitInfo1Type::length_unit_type,
            UnitInfo1Type::LengthPrefixVal,
            (UnitInfo1Type::LengthPowerVal),
            typename UnitInfo1Type::mass_unit_type,
            UnitInfo1Type::MassPrefixVal,
            (UnitInfo1Type::MassPowerVal),
            typename UnitInfo1Type::time_unit_type,
            UnitInfo1Type::TimePrefixVal,
            (UnitInfo1Type::TimePowerVal),
            typename UnitInfo1Type::current_unit_type,
            UnitInfo1Type::CurrentPrefixVal,
            (UnitInfo1Type::CurrentPowerVal),
            typename UnitInfo1Type::temperature_unit_type,
            UnitInfo1Type::TemperaturePrefixVal,
            (UnitInfo1Type::TemperaturePowerVal),
            typename UnitInfo1Type::amountofsubstance_unit_type,
            UnitInfo1Type::AmountOfSubstancePrefixVal,
            (UnitInfo1Type::AmountOfSubstancePowerVal),
            typename UnitInfo1Type::luminousintensity_unit_type,
            UnitInfo1Type::LuminousIntensityPrefixVal,
            (UnitInfo1Type::LuminousIntensityPowerVal),
            typename UnitInfo1Type::angle_unit_type,
            UnitInfo1Type::AnglePrefixVal,
            (UnitInfo1Type::AnglePowerVal - 1),             // turns from angle to slope
            typename UnitInfo1Type::unit_type>;
    };

    // si-unit operation arcus tangent must use unit promotion
    ///
    ///
    ///@tparam RBInfoType - information about the RB infotype
    ///
    template<class RBInfoType>
    struct TSIUnitRBAtanPromote
    {
        using unit_info_type = vfc::TRBInfoType<
            typename RBInfoType::pixel_unit_type,
            RBInfoType::PixelPrefixVal,
            (RBInfoType::PixelPowerVal),
            typename RBInfoType::percentage_unit_type,
             RBInfoType::PercentagePrefixVal,
            (RBInfoType::PercentagePowerVal),
            typename RBInfoType::unit_type>;
    };

    // si-unit operation arcus tangent must use unit promotion
    ///
    ///
    ///@tparam UnitInfo1Type - information about the unitinfotype
    ///
    template<class UnitInfo1Type>
    struct TSIUnitAtanPromote
    {
        using unit_info_type = vfc::TUnitInfoType<
            typename UnitInfo1Type::length_unit_type,
            UnitInfo1Type::LengthPrefixVal,
            (UnitInfo1Type::LengthPowerVal),
            typename UnitInfo1Type::mass_unit_type,
            UnitInfo1Type::MassPrefixVal,
            (UnitInfo1Type::MassPowerVal),
            typename UnitInfo1Type::time_unit_type,
            UnitInfo1Type::TimePrefixVal,
            (UnitInfo1Type::TimePowerVal),
            typename UnitInfo1Type::current_unit_type,
            UnitInfo1Type::CurrentPrefixVal,
            (UnitInfo1Type::CurrentPowerVal),
            typename UnitInfo1Type::temperature_unit_type,
            UnitInfo1Type::TemperaturePrefixVal,
            (UnitInfo1Type::TemperaturePowerVal),
            typename UnitInfo1Type::amountofsubstance_unit_type,
            UnitInfo1Type::AmountOfSubstancePrefixVal,
            (UnitInfo1Type::AmountOfSubstancePowerVal),
            typename UnitInfo1Type::luminousintensity_unit_type,
            UnitInfo1Type::LuminousIntensityPrefixVal,
            (UnitInfo1Type::LuminousIntensityPowerVal),
            typename UnitInfo1Type::angle_unit_type,
            UnitInfo1Type::AnglePrefixVal,
            (UnitInfo1Type::AnglePowerVal + 1), // turns from slope to angle
            typename UnitInfo1Type::unit_type>;
    };

    /// Alias metaprogram to determine which unit-info to choose for binary
    /// choices. By default we want the first type unless is has a zero power
    /// and the second type has a non-zero power. In that case we choose the
    /// second type.
    template<EUnitDomain domain, typename UnitInfo1Type, typename UnitInfo2Type>
    using dominantUnitType_t =
        typename vfc::TIf<(domainPower_t<domain,UnitInfo1Type>::value == 0 && domainPower_t<domain,UnitInfo2Type>::value != 0),
                            domainUnit_t<domain,UnitInfo2Type>,
                            domainUnit_t<domain,UnitInfo1Type>>::type;

    ///
    ///
    ///@tparam UnitInfo1Type - information about the unitinfotype
    ///@tparam UnitInfo2Type - information about the unitinfotype
    ///
    template<class UnitInfo1Type, class UnitInfo2Type>
    struct TSIUnitMultiplicationPromote
    {
        using unit_info_type = vfc::TUnitInfoType<
            dominantUnitType_t<EUnitDomain::Length, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::LengthPrefixVal,
            (UnitInfo1Type::LengthPowerVal + UnitInfo2Type::LengthPowerVal),
            dominantUnitType_t<EUnitDomain::Mass, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::MassPrefixVal,
            (UnitInfo1Type::MassPowerVal + UnitInfo2Type::MassPowerVal),
            dominantUnitType_t<EUnitDomain::Time, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::TimePrefixVal,
            (UnitInfo1Type::TimePowerVal + UnitInfo2Type::TimePowerVal),
            dominantUnitType_t<EUnitDomain::Current, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::CurrentPrefixVal,
            (UnitInfo1Type::CurrentPowerVal + UnitInfo2Type::CurrentPowerVal),
            dominantUnitType_t<EUnitDomain::Temperature, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::TemperaturePrefixVal,
            (UnitInfo1Type::TemperaturePowerVal + UnitInfo2Type::TemperaturePowerVal),
            dominantUnitType_t<EUnitDomain::AmountOfSubstance, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::AmountOfSubstancePrefixVal,
            (UnitInfo1Type::AmountOfSubstancePowerVal + UnitInfo2Type::AmountOfSubstancePowerVal),
            dominantUnitType_t<EUnitDomain::LuminousIntensity, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::LuminousIntensityPrefixVal,
            (UnitInfo1Type::LuminousIntensityPowerVal + UnitInfo2Type::LuminousIntensityPowerVal),
            dominantUnitType_t<EUnitDomain::Angle, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::AnglePrefixVal,
            (UnitInfo1Type::AnglePowerVal + UnitInfo2Type::AnglePowerVal) * (vfc::TIsMultPowAng<UnitInfo1Type, UnitInfo2Type>::value) ,
            typename UnitInfo1Type::unit_type>;
    };

    ///
    ///
    ///@tparam UnitInfo1Type - information about the unitinfotype
    ///@tparam UnitInfo2Type - information about the unitinfotype
    ///
    template<class UnitInfo1Type, class UnitInfo2Type>
    struct TSIUnitDivisionPromote
    {
        using unit_info_type = vfc::TUnitInfoType<
            dominantUnitType_t<EUnitDomain::Length, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::LengthPrefixVal,
            (UnitInfo1Type::LengthPowerVal - UnitInfo2Type::LengthPowerVal),
            dominantUnitType_t<EUnitDomain::Mass, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::MassPrefixVal,
            (UnitInfo1Type::MassPowerVal - UnitInfo2Type::MassPowerVal),
            dominantUnitType_t<EUnitDomain::Time, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::TimePrefixVal,
            (UnitInfo1Type::TimePowerVal - UnitInfo2Type::TimePowerVal),
            dominantUnitType_t<EUnitDomain::Current, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::CurrentPrefixVal,
            (UnitInfo1Type::CurrentPowerVal - UnitInfo2Type::CurrentPowerVal),
            dominantUnitType_t<EUnitDomain::Temperature, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::TemperaturePrefixVal,
            (UnitInfo1Type::TemperaturePowerVal - UnitInfo2Type::TemperaturePowerVal),
            dominantUnitType_t<EUnitDomain::AmountOfSubstance, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::AmountOfSubstancePrefixVal,
            (UnitInfo1Type::AmountOfSubstancePowerVal - UnitInfo2Type::AmountOfSubstancePowerVal),
            dominantUnitType_t<EUnitDomain::LuminousIntensity, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::LuminousIntensityPrefixVal,
            (UnitInfo1Type::LuminousIntensityPowerVal - UnitInfo2Type::LuminousIntensityPowerVal),
            dominantUnitType_t<EUnitDomain::Angle, UnitInfo1Type, UnitInfo2Type>,
            UnitInfo1Type::AnglePrefixVal,
            (UnitInfo1Type::AnglePowerVal - UnitInfo2Type::AnglePowerVal) * (vfc::TIsDivPowAng<UnitInfo1Type, UnitInfo2Type>::value) ,
            typename UnitInfo1Type::unit_type>;
    };
    ///
    ///
    ///@tparam UnitInfoType - information about the unitinfotype
    ///
    template<class UnitInfoType>
    struct TSIUnitSqrPromote
    {
        using unit_info_type = vfc::TUnitInfoType<
            typename UnitInfoType::length_unit_type,
            UnitInfoType::LengthPrefixVal,
            (UnitInfoType::LengthPowerVal * 2),
            typename UnitInfoType::mass_unit_type,
            UnitInfoType::MassPrefixVal,
            (UnitInfoType::MassPowerVal * 2),
            typename UnitInfoType::time_unit_type,
            UnitInfoType::TimePrefixVal,
            (UnitInfoType::TimePowerVal * 2),
            typename UnitInfoType::current_unit_type,
            UnitInfoType::CurrentPrefixVal,
            (UnitInfoType::CurrentPowerVal * 2),
            typename UnitInfoType::temperature_unit_type,
            UnitInfoType::TemperaturePrefixVal,
            (UnitInfoType::TemperaturePowerVal * 2),
            typename UnitInfoType::amountofsubstance_unit_type,
            UnitInfoType::AmountOfSubstancePrefixVal,
            (UnitInfoType::AmountOfSubstancePowerVal * 2),
            typename UnitInfoType::luminousintensity_unit_type,
            UnitInfoType::LuminousIntensityPrefixVal,
            (UnitInfoType::LuminousIntensityPowerVal * 2),
            typename UnitInfoType::angle_unit_type,
            UnitInfoType::AnglePrefixVal,
            (UnitInfoType::AnglePowerVal * 2),
            typename UnitInfoType::unit_type>;
    };

    ///
    ///
    ///@tparam UnitInfoType - information about the unitinfotype
    ///
    template<class UnitInfoType>
    struct TSIUnitSqrtPromote
    {
        using unit_info_type = vfc::TUnitInfoType<
            typename UnitInfoType::length_unit_type,
            UnitInfoType::LengthPrefixVal,
            (UnitInfoType::LengthPowerVal / 2),
            typename UnitInfoType::mass_unit_type,
            UnitInfoType::MassPrefixVal,
            (UnitInfoType::MassPowerVal / 2),
            typename UnitInfoType::time_unit_type,
            UnitInfoType::TimePrefixVal,
            (UnitInfoType::TimePowerVal / 2),
            typename UnitInfoType::current_unit_type,
            UnitInfoType::CurrentPrefixVal,
            (UnitInfoType::CurrentPowerVal / 2),
            typename UnitInfoType::temperature_unit_type,
            UnitInfoType::TemperaturePrefixVal,
            (UnitInfoType::TemperaturePowerVal / 2),
            typename UnitInfoType::amountofsubstance_unit_type,
            UnitInfoType::AmountOfSubstancePrefixVal,
            (UnitInfoType::AmountOfSubstancePowerVal / 2),
            typename UnitInfoType::luminousintensity_unit_type,
            UnitInfoType::LuminousIntensityPrefixVal,
            (UnitInfoType::LuminousIntensityPowerVal / 2),
            typename UnitInfoType::angle_unit_type,
            UnitInfoType::AnglePrefixVal,
            (UnitInfoType::AnglePowerVal / 2),
            typename UnitInfoType::unit_type>;
    };

    // si-unit of atan2(y,x) must be compatible with atan(y/x)
    ///
    ///
    ///@tparam UnitInfoTypeY - SiUnit rb info type y
    ///@tparam UnitInfoTypeX - SiUnit rb info type x
    ///
    template<class UnitInfoTypeY, class UnitInfoTypeX>
    struct TSIUnitAtan2Promote
    {
        VFC_STATIC_ASSERT((vfc::TIsSameType<typename UnitInfoTypeY::angle_unit_type,
            typename UnitInfoTypeX::angle_unit_type>::value==1));

        using yx_slope_type = typename TSIUnitDivisionPromote<UnitInfoTypeY,UnitInfoTypeX>::unit_info_type;
        using unit_info_type = typename TSIUnitAtanPromote<yx_slope_type>::unit_info_type;
    };

    ///
    ///
    ///@tparam RBInfo1Type - SiUnit rb info type
    ///@tparam RBInfo2Type - SiUnit rb info type
    ///
    template<class RBInfo1Type, class RBInfo2Type>
    struct TSIUnitRBMultiplicationPromote
    {
        using unit_info_type = vfc::TRBInfoType<
            dominantUnitType_t<EUnitDomain::Pixel, RBInfo1Type, RBInfo2Type>,
            RBInfo1Type::PixelPrefixVal,
            (RBInfo1Type::PixelPowerVal + RBInfo2Type::PixelPowerVal),
            dominantUnitType_t<EUnitDomain::Percentage, RBInfo1Type, RBInfo2Type>,
             RBInfo1Type::PercentagePrefixVal,
            (RBInfo1Type::PercentagePowerVal + RBInfo2Type::PercentagePowerVal),
            typename RBInfo1Type::unit_type>;
    };

    ///
    ///
    ///@tparam RBInfo1Type - SiUnit rb info type
    ///@tparam RBInfo2Type - SiUnit rb info type
    ///
    template<class RBInfo1Type, class RBInfo2Type>
    struct TSIUnitRBDivisionPromote
    {
        using unit_info_type = vfc::TRBInfoType<
            dominantUnitType_t<EUnitDomain::Pixel, RBInfo1Type, RBInfo2Type>,
            RBInfo1Type::PixelPrefixVal,
            (RBInfo1Type::PixelPowerVal - RBInfo2Type::PixelPowerVal),
            dominantUnitType_t<EUnitDomain::Percentage, RBInfo1Type, RBInfo2Type>,
            RBInfo1Type::PercentagePrefixVal,
            (RBInfo1Type::PercentagePowerVal - RBInfo2Type::PercentagePowerVal),
            typename RBInfo1Type::unit_type>;
    };

    ///
    ///
    ///@tparam RBInfoType - SiUnit rb info type
    ///
    template<class RBInfoType>
    struct TSIUnitRBSqrPromote
    {
        using unit_info_type = vfc::TRBInfoType<
            typename RBInfoType::pixel_unit_type,
            RBInfoType::PixelPrefixVal,
            (RBInfoType::PixelPowerVal * 2),
            typename RBInfoType::percentage_unit_type,
            RBInfoType::PercentagePrefixVal,
            (RBInfoType::PercentagePowerVal * 2),
            typename RBInfoType::unit_type>;
    };

    ///
    ///
    ///@tparam RBInfoType - SiUnit type for sqrt
    ///
    template<class RBInfoType>
    struct TSIUnitRBSqrtPromote
    {
        using unit_info_type = vfc::TRBInfoType<
            typename RBInfoType::pixel_unit_type,
            RBInfoType::PixelPrefixVal,
            (RBInfoType::PixelPowerVal / 2),
            typename RBInfoType::percentage_unit_type,
            RBInfoType::PercentagePrefixVal,
            (RBInfoType::PercentagePowerVal / 2),
            typename RBInfoType::unit_type>;
    };

    ///
    ///
    ///@tparam SIBaseUnitType - SiUnit base type
    ///
    template<class SIBaseUnitType>
    struct TSIType
    {
        using si_base_unit_type = SIBaseUnitType;

        enum
        {
            ConversionRational = 1,
            FloatingOffset = 0,
        };
        static const vfc::int32_t Num = 1;
        static const vfc::int32_t Den = 1;
        static const vfc::int32_t Offset = 0;

    };

    //SI base units
    class CLength { };
    class CMass { };
    class CTime { };
    class CCurrent { };
    class CTemperature { };
    class CAmountOfSubstance { };
    class CLuminousIntensity { };
    class CAngle { };

    //RB Types
    class CPixel { };

    //User type for DIN70k coordinate system with base in middle of front axle
    class CDinFrontType { };
    //User type for DIN70k coordinate system with base in middle of rear axle
    class CDinRearType  { };
    //User type for DIN70k coordinate system with base in projection of middle of rear axle to the ground
    class CDinWorldType { };
    //User type for DIN70k coordinate system with base in principle point of camera
    class CDinCamType   { };
    //User type for CV coordinate system with base in middle of front axle
    class CCvFrontType  { };
    //User type for CV coordinate system with base in middle of rear axle
    class CCvRearType   { };
    //User type for CV coordinate system with base in projection of middle of rear axle to the ground
    class CCvWorldType  { };
    //User type for CV coordinate system with base in principle point of camera
    class CCvCamType    { };

    using CLengthType = TSIType<CLength>;
    using CMassType = TSIType<CMass>;
    using CTimeType = TSIType<CTime>;
    using CCurrentType = TSIType<CCurrent>;
    using CTemperatureType = TSIType<CTemperature>;
    using CAmountOfSubstanceType = TSIType<CAmountOfSubstance>;
    using CLuminousIntensityType = TSIType<CLuminousIntensity>;
    using CAngleType = TSIType<CAngle>;

    using CPixelType = TSIType<CPixel>;
    using CPercentageType = TSIType<CPercentage>;

    using info_nil_type = vfc::TUnitInfoType<
        vfc::CLengthType, vfc::BaseUnit, 0,
        vfc::CMassType, vfc::BaseUnit, 0,
        vfc::CTimeType, vfc::BaseUnit, 0,
        vfc::CCurrentType, vfc::BaseUnit, 0,
        vfc::CTemperatureType, vfc::BaseUnit, 0,
        vfc::CAmountOfSubstanceType, vfc::BaseUnit, 0,
        vfc::CLuminousIntensityType, vfc::BaseUnit, 0,
        vfc::CAngleType, vfc::BaseUnit, 0,
        vfc::CBasicType>;

    using info_rbnil_type = vfc::TRBInfoType<
        vfc::CPixelType, vfc::BaseUnit, 0,             //pixle
        vfc::CPercentageType, vfc::BaseUnit, 0,        //Percentage
        vfc::CBasicType>;

    struct CDefaultType
    {
    };
}

#endif //RB_VFC_SIUNITS_HELPER_HPP_INCLUDED
