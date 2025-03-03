/// @copyright Copyright (C) 2017-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief storage class for storing 16bit float data


#ifndef VFC_FLOAT16_STORAGE_HPP_INCLUDED
#define VFC_FLOAT16_STORAGE_HPP_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_types.hpp"    // used for fundamental types
#include "vfc/core/vfc_config.hpp"   // used for predefines for compiler-checks

namespace vfc_cppunit {
    class vfc_float16;
}


namespace vfc
{    // namespace vfc opened

namespace intern
{
    enum class EFloat16Constant : vfc::uint32_t
    {
        NoSignMask32      = 0x7FFFFFFFU,          ///< mask for non-sign bits for float32
        NoSignMask16      = 0x7FFFU,              ///< mask for non-sign bits for float16
        SignMask32        = 0x80000000U,          ///< mask for sign bit for float32
        SignMask16        = 0x8000U,              ///< mask for sign bit for float16
        ExpMask32         = 0x7F800000U,          ///< mask for exponent bits for float32
        ExpMask16         = 0x7C00U,              ///< mask for exponent bits for float16
        MantissaMask32    = 0x007FFFFFU,          ///< mask for mantissa bits for float32
        MantissaMask16    = 0x03FFU,              ///< mask for mantissa bits for float16
        ImplicitMask32    = 0x00800000U,          ///< implicit mantissa bit for float32
        ImplicitMask16    = 0x0400U,              ///< implicit mantissa bit for float16
        InfBits16         = 0x7C00U,              ///< signless bitpattern for infinity
        NaN32             = 0x7FC00000U,          ///< NaN mask for float32
        NaN16             = 0x7E00U,              ///< NaN mask for float16
        SignShift         = 0x10U,                ///< number of bits to shift sign bit from float32 to float16
        MaxExp16          = 0x1FU,                ///< maximum exponent for float16
        ExpShift32   = 0x17U,                     ///< number of bits exponents in float32 are shifted
        ExpShift16   = 0x0AU,                     ///< number of bits exponents in float16 are shifted
        ExpShiftDiff = (ExpShift32 - ExpShift16), ///< difference in shift distance from float32 to float16
        ExpBias32    = 0x7FU,                     ///< bias of exponent value in float32
        ExpBias16    = 0x0FU,                     ///< bias of exponent value in float16
        ExpBiasDiff = (ExpBias32 - ExpBias16),    ///< difference in bias from float32 to float16
        RoundMask = 0x00001FFFU,                  ///< bit which indicates rounding when converting float32 to float16
        EvenBit   = 0x2000U,                      ///< bit to check for the bankers rounding case
        TieCheck  = 0x01000U,                     ///< bit mask used to check for round up, round down or tie case
        RoundMaskUnderflow = 0x00FFFFFFU,         ///< bit which indicates rounding when converting float32 to float16, underflow case
        EvenBitUnderflow   = 0x0001U,             ///< bit to check for the bankers rounding case, underflow case
        TieCheckUnderflow  = 0x00800000U,         ///< bit mask used to check for round up, round down or tie case, underflow case
        MaxValue16 = 0x7BFFU,                     ///< bits pattern of maximum float16 value
        Lowest16 = 0x8001U,                       ///< bits for lowest possible float16 value
        Epsilon16 = 0x1400U,                      ///< bits epsilon for float16
        RoundError16 = 0x3800U                    ///< bits rounding error for float16
    };

    /// templated explicit conversion of enum
    template<typename ValueType>
    static constexpr auto as(const EFloat16Constant f_const) -> ValueType
    {
        return static_cast<ValueType>(f_const);
    }

    template<typename DestType, typename SourceType, class Enable>
    struct BitCastConverter;
} // namespace intern

    enum EcfRound : vfc::int32_t
    {
        NearestToEven ,    ///< bankers rounding: On tie case round to next even number
        ToInfinity,        ///< for positive numbers round to positive infinity for negative numbers to negative infinity
    };

    //=============================================================================
    // E X P O R T E D   C L A S S
    //
    /// @class CFloat16Storage
    /// @brief storage class for low-precision float values, no overloaded operators
    ///
    /// Most hardware with floating point support does support `float32_t` but
    /// sometimes that amount of precision is not needed for a specific
    /// application. Several architectures support the 16bit half-float format
    /// which has 10 mantissa, 5 exponent and 1 sign bit. Using
    /// CFloat16Storage the stored half-float values can be converted to
    /// `float32_t` values and back.
    /// @warning Attention: Conversion from `float32_t` bit to `float16_t` bit follows
    /// with loss of accuracy!
    ///
    /// @see ISO/IEC/IEEE 60559, Edition 1.0, 2011-06, Chapter 3.6, Table 3.5
    //=============================================================================

    class CFloat16Storage
    {
    public:

        /// default constructor
        /// @dspec{1954}     The SW component "vfc" shall construct a Float16 storage instance which is intialized to the value zero.
        /// @dsphinx{CFloat16Storage - default constructor, FUNC_SW_VFC_FLOAT16_STORAGE_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_FLOAT16}
        inline
        constexpr CFloat16Storage() : m_value(0U)
        {
            // intentionally left blank
        }

        /// construct from float32_t, allow implicit construction
        /// @dspec{423}     The SW component "vfc" shall construct a Float16 storage instance from a given float32_t
        ///                 value and a given rounding mode.
        /// @dsphinx{CFloat16Storage - parametrized constructor from float32, FUNC_SW_VFC_FLOAT16_STORAGE_CONSTRUCTOR_FROM_FLOAT32, closed, REQ_SW_VFC_FLOAT16}
        /// @param f_value  the 32bit floating point number to construct the 16bit float from
        /// @param f_roundMode  the rounding mode used during construction
        inline CFloat16Storage(float32_t f_value); // PRQA S 2180 # Technical debt L2 id=00c1349e9cd2a98f4225-17dfff3d375798c3

        /// construct from float32_t, allow implicit construction
        /// @dspec{423}     The SW component "vfc" shall construct a Float16 storage instance from a given float32_t
        ///                 value and a given rounding mode.
        /// @dsphinx{CFloat16Storage - parametrized constructor from float32 with rounding mode provided, FUNC_SW_VFC_FLOAT16_STORAGE_CONSTRUCTOR_FROM_FLOAT32_WITH_ROUNDING_MODE, closed, REQ_SW_VFC_FLOAT16}
        /// @param f_value  the 32bit floating point number to construct the 16bit float from
        /// @param f_roundMode  the rounding mode used during construction
        inline CFloat16Storage(float32_t f_value, EcfRound f_roundMode);

        /// constructor method from integer
        /// @dspec{424}     The SW component "vfc" shall construct and return a Float16 storage instance from a given
        ///                 uint16_t representation value.
        /// @dsphinx{CFloat16Storage - fromUint16(), FUNC_SW_VFC_FLOAT16_STORAGE_FROM_UINT16, closed, REQ_SW_VFC_FLOAT16}
        /// @param f_value  the 16bit integer number to construct the 16bit float from
        /// @return the constructed 16bit float
        static constexpr inline auto fromUint16(const uint16_t& f_value) -> CFloat16Storage;

        /// conversion to float32_t, return extended value with less
        /// mantissa significant bits set to 0
        /// @dspecref{425}
        /// @dsphinx{CFloat16Storage - toFloat32(), FUNC_SW_VFC_FLOAT16_STORAGE_TO_FLOAT32, closed, REQ_SW_VFC_FLOAT16}
        inline auto toFloat32() const -> float32_t;

        /// check if stored number is negative, mostly for tests
        /// @dspec{426}     The SW component "vfc" shall return the bool value "true" if a given Float16 storage
        ///                 instance represents a negative value, otherwise it shall return the bool value "false".
        /// @dsphinx{CFloat16Storage - isNegative(), FUNC_SW_VFC_FLOAT16_STORAGE_IS_NEGATIVE, closed, REQ_SW_VFC_FLOAT16}
        /// @return true if 16bit is negative, otherwise false
        inline bool isNegative() const;

    private:

        constexpr explicit inline CFloat16Storage(const uint16_t& f_value) : m_value(f_value)
        {
            // intentionally left blank
        }

        /// apply enabled rounding mode for tie case
        static inline int32_t
        calcRoundOffset(uint32_t f_check_pattern, uint32_t f_check_bit, EcfRound f_roundMode);

        /// union for alias-safe conversions between float32_t and uint32_t
        union Ufui32_t // PRQA S 2176 # Technical debt L2 id=00c1aa2395911c9e467a-4ef8c218878c4a3e // PRQA S 2406 # Technical debt L4 id=00c1254bc29af7284778-4204d1f1e654cc1f
        {
            float32_t m_float32;
            uint32_t  m_uint32;
        };

        using EConstant = intern::EFloat16Constant;

        /// templated explicit conversion of enum
        // qacpp-1724-R3: Private method is called only from public template member function.
        template<typename ValueType>
        static constexpr auto as(const EConstant f_const) -> ValueType // PRQA S 1724 # R3
        {
            return intern::as<ValueType>(f_const);
        }

        uint16_t m_value;
        // qacpp-2107-R1: Friend declaration for testing purposes.
        friend class ::vfc_cppunit::vfc_float16; // PRQA S 2107 # R1

        // qacpp-2107-R2: Friend Declaration needed for limited, specific access to members.
        template <typename, typename, typename>
        friend struct vfc::intern::BitCastConverter; // PRQA S 2107 # R2
    }; // class CFloat16Storage


#if defined(VFC_NATIVE_FLOAT16_TYPE)
    /// wrapper to align interface to CFloat16Storage
    /// disallow arithmetic operations
    class CF16NativeStorage
    {
    public:
        /// default constructor
        /// @dspecref{1954}
        /// @dsphinx{CF16NativeStorage - default constructor, FUNC_SW_VFC_CF16_NATIVE_STORAGE_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_FLOAT16}
        inline
        constexpr CF16NativeStorage() : m_value(0.0F)
        {
            // intentionally left blank
        }

        /// construct from float32_t, allow implicit construction
        /// @dspecref{423}
        /// @dsphinx{CF16NativeStorage - parametrized constructor from float32, FUNC_SW_VFC_CF16_NATIVE_STORAGE_CONSTRUCTOR_FROM_FLOAT32, closed, REQ_SW_VFC_FLOAT16}
        /// @param f_value  the 32bit floating point number to construct the 16bit float from
        inline
        constexpr CF16NativeStorage(float32_t f_value) : m_value(f_value)
        {
            // intentionally left blank
        }

        /// constructor with explicit rounding mode is not available in CF16NativeStorage
        CF16NativeStorage(float32_t f_value, EcfRound f_roundMode) = delete;

        /// conversion form uint16_t not available in CF16NativeStorage
        static inline auto fromUint16(const uint16_t& f_value) -> CFloat16Storage = delete;

        /// conversion to float32_t, return extended value with less
        /// mantissa significant bits set to 0
        /// @dspecref{425}
        /// @dsphinx{CF16NativeStorage - toFloat32(), FUNC_SW_VFC_CF16_NATIVE_STORAGE_TO_FLOAT32, closed, REQ_SW_VFC_FLOAT16}
        inline auto toFloat32() const -> float32_t
        {
            return static_cast<float32_t>(m_value);
        }

        /// check if stored number is negative, mostly for tests
        /// @dspecref{426}
        /// @dsphinx{CF16NativeStorage - isNegative(), FUNC_SW_VFC_CF16_NATIVE_STORAGE_IS_NEGATIVE, closed, REQ_SW_VFC_FLOAT16}
        /// @return true if 16bit is negative, otherwise false
        inline bool isNegative() const
        {
            return toFloat32() < 0.0F;
        }

    private:
        VFC_NATIVE_FLOAT16_TYPE m_value;

        // qacpp-2107-R2: Friend Declaration needed for limited, specific access to members.
        friend inline bool isNAN (const CF16NativeStorage& f_value); // PRQA S 2107 # R2

        // qacpp-2107-R2: Friend Declaration needed for limited, specific access to members.
        template <typename, typename, typename> friend struct vfc::intern::BitCastConverter; // PRQA S 2107 # R2
    };

    using float16_storage_t = CF16NativeStorage;

    /// @dsphinx{isNAN(), FUNC_SW_VFC_FLOAT16_NATIVE_STORAGE_IS_NAN, closed, REQ_SW_VFC_FLOAT16}
    /// Overload function for vfc::isNAN for the type CF16NativeStorage
    /// @param f_value to be checked for isNAN.
    /// @return true, if f_value is NAN, else false
    inline bool isNAN (const CF16NativeStorage& f_value);
#else
    using float16_storage_t = CFloat16Storage;
#endif

    /// @dsphinx{isNAN(), FUNC_SW_VFC_FLOAT16_STORAGE_IS_NAN, closed, REQ_SW_VFC_FLOAT16}
    /// Overload function for vfc::isNAN for the type CFloat16Storage
    /// @param f_value to be checked for isNAN.
    /// @return true, if f_value is NAN, else false
    inline bool isNAN (const CFloat16Storage& f_value);

} // namespace vfc closed


#include "vfc/core/vfc_float16_storage.inl"

#endif //VFC_FLOAT16_STORAGE_HPP_INCLUDED
