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
/// @brief Implementation file.
///
/// @par Revision History:
///     $Source: vfc_siunits.inl $
///     $Revision: 1.5 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2014/09/24 14:20:32MESZ $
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

#ifndef SIUNITS_INL_INCLUDED
#define SIUNITS_INL_INCLUDED

#include "vfc/core/vfc_siunits_helper.hpp"  // For UnitInfoType & conversions
#include "vfc/core/vfc_algorithm.hpp"
#include "vfc/core/vfc_math.hpp"            // For sqr, abs

#include VFC_INCLUDE_INTERN_MATH_IMPL

/// define all functions which potentially will be used in only_qm in the internal namespace
/// The internal functions do not perform float type checks and can be used for QM environments.
namespace vfc {

    namespace intern {

        template<class ValueType,
                 class UnitInfo1Type,
                 class RBInfoType,
                 class UserType,
                 template<class, class, class> class ConvertPolicyType>
        const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
                            RBInfoType, UserType, ConvertPolicyType>
        tan(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val);

        template<class ValueType,
                 class UnitInfo1Type,
                 class RBInfoType,
                 class UserType,
                 template<class, class, class> class ConvertPolicyType>
        const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
                            RBInfoType, UserType, ConvertPolicyType>
        sin(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val);

        template<class ValueType,
                 class UnitInfo1Type,
                 class RBInfoType,
                 class UserType,
                 template<class, class, class> class ConvertPolicyType>
        const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
                            RBInfoType, UserType, ConvertPolicyType>
        cos(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val);

        template<class ValueType,
                 class UnitInfo1Type,
                 class RBInfoType,
                 class UserType,
                 template<class, class, class> class ConvertPolicyType>
        const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type,
                            RBInfoType, UserType, ConvertPolicyType>
        atan(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val);

        template<class ValueType,
            class UnitInfo1Type, class UnitInfo2Type,
            class RBInfo1Type, class RBInfo2Type,
            class UserType,
            template<class, class, class> class ConvertPolicyType>
        const vfc::TSIUnits<ValueType,
            typename vfc::TSIUnitAtan2Promote<UnitInfo1Type, UnitInfo2Type>::unit_info_type,
            typename vfc::TSIUnitRBDivisionPromote<RBInfo1Type, RBInfo2Type>::unit_info_type,
            UserType, ConvertPolicyType>
        atan2(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfo1Type, UserType, ConvertPolicyType> f_y_val,
              vfc::TSIUnits<ValueType, UnitInfo2Type, RBInfo2Type, UserType, ConvertPolicyType> f_x_val);

        template<class ValueType,
                 class UnitInfo1Type,
                 class RBInfoType,
                 class UserType,
                 template<class, class, class> class ConvertPolicyType>
        const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type,
                            RBInfoType, UserType, ConvertPolicyType>
        asin(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val);

        template<class ValueType,
                 class UnitInfo1Type,
                 class RBInfoType,
                 class UserType,
                 template<class, class, class> class ConvertPolicyType>
        const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type,
                            RBInfoType, UserType, ConvertPolicyType>
        acos(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val);

        template <class ValueType, class UnitInfoType, class RBInfoType, class UserType,
                  template <class, class, class> class ConvertPolicyType>
        struct NanPropagateDelegate<vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>>
        {
            static constexpr inline vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>
            minNaNPropagate(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> &a,
                            const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> &b)
            {
                return vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>(vfc::minNaNPropagate(a.value(), b.value()));
            }

            static constexpr inline vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>
            maxNaNPropagate(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> &a,
                            const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> &b)
            {
                return vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>(vfc::maxNaNPropagate(a.value(), b.value()));
            }
        };
    }
#ifdef VFC_ENABLE_QM_MATH
    // For QM software the unrestricted versions are available in the namespace only_qm
    namespace only_qm
    {
        using intern::tan;
        using intern::sin;
        using intern::cos;
        using intern::atan;
        using intern::atan2;
        using intern::asin;
        using intern::acos;
    }
#endif //VFC_ENABLE_QM_MATH
}

 // tan function for si-unit
template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::intern::tan(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    // Only rb-unit or valid angle dominant unit allowed to detect accidental errors
    VFC_STATIC_ASSERT(((vfc::TIsValidAngleDominant<UnitInfo1Type>::value) || (UnitInfo1Type::SIUnit == 0)));
    vfc::TBasicTypeConvert<typename UnitInfo1Type::angle_unit_type, vfc::CAngleType>::performConversion(f_val.value());
    return (vfc::TSIUnits<ValueType,
        typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
        RBInfoType, UserType,
        ConvertPolicyType>(vfc_intern_math_alias::tan_o(f_val.value())));
}

template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::tan(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value,
        "invalid value type used for tan");
    return vfc::intern::tan(f_val);
}

// sin function for si-unit
template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::intern::sin(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    // Only rb-unit or valid angle dominant unit allowed to detect accidental errors
    VFC_STATIC_ASSERT(((vfc::TIsValidAngleDominant<UnitInfo1Type>::value) || (UnitInfo1Type::SIUnit == 0)));
    vfc::TBasicTypeConvert<typename UnitInfo1Type::angle_unit_type, vfc::CAngleType>::performConversion(f_val.value());
    return (vfc::TSIUnits<ValueType,
        typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
        RBInfoType, UserType,
        ConvertPolicyType>(vfc_intern_math_alias::sin_o(f_val.value())));
}

template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::sin(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value,
        "invalid value type used for sin");
    return vfc::intern::sin(f_val);
}

// cos function for si-unit
template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::intern::cos(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    // Only rb-unit or valid angle dominant unit allowed to detect accidental errors
    VFC_STATIC_ASSERT(((vfc::TIsValidAngleDominant<UnitInfo1Type>::value) || (UnitInfo1Type::SIUnit == 0)));
    vfc::TBasicTypeConvert<typename UnitInfo1Type::angle_unit_type, vfc::CAngleType>::performConversion(f_val.value());
    return (vfc::TSIUnits<ValueType,
        typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
        RBInfoType, UserType,
        ConvertPolicyType>(vfc_intern_math_alias::cos_o(f_val.value())));
}

template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::cos(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value,
        "invalid value type used for cos");
    return vfc::intern::cos(f_val);
}

// atan function for si-unit
template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::intern::atan(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    // Only not angle dominant unit and unit with not positive power allowed to detect accidental errors
    VFC_STATIC_ASSERT(((UnitInfo1Type::AnglePowerVal == 0) && (vfc::TIsNegativePower<UnitInfo1Type>::value)));
    using l_arc_info_type = typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type;
    using l_arc_angle_type = typename l_arc_info_type::angle_unit_type;
    ValueType result = vfc_intern_math_alias::atan_o(f_val.value()); // atan always returnes radian

    // convert value from radian (CAngleType) to target angle type:
    vfc::TBasicTypeConvert<vfc::CAngleType, l_arc_angle_type>::performConversion(result);

    // now wrap the value into the SI type:
    return vfc::TSIUnits<ValueType, l_arc_info_type, RBInfoType, UserType, ConvertPolicyType>(result);
}

template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::atan(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value,
        "invalid value type used for atan");
    return vfc::intern::atan(f_val);
}

// atan2 function for two differtent si-unit-types
template<class ValueType,
    class UnitInfo1Type, class UnitInfo2Type,
    class RBInfo1Type, class RBInfo2Type,
    class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType,
    typename vfc::TSIUnitAtan2Promote<UnitInfo1Type, UnitInfo2Type>::unit_info_type,
    typename vfc::TSIUnitRBDivisionPromote<RBInfo1Type, RBInfo2Type>::unit_info_type,
    UserType, ConvertPolicyType>
    vfc::intern::atan2(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfo1Type, UserType, ConvertPolicyType> f_y_val,
        vfc::TSIUnits<ValueType, UnitInfo2Type, RBInfo2Type, UserType, ConvertPolicyType> f_x_val)
{
    // Only unit with not positive power allowed to detect accidental errors
    VFC_STATIC_ASSERT(UnitInfo1Type::AnglePowerVal == 0);
    using l_arc_info_type = typename vfc::TSIUnitAtan2Promote<UnitInfo1Type, UnitInfo2Type>::unit_info_type;
    using l_arc_angle_type = typename l_arc_info_type::angle_unit_type;
    using rb_res_type = typename vfc::TSIUnitRBDivisionPromote<RBInfo1Type, RBInfo2Type>::unit_info_type;
    vfc::TSIUnits<ValueType,
        l_arc_info_type,
        rb_res_type, UserType,
        ConvertPolicyType> l_res(vfc_intern_math_alias::atan2_o(f_y_val.value(), f_x_val.value()));
    vfc::TBasicTypeConvert<vfc::CAngleType, l_arc_angle_type>::performConversion(l_res.value());
    return l_res;
}

template<class ValueType,
    class UnitInfo1Type, class UnitInfo2Type,
    class RBInfo1Type, class RBInfo2Type,
    class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType,
    typename vfc::TSIUnitAtan2Promote<UnitInfo1Type, UnitInfo2Type>::unit_info_type,
    typename vfc::TSIUnitRBDivisionPromote<RBInfo1Type, RBInfo2Type>::unit_info_type,
    UserType, ConvertPolicyType>
    vfc::atan2(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfo1Type, UserType, ConvertPolicyType> f_y_val,
        vfc::TSIUnits<ValueType, UnitInfo2Type, RBInfo2Type, UserType, ConvertPolicyType> f_x_val)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value,
        "invalid value type used for atan2");
    return vfc::intern::atan2(f_y_val, f_x_val);
}

// asin function for si-unit
template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::intern::asin(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    validate_range(f_val.value(), static_cast<ValueType>(-1.0) , static_cast<ValueType>(1.0));

    // Only not angle dominant unit and unit with not positive power allowed to detect accidental errors
    VFC_STATIC_ASSERT(((UnitInfo1Type::AnglePowerVal == 0) && (vfc::TIsNegativePower<UnitInfo1Type>::value)));
    using l_arc_info_type = typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type;
    using l_arc_angle_type = typename l_arc_info_type::angle_unit_type;
    vfc::TSIUnits<ValueType,
        l_arc_info_type,
        RBInfoType, UserType,
        ConvertPolicyType> l_res(vfc_intern_math_alias::asin_o(f_val.value()));
    vfc::TBasicTypeConvert<vfc::CAngleType, l_arc_angle_type>::performConversion(l_res.value());
    return l_res;
}

template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::asin(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value,
        "invalid value type used for asin");
    return vfc::intern::asin(f_val);
}

// acos function for si-unit
template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::intern::acos(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    validate_range(f_val.value(), static_cast<ValueType>(-1.0) , static_cast<ValueType>(1.0));

    // Only not angle dominant unit and unit with not positive power allowed to detect accidental errors
    VFC_STATIC_ASSERT(((UnitInfo1Type::AnglePowerVal == 0) && (vfc::TIsNegativePower<UnitInfo1Type>::value)));
    using l_arc_info_type = typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type;
    using l_arc_angle_type = typename l_arc_info_type::angle_unit_type;
    vfc::TSIUnits<ValueType,
        l_arc_info_type,
        RBInfoType, UserType,
        ConvertPolicyType> l_res(vfc_intern_math_alias::acos_o(f_val.value()));
    vfc::TBasicTypeConvert<vfc::CAngleType, l_arc_angle_type>::performConversion(l_res.value());
    return l_res;
}

template<class ValueType, class UnitInfo1Type, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfo1Type>::unit_info_type,
    RBInfoType, UserType, ConvertPolicyType>
    vfc::acos(vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value,
        "invalid value type used for acos");
    return vfc::intern::acos(f_val);
}

// floor function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>
vfc::floor(vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    static_assert(TIsIntegral<ValueType>::value || TIsValidFloatingForFunction<ValueType>::value,
        "invalid value type used for floor");
    return (vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>(
        vfc_intern_math_alias::floor_o(f_val.value())));
}

// sqr function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSqrPromote<UnitInfoType>::unit_info_type,
    typename vfc::TSIUnitRBSqrPromote<RBInfoType>::unit_info_type, UserType, ConvertPolicyType>
    vfc::sqr(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_val)
{

    return (vfc::TSIUnits<ValueType,
        typename vfc::TSIUnitSqrPromote<UnitInfoType>::unit_info_type,
        typename vfc::TSIUnitRBSqrPromote<RBInfoType>::unit_info_type, UserType, ConvertPolicyType>(
            vfc::sqr(f_val.value())));
}

// sqrt function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSqrtPromote<UnitInfoType>::unit_info_type,
    typename vfc::TSIUnitRBSqrtPromote<RBInfoType>::unit_info_type, UserType, ConvertPolicyType>
    vfc::sqrt(vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    static_assert((UnitInfoType::LengthPowerVal % 2) == 0,"Cannot compute square root of length unit with odd exponent.");
    static_assert((UnitInfoType::MassPowerVal % 2) == 0,"Cannot compute square root of mass unit with odd exponent.");
    static_assert((UnitInfoType::TimePowerVal % 2) == 0,"Cannot compute square root of time unit with odd exponent.");
    static_assert((UnitInfoType::CurrentPowerVal % 2) == 0,"Cannot compute square root of current unit with odd exponent.");
    static_assert((UnitInfoType::TemperaturePowerVal % 2) == 0,"Cannot compute square root of temperature unit with odd exponent.");
    static_assert((UnitInfoType::AmountOfSubstancePowerVal % 2) == 0,"Cannot compute square root of AmountOfSubstance unit with odd exponent.");
    static_assert((UnitInfoType::LuminousIntensityPowerVal % 2) == 0,"Cannot compute square root of LuminousIntensity unit with odd exponent.");
    static_assert((UnitInfoType::AnglePowerVal % 2) == 0,"Cannot compute square root of angle unit with odd exponent.");

    static_assert((RBInfoType::PixelPowerVal % 2) == 0,"Cannot compute square root of pixel unit with odd exponent.");
    static_assert((RBInfoType::PercentagePowerVal % 2) == 0,"Cannot compute square root of percentage unit with odd exponent.");

    return (vfc::TSIUnits<ValueType,
        typename vfc::TSIUnitSqrtPromote<UnitInfoType>::unit_info_type,
        typename vfc::TSIUnitRBSqrtPromote<RBInfoType>::unit_info_type, UserType, ConvertPolicyType>(
            vfc::sqrt(f_val.value())));
}

// abs function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>
vfc::abs(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val)
{
    return (vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>(
        vfc::abs(f_val.value())));
}

// abs_ref function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType>
inline
const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>
vfc::abs_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_val_r)
{
    return vfc::abs(f_val_r);
}


// isNAN function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
bool vfc::isNAN(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_nanValue)
{
    const ValueType l_nanValue = f_nanValue.value();
    return vfc::isNAN(l_nanValue);
}

// isNAN_ref function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::isNAN_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_nanValue_r)
{
    return vfc::isNAN(f_nanValue_r);
}


// isINF function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
bool vfc::isINF(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_infValue)
{
    VFC_STATIC_ASSERT(1 == vfc::TIsFloating<ValueType>::value); // Only float are supported
    const ValueType l_infValue = f_infValue.value();
    return vfc::isINF(l_infValue);
}

// isINF_ref function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::isINF_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_infValue_r)
{
    return vfc::isINF(f_infValue_r);
}


// isZero function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::isZero(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_zeroValue)
{
    const ValueType l_zeroValue = f_zeroValue.value();
    return vfc::isZero(l_zeroValue);
}

// isZero_ref function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::isZero_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_zeroValue_r)
{
    return vfc::isZero(f_zeroValue_r);
}


// notZero function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::notZero(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_notzeroValue)
{
    const ValueType l_notzeroValue = f_notzeroValue.value();
    return vfc::notZero(l_notzeroValue);
}

// notZero function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::notZero_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_notzeroValue_r)
{
    return vfc::notZero(f_notzeroValue_r);
}


// ispositive function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::isPositive(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_positiveValue)
{
    const ValueType l_positiveValue = f_positiveValue.value();
    return vfc::isPositive(l_positiveValue);
}

// ispositive function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::isPositive_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_positiveValue_r)
{
    return vfc::isPositive(f_positiveValue_r);
}

// notPositive function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::notPositive(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_notpositiveValue)
{
    const ValueType l_notpositiveValue = f_notpositiveValue.value();
    return vfc::notPositive(l_notpositiveValue);
}

// notPositive_ref function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::notPositive_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_notpositiveValue_r)
{
    return vfc::notPositive(f_notpositiveValue_r);
}


// isNegative function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::isNegative(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_negativeValue)
{
    const ValueType l_negativeValue = f_negativeValue.value();
    return vfc::isNegative(l_negativeValue);
}

// isNegative_ref function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::isNegative_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_negativeValue_r)
{
    return vfc::isNegative(f_negativeValue_r);
}


// notNegative function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::notNegative(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_notnegativeValue)
{
    const ValueType l_notnegativeValue = f_notnegativeValue.value();
    return vfc::notNegative(l_notnegativeValue);
}

// notNegative_ref function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::notNegative_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_notnegativeValue_r)
{
    return vfc::notNegative(f_notnegativeValue_r);
}


// isEqual function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
bool vfc::isEqual(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueA,
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueB)
{
    const ValueType l_valueA = f_testValueA.value();
    const ValueType l_valueB = f_testValueB.value();
    return vfc::isEqual(l_valueA, l_valueB);
}

// isEqual_ref function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::isEqual_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueA_r,
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueB_r)
{
    return vfc::isEqual(f_testValueA_r, f_testValueB_r);
}


// isEqual function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
bool vfc::isEqual(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueA,
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueB,
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testEpsilonValue)
{
    const ValueType l_valueA = f_testValueA.value();
    const ValueType l_valueB = f_testValueB.value();
    const ValueType l_epilisonValue = f_testEpsilonValue.value();
    return vfc::isEqual(l_valueA, l_valueB, l_epilisonValue);
}

// isEqual_ref function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::isEqual_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueA_r,
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueB_r,
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testEpsilonValue_r)
{
    return vfc::isEqual(f_testValueA_r, f_testValueB_r, f_testEpsilonValue_r);
}


// notEqual function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
bool vfc::notEqual(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueA,
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueB)
{
    const ValueType l_valueA = f_testValueA.value();
    const ValueType l_valueB = f_testValueB.value();
    return vfc::notEqual(l_valueA, l_valueB);
}

// notEqual_ref function for si-unit
template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
    template<class, class, class> class ConvertPolicyType >
inline
bool vfc::notEqual_ref(const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueA_r,
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueB_r)
{
    return vfc::notEqual(f_testValueA_r, f_testValueB_r);
}

//Specialization of numeric_limits
namespace std
{
    //=============================================================================
    //  numeric_limits<>
    //-----------------------------------------------------------------------------
    /// @brief Specialization of std:numeric_limits for siunit types,
    /// to provide the properties of the used arithmetic types.
    /// @param ValueType            Defines the DataType
    /// @param UnitInfoType         Defines the type of SIUnit
    /// @param RBInfoType           New Bosch specific Info type
    /// @param UserType             Defines a specific UserType SIUnit
    /// @ingroup                    vfc_core
    //=============================================================================
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType,
        template<class, class, class> class ConvertPolicyType>
    class numeric_limits<vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> > : public numeric_limits<ValueType> {

        using SIUnit_t = vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>;
    public:

#ifndef VFC_COMPILER_VISUALC
        // will produce compiler warning C4516
        VFC_STATIC_ASSERT((numeric_limits<ValueType>::is_specialized));
#endif
        static constexpr SIUnit_t min() VFC_NOEXCEPT { return SIUnit_t(vfc::numeric_limits<ValueType>::min()); }
        static constexpr SIUnit_t max() VFC_NOEXCEPT { return SIUnit_t(vfc::numeric_limits<ValueType>::max()); }
        static constexpr SIUnit_t lowest() VFC_NOEXCEPT { return SIUnit_t(vfc::numeric_limits<ValueType>::lowest()); }
        static constexpr SIUnit_t epsilon() VFC_NOEXCEPT { return SIUnit_t(vfc::numeric_limits<ValueType>::epsilon()); }
        static constexpr SIUnit_t round_error() VFC_NOEXCEPT { return SIUnit_t(vfc::numeric_limits<ValueType>::round_error()); }
        static constexpr SIUnit_t infinity() VFC_NOEXCEPT { return SIUnit_t(vfc::numeric_limits<ValueType>::infinity()); }
        static constexpr SIUnit_t quiet_NaN() VFC_NOEXCEPT { return SIUnit_t(vfc::numeric_limits<ValueType>::quiet_NaN()); }
        static constexpr SIUnit_t signaling_NaN() VFC_NOEXCEPT { return SIUnit_t(vfc::numeric_limits<ValueType>::signaling_NaN()); }
    };
}// closed namespace std

#endif //SIUNITS_INL_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_siunits.inl  $
//  Revision 1.5 2014/09/24 14:20:32MESZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - vfc_siunits: correct the Degree/Radian handling (mantis0004533)
//  Revision 1.4 2012/12/18 08:27:31MEZ Jaeger Thomas (CC-DA/EPV2) (JAT2HI)
//  - Replace tabs by 4 spaces (mantis 4199)
//  Revision 1.3 2011/04/14 13:43:03MESZ Vanitha Nagarajan (RBEI/ESB3) (NVA1COB)
//  - Functional - -Mantis3670 -- Additional functions for SI-units
//  Revision 1.2 2010/09/22 13:30:15IST Jaeger Thomas (CC/EPV2) (JAT2HI)
//  - Siunits fail with the cw85 compiler (mantis3389)
//  Revision 1.1 2010/08/11 17:57:07MESZ Jaeger Thomas (CC/EPV2) (JAT2HI)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs2/appl_sw/versatile/pc_ivs2_vfc/devl/include/vfc/core/core.pj
//  Revision 1.14 2010/07/14 09:33:10MESZ Gaurav Jain (RBEI/ESB2) (gaj2kor)
//  -Addidtion of atan function. (mantis 0003347)
//  Revision 1.13 2010/07/12 12:35:28CEST Pavithra K T (RBEI/ESB2) (pkt1kor)
//  - Global functions put into vfc namespace.(mantis : 0003348)
//  Revision 1.12 2010/06/14 17:02:27IST Gaurav Jain (RBEI/ESB2) (gaj2kor)
//  - Inclusion of TypePromotion for sqr and sqrt functions. (mantis : 0003341)
//  Revision 1.10 2010/06/02 13:34:07CEST Gaurav Jain (RBEI/EAS3) (gaj2kor)
//  -Introduction of RB Types as new template parameter. (Mantis :0003259)
//  Revision 1.9 2010/03/11 10:53:11GMT+05:30 Gaurav Jain (RBEI/EAC1) (gaj2kor)
//  -Inclusion of new SIUnits UserType (like "pixel", "coord system").
//  Revision 1.8 2008/12/11 17:01:14GMT+05:30 Dilip Krishna (RBEI/EAS6) (dkn2kor)
//  - major redesign to accomodate the conversion between different types
//  Revision 1.7 2008/10/09 17:12:02IST Jaeger Thomas (CC-DA/ESV1) (JAT2HI)
//  - updates
//  Revision 1.6 2008/09/17 07:48:35CEST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  -add support for electric current (A) (mantis:- 2328)
//  -add support for Candela (mantis:- 2340)
//  Revision 1.5 2008/08/20 18:26:38IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  SiUnit new Design implementation
//  - Implicit conversion etc.
//  Revision 1.4 2008/06/11 19:56:18IST Venkatesh Somanahalli (RBEI/EAE6) (ves3kor)
//  copy ctor and assignment operator has been removed and UserType has been added in operator&
//  Revision 1.3 2008/06/03 18:44:18IST Venkatesh Somanahalli (RBEI/EAE6) (ves3kor)
//  -Default value "0" for all the ValueTypes has been used.
//  -The ValueType2 has been removed for POD operations.
//  -Use of std 'int' been replaced with vfc::int32_t types.
//  -All the implementation part is  done in this file.
//  Revision 1.2 2008/05/09 17:42:52IST Venkatesh Somanahalli (RBEI/EAE6) (ves3kor)
//  added the free operator * and operator /
//  Revision 1.1 2008/04/28 17:24:19IST Venkatesh Somanahalli (RBEI/EAE6) (ves3kor)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/proposals/vfc_siunits/vfc_siunits.pj
//  Revision 1.2 2008/03/19 18:45:42IST Dilip Krishna (RBEI/EAE6) (dkn2kor)
//  - implemented missing operators, added generic type capability to siunits
//  Revision 1.1 2008/03/07 19:56:31IST Dilip Krishna (RBEI/EAE6) (dkn2kor)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/private_workspace/jat2hi/test/appl_sw/versatile/pc_ivs2_siunits/devl/include/siunits/siunits_user_include.pj
//=============================================================================
