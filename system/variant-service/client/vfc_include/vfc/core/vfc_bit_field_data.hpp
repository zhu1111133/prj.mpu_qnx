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
//       Projectname:
//  Target system(s):
//       Compiler(s): VS7.10
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: bol3lr
//  Department: CC-DA/ESI5
//=============================================================================
//  F I L E   C O N T E N T S   A N D   R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @brief This is a brief description.
/// @par Synopsis:
///     This is the detailed description.
///
/// @par Revision History:
///     $Source: vfc_bit_field_data.hpp $
///     $Revision: 1.0 $
///     $Author: Bornmann Lutz (CC-DA/ESI5) (BOL3LR) $
///     $Date: 2012/12/18 08:27:30MEZ $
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

#ifndef VFC_BIT_FIELD_DATA_HPP_INCLUDED
#define VFC_BIT_FIELD_DATA_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"                    // using base types
#include "vfc/core/vfc_type_traits.hpp"              // using TIsCPPIntegral
#include "vfc/core/vfc_metaprog.hpp"                 // using TIsEnumType
#include "vfc/core/vfc_functional.hpp"               // using isGreaterEnum, isEqualEnum
#include "vfc/core/vfc_util.hpp"                     // nop

#include "vfc/core/vfc_bit_array_view_intern.hpp"    // using sTBitArrayView
#include "vfc/container/vfc_carray.hpp"              // using TCArray

#include <cstring>                                   // using std::memset

namespace vfc
{    // namespace vfc opened


    //=========================================================================
    ///  DOXYGEN DEFGROUP vfc_group_core_types_bit_field_data BEGIN
    //-------------------------------------------------------------------------
    /// @defgroup vfc_group_core_types_bit_field_data Bit field Data
    /// @ingroup vfc_group_core_types
    /// @brief C++ Implementation of c bit field.
    /// @{

    //=============================================================================
    //  TField<>
    //-----------------------------------------------------------------------------
    /// Class to define a data field structure. It is used to do an template
    /// compiletime definition of an single field (similar like a C++ bit field
    /// value). Like a C++ bit field value the number of bits and the access value
    /// type will be defined.
    ///
    /// @code
    /// c BitField and his TField representation:
    /// struct SBitField{
    ///   vfc::uint32_t field_a : 3; // vfc::TField<EnumType, EnumType::ID_A, 3, vfc::uint32_t>
    ///   vfc::uint32_t field_b : 7; // vfc::TField<EnumType, EnumType::ID_B, 7, vfc::uint32_t>
    ///};
    /// @endcode
    /// @ingroup   vfc_group_core_types_bit_field_data
    ///
    /// @tparam AccessType the type to access the data, which is by default uint32_t
    /// @tparam EnumType the type of enum for the id value
    /// @tparam IDValue the id value
    /// @tparam AmountBitsValue the amount of storage bits for the data field
    //=============================================================================
    template<typename AccessType, typename EnumType, EnumType IDValue, uint32_t AmountBitsValue>
    struct TField
    {
        /// TField is not meant to be an object
        TField() = delete;

        using enum_t = EnumType;
        static_assert(TIsEnumType<enum_t>::value, "EnumType must be of type enum");

        static_assert(TIsCPPIntegral<AccessType>::value, "AccessType must be of type integral");
        using access_t = AccessType;

        static constexpr enum_t Id = IDValue;

        static constexpr uint32_t AmountOfBits = AmountBitsValue;
        static_assert( AmountOfBits <= (sizeof(access_t) * CHAR_BIT), "Desired amount of bits do not fit in access type.");
    };

namespace intern
{    // namespace intern opened

    /// Specifier to define a data field structure for boolean, which takes only one bit
    /// @ingroup vfc_group_core_types_bit_field_data
    template<typename EnumType, EnumType IDValue>
    // struct TBoolField : public TField<EnumType, IDValue, 1U, bool>
    struct TBoolField : public TField<uint8_t, EnumType, IDValue, 1U>
    {
        /// TField is not meant to be an object
        TBoolField() = delete;
    };

    /// Accumulate bits till a given id
    /// @ingroup vfc_group_core_types_bit_field_data
    /// @tparam EnumType the type of enum for the id value
    /// @tparam TillIDValue the value of the last id to be accumulated
    /// @tparam FieldType the first field
    /// @tparam FieldTypes the rest fields
    template<typename EnumType, EnumType TillIDValue, typename FieldType, typename... FieldTypes>
    class TAccumulateFieldsTill
    {
        /// TAccumulateFieldsTill is not meant to be an object
        TAccumulateFieldsTill() = delete;

        /// Accumulate bits recursively, until the given FoundValue is true
        /// @param[in] FoundValue the value of the accumulation termination
        /// @param[in] RestFieldTypes the rest fields
        template<bool FoundValue, typename... RestFieldTypes>
        struct TAccumulate;
        /// no implementation on purpose, no field with TillIDValue found, accumulation can't completed

        /// specify the case that FoundValue is true
        template<typename... RestFieldTypes>
        struct TAccumulate<true, RestFieldTypes...>
        {
            static constexpr uint32_t value = 0U;
        };

        /// specify the case that FoundValue is false
        template<typename CurrFieldType, typename NextFieldType, typename... RestFieldTypes>
        struct TAccumulate<false, CurrFieldType, NextFieldType, RestFieldTypes...>
        {
            using accumulate_t = TAccumulate<(isEqualEnum(TillIDValue, NextFieldType::Id)), NextFieldType, RestFieldTypes...>;
            static constexpr uint32_t value = CurrFieldType::AmountOfBits + accumulate_t::value;
        };

        /// internal type for accumulation
        using accumulate_t = TAccumulate<isEqualEnum(TillIDValue, FieldType::Id), FieldType, FieldTypes...>;
    public:
        /// result of the accumulation
        static constexpr uint32_t value = accumulate_t::value;
    };

    /// Check if the given id is contained in the given fields
    /// @ingroup vfc_group_core_types_bit_field_data
    /// @tparam EnumType the type of enum for the id value
    /// @tparam SearchValue the id to be searched
    /// @tparam FieldTypes the rest fields
    template<typename EnumType, EnumType SearchValue, typename... FieldTypes>
    class TContainsIDValue
    {
        /// TContainsIDValue is not meant to be an object
        TContainsIDValue() = delete;

        /// Check if the first given value is contained in the field
        /// @param[in] CurrFieldType the first field to be checked
        /// @param[in] RestFieldTypes the rest fields
        template<typename CurrFieldType, typename... RestFieldTypes>
        struct TContains
        {
            static constexpr bool value = (SearchValue == CurrFieldType::Id) ? true : TContains<RestFieldTypes...>::value;
        };

        /// break condition: Only one field type left
        template<typename CurrFieldType>
        struct TContains<CurrFieldType>
        {
            static constexpr bool value = (SearchValue == CurrFieldType::Id);
        };

    public:
        /// result of the check
        static constexpr bool value = TContains<FieldTypes...>::value;
    };

    /// Validator of the IDs of given field
    /// @ingroup vfc_group_core_types_bit_field_data
    /// @tparam FieldTypes the given fields
    template <typename... FieldTypes>
    class TIDValidator
    {
        /// TIDValidator is not meant to be an object
        TIDValidator() = delete;

        /// Validator of the IDs of given field recursively
        /// @param[in] ValidValue the result of the current validation
        /// @param[in] RestFieldTypes the rest fields
        template <bool ValidValue, typename... RestFieldTypes>
        struct TValidate
        {
            /// No specialization below is fulfilled. Therefore nothing can be wrong.
            static constexpr bool value = true;
        };

        /// break condition: at least one field type found which has a lower enum value then the field type before in the list
        template <typename... RestFieldTypes>
        struct TValidate<false, RestFieldTypes...>
        {
            static constexpr bool value = false;
        };

        /// break condition: Only one field type left and therefore nothing left to do.
        template <typename FirstType>
        struct TValidate<true, FirstType>
        {
            static constexpr bool value = true;
        };

        /// break condition: Recursive defintion for all field types and compare IDs.
        template <typename FirstType, typename SecondType, typename... RestFieldTypes>
        struct TValidate<true, FirstType, SecondType, RestFieldTypes...>
        {
            /// SecondType will be the the FirstType of the next recursive definition
            static constexpr bool value = TValidate<isGreaterEnum(SecondType::Id, FirstType::Id), SecondType, RestFieldTypes...>::value;
        };

    public:
        /// result of the validation
        static constexpr bool value = TValidate<true, FieldTypes...>::value;
    };

    /// Calculate amount of the bits to the  given field
    /// @ingroup vfc_group_core_types_bit_field_data
    /// @tparam FieldTypes the given fields
    template <typename... FieldTypes>
    class TAmountOfBits
    {
        /// TAmountOfBits is not meant to be an object
        TAmountOfBits() = delete;

        /// Calculate the amount of the bits to the given field recursively
        /// @param[in] AmountOfBitsValue the result of the current calculation
        /// @param[in] RestFieldTypes the rest fields
        template <uint32_t AmountOfBitsValue, typename... RestFieldTypes>
        struct TAccumulate;

        /// break condition: No field type left. Therefore take the passed amount of bits.
        template <uint32_t AmountOfBitsValue>
        struct TAccumulate<AmountOfBitsValue>
        {
            static constexpr uint32_t value = AmountOfBitsValue;
        };

        /// Do recursive definition and accumulate AmountOfBits of single field type
        template <uint32_t AmountOfBitsValue, typename FieldType, typename... RestFieldTypes>
        struct TAccumulate<AmountOfBitsValue, FieldType, RestFieldTypes...>
        {
            static constexpr uint32_t value = TAccumulate<AmountOfBitsValue + FieldType::AmountOfBits, RestFieldTypes...>::value;
        };

    public:
        /// result of the bits amount
        static constexpr uint32_t value = TAccumulate<0, FieldTypes...>::value;
    };

    /// Validator of the value of given field
    /// @ingroup vfc_group_core_types_bit_field_data
    /// @tparam FieldTypes the given fields
    template <typename... FieldTypes>
    class TFieldValidator
    {
        /// TFieldValidator is not meant to be an object
        TFieldValidator() = delete;

        /// Validator of the value of given field recursively
        /// @tparam RestFieldTypes the rest fields
        template <typename... RestFieldTypes>
        struct TValidate{
            // No specialization below is fulfilled and no assertion is broken
            // Therefore nothing can be wrong.
            static constexpr bool value = true;
        };

        /// Valid field types recursively
        template <typename FieldType, typename... RestFieldTypes>
        struct TValidate<FieldType, RestFieldTypes...> : TValidate<RestFieldTypes...>
        {
            using expected_base_type = TField<typename FieldType::access_t, typename FieldType::enum_t, FieldType::Id, FieldType::AmountOfBits>;
            static_assert((TIsBaseOf<expected_base_type, FieldType>::value), "Template parameter type not of base type field");
            static_assert((!TContainsType<FieldType, RestFieldTypes...>::value), "Field type not unique");
        };

        /// break condition: last field type left.
        template <typename FieldType>
        struct TValidate<FieldType> : TValidate<>
        {
            using expected_base_type = TField<typename FieldType::access_t, typename FieldType::enum_t, FieldType::Id, FieldType::AmountOfBits>;
            static_assert((TIsBaseOf<expected_base_type, FieldType>::value), "Template parameter type not of base type field");
        };

    public:
        static constexpr bool value = TValidate<FieldTypes...>::value;
    };

    /// Find type of the given id in the given fields
    /// @ingroup vfc_group_core_types_bit_field_data
    /// @tparam EnumType the type of enum for the id value
    /// @tparam SearchValue the id to be searched
    /// @tparam FieldTypes the given fields
    template <typename EnumType, EnumType SearchValue, typename... FieldTypes>
    class TFindFieldType
    {
        /// TFindFieldType is not meant to be an object
        TFindFieldType() = delete;

        /// Wrapper to access found type via ::type
        /// @param[in] FieldType the found field
        template<typename FieldType>
        struct TFound{
            using type = FieldType;
        };

        /// Find type of the given id in the given fields
        /// @param[in] found the result of current search
        /// @param[in] RestFieldTypes the rest fields
        template<bool found, typename... RestFieldTypes>
        struct TFind;
        /// no implementation on purpose, if no specification below is fulfilled
        /// in the filed list, no type can be returned and therefore compiler error must be thrown.

        /// break condition: found is true.
        template< typename... RestFieldTypes>
        struct TFind<true, RestFieldTypes...>
        {
        };

        /// Find fields recursively
        template<typename ParameterToCheckType, typename... RestFieldTypes>
        struct TFind<false, ParameterToCheckType, RestFieldTypes...>
        {
            static constexpr bool found = isEqualEnum(SearchValue, ParameterToCheckType::Id);
            using next_find_t = TFind<found, RestFieldTypes...>;
            using type = typename vfc::TIf<found, TFound<ParameterToCheckType>, next_find_t>::type::type;
        };

        /// internal type for finding data field
        using find_t = TFind<false, FieldTypes...>;
    public:
        /// result of the searched data field
        using type = typename find_t::type;
    };

    /// internal definition of TBitFieldData. For more details see vfc::TBitFieldData description
    /// @ingroup vfc_group_core_types_bit_field_data
    /// @tparam EnumType the type of enum for the id value
    /// @tparam FieldTypes the given fields
    template<typename EnumType, typename ...FieldTypes>
    class TBitFieldData
    {
    private:
        /// endian policy for bitarray
        using endian_policy_t = CBitArrayViewLittleEndianPolicy;

    public:
        static constexpr uint32_t NumberOfParameters = sizeof...(FieldTypes); // PRQA S 3010 # Technical debt L2 id=01c02af5d0028b1d4038-f0e1a6d7f71a3df6

        static constexpr uint32_t AmountOfBits = TAmountOfBits<FieldTypes...>::value;
        static_assert(0 < AmountOfBits,           "At least one bit must be defined for all field types.");

        static_assert(TIsEnumType<EnumType>::value, "The parameter EnumType must be of type enum.");
        using enum_t = EnumType;

        static_assert(TIDValidator<FieldTypes...>::value,    "The parameters FieldTypes contains inconsistent enumerations, see documentation of TBitFieldData.");
        static_assert(TFieldValidator<FieldTypes...>::value, "Inconsistent FieldTypes parameter, see documentation of TBitFieldData.");

        template<enum_t IDValue>
        struct TParameter
        {
            static_assert((TContainsIDValue<enum_t, IDValue, FieldTypes...>::value), "Requested Id value not contained configured Fields");
            using type = typename TFindFieldType<enum_t, IDValue, FieldTypes...>::type;
        };

    private:
        /// value type should be aligned to  1- 8 Bits -> unit8_t,
        ///                                  9-16 Bits -> unit16_t,
        ///                                 17-32 Bits -> uint32_t,
        ///                                 33-XX Bits -> unit64_t
        /// otherwise unaligned hardware access would take more runtime.
        static constexpr bool use_unit8  = ( 8U >= AmountOfBits);
        static constexpr bool use_unit16 = (16U >= AmountOfBits);
        static constexpr bool use_unit32 = (32U >= AmountOfBits);

        /// value type of storage array
        using value_t = typename TIf<use_unit8, uint8_t,
                            typename TIf<use_unit16, uint16_t,
                                typename TIf<use_unit32, uint32_t,
                                            uint64_t
                                        >::type
                                    >::type
                                >::type;

        /// the amount of bytes, which is necessary to store the whole data
        /// e.g. 9 Bits - 1 = 8 Bits; 8 Bits / 8 Bits = 1 Byte; 1 + 1 = 2 Byte;
        static constexpr uint32_t AmountOfBytes  = ((AmountOfBits - 1U) / CHAR_BIT + 1U);
        /// the size of array, which is necessary to store the whole data
        static constexpr uint32_t AmountOfValues = ((AmountOfBytes - 1U) / sizeof(value_t)) + 1U;

        /// container type for the field data
        using container_t = TCArray<value_t, AmountOfValues>;

    public:
        TBitFieldData() : m_container() // PRQA S 2628 # Technical debt L2 id=00c196d57a624f9b4f1b-f0fd49784a989ba6
        {
            /// empty on purpose
        }

        ~TBitFieldData() = default;

        /// copy constructor
        TBitFieldData(const TBitFieldData& other)
        {
            this->m_container = other.m_container;
        }

        /// move constructor
        TBitFieldData(TBitFieldData&& other)
            : m_container(std::move(other.m_container))
        {
            /// empty on purpose
        }

        /// copy assignment constructor
        TBitFieldData& operator=(const TBitFieldData& other)
        {
            if (this != &other)
            {
                this->m_container = other.m_container;
            }
            return *this;
        }

        /// move assignment constructor
        TBitFieldData& operator=(TBitFieldData&& other)
        {
            if (this != &other)
            {
                m_container = std::move(other.m_container);
            }
            return *this;
        }

        /// get value of the given id
        /// @param[in] IDValue the given id value
        template<enum_t IDValue>
        typename TParameter<IDValue>::type::access_t get() const
        {
            using field_t  = typename TParameter<IDValue>::type;
            using access_t = typename field_t::access_t;

            using BitPosition = TAccumulateFieldsTill<enum_t, IDValue, FieldTypes...>;

            using view_t = TBitArrayView<access_t, BitPosition::value, field_t::AmountOfBits, endian_policy_t>;

            return view_t::getValue(&m_container[0U]);
        }


        /// set value to the bit field of the given id
        /// @param[in] IDValue the given id value
        template<enum_t IDValue>
        void set(typename TParameter<IDValue>::type::access_t f_value)
        {
            using field_t = typename TParameter<IDValue>::type;
            using access_t = typename field_t::access_t;

            using BitPosition = TAccumulateFieldsTill<enum_t, IDValue, FieldTypes...>;

            static constexpr access_t MaxValue {intern::maxValueForBits<access_t, field_t::AmountOfBits>()};
            static constexpr access_t MinValue {intern::minValueForBits<access_t, field_t::AmountOfBits>()};

            vfc::nop(MaxValue);    // only used in assertion below
            vfc::nop(MinValue);    // only used in assertion below
            // check if the given value fits into field
            VFC_ASSERT2((MaxValue >= f_value), "The given value does not fit in the bit field, too large.");
            VFC_ASSERT2((MinValue == 0) || (MinValue <= f_value), "The given value does not fit in the bit field, too small.");

            using view_t = TBitArrayView<access_t, BitPosition::value, field_t::AmountOfBits, endian_policy_t>;

            view_t::setValue(f_value, &m_container[0U]);
        }

    private:
        container_t m_container;
    };
}    // namespace intern end

    //=============================================================================
    /// @class TBitFieldData
    /// @brief
    /// TBitFieldData represent a data structure to group several data, which stored
    /// in any single bit or group of bits. The bit width is custom defined.
    /// To define the following c bit field struct:
    ///
    /// @code
    /// struct cBitField
    /// {
    ///      unsigned int color        : 8;
    ///      unsigned char width       : 4, // Split a byte into 2 fields of 4 bits
    ///                    height      : 4;
    /// } myField;
    /// @endcode
    ///
    /// Using TBitFieldData:
    /// @code
    /// enum MyEnumType {COLOR, WIDTH, HEIGHT};
    /// TBitFieldData<TField<MyEnumType, COLOR,  8, vfc::uint32_t>,
    ///               TField<MyEnumType, WIDTH,  4, vfc::uint16_t>,
    ///               TField<MyEnumType, HEIGHT, 4, vfc::uint16_t>
    ///              > myField;
    /// @endcode
    ///
    /// The advantages of the class TBitFieldData is the memory layout is compiler-independent and
    /// the access to each field of data is aligned.
    ///
    /// @note The amount of bits represented by the TBitFieldData is not meant for huge data and should
    ///       not exceed a size of 16 bytes.
    ///
    /// @note All field types must be unique. It's not allowed to pass N time the same type.
    /// @note All field types must be derived from TField class.
    /// @note The field IDs must be passed in order of monotonic increasing.
    ///
    /// @note TBitFieldData is not concurrency safe. Therefore use the APIs just in sequential context.
    /// @ingroup vfc_group_core_types_bit_field_data
    ///
    /// @tparam FieldType First field of TBitFieldData (at least one field must be defined)
    /// @tparam FieldTypes... N fields of the TBitFieldData.
    template<typename FieldType, typename ...FieldTypes>
    class TBitFieldData
    {
    public:
        /// Enum type, which all field types must base on
        using enum_t = typename FieldType::enum_t;
        /// Base class for the bitfield internal logic.
        using Base_t = intern::TBitFieldData<enum_t, FieldType, FieldTypes...>;
        /// Parameter class for different field
        template<enum_t IDValue>
        using parameter_t = typename Base_t::template TParameter<IDValue>;

        static constexpr uint32_t NumberOfParameters = Base_t::NumberOfParameters;

        static constexpr uint32_t AmountOfBits = Base_t::AmountOfBits;

        /// get value of the given id
        /// @dspec{1998}     The SW component "vfc" shall read and decode the value specified by the given enum value
        ///                  from the internal bit-level storage of the given BitFieldData instance and return the decoded value.
        /// @dsphinx{TBitFieldData - get(), FUNC_SW_VFC_BITFIELD_DATA_GET_ID_VALUE, closed, REQ_SW_VFC_BITFIELD}
        /// @tparam IDValue the given id value
        /// @return the id value
        template<enum_t IDValue>
        typename parameter_t<IDValue>::type::access_t get() const
        {
            return mBase.template get<IDValue>();
        }

        /// get value of the FieldType
        /// @dspecref{1998}
        /// @dsphinx{TBitFieldData - get(), FUNC_SW_VFC_BITFIELD_DATA_GET_FIELD, closed, REQ_SW_VFC_BITFIELD}
        /// @tparam CurrFieldType type of the given field
        /// return the current field
        template<typename CurrFieldType>
        typename CurrFieldType::access_t get() const
        {
            static_assert((TContainsType<CurrFieldType, FieldType, FieldTypes...>::value), "FieldType X of get<X> isn't contained in FieldTypes... .");

            return mBase.template get<CurrFieldType::Id>();
        }

        /// set value to the bit field of the given id
        /// @dspec{1999}     The SW component "vfc" shall encode and store the given value in the bits specified
        ///                  via the given enum value into the internal bit-level storage of the given BitFieldData instance.
        /// @dsphinx{TBitFieldData - set(), FUNC_SW_VFC_BITFIELD_DATA_SET_ID_VALUE, closed, REQ_SW_VFC_BITFIELD}
        /// @tparam IDValue the given id value
        /// @param the given id value to set
        template<enum_t IDValue>
        void set(typename parameter_t<IDValue>::type::access_t f_value)
        {
            mBase.template set<IDValue>(f_value);
        }

        /// set value to the given bit field
        /// @dspecref{1999}
        /// @dsphinx{TBitFieldData - get(), FUNC_SW_VFC_BITFIELD_DATA_SET_FIELD, closed, REQ_SW_VFC_BITFIELD}
        /// @tparam CurrFieldType type of the given field
        /// @param  f_value the given bit field to be set
        template<typename CurrFieldType>
        void set(typename CurrFieldType::access_t f_value)
        {
            static_assert((TContainsType<CurrFieldType, FieldType,  FieldTypes...>::value), "FieldType X of set<X> isn't contained in FieldTypes... .");

            mBase.template set<CurrFieldType::Id>(f_value);
        }
    private:
        /// member for implementation class
        Base_t mBase;
    };

    //=========================================================================
    ///  DOXYGEN DEFGROUP vfc_group_core_types_bit_field_data END
    //-------------------------------------------------------------------------
    /// @}
    //-------------------------------------------------------------------------
}
#endif //VFC_BIT_FIELD_DATA_HPP_INCLUDED
