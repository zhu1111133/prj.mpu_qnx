/// @copyright (C) 2008-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief
/// @author jat2hi
/// @swcomponent vfc

#ifndef SIUNITS_HPP_INCLUDED
#define SIUNITS_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"           // vfc::int32_t
#include "vfc/core/vfc_metaprog.hpp"        // TIf
#include "vfc/core/vfc_type_traits.hpp"     // TIsFundamental
#include "vfc/core/vfc_math.hpp"            // vfc::divide
#include "vfc/core/vfc_trig.hpp"            // validate_range
#include "vfc/core/vfc_siunits_helper.hpp"  // For UnitInfoType & conversions
#include "vfc/core/vfc_util.hpp"            // for vfc::ignoreReturn

namespace vfc
{   // open namespace vfc



    //=============================================================================
    /// @class TSIUnits
    /// @brief The TSIUnits class is a generic template class that can be used to create
    /// many siunit types with a desired datatype
    ///
    /// @tparam ValueType            Defines the DataType
    /// @tparam UnitInfoType         Defines the type of SIUnit
    /// @tparam RBInfoType           New Bosch specific Info type
    /// @tparam UserType             Defines a specific UserType SIUnit
    /// @tparam ConvertPolicyType    Defines the convert policy type
    /// @author                     dkn2kor
    /// @ingroup                    vfc_core
    //=============================================================================
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,     // new Bosch specific Info type
        class UserType = vfc::CDefaultType,
        template<class, class, class> class ConvertPolicyType = vfc::TConvert>
    class TSIUnits
    {

    public:
        // typedefs
        using value_type = ValueType;
        using user_type = UserType;
        using self_type = TSIUnits<ValueType, UnitInfoType, RBInfoType,  UserType, ConvertPolicyType>;
        using unit_type = UnitInfoType;
        using rbunit_type = RBInfoType;
        using convert_type = ConvertPolicyType<UnitInfoType, UnitInfoType, ValueType>;

        using sqrt_promoted_type = TSIUnits<ValueType, typename vfc::TSIUnitSqrtPromote<UnitInfoType>::unit_info_type,
                                                       typename vfc::TSIUnitRBSqrtPromote<RBInfoType>::unit_info_type,  UserType, ConvertPolicyType>;

        using sqr_promoted_type = TSIUnits<ValueType, typename vfc::TSIUnitSqrPromote<UnitInfoType>::unit_info_type,
                                                      typename vfc::TSIUnitRBSqrPromote<RBInfoType>::unit_info_type,  UserType, ConvertPolicyType>  ;

        using trig_promoted_type = TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfoType>::unit_info_type, RBInfoType,  UserType, ConvertPolicyType>;



        //---------------------------------------------------------------------
        /// Default constructor
        /// Calls default constructor of ValueType.
        /// If no initialization is intended use the constructor with
        /// uninitialized_tag.
        /// @dspec{1526}     The SW component "vfc" shall construct a new siunit instance
        ///                  where the value is default-initialized.
        /// @dsphinx{TSIUnits - default constructor, FUNC_SW_VFC_SI_UNITS_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @author     dkn2kor
        //---------------------------------------------------------------------
        TSIUnits() : m_value{}
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for SIUnit default constructor");
        }

        //---------------------------------------------------------------------
        /// Non-initializing constructor
        /// @dspec{1527}     The SW component "vfc" shall construct a new siunit instance
        ///                  where the value is not initialized
        /// @dsphinx{TSIUnits - non-initializing constructor, FUNC_SW_VFC_SI_UNITS_NON_INITIALIZING_CONSTRUCTOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @author     hrp2lr
        //---------------------------------------------------------------------
        // qacpp-4206-R1: Member object 'm_value' is not initialized by constructor.
        explicit TSIUnits(uninitialized_tag)// PRQA S 4206 # R1
        // intentionally no m_value initialization
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for SIUnit non-initializing constructor");
        }

        //---------------------------------------------------------------------
        /// Explicit    Constructs with the specified value
        /// @dspec{1528}     The SW component "vfc" shall construct a new siunit instance
        ///                  with the given value.
        /// @dsphinx{TSIUnits - default constructor, FUNC_SW_VFC_SI_UNITS_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param  f_value_r   Data to be stored
        /// @author     ves3kor
        //---------------------------------------------------------------------
        explicit constexpr TSIUnits(const ValueType& f_value_r) : m_value(f_value_r) // PRQA S 2446 # Tool issue, see CDF-1530
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for SIUnit ValueType constructor");
        }

        /// @brief Request default copy constructor for non type-changing copies.
        TSIUnits(const TSIUnits& f_value_r) = default;

        //---------------------------------------------------------------------
        /// Explicit    Constructs with the SIUnits type
        /// @dspec{1952}     The SW component "vfc" shall construct a new siunit instance
        ///                  with a value that is converted from a compatible siunit instance.
        /// @dsphinx{TSIUnits - constructor with other unit info type, FUNC_SW_VFC_SI_UNITS_CONSTRUCTOR_WITH_OTHER_SI_UNIT, closed, REQ_SW_VFC_SI_UNITS}
        /// @tparam OtherUnitInfoType defines the other type of SIUnit
        /// @param  f_value_r   Data to be stored
        /// @author     ves3kor
        //---------------------------------------------------------------------
        // qacpp-2203-R1: Implicit conversion intended.
        template<class OtherUnitInfoType>
        TSIUnits(const vfc::TSIUnits<ValueType, // PRQA S 2203 # R1
            OtherUnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_value_r) :
            m_value{f_value_r.value()}
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for SIUnit UnitInfoType converting copy constructor");
            TSICompatibleCheck<UnitInfoType, OtherUnitInfoType>::check();

            ConvertPolicyType<OtherUnitInfoType, UnitInfoType,
                typename vfc::TIf<(vfc::TIsFloating<ValueType>::value==1),
                    CFloatingType, CIntegralType>::type>::performValueConversion(m_value);
        }

        //---------------------------------------------------------------------
        /// Explicit    Constructs with the SIUnits type
        /// @dspecref{1952}
        /// @dsphinx{TSIUnits - constructor with other RB Info Type, FUNC_SW_VFC_SI_UNITS_CONSTRUCTOR_WITH_OTHER_RB_UNIT, closed, REQ_SW_VFC_SI_UNITS}
        /// @tparam OtherRBInfoType defines the other type of RBUnit
        /// @param  f_value_r   Data to be stored
        /// @author     ves3kor
        //---------------------------------------------------------------------
        // qacpp-2203-R1: Implicit conversion intended.
        template<class OtherRBInfoType>
        TSIUnits(const vfc::TSIUnits<ValueType, // PRQA S 2203 # R1
            UnitInfoType, OtherRBInfoType, UserType, ConvertPolicyType>& f_value_r) :
            m_value{f_value_r.value()}
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for SIUnit RBInfoType converting copy constructor");
            static_assert((OtherRBInfoType::PixelPrefixVal == RBInfoType::PixelPrefixVal) || 
                ((OtherRBInfoType::PixelPowerVal == 0) && (RBInfoType::PixelPowerVal == 0)), "PixelPrefixVal conversion not supported");
            static_assert((OtherRBInfoType::PercentagePrefixVal == RBInfoType::PercentagePrefixVal) ||
                ((OtherRBInfoType::PercentagePowerVal == 0) && (RBInfoType::PercentagePowerVal == 0)), "PercentagePrefixVal conversion not supported");
            TRBConvert<OtherRBInfoType, RBInfoType,
                typename vfc::TIf<(vfc::TIsFloating<ValueType>::value==1),
                    CFloatingType, CIntegralType>::type>::performValueConversion(m_value);
        }

        /// @brief Request default destructor.
        ~TSIUnits() = default;

        //---------------------------------------------------------------------
        /// Returns the contained value
        /// @dspec{1290}     The SW component "vfc" shall return a scalar value of a
        ///                  given siunit value.
        /// @dsphinx{TSIUnits - value(), FUNC_SW_VFC_SI_UNITS_VALUE, closed, REQ_SW_VFC_SI_UNITS}
        /// @return     returns value of data type
        /// @author     ves3kor
        //---------------------------------------------------------------------
        constexpr
        ValueType value() const // PRQA S 2446 # Tool issue, see CDF-1530
        {
            return m_value;
        }

        //---------------------------------------------------------------------
        /// Returns the reference of the contained value
        /// @dspecref{1290}
        /// @return     returns reference of the value
        /// @author     ves3kor
        //---------------------------------------------------------------------
        ValueType& value() // PRQA S 2446 # Tool issue, see CDF-1530
        {
            return m_value; // PRQA S 4024 # Technical debt L2 id=00c13193243c28234efc-05da233a2e6eb15e
        }


        //---------------------------------------------------------------------
        /// Negation operator
        /// @dspec{1600}     The SW component "vfc" shall negate a given siunit value and
        ///                  return the negated value.
        /// @dsphinx{TSIUnits - unary negation operator, FUNC_SW_VFC_SI_UNITS_UNARY_NEGATION_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @return returns subtracted TSIUnits
        /// @author    ves3kor
        //---------------------------------------------------------------------
        TSIUnits operator -() const
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for TSIUnits::operator-");
            const self_type result(-(this->m_value));
            return result;
        }

        //---------------------------------------------------------------------
        /// Decrement operator
        /// @dspec{1286}     The SW component "vfc" shall decrement a given siunit value by one.
        /// @dsphinx{TSIUnits - prefix decrement operator, FUNC_SW_VFC_SI_UNITS_PREFIX_DECREMENT_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @return returns reference to decremented TSIUnits
        /// @author    ves3kor
        //---------------------------------------------------------------------
        TSIUnits& operator --()
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for prefix TSIUnits::operator--");
            --m_value;
            return *this;
        }

        //---------------------------------------------------------------------
        /// Post decrement operator
        /// @dspecref{1286}
        /// @dsphinx{TSIUnits - postfix decrement operator, FUNC_SW_VFC_SI_UNITS_POSTFIX_DECREMENT_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @return returns decremented TSIUnits
        /// @author    ves3kor
        //---------------------------------------------------------------------
        TSIUnits operator --(int)
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for postfix TSIUnits::operator--");
            const self_type result(*this);
            vfc::ignoreReturn(--(*this));   // Dubious QACPP-3804 // PRQA S 3362 # Technical debt L2 id=00c1e3e56d20d84e4e22-5ea68fdb2ec5c479
            return result;
        }

        //---------------------------------------------------------------------
        /// Increment operator
        /// @dspec{1287}     The SW component "vfc" shall increment a given siunit value by one.
        /// @dsphinx{TSIUnits - prefix increment operator, FUNC_SW_VFC_SI_UNITS_PREFIX_INCREMENT_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @return returns reference to incremented TSIUnits
        /// @return    returns result of siunit_type types.
        /// @author    ves3kor
        //---------------------------------------------------------------------
        TSIUnits& operator ++()
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for prefix TSIUnits::operator++");
            ++m_value;
            return *this;
        }


        //---------------------------------------------------------------------
        /// Post increment operator
        /// @dspecref{1287}
        /// @dsphinx{TSIUnits - postfix increment operator, FUNC_SW_VFC_SI_UNITS_POSTFIX_INCREMENT_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @return returns incremented TSIUnits
        /// @return    returns result of siunit_type types.
        /// @author    ves3kor
        //---------------------------------------------------------------------
        TSIUnits operator ++(int)
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for postfix TSIUnits::operator++");
            const self_type result(*this);
            vfc::ignoreReturn(++(*this));   // Dubious QACPP-3804 // PRQA S 3360 # Technical debt L2 id=00c1388ad59cf42a4225-2e998f52601036a0
            return result;
        }
        //---------------------------------------------------------------------
        /// Comparison Operator
        /// @dspec{1285}     The SW component "vfc" shall compare two given values and check
        ///                  if the first given value is smaller than, smaller or equal than,
        ///                  equal to, not equal to, larger than, or larger or equal than the
        ///                  other given value an return the boolean value "true" if the comparision
        ///                  was true, otherwise it shall return the boolean value "false".
        /// @dsphinx{TSIUnits - equality operator: equal to, FUNC_SW_VFC_SI_UNITS_EQUAL_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param     f_rhs_r  data to be compared
        /// @return    returns if the data contained within is equal to that of f_rhs_r
        /// @author    ves3kor
        //---------------------------------------------------------------------
        bool operator ==(const TSIUnits& f_rhs_r) const // PRQA S 2066 # Technical debt L4 id=00c191871b0ea11648f6-b814762beb549364
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for TSIUnits::operator==");
            return (this->m_value == f_rhs_r.m_value); // Warning qacpp-3270 - if warning is triggered here consider using function isEqual // PRQA S 3270 # Technical debt L2 id=0127b877fc28826344ea-2d6497d0961ecad7
        }


        //---------------------------------------------------------------------
        /// Is not equal to comparison Operator
        /// @dspecref{1285}
        /// @dsphinx{TSIUnits - equality operator: not equal to, FUNC_SW_VFC_SI_UNITS_NOT_EQUAL_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param     f_rhs_r  data to be compared
        /// @return    returns if the data contained within is unequal to that of f_rhs_r
        /// @author    ves3kor
        //---------------------------------------------------------------------
        bool operator !=(const TSIUnits& f_rhs_r) const // PRQA S 2066 # Technical debt L4 id=00c1a1996bb6ceee4222-1e20d9ad2c1f4b90
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for TSIUnits::operator!=");
            return (!((*this) == f_rhs_r));
        }


        //---------------------------------------------------------------------
        /// Less than Operator
        /// @dspecref{1285}
        /// @dsphinx{TSIUnits - less than operator, FUNC_SW_VFC_SI_UNITS_LESS_THAN_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param     f_rhs_r  data to be compared
        /// @return    returns if the data contained within is less than that of f_rhs_r
        /// @author    ves3kor
        //---------------------------------------------------------------------
        bool operator <(const TSIUnits& f_rhs_r) const // PRQA S 2066 # Technical debt L4 id=00c1474271be8a664335-0c17375cb08859af
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for TSIUnits::operator<TSIUnits::operator>");
            return (this->m_value < f_rhs_r.m_value);
        }


        //---------------------------------------------------------------------
        /// Greater than Operator
        /// @dspecref{1285}
        /// @dsphinx{TSIUnits - greater than operator, FUNC_SW_VFC_SI_UNITS_GREATER_THAN_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param     f_rhs_r  data to be compared
        /// @return    returns if the data contained within is greater than that of f_rhs_r
        /// @author    ves3kor
        //---------------------------------------------------------------------
        bool operator >(const TSIUnits& f_rhs_r) const // PRQA S 2066 # Technical debt L4 id=00c1db83e419171a448a-105759b2b11082d2
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for TSIUnits::operator>");
            return (f_rhs_r < (*this));
        }

        //---------------------------------------------------------------------
        /// Lesser than Or Equal to Operator
        /// @dspecref{1285}
        /// @dsphinx{TSIUnits - less than or equal to operator, FUNC_SW_VFC_SI_UNITS_LESS_EQUAL_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @note Implemented expression negates, comparison correct.
        /// @param     f_rhs_r  data to be comapared
        /// @return    returns if the data contained within is less than or equal to that of f_rhs_r
        /// @author    ves3kor
        //---------------------------------------------------------------------
        bool operator <=(const TSIUnits& f_rhs_r) const // PRQA S 2066 # Technical debt L4 id=00c1efc9ddebea764e86-f74acde8eb9ab1d8
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for TSIUnits::operator<=");
            return (!(f_rhs_r < (*this)));
        }

        //---------------------------------------------------------------------
        /// Greater than Or Equal to Operator
        /// @dspecref{1285}
        /// @dsphinx{TSIUnits - greater than or equal to operator, FUNC_SW_VFC_SI_UNITS_GREATER_EQUAL_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @note Implemented expression negates, comparison correct.
        /// @param     f_rhs_r  data to be compared
        /// @return    returns if the data contained within is greater than or equal to that of f_rhs_r
        /// @author    ves3kor
        //---------------------------------------------------------------------
        bool operator >=(const TSIUnits& f_rhs_r) const // PRQA S 2066 # Technical debt L4 id=00c1dce889811d9b4d79-1d23602cea05cbaf
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for TSIUnits::operator>=");
            return (!((*this) < f_rhs_r));
        }

        //---------------------------------------------------------------------
        /// Addition Assignment Operator
        /// @dspec{1965}     The SW component "vfc" shall add the first given siunit value
        ///                  to the second given siunit value and store the resulting value
        ///                  in the first given siunit.
        /// @dsphinx{TSIUnits - addition assignment operator, FUNC_SW_VFC_SI_UNITS_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param     f_rhs_r  data to be added
        /// @return    returns reference to added this
        /// @author    ves3kor
        //---------------------------------------------------------------------
        template<class OtherUnitInfoType>
        TSIUnits& operator +=( // PRQA S 2637 # Technical debt L4 id=00c1e95c893c78f44f2c-e866981d9d360294
                const TSIUnits<ValueType, OtherUnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_rhs_r)
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for SIUnit");
            // Operation allowed only with the same power of the types
            TSICompatibleCheck<UnitInfoType, OtherUnitInfoType>::check();

            ValueType value = f_rhs_r.value();
            ConvertPolicyType<OtherUnitInfoType, UnitInfoType,
                typename vfc::TIf<(vfc::TIsIntegral<ValueType>::value==1),
                    CIntegralType, CFloatingType>::type>::performValueConversion(value);

            m_value += value;
            return (*this);
        }


        //---------------------------------------------------------------------
        /// Subtraction Assignment Operator
        /// @dspec{1966}     The SW component "vfc" shall subtract the second given siunit
        ///                  value from the first given siunit value and store the resulting
        ///                  difference value in the first given siunit value.
        /// @dsphinx{TSIUnits - subtraction assignment operator, FUNC_SW_VFC_SI_UNITS_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param     f_rhs_r  data to be subtracted
        /// @return    returns reference to subtracted this
        /// @author    ves3kor
        //---------------------------------------------------------------------
        template<class OtherUnitInfoType>
        TSIUnits& operator -=( // PRQA S 2637 # Technical debt L4 id=00c112d38b0e22824b9c-0870d64cd8ae8918
                const TSIUnits<ValueType, OtherUnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_rhs_r)
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "invalid arithmetic type used for TSIUnits::operator-=");
            // Operation allowed only with the same power of the types
            TSICompatibleCheck<UnitInfoType, OtherUnitInfoType>::check();

            ValueType value = f_rhs_r.value();
            ConvertPolicyType<OtherUnitInfoType, UnitInfoType,
                typename vfc::TIf<(vfc::TIsFloating<ValueType>::value==1),
                    CFloatingType, CIntegralType>::type>::performValueConversion(value);

            m_value -= value;
            return (*this);
        }

        //---------------------------------------------------------------------
        /// Multiplication Assignment Operator
        /// @dspec{1967}     The SW component "vfc" shall multiply the first given siunit
        ///                  value with a second given siunit value that represents a dimensionless
        ///                  value or a scalar value and store the resulting value in the first
        ///                  given siunit value.
        /// @dsphinx{TSIUnits - multiplication assignment operator, FUNC_SW_VFC_SI_UNITS_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param     f_rhs_r  data to be multiplied
        /// @return    returns reference to multiplied this
        /// @author    ves3kor
        //---------------------------------------------------------------------
        TSIUnits& operator *=(const value_type& f_rhs_r) // PRQA S 2446 # Tool issue, see CDF-1530
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "Invalid arithmetic type used for TSIUnits::operator*= (ValueType)");
            m_value *= f_rhs_r;
            return (*this);
        }

        //---------------------------------------------------------------------
        /// Multiplication Assignment Operator with other RBInfoType and other UnitInfoType TSIUnits as RHS.
        /// @dspecref{1967}
        /// @dsphinx{TSIUnits - template multiplication assignment operator, FUNC_SW_VFC_SI_UNITS_TEMPLATE_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param     f_rhs_r  data to be multiplied
        /// @return    returns reference to multiplied this
        /// @author    lai2lr
        //---------------------------------------------------------------------
        template<class OtherUnitInfoType, class OtherRBInfoType>
        TSIUnits& operator *=( // PRQA S 2637 # Technical debt L4 id=00c10cfed31d99564370-3a0d9c438ab1e358
            const TSIUnits<ValueType, OtherUnitInfoType, OtherRBInfoType, UserType, ConvertPolicyType>& f_rhs_r)
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "Invalid arithmetic type used for TSIUnits::operator*= (OtherUnitInfoType, OtherRBInfoType)");
            //Static assert for OtherUnitInfoType is a Nil type
            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::LengthPrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::LengthPowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::MassPrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::MassPowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::TimePrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::TimePowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::CurrentPrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::CurrentPowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::TemperaturePrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::TemperaturePowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::AmountOfSubstancePrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::AmountOfSubstancePowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::LuminousIntensityPrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::LuminousIntensityPowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::AnglePrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::AnglePowerVal == 0);

            //Static assert for OtherRBInfoType is a Nil type
            VFC_STATIC_ASSERT(intern::isSameVal(OtherRBInfoType::PixelPrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherRBInfoType::PixelPowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherRBInfoType::PercentagePrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherRBInfoType::PercentagePowerVal == 0);

            this->operator *=(f_rhs_r.value());
            return (*this);
        }


        //---------------------------------------------------------------------
        /// Division Assignment Operator
        /// @dspec{1298}     The SW component "vfc" shall divide two given siunits and return
        ///                  their quotient value.
        /// @dsphinx{TSIUnits - division assignment operator, FUNC_SW_VFC_SI_UNITS_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param     f_rhs_r  divisor data
        /// @return    returns reference to divided this
        /// @author    ves3kor
        //---------------------------------------------------------------------
        TSIUnits& operator /=(const value_type& f_rhs_r) // PRQA S 2446 # Tool issue, see CDF-1530
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "Invalid arithmetic type used for TSIUnits::operator/= (ValueType)");
            m_value /= f_rhs_r;
            return (*this);
        }

        //---------------------------------------------------------------------
        /// Division Assignment Operator with other RBInfoType and other UnitInfoType TSIUnits as RHS.
        /// @dspecref{1298}
        /// @dsphinx{TSIUnits - template division assignment operator, FUNC_SW_VFC_SI_UNITS_TEMPLATE_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param     f_rhs_r  divisor data
        /// @return    returns reference to divided this
        /// @author    gaj2kor
        //---------------------------------------------------------------------
        template<class OtherUnitInfoType, class OtherRBInfoType>
        TSIUnits& operator /=(
                const TSIUnits<ValueType, OtherUnitInfoType, OtherRBInfoType, UserType, ConvertPolicyType>& f_rhs_r)
        {
            static_assert(TIsValidArithmetic<ValueType>::value,
                "Invalid arithmetic type used for TSIUnits::operator/= (OtherUnitInfoType, OtherRBInfoType)");
            //Static assert for OtherUnitInfoType is a Nil type
            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::LengthPrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::LengthPowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::MassPrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::MassPowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::TimePrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::TimePowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::CurrentPrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::CurrentPowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::TemperaturePrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::TemperaturePowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::AmountOfSubstancePrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::AmountOfSubstancePowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::LuminousIntensityPrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::LuminousIntensityPowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherUnitInfoType::AnglePrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherUnitInfoType::AnglePowerVal == 0);

            //Static assert for OtherRBInfoType is a Nil type
            VFC_STATIC_ASSERT(intern::isSameVal(OtherRBInfoType::PixelPrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherRBInfoType::PixelPowerVal == 0);

            VFC_STATIC_ASSERT(intern::isSameVal(OtherRBInfoType::PercentagePrefixVal, vfc::BaseUnit));
            VFC_STATIC_ASSERT(OtherRBInfoType::PercentagePowerVal == 0);

            this->operator /=(f_rhs_r.value());
            return (*this);
        }

        //---------------------------------------------------------------------
        /// Modulo Assignment Operator
        /// @dspec{1967}     The SW component "vfc" shall divide the first given siunit
        ///                  value by the second given siunit value and store the operation's
        ///                  remainder value in the first given siunit value.
        /// @dsphinx{TSIUnits - modulus assignment operator, FUNC_SW_VFC_SI_UNITS_MODULUS_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
        /// @param     f_rhs_r modulo divisor data on rhs
        /// @return    returns reference to executed modulo operation on this
        /// @author    ves3kor
        //---------------------------------------------------------------------
        template<class OtherUnitInfoType>
        TSIUnits& operator %=(
                const TSIUnits<ValueType, OtherUnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_rhs_r)
        {
            TSICompatibleCheck<UnitInfoType, OtherUnitInfoType>::check();

            // only Integers are accepted
            VFC_STATIC_ASSERT((TIsFloating<ValueType>::value==0));

            this->m_value %= f_rhs_r.value();
            return (*this);
        }


    private:
        value_type  m_value; ///< Member variable used store the data value // PRQA S 2446 # Tool issue, see CDF-1530
    };

    //-----------------------------------------------------------------------------
    /// TSIUnits + operator @sa TSIUnits
    /// computes the sum of the two operands.
    /// @dspec{1284}     The SW component "vfc" shall add two given siunit values and
    ///                  return the resulting siunit value.
    /// @dsphinx{TSIUnits - addition operator, FUNC_SW_VFC_SI_UNITS_ADDITION_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
    /// @param f_lhs_r              TSIUnits expression.
    /// @param f_rhs_r              TSIUnits expression.
    /// @return returns the sum of the two operands.
    /// @note f_lhs_r and f_rhs_r should belong the same SI unit type
    /// @author                     ves3kor
    /// @ingroup                    vfc_core
    //=============================================================================

    template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
                                        template<class, class, class> class ConvertPolicyType>
    inline
    const TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>
    operator +(
        const TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_lhs_r,
        const TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_rhs_r)
    {
        static_assert(TIsValidArithmetic<ValueType>::value,
            "invalid arithmetic type used for operator+(TSIUnits, TSIUnits)");
        vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> result(f_lhs_r);
        result.operator+=(f_rhs_r);
        return result;
    }

    //-----------------------------------------------------------------------------
    /// TSIUnits - operator @sa TSIUnits
    /// computes the difference between the two operands.
    /// @dspec{1283}     The SW component "vfc" shall subtract the second given siunit
    ///                  value from the first given siunit value and return the resulting
    ///                  difference value.
    /// @dsphinx{TSIUnits - subtraction operator, FUNC_SW_VFC_SI_UNITS_SUBTRACTION_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
    /// @param f_lhs_r              TSIUnits expression.
    /// @param f_rhs_r              TSIUnits expression.
    /// @return returns the difference of the two operands.
    /// @note f_lhs_r and f_rhs_r should belong the same SI unit type
    /// @author                     ves3kor
    /// @ingroup                    vfc_core
    //=============================================================================
    template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
                                        template<class, class, class> class ConvertPolicyType>
    inline
    const TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>
    operator -(
        const TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_lhs_r,
        const TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_rhs_r)
    {
        static_assert(TIsValidArithmetic<ValueType>::value,
            "invalid arithmetic type used for operator-(TSIUnits, TSIUnits");
        vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> result(f_lhs_r);
        result.operator-=(f_rhs_r);
        return result;
    }

    //-----------------------------------------------------------------------------
    /// TSIUnits * operator.  @sa TSIUnits
    /// computes the multiplication of two operands.
    /// @dspec{1282}     The SW component "vfc" shall multiply two given values where at least
    ///                  one of the values is a siunit value and return the resulting siunit value.
    /// @dsphinx{TSIUnits - multiplication operator: SI Unit type * SI Unit type, FUNC_SW_VFC_SI_UNITS_MULTIPLICATION_OPERATOR_WITH_SI_UNIT_MUL_SI_UNIT, closed, REQ_SW_VFC_SI_UNITS}
    /// @param f_val1_r             TSIUnits expression.
    /// @param f_val2_r             TSIUnits expression.
    /// @return returns the multiplication of the two operands.
    /// @author                     ves3kor
    /// @ingroup                    vfc_core
    //=============================================================================
    template<class ValueType, class UnitInfo1Type, class UnitInfo2Type, class RBInfo1Type, class RBInfo2Type,
                                        class UserType, template<class, class, class> class ConvertPolicyType>
    inline
    const vfc::TSIUnits<ValueType,
        typename vfc::TSIUnitMultiplicationPromote<UnitInfo1Type, UnitInfo2Type>::unit_info_type,
        typename vfc::TSIUnitRBMultiplicationPromote<RBInfo1Type, RBInfo2Type>::unit_info_type,
        UserType,
        ConvertPolicyType>
    operator *( // PRQA S 4222 # Technical debt L2 id=00c16344164775384546-4787d14a683407a0
        const vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfo1Type, UserType, ConvertPolicyType>& f_val1_r,
        const vfc::TSIUnits<ValueType, UnitInfo2Type, RBInfo2Type, UserType, ConvertPolicyType>& f_val2_r)
    {
        static_assert(TIsValidArithmetic<ValueType>::value,
            "invalid arithmetic type used for operator*(TSIUnits, TSIUnits) (different info types)");

        ValueType l_value2 = f_val2_r.value();
        using res_unit_info_type = typename TSIUnitMultiplicationPromote<UnitInfo1Type, UnitInfo2Type>::unit_info_type;

        ConvertPolicyType<UnitInfo2Type,
            vfc::TUnitInfoType<
                               typename res_unit_info_type::length_unit_type,
                               UnitInfo1Type::LengthPrefixVal,
                               UnitInfo2Type::LengthPowerVal,
                               typename res_unit_info_type::mass_unit_type,
                               UnitInfo1Type::MassPrefixVal,
                               UnitInfo2Type::MassPowerVal,
                               typename res_unit_info_type::time_unit_type,
                               UnitInfo1Type::TimePrefixVal,
                               UnitInfo2Type::TimePowerVal,
                               typename res_unit_info_type::current_unit_type,
                               UnitInfo1Type::CurrentPrefixVal,
                               UnitInfo2Type::CurrentPowerVal,
                               typename res_unit_info_type::temperature_unit_type,
                               UnitInfo1Type::TemperaturePrefixVal,
                               UnitInfo2Type::TemperaturePowerVal,
                               typename res_unit_info_type::amountofsubstance_unit_type,
                               UnitInfo1Type::AmountOfSubstancePrefixVal,
                               UnitInfo2Type::AmountOfSubstancePowerVal,
                               typename res_unit_info_type::luminousintensity_unit_type,
                               UnitInfo1Type::LuminousIntensityPrefixVal,
                               UnitInfo2Type::LuminousIntensityPowerVal,
                               typename res_unit_info_type::angle_unit_type,
                               UnitInfo1Type::AnglePrefixVal,
                               UnitInfo2Type::AnglePowerVal,
                               typename UnitInfo2Type::unit_type
                        >,
            typename vfc::TIf<(vfc::TIsIntegral<ValueType>::value==1),
            CIntegralType, CFloatingType>::type>::performValueConversion(l_value2);

        return (vfc::TSIUnits<ValueType,
            typename TSIUnitMultiplicationPromote<UnitInfo1Type, UnitInfo2Type>::unit_info_type,
            typename TSIUnitRBMultiplicationPromote<RBInfo1Type, RBInfo2Type>::unit_info_type,
            UserType, ConvertPolicyType>(f_val1_r.value() * l_value2)); // PRQA S 3010 # Technical debt L2 id=00c1fbd2efc6967d42b1-7401fe3fd3b22529
    }

    //-----------------------------------------------------------------------------
    /// TSIUnits * operator. @sa TSIUnits
    /// computes the multiplication of two operands (siunits_type * pod_type)
    /// @dspecref{1282}
    /// @dsphinx{TSIUnits - multiplication operator: SI Unit type * POD type, FUNC_SW_VFC_SI_UNITS_MULTIPLICATION_OPERATOR_WITH_SI_UNIT_MUL_POD, closed, REQ_SW_VFC_SI_UNITS}
    /// @param f_lhs_r              TSIUnits expression.
    /// @param f_rhs_r              POD      expression
    /// @return returns the multiplication of the two operands.
    /// @author                     ves3kor
    /// @ingroup                    vfc_core
    //=============================================================================
    template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
                                        template<class, class, class> class ConvertPolicyType>
    inline
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>
    operator *(
        const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_lhs_r,
        const ValueType& f_rhs_r)
    {
        static_assert(TIsValidArithmetic<ValueType>::value,
            "invalid arithmetic type used for operator*(TSIUnits, TSIUnits) (identical info types)");

        vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> result(f_lhs_r);
        result.operator*=(f_rhs_r);
        return result;
    }


    //-----------------------------------------------------------------------------
    /// TSIUnits * operator. @sa TSIUnits
    /// computes the multiplication of two operands (pod_type * siunit_type)
    /// @dspecref{1282}
    /// @dsphinx{TSIUnits - multiplication operator: POD type * SI Unit type, FUNC_SW_VFC_SI_UNITS_MULTIPLICATION_OPERATOR_WITH_POD_MUL_SI_UNIT, closed, REQ_SW_VFC_SI_UNITS}
    /// @param f_lhs_r              POD      expression
    /// @param f_rhs_r              TSIUnits expression.
    /// @return returns the multiplication of the two operands.
    /// @author                     ves3kor
    /// @ingroup                    vfc_core
    //=============================================================================
    template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
                                        template<class, class, class> class ConvertPolicyType>
    inline
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>
    operator *(
        const ValueType& f_lhs_r,
        const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_rhs_r)
    {
        static_assert(TIsValidArithmetic<ValueType>::value,
            "invalid arithmetic type used for operator*(ValueType, TSIUnits)");

        vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> result(f_rhs_r);
        result.operator*=(f_lhs_r);
        return result;
    }

    //-----------------------------------------------------------------------------
    /// TSIUnits / operator. @sa TSIUnits
    /// computes the division of two operands  (siunits_type / siunits_type)
    /// @dspecref{1298}
    /// @dsphinx{TSIUnits - division operator:  SI Unit type / SI Unit type, FUNC_SW_VFC_SI_UNITS_DIVISION_OPERATOR_WITH_SI_UNIT_DIV_SI_UNIT, closed, REQ_SW_VFC_SI_UNITS}
    /// @param f_val1_r             TSIUnits expression.
    /// @param f_val2_r             TSIUnits expression.
    /// @return returns the division of the two operands.
    /// @author                     ves3kor
    /// @ingroup                    vfc_core
    //=============================================================================
    template<class ValueType, class UnitInfo1Type, class UnitInfo2Type, class RBInfo1Type,
             class RBInfo2Type, class UserType, template<class, class, class> class ConvertPolicyType>
    inline
    const vfc::TSIUnits<ValueType,
        typename TSIUnitDivisionPromote<UnitInfo1Type, UnitInfo2Type>::unit_info_type,
        typename TSIUnitRBDivisionPromote<RBInfo1Type, RBInfo2Type>::unit_info_type,
        UserType,
        ConvertPolicyType>
    operator /( // PRQA S 4222 # Technical debt L2 id=00c19e43e44321fb47ba-e72a8af037fd74a1
        const vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfo1Type, UserType, ConvertPolicyType>& f_val1_r,
        const vfc::TSIUnits<ValueType, UnitInfo2Type, RBInfo2Type, UserType, ConvertPolicyType>& f_val2_r)
    {
        static_assert(TIsValidArithmetic<ValueType>::value,
            "invalid arithmetic type used for operator/(TSIUnits, TSIUnits) (different info types)");

        ValueType l_value2 = f_val2_r.value();

        using res_unit_info_type = typename TSIUnitDivisionPromote<UnitInfo1Type, UnitInfo2Type>::unit_info_type;

        ConvertPolicyType<UnitInfo2Type,
            vfc::TUnitInfoType<
            typename res_unit_info_type::length_unit_type,
            UnitInfo1Type::LengthPrefixVal,
            UnitInfo2Type::LengthPowerVal,
            typename res_unit_info_type::mass_unit_type,
            UnitInfo1Type::MassPrefixVal,
            UnitInfo2Type::MassPowerVal,
            typename res_unit_info_type::time_unit_type,
            UnitInfo1Type::TimePrefixVal,
            UnitInfo2Type::TimePowerVal,
            typename res_unit_info_type::current_unit_type,
            UnitInfo1Type::CurrentPrefixVal,
            UnitInfo2Type::CurrentPowerVal,
            typename res_unit_info_type::temperature_unit_type,
            UnitInfo1Type::TemperaturePrefixVal,
            UnitInfo2Type::TemperaturePowerVal,
            typename res_unit_info_type::amountofsubstance_unit_type,
            UnitInfo1Type::AmountOfSubstancePrefixVal,
            UnitInfo2Type::AmountOfSubstancePowerVal,
            typename res_unit_info_type::luminousintensity_unit_type,
            UnitInfo1Type::LuminousIntensityPrefixVal,
            UnitInfo2Type::LuminousIntensityPowerVal,
            typename res_unit_info_type::angle_unit_type,
            UnitInfo1Type::AnglePrefixVal,
            UnitInfo2Type::AnglePowerVal,
            typename UnitInfo2Type::unit_type
            >,
            typename vfc::TIf<(vfc::TIsIntegral<ValueType>::value==1),
            CIntegralType, CFloatingType>::type>::performValueConversion(l_value2);


        return vfc::TSIUnits<ValueType,
            typename TSIUnitDivisionPromote<UnitInfo1Type, UnitInfo2Type>::unit_info_type,
            typename TSIUnitRBDivisionPromote<RBInfo1Type, RBInfo2Type>::unit_info_type,
            UserType, ConvertPolicyType>(vfc::divide(f_val1_r.value(), l_value2));
    }

    //-----------------------------------------------------------------------------
    /// TSIUnits / operator. @sa TSIUnits
    /// computes the division of two operands ( siunits_type / pod_type )
    /// @dspecref{1298}
    /// @dsphinx{TSIUnits - division operator:  SI Unit type / POD type, FUNC_SW_VFC_SI_UNITS_DIVISION_OPERATOR_WITH_SI_UNIT_DIV_POD, closed, REQ_SW_VFC_SI_UNITS}
    /// @param f_lhs_r              TSIUnits expression.
    /// @param f_rhs_r              POD      expression.
    /// @return returns the division of the two operands.
    /// @author                     ves3kor
    /// @ingroup                    vfc_core
    //=============================================================================
    template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
                                        template<class, class, class> class ConvertPolicyType>
    inline
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>
    operator /(
        const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_lhs_r,
        const ValueType& f_rhs_r)
    {
        static_assert(TIsValidArithmetic<ValueType>::value,
            "invalid arithmetic type used for operator/(TSIUnits, ValueType)");

        vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType,  UserType, ConvertPolicyType> result(f_lhs_r);
        result.operator/=(f_rhs_r);
        return result;
    }

    //-----------------------------------------------------------------------------
    /// TSIUnits / operator. @sa TSIUnits
    /// computes the division of two operands (pod_type / siunits_type )
    /// @dspecref{1298}
    /// @dsphinx{TSIUnits - division operator:  POD type / SI Unit type, FUNC_SW_VFC_SI_UNITS_DIVISION_OPERATOR_WITH_POD_DIV_SI_UNIT, closed, REQ_SW_VFC_SI_UNITS}
    /// @param f_lhs_r              POD      expression.
    /// @param f_rhs_r              TSIUnits expression.
    /// @return returns the division of the two operands.
    /// @author                     ves3kor
    /// @ingroup                    vfc_core
    //=============================================================================
    template<class ValueType, class UnitInfoType, class RBInfoType, class UserType,
                                        template<class, class, class> class ConvertPolicyType>
    inline
    const vfc::TSIUnits<ValueType,
        typename TSIUnitDivisionPromote<info_nil_type, UnitInfoType>::unit_info_type,
        typename TSIUnitRBDivisionPromote<info_rbnil_type, RBInfoType>::unit_info_type,
        UserType,
        ConvertPolicyType>
    operator /( // PRQA S 4222 # Technical debt L2 id=00c18d922a04741045eb-e72a8af037fd74a1
    const ValueType& f_lhs_r,
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_rhs_r)
    {
        static_assert(TIsValidArithmetic<ValueType>::value,
            "invalid arithmetic type used for operator/(ValueType, TSIUnits)");

        ValueType l_rhsValue = f_rhs_r.value();
        using my3_unit_info_type = vfc::TUnitInfoType<
            vfc::CLengthType,
            vfc::BaseUnit,
            (0 - UnitInfoType::LengthPowerVal),
            vfc::CMassType,
            vfc::BaseUnit,
            (0 - UnitInfoType::MassPowerVal),
            vfc::CTimeType,
            vfc::BaseUnit,
            (0 - UnitInfoType::TimePowerVal),
            vfc::CCurrentType,
            vfc::BaseUnit,
            (0 - UnitInfoType::CurrentPowerVal),
            vfc::CTemperatureType,
            vfc::BaseUnit,
            (0 - UnitInfoType::TemperaturePowerVal),
            vfc::CAmountOfSubstanceType,
            vfc::BaseUnit,
            (0 - UnitInfoType::AmountOfSubstancePowerVal),
            vfc::CLuminousIntensityType,
            vfc::BaseUnit,
            (0 - UnitInfoType::LuminousIntensityPowerVal),
            vfc::CAngleType,
            vfc::BaseUnit,
            (0 - UnitInfoType::AnglePowerVal),
            vfc::CBasicType>;
        ConvertPolicyType<UnitInfoType, my3_unit_info_type,
            typename vfc::TIf<(vfc::TIsIntegral<ValueType>::value==1),
            CIntegralType, CFloatingType>::type>::performValueConversion(l_rhsValue);

        const vfc::TSIUnits<ValueType,
            typename TSIUnitDivisionPromote<info_nil_type, UnitInfoType>::unit_info_type,
            typename TSIUnitRBDivisionPromote<info_rbnil_type, RBInfoType>::unit_info_type,
            UserType,
            ConvertPolicyType> l_result((f_lhs_r / l_rhsValue));

        return l_result;
    }

    //-----------------------------------------------------------------------------
    /// TSIUnits % operator @sa TSIUnits
    /// computes the modulus of two operands
    /// @dspec{1297}     The SW component "vfc" shall apply the euclidean division (modulo)
    ///                  to two given siunit values and return the modulus value.
    /// @dsphinx{TSIUnits - modulus operator, FUNC_SW_VFC_SI_UNITS_MODULUS_OPERATOR, closed, REQ_SW_VFC_SI_UNITS}
    /// @param f_lhs_r              TSIUnits expression.
    /// @param f_rhs_r              TSIUnits expression.
    /// @return returns the modulus of the two operands.
    /// @author                     ves3kor
    /// @ingroup                    vfc_core
    //=============================================================================
    template<class ValueType, class UnitInfo1Type, class UnitInfo2Type,class RBInfo1Type,
             class RBInfo2Type, class UserType, template<class, class, class> class ConvertPolicyType>
    inline
    const vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfo1Type, UserType, ConvertPolicyType>
    operator %( // PRQA S 4222 # Technical debt L2 id=00c162741ca5c44d4604-8406016d60756213
    const vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfo1Type, UserType, ConvertPolicyType>& f_lhs_r,
    const vfc::TSIUnits<ValueType, UnitInfo2Type, RBInfo2Type, UserType, ConvertPolicyType>& f_rhs_r)
    {
        // only Integers are accepted
        VFC_STATIC_ASSERT((TIsFloating<ValueType>::value==0));

        return vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfo1Type, UserType, ConvertPolicyType>(
            f_lhs_r.value() % f_rhs_r.value());
    }


    /// Type trait: is argument an SI unit?
    /// Primary template is in ``vfc_type_traits.hpp``.
    template< typename ValueType, typename UnitInfoType, typename RBInfoType, typename UserType,
              template<class, class, class> class ConvertPolicyType >
    struct TIsSIUnitType< TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> >
        :true_t
    {};

    /// Type trait: TSIUnits is a fundamental type, if `ValueType` is fundamental.
    template< typename ValueType, typename UnitInfoType, typename RBInfoType, typename UserType,
              template<class, class, class> class ConvertPolicyType >
    struct TIsFundamental< TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> >
        :TIsFundamental< ValueType >
    {};

    /// Type trait: TSIUnits is a floating type, if `ValueType` is a float type.
    template< typename ValueType, typename UnitInfoType, typename RBInfoType, typename UserType,
              template<class, class, class> class ConvertPolicyType >
    struct TIsFloating< TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> >
        :TIsFloating< ValueType >
    {};

    /// Type trait: TSIUnits is among valid floating types, if `ValueType` is a valid float type.
    template< typename ValueType, typename UnitInfoType, typename RBInfoType, typename UserType,
              template<class, class, class> class ConvertPolicyType >
    struct TIsValidFloating< TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> >
        :TIsValidFloating< ValueType >
    {};

    /// Type trait: TSIUnits is among valid arithmetic types, if `ValueType` is a valid arithmetic type.
    template< typename ValueType, typename UnitInfoType, typename RBInfoType, typename UserType,
              template<class, class, class> class ConvertPolicyType >
    struct TIsValidArithmetic< TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> >
        :TIsValidArithmetic< ValueType >
    {};


    //---------------------------------------------------------------------
    /// To calculate tan @sa TSIUnits
    /// @dspec{1278}     The SW component "vfc" shall calculate and return the value of the
    ///                  tangent function for a given siunit value.
    /// @dsphinx{TSIUnits - tan(), FUNC_SW_VFC_SI_UNITS_TAN, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_val  to calculate tan of
    /// @return    returns tan function value
    /// @author    gaj2kor
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfoType>::unit_info_type,
           RBInfoType, UserType, ConvertPolicyType> tan(
             vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val);

    //---------------------------------------------------------------------
    /// To calculate sin @sa TSIUnits
    /// @dspec{1280}     The SW component "vfc" shall calculate and return the the value
    ///                  of the sine function for a given siunit value.
    /// @dsphinx{TSIUnits - sin(), FUNC_SW_VFC_SI_UNITS_SIN, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_val  to calculate sin of
    /// @return    returns sin function value
    /// @author    gaj2kor
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfoType>::unit_info_type,
           RBInfoType, UserType, ConvertPolicyType> sin(
             vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val);

    //---------------------------------------------------------------------
    /// To calculate cos @sa TSIUnits
    /// @dspec{1279}     The SW component "vfc" shall calculate and return the value of the
    ///                  cosine function for a given siunit value.
    /// @dsphinx{TSIUnits - cos(), FUNC_SW_VFC_SI_UNITS_COS, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_val  to calculate cos of
    /// @return    returns cos function value
    /// @author    gaj2kor
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSinCosPromote<UnitInfoType>::unit_info_type,
           RBInfoType, UserType, ConvertPolicyType> cos(
             vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val);

    //---------------------------------------------------------------------
    /// To calculate atan @sa TSIUnits
    /// @dspec{1275}     The SW component "vfc" shall calculate and return the value of the
    ///                  inverse tangent function for a given siunit value.
    /// @dsphinx{TSIUnits - atan(), FUNC_SW_VFC_SI_UNITS_ATAN, closed, REQ_SW_VFC_SI_UNITS}
    /// @param f_val to calculate atan of
    /// @return returns atan function value
    /// @author sst1lr
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfoType>::unit_info_type,
           RBInfoType, UserType, ConvertPolicyType> atan(
             vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val);

    //---------------------------------------------------------------------
    /// calculate atan2, different units for x and y possible @sa TSIUnits
    /// @dspec{1274}     The SW component "vfc" shall calculate and return the value of the
    ///                  inverse tangent function for a given siunit x value and a given siunit
    ///                  y value.
    /// @dsphinx{TSIUnits - atan2(), FUNC_SW_VFC_SI_UNITS_ATAN2, closed, REQ_SW_VFC_SI_UNITS}
    /// @param f_y_val y coordinate of vector to calculate atan of
    /// @param f_x_val x coordinate of vector to calculate atan of
    /// @return returns atan2 function value
    /// @author hrp2lr
    //---------------------------------------------------------------------
    template<class ValueType,
             class UnitInfo1Type, class UnitInfo2Type,
             class RBInfo1Type,   class RBInfo2Type,
             class UserType,
             template<class, class, class> class ConvertPolicyType>
    const vfc::TSIUnits<ValueType,
                        typename vfc::TSIUnitAtan2Promote<UnitInfo1Type,UnitInfo2Type>::unit_info_type,
                        typename vfc::TSIUnitRBDivisionPromote<RBInfo1Type, RBInfo2Type>::unit_info_type,
                        UserType, ConvertPolicyType> atan2(
             vfc::TSIUnits<ValueType, UnitInfo1Type, RBInfo1Type, UserType, ConvertPolicyType> f_y_val,
             vfc::TSIUnits<ValueType, UnitInfo2Type, RBInfo2Type, UserType, ConvertPolicyType> f_x_val);

    //---------------------------------------------------------------------
    /// To calculate asin @sa TSIUnits
    /// @dspec{1277}     The SW component "vfc" shall calculate and return the value of
    ///                  the inverse sine function for a given siunit value.
    /// @dsphinx{TSIUnits - asin(), FUNC_SW_VFC_SI_UNITS_ASIN, closed, REQ_SW_VFC_SI_UNITS}
    /// @pre The input parameter value has to be in range from -1 to 1.
    /// @param f_val to calculate asin of
    /// @return returns asin function value
    /// @author hrp2lr
    /// @note If the input value originates from an algebraical formula,
    ///  then it is possible that the numerical value exceeds the valid
    ///  range [-1,1] slightly which will cause this function to fail
    ///  with undefined behavior (usually a trap). In these cases it is
    ///  mandatory to clamp the value to the legal range.
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfoType>::unit_info_type,
           RBInfoType, UserType, ConvertPolicyType> asin(
             vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val);

    //---------------------------------------------------------------------
    /// To calculate acos @sa TSIUnits
    /// @spec{1276}     The SW component "vfc" shall calculate and return the value of
    ///                 the inverse cosine function for a given siunit value.
    /// @dsphinx{TSIUnits - acos(), FUNC_SW_VFC_SI_UNITS_ACOS, closed, REQ_SW_VFC_SI_UNITS}
    /// @pre The input parameter value has to be in range from -1 to 1.
    /// @param f_val to calculate asin of
    /// @return returns acos function value
    /// @author hrp2lr
    /// @note If the input value originates from an algebraical formula,
    ///  then it is possible that the numerical value exceeds the valid
    ///  range [-1,1] slightly which will cause this function to fail
    ///  with undefined behavior (usually a trap). In these cases it is
    ///  mandatory to clamp the value to the legal range.
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    const vfc::TSIUnits<ValueType, typename vfc::TSIUnitAtanPromote<UnitInfoType>::unit_info_type,
           RBInfoType, UserType, ConvertPolicyType> acos(
             vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val);

    //---------------------------------------------------------------------
    /// To calculate floor @sa TSIUnits
    /// @dspec{1273}     The SW component "vfc" shall round and return a given siunit
    ///                  value down towards the integer that is smaller or equal to the given value.
    /// @dsphinx{TSIUnits - floor(), FUNC_SW_VFC_SI_UNITS_FLOOR, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_val  to calculate floor of
    /// @return returns floor function value
    /// @author    gaj2kor
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> floor
                    ( vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val);

    //---------------------------------------------------------------------
    /// To calculate sqr @sa TSIUnits
    /// @dspec{1270}     The SW component "vfc" shall calculate and return the square value
    ///                  of a given siunit value.
    /// @dsphinx{TSIUnits - sqr(), FUNC_SW_VFC_SI_UNITS_SQR, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_val  to calculate square of
    /// @return    returns square of input parameter
    /// @author    gaj2kor
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSqrPromote<UnitInfoType>::unit_info_type,
            typename vfc::TSIUnitRBSqrPromote<RBInfoType>::unit_info_type, UserType, ConvertPolicyType> sqr
                    ( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_val);

    //---------------------------------------------------------------------
    /// To calculate sqrt @sa TSIUnits
    /// @dspec{1269}     The SW component "vfc" shall calculate and return the square root
    ///                  value of a given siunit value.
    /// @dsphinx{TSIUnits - sqrt(), FUNC_SW_VFC_SI_UNITS_SQRT, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_val  to calculate square root of
    /// @return    returns square root of input parameter
    /// @author    gaj2kor
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    const vfc::TSIUnits<ValueType, typename vfc::TSIUnitSqrtPromote<UnitInfoType>::unit_info_type,
            typename vfc::TSIUnitRBSqrtPromote<RBInfoType>::unit_info_type, UserType, ConvertPolicyType> sqrt
                    ( vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val);

    //---------------------------------------------------------------------
    /// To calculate abs @sa TSIUnits
    /// @dspec{1292}     The SW component "vfc" shall calculate and return the absolute
    ///                  value of a given siunit value.
    /// @dsphinx{TSIUnits - abs(), FUNC_SW_VFC_SI_UNITS_ABS, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_val  to calculate absolute of
    /// @return    returns absolute value
    /// @author    gaj2kor
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> abs
                    ( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_val);

    //---------------------------------------------------------------------
    /// To calculate abs @sa TSIUnits.
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular abs function instead.
    /// @dspecref{1292}
    /// @dsphinx{TSIUnits - abs_ref(), FUNC_SW_VFC_SI_UNITS_ABS_REF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_val_r  to calculate absolute of
    /// @return    returns absolute value
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> abs_ref
                    ( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_val_r);


    //---------------------------------------------------------------------
    /// To Find NAN @sa TSIUnits
    /// @dspec{788}     The SW component "vfc" shall check if the floating point value of the
    ///                 given siunit represents NAN and return the boolean value "true" if it does,
    ///                 else it shall return the boolean value "false".
    /// @dsphinx{TSIUnits - isNAN(), FUNC_SW_VFC_SI_UNITS_IS_NAN, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_nanValue  to find not a number
    /// @return    returns true if given value is NAN, false otherwise
    /// @author    nva1cob
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isNAN( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_nanValue);

    //---------------------------------------------------------------------
    /// To Find NAN @sa TSIUnits
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular isNAN function instead.
    /// @dspecref{788}
    /// @dsphinx{TSIUnits - isNAN_ref(), FUNC_SW_VFC_SI_UNITS_IS_NAN_REF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_nanValue_r  to find not a number
    /// @return    returns true if given value is NAN, false otherwise
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isNAN_ref( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_nanValue_r);


    //---------------------------------------------------------------------
    /// To find INF @sa TSIUnits
    /// @dspec{789}     The SW component "vfc" shall check if the floating point value of
    ///                 the given siunit represents an infinite value and return the boolean
    ///                 value "true" if it does, else it shall return the boolean value "false".
    /// @dsphinx{TSIUnits - isINF(), FUNC_SW_VFC_SI_UNITS_IS_INF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_infValue  to find infinity or not
    /// @return    returns true if given value is +INF or -INF, false otherwise.
    /// @author    nva1cob
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isINF( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_infValue);

    //---------------------------------------------------------------------
    /// To find INF @sa TSIUnits
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular isINF function instead.
    /// @dspecref{789}
    /// @dsphinx{TSIUnits - isINF_ref(), FUNC_SW_VFC_SI_UNITS_IS_INF_REF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_infValue_r  to find infinity or not
    /// @return    returns true if given value is +INF or -INF, false otherwise.
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isINF_ref( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_infValue_r);


    //---------------------------------------------------------------------
    /// To find value is zero or not @sa TSIUnits
    /// @dspec{1306}     The SW component "vfc" shall check if the floating point value of
    ///                  the given siunit represents a numerically zero value and return the
    ///                  boolean value "true" if it does, else it shall return the boolean value "false".
    /// @dsphinx{TSIUnits - isZero(), FUNC_SW_VFC_SI_UNITS_IS_ZERO, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_zeroValue  to find  value is zero or not
    /// @return    returns true if specified value equals zero, false otherwise.
    /// @author    nva1cob
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isZero( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_zeroValue);

    //---------------------------------------------------------------------
    /// To find value is zero or not @sa TSIUnits
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular isZero function instead.
    /// @dspecref{1306}
    /// @dsphinx{TSIUnits - isZero_ref(), FUNC_SW_VFC_SI_UNITS_IS_ZERO_REF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_zeroValue_r  to find  value is zero or not
    /// @return    returns true if specified value equals zero, false otherwise.
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isZero_ref( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_zeroValue_r);


    //---------------------------------------------------------------------
    /// To find value is notzero @sa TSIUnits
    /// @dspec{1305}     The SW component "vfc" shall check if the floating point value of
    ///                  the given siunit represents a numerically non-zero value and return
    ///                  the boolean value "true" if it does, else it shall return the boolean value "false".
    /// @dsphinx{TSIUnits - notZero(), FUNC_SW_VFC_SI_UNITS_NOT_ZERO, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_notzeroValue  to find  value is notzero
    /// @return    returns true if specified value is NOT zero.
    /// @author    nva1cob
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool notZero( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_notzeroValue);

    //---------------------------------------------------------------------
    /// To find value is notzero @sa TSIUnits
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular notZero function instead.
    /// @dspecref{1305}
    /// @dsphinx{TSIUnits - notZero_ref(), FUNC_SW_VFC_SI_UNITS_NOT_ZERO_REF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_notzeroValue_r  to find  value is notzero
    /// @return    returns true if specified value is NOT zero.
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool notZero_ref( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_notzeroValue_r);


    //---------------------------------------------------------------------
    /// To find value is positive @sa TSIUnits
    /// @dspec{1304}     The SW component "vfc" shall check if the floating point value of
    ///                  the given siunit represents a numerically positive value and return
    ///                  the boolean value "true" if it does, else it shall return the boolean
    ///                  value "false".
    /// @dsphinx{TSIUnits - isPositive(), FUNC_SW_VFC_SI_UNITS_IS_POSITIVE, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_positiveValue  to find  value is positive
    /// @return    returns true if specified value is greater zero
    /// @author    nva1cob
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isPositive( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_positiveValue);

    //---------------------------------------------------------------------
    /// To find value is positive @sa TSIUnits
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular isPositive function instead.
    /// @dspecref{1304}
    /// @dsphinx{TSIUnits - isPositive_ref(), FUNC_SW_VFC_SI_UNITS_IS_POSITIVE_REF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_positiveValue_r  to find  value is positive
    /// @return    returns true if specified value is greater zero
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isPositive_ref( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_positiveValue_r);

    //---------------------------------------------------------------------
    /// To find value is notpositive @sa TSIUnits
    /// @dspec{1303}     The SW component "vfc" shall check if the floating point value of
    ///                  the given siunit represents a numerically not positive value and
    ///                  return the boolean value "true" if it does, else it shall return the
    ///                  boolean value "false".
    /// @dsphinx{TSIUnits - notPositive(), FUNC_SW_VFC_SI_UNITS_NOT_POSITIVE, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_notpositiveValue  to find  value is notpositive
    /// @return    returns true if specified value is zero or less
    /// @author    nva1cob
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool notPositive( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_notpositiveValue);

    //---------------------------------------------------------------------
    /// To find value is notpositive @sa TSIUnits
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular notPositive function instead.
    /// @dspecref{1303}
    /// @dsphinx{TSIUnits - notPositive_ref(), FUNC_SW_VFC_SI_UNITS_NOT_POSITIVE_REF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_notpositiveValue_r  to find  value is notpositive
    /// @return    returns true if specified value is zero or less
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool notPositive_ref( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_notpositiveValue_r);


    //---------------------------------------------------------------------
    /// To find value is negative @sa TSIUnits
    /// @dspec{1302}     The SW component "vfc" shall check if the floating point value
    ///                  of the given siunit represents a numerically negative value and
    ///                  return the boolean value "true" if it does, else it shall return
    ///                  the boolean value "false".
    /// @dsphinx{TSIUnits - isNegative(), FUNC_SW_VFC_SI_UNITS_IS_NEGATIVE, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_negativeValue  to find  value is negative
    /// @return    returns true, if specified value is less zero
    /// @author    nva1cob
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isNegative( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_negativeValue);

    //---------------------------------------------------------------------
    /// To find value is negative @sa TSIUnits
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular isNegative function instead.
    /// @dspecref{1302}
    /// @dsphinx{TSIUnits - isNegative_ref(), FUNC_SW_VFC_SI_UNITS_IS_NEGATIVE_REF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_negativeValue_r  to find  value is negative
    /// @return    returns true, if specified value is less zero
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isNegative_ref( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_negativeValue_r);


    //---------------------------------------------------------------------
    /// To find value is notnegative @sa TSIUnits
    /// @dspec{1301}     The SW component "vfc" shall check if the floating point value of
    ///                  the given siunit represents a numerically not negative value and
    ///                  return the boolean value "true" if it does, else it shall return
    ///                  the boolean value "false".
    /// @dsphinx{TSIUnits - notNegative(), FUNC_SW_VFC_SI_UNITS_NOT_NEGATIVE, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_notnegativeValue  to find  value is not negative
    /// @return    returns true, if specified value is zero or greater
    /// @author    nva1cob
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool notNegative( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_notnegativeValue);

    //---------------------------------------------------------------------
    /// To find value is notnegative @sa TSIUnits
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular notNegative function instead.
    /// @dspecref{1301}
    /// @dsphinx{TSIUnits - notNegative_ref(), FUNC_SW_VFC_SI_UNITS_NOT_NEGATIVE_REF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_notnegativeValue_r  to find  value is not negative
    /// @return    returns true, if specified value is zero or greater
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool notNegative_ref( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_notnegativeValue_r);


    //---------------------------------------------------------------------
    /// To find values are equal @sa TSIUnits
    /// @dspec{1300}     The SW component "vfc" shall check if the two floating point values
    ///                  of two given siunits are numerically equivalent and return the boolean
    ///                  value "true" if they are, else it shall return the boolean value "false".
    /// @dsphinx{TSIUnits - isEqual(), FUNC_SW_VFC_SI_UNITS_IS_EQUAL, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_testValueA  first value for comparision
    /// @param     f_testValueB  second value for comparision
    /// @return    returns true if specified values are equal, false otherwise
    /// @author    nva1cob
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isEqual( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueA,
                  const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueB);

    //---------------------------------------------------------------------
    /// To find values are equal @sa TSIUnits
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular isEqual function instead.
    /// @dspecref{1300}
    /// @dsphinx{TSIUnits - isEqual_ref(), FUNC_SW_VFC_SI_UNITS_IS_EQUAL_REF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_testValueA_r  first value for comparision
    /// @param     f_testValueB_r  second value for comparision
    /// @return    returns true if specified values are equal, false otherwise
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isEqual_ref( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueA_r,
                  const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueB_r);


    //---------------------------------------------------------------------
    /// To find values are equal with epsilon @sa TSIUnits
    /// @dspecref{1300}
    /// @dsphinx{TSIUnits - isEqual() with epsilon, FUNC_SW_VFC_SI_UNITS_IS_EQUAL_WITH_EPSILON, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_testValueA  first value for comparision
    /// @param     f_testValueB  second value for comparision
    /// @param     f_testEpsilonValue  epsilon value for comparision
    /// @return    returns true if specified values are equal within given epsilon
    /// @author    nva1cob
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isEqual( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueA,
                  const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueB,
                  const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testEpsilonValue);

    //---------------------------------------------------------------------
    /// To find values are equal with epsilon @sa TSIUnits
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular isEqual function instead.
    /// @dspecref{1300}
    /// @dsphinx{TSIUnits - isEqual_ref() with epsilon, FUNC_SW_VFC_SI_UNITS_IS_EQUAL_REF_WITH_EPSILON, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_testValueA_r  first value for comparision
    /// @param     f_testValueB_r  second value for comparision
    /// @param     f_testEpsilonValue_r  epsilon value for comparision
    /// @return    returns true if specified values are equal within given epsilon
    //---------------------------------------------------------------------
    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool isEqual_ref( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueA_r,
                  const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueB_r,
                  const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testEpsilonValue_r);


    //---------------------------------------------------------------------
    /// To find values are not equal @sa TSIUnits
    /// @dspec{1299}     The SW component "vfc" shall check if the two floating point
    ///                  values of two given siunits are not numerically equivalent and
    ///                  return the boolean value "true" if it they are not equivalent,
    ///                  else it shall return the boolean value "false".
    /// @dsphinx{TSIUnits - notEqual(), FUNC_SW_VFC_SI_UNITS_NOT_EQUAL, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_testValueA  first value for comparision
    /// @param     f_testValueB  second value for comparision
    /// @return    returns true if specified values are NOT equal, false otherwise
    /// @author    nva1cob
    //---------------------------------------------------------------------
   template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool notEqual( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueA,
                   const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType> f_testValueB);

    //---------------------------------------------------------------------
    /// To find values are not equal @sa TSIUnits
    /// Don't use this function unless you need a function pointer or reference with exactly this signature.
    /// Use the regular notEqual function instead.
    /// @dspecref{1299}
    /// @dsphinx{TSIUnits - notEqual_ref(), FUNC_SW_VFC_SI_UNITS_NOT_EQUAL_REF, closed, REQ_SW_VFC_SI_UNITS}
    /// @param     f_testValueA_r  first value for comparision
    /// @param     f_testValueB_r  second value for comparision
    /// @return    returns true if specified values are NOT equal, false otherwise
    //---------------------------------------------------------------------
   template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType ,
        template<class, class, class> class ConvertPolicyType >
    bool notEqual_ref( const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueA_r,
                   const vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>& f_testValueB_r);

}// closed namespace vfc

#include "vfc/core/vfc_siunits.inl"

#endif //SIUNITS_HPP_INCLUDED
