//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  @copyright (c) 2011 - 2018 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================
//  P R O J E C T   I N F O R M A T I O N
//-----------------------------------------------------------------------------
//     Projectname: vfc
//  Target systems: all
//       Compilers: ISO std compliant
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: Thomas Jaeger
//  Department: CC-DA/ENV1
//=============================================================================
/// @swcomponent vfc
/// @file  vfc_bit_array_view_intern.hpp
/// @brief Internal implementation file for bit-level access, no public APIs
//=============================================================================

#ifndef VFC_BIT_ARRAY_VIEW_INTERN_HPP_INCLUDED
#define VFC_BIT_ARRAY_VIEW_INTERN_HPP_INCLUDED

#include "vfc/core/vfc_algorithm.hpp"       // using vfc::min
#include "vfc/core/vfc_bitalgo.hpp"         // using vfc::smallestPow2, vfc::largestPow2
#include "vfc/core/vfc_endianess.hpp"       // using convert...ToSystem
#include "vfc/core/vfc_metaprog.hpp"        // using TIf, TSigned2Unsigned
#include "vfc/core/vfc_types.hpp"           // using vfc::int32, vfc::uint8
#include "vfc/core/vfc_type_traits.hpp"     // using vfc::TIsUnsignedArithmetic

namespace vfc
{

    namespace intern
    {

        /// maximum number of bytes to read/write with largest standard data type
        constexpr const uint32_t MaxAlignedReadBytes = sizeof(vfc::uint64_t);

        template<typename ValueType>
        struct TAllBits;

        template<> struct TAllBits<int8_t> : public TIntegralConstant<int8_t,-1> {};
        template<> struct TAllBits<uint8_t> : public TIntegralConstant<uint8_t, 0xFFU> {};
        template<> struct TAllBits<int16_t> : public TIntegralConstant<int16_t,-1> {};
        template<> struct TAllBits<uint16_t> : public TIntegralConstant<uint16_t, 0xFFFFU> {};
        template<> struct TAllBits<int32_t> : public TIntegralConstant<int32_t,-1> {};
        template<> struct TAllBits<uint32_t> : public TIntegralConstant<uint32_t, 0xFFFFFFFFU> {};
        template<> struct TAllBits<int64_t> : public TIntegralConstant<int64_t,-1> {};
        template<> struct TAllBits<uint64_t> : public TIntegralConstant<uint64_t, 0xFFFFFFFFFFFFFFFFU> {};

        /// generate bit-mask where the lowest lengthValue bit are set to 1, all other bit to 0
        /// @tparam ValueType integral type of the mask to be created
        /// @param f_lengthValue number of consecutive 1 bits in mask to be generated
        /// @return bit-mask where the lowest lengthValue bit are set to 1, all other bit to 0
        template<class ValueType>
        constexpr
        const ValueType genMask(vfc::uint32_t f_lengthValue)
        {
            static_assert(true == TIsIntegral<ValueType>::value, "Only integral types allowed as mask value");
            static_assert(TIsUnsignedArithmetic<ValueType>::value || static_cast<ValueType>(~0ULL >> (64 - sizeof(ValueType) * CHAR_BIT)) == -1,
                         "Assumption about signed conversion broken");

            using uintType = typename vfc::TSigned2Unsigned<ValueType>::type;

            // Returns zero or the full bit mask if the boundary condition is met,
            // in all other cases the full bit mask is shifted to the right by the specified number.
            return 0U == f_lengthValue ? static_cast<ValueType>(0) : (sizeof(ValueType) * CHAR_BIT) <= f_lengthValue ? TAllBits<ValueType>::value :
                static_cast<ValueType>(static_cast<uintType>(TAllBits<uintType>::value >> static_cast<vfc::uint32_t>((sizeof(ValueType) * CHAR_BIT) - f_lengthValue)));
        }

        template<typename ValueType, vfc::int32_t NumBits>
        constexpr ValueType maxValueForBits()
        {
            using isUnsigned = TIsUnsignedArithmetic<ValueType>;
            using radix = vfc::TIntegralConstant<ValueType, vfc::numeric_limits<ValueType>::radix>;
            static_assert(radix::value == 2, "Binary numeric type expected.");
            return vfc::TPower<radix::value, isUnsigned::value ? NumBits : NumBits - 1>::value_ui64 - ValueType{1};
        }

        template<typename ValueType, vfc::int32_t NumBits, vfc::enable_if_t<vfc::TIsSignedArithmetic<ValueType>::value, bool> = true>
        constexpr ValueType minValueForBits()
        {
            using radix = vfc::TIntegralConstant<ValueType, vfc::numeric_limits<ValueType>::radix>;
            static_assert(radix::value == 2, "Binary numeric type expected.");
            return -static_cast<ValueType>(vfc::TPower<radix::value, NumBits-1>::value_ui64);
        }

        template<typename ValueType, vfc::int32_t NumBits, vfc::enable_if_t<vfc::TIsUnsignedArithmetic<ValueType>::value, bool> = true>
        constexpr ValueType minValueForBits()
        {
            return vfc::typedZero<ValueType>();
        }


        /// calculate the largest size of the access that can read the start of
        /// f_numBytesToReadBytes bytes at f_alignOffset.
        /// @param[in] f_alignOffset lowest bits of pointer address (pointer modulo MaxAlignedReadBytes)
        /// @param[in] f_numBytesToRead number of total bytes to read
        /// @return[uint32_t] number of bytes that can be read with an aligned access
        ///
        /// Example:
        /// Mem: 012345670123456 (bytes)
        /// read .xxxxxxxxxx.... f_alignOffset = 1, f_numBytesToRead = 10
        /// res  .1............. must read single byte (to stay in bounds)
        /// read ..xxxxxxxxxx... f_alignOffset = 2, f_numBytesToRead = 10
        /// res  ..22........... can use 2-byte aligned access
        /// read ....xxxxxxx.... f_alignOffset = 4, f_numBytesToRead = 7
        /// res  ....4444....... can use 4-byte aligned access, but not 8 bytes
        /// read ....x.......... f_alignOffset = 4, f_numBytesToRead = 1
        /// res  ....1.......... alignment is good, but use 1-byte access to stay in bounds
        inline
        constexpr
        uint32_t maxSizeOfAlignedAccess(vfc::uint32_t f_alignOffset, vfc::uint32_t f_numBytesToRead)
        {
            return vfc::min(largestPow2(f_numBytesToRead), // maximum size that is needed
                            (smallestPow2(f_alignOffset) == 0U ? MaxAlignedReadBytes :
                             smallestPow2(f_alignOffset)));
        }

        /// Metaprogramming type:
        /// @tparam AlignOffsetModulus the current alignment offset modulus
        /// @tparam TotalBytesToRead the number of total bytes to read it returns the type to read next.
        template<vfc::uint32_t AlignOffsetModulus, vfc::uint32_t TotalBytesToRead>
        struct TAlignedAccessType
        {
            static_assert(AlignOffsetModulus <= MaxAlignedReadBytes, "AlignOffsetModulus must be <= MaxAlignedReadBytes");

            static constexpr uint32_t NumBytesNextRead = maxSizeOfAlignedAccess(AlignOffsetModulus, TotalBytesToRead);
            static_assert(0U < NumBytesNextRead, "NumBytesNextRead must be bigger then 0U");

            using type = typename TIf<(8U==NumBytesNextRead), uint64_t,
                        typename TIf<(4U==NumBytesNextRead), uint32_t,
                            typename TIf<(2U==NumBytesNextRead), uint16_t, uint8_t>::type
                            >::type
                        >::type;
        };

        /// Metaprogramming type:
        /// @param[in] NumBytes the number of bytes to access, return a type that can hold the intermediate results
        template<vfc::uint32_t NumBytes>
        struct TUnsignedAccessType
        {
            static_assert(9U>=NumBytes, "No type available to store more than 9 bytes");
            using type = typename TIf<(4U>=NumBytes), uint32_t, uint64_t>::type;
        };


        /// See @LeftRightShift
        template< typename ResultType, uint32_t LeftShiftValue, uint32_t RightShiftValue, bool LeftBiggerThanRight >
        struct LeftRightShiftImpl
        {
            static inline
            auto shift( ResultType f ) -> ResultType { return (f << (LeftShiftValue - RightShiftValue)); }
        };


        template< typename ResultType, uint32_t LeftShiftValue, uint32_t RightShiftValue >
        struct LeftRightShiftImpl< ResultType, LeftShiftValue, RightShiftValue, false >
        {
            static inline
            auto shift( ResultType f ) -> ResultType { return (f >> (RightShiftValue - LeftShiftValue)); }
        };


        template< typename ResultType, uint32_t LeftShiftValue >
        struct LeftRightShiftImpl< ResultType, LeftShiftValue, LeftShiftValue, false >
        {
            static inline
            auto shift( ResultType f ) -> ResultType { return f; }
        };


        /// LeftRightShift: Function to shift a value by `LeftShiftValue` to the left and by `RightShiftValue` to the
        /// right. Uses above specializations to select the implementation of `shift()`.
        /// @tparam LeftShiftValue number of bits to shift to the left.
        /// @tparam RightShiftValue number of bits to shift to the right.
        /// @param[in] f Raw value to be shifted.
        /// @return The shifted value.
        template< typename ResultType, uint32_t LeftShiftValue, uint32_t RightShiftValue >
        struct LeftRightShift
            :LeftRightShiftImpl<ResultType, LeftShiftValue, RightShiftValue, (LeftShiftValue > RightShiftValue)>
        {};



        /// policy class for big endian representation
        /// Example on little endian system:
        /// For uint32_t testvalue = 0x55d6ea8d
        /// Memory layout on little endian system:
        /// 76543210765432107654321076543210 (bits index with MSB first)
        /// 0       1       2       3        (bytes index)
        /// 8   d   e   a   d   6   5   5    (hex value)
        /// Bit arrays of 12 bits of big endian representation:
        /// 0           1           2        (bit array index)
        /// \----  ----/\----  ----/
        ///      \/          \/
        ///    0x8de        0xad6            (bit array value)
        ///
        /// Memory layout on big endian system:
        /// 76543210765432107654321076543210 (bits index with LSB first)
        /// 0       1       2       3        (bytes index)
        /// 5   5   d   6   e   a   8   d    (hex value)
        /// Bit arrays of 12 bits of big endian representation:
        /// 0           1           2        (bit array index)
        /// \----  ----/\----  ----/
        ///      \/           \/
        ///    0x55d         0x6ea           (bit array value)
        class CBitArrayViewBigEndianPolicy
        {
        public:
            /// Number of bytes to be shifted
            /// @param[in] NumBytesRemaining the number of bytes to be shifted
            /// @param[in] AccessTypeSize the number of bytes of access type
            /// @return the shifted bytes
            static constexpr
            vfc::uint32_t calcShiftBytes(vfc::uint32_t, vfc::uint32_t NumBytesRemaining, vfc::uint32_t AccessTypeSize)
            {
                return NumBytesRemaining - AccessTypeSize;
            }

            /// @tparam ArgType type of the given argument
            /// @param[in] f_arg number to be convert to system order
            /// @return the passed argument converted to system order
            template <class ArgType>
            static inline
            ArgType convToSystemOrder(const ArgType& f_arg)
            {
                return vfc::convertBigEndianToSystem(f_arg);
            }

            /// @tparam ArgType type of the given argument
            /// @param[in] f_arg number to be convert from system order to big endian
            /// @return ArgType  the passed argument converted from system order to big endian
            template <class ArgType>
            static inline
            ArgType convFromSystemOrder(const ArgType& f_arg)
            {
                return vfc::convertSystemToBigEndian(f_arg);
            }
        };

        /// policy class for little endian representation
        /// Example on little endian system:
        /// For uint32_t testvalue = 0x55d6ea8d
        /// Memory layout on little endian system:
        /// 01234567012345670123456701234567 (bits index with LSB first)
        /// 0       1       2       3        (bytes index)
        /// d   8   a   e   6   d   5   5    (hex value)
        /// Bit arrays of 12 bits of little endian representation:
        /// 0           1           2        (bit array index)
        /// \----  ----/\----  ----/
        ///      \/          \/
        ///    0xa8d        0xd6e           (bit array value)
        ///
        /// Memory layout on big endian system:
        /// 01234567012345670123456701234567 (bits index with LSB first)
        /// 0       1       2       3        (bytes index)
        /// 5   5   6   d   a   e   d   8    (hex value)
        /// Bit arrays of 12 bits of little endian representation:
        /// 0           1           2        (bit array index)
        /// \----  ----/\----  ----/
        ///      \/          \/
        ///    0x655        0xead           (bit array value)
        class CBitArrayViewLittleEndianPolicy
        {
        public:
            /// Number of bytes to be shfted
            /// @param[in] NumBytesToRead the number of bytes to be read
            /// @param[in] NumBytesRemaining the remaining number of bytes to be shifted
            /// @return the shifted bytes
            static constexpr
            vfc::uint32_t calcShiftBytes(vfc::uint32_t NumBytesToRead, vfc::uint32_t NumBytesRemaining, vfc::uint32_t )
            {
                return NumBytesToRead - NumBytesRemaining;
            }

            /// @tparam ArgType type of the given argument
            /// @param[in] f_arg number to be convert to system order
            /// @return ArgType the passed argument converted to system order
            template <class ArgType>
            static inline
            ArgType convToSystemOrder(const ArgType& f_arg)
            {
                return vfc::convertLittleEndianToSystem(f_arg);
            }

            /// @param[in] ArgType type of the given argument
            /// @param[in] f_arg number to be convert from system order to little endian
            /// @return ArgType the passed argument converted from system order to little endian
            template <class ArgType>
            static inline
            ArgType convFromSystemOrder(const ArgType& f_arg)
            {
                return vfc::convertSystemToLittleEndian(f_arg);
            }
        };

        /// common constants for both little and big endian case
        /// @tparam StartBitValue first bit of the accessed bit range
        /// @tparam LengthValue number of bits of the accessed bit range
        template<vfc::uint32_t StartBitValue, vfc::uint32_t LengthValue>
        struct TBitArrayViewBaseConstants
        {
            // position (0-based) of bit within first byte to read
            static constexpr vfc::uint32_t LSBBitPosInByte = StartBitValue % CHAR_BIT;
            static constexpr vfc::uint32_t TotalNumBytesToRead = (((LengthValue + LSBBitPosInByte) - 1U) / CHAR_BIT) + 1U;
        };

        /// constants class
        /// @tparam StartBitValue  first bit of the accessed bit range
        /// @tparam LengthValue  number of bits of the accessed bit range
        /// @tparam EndianessPolicyType  the endianess policy
        template<vfc::uint32_t StartBitValue, vfc::uint32_t LengthValue, class EndianessPolicyType>
        struct TBitArrayViewConstants
        {
            // empty on purpose
            // EndianessPolicyType should be CBitArrayViewBigEndianPolicy or CBitArrayViewLittleEndianPolicy
        };

        /// constants class for little endian representation
        /// @tparam StartBitValue  first bit of the accessed bit range
        /// @tparam LengthValue  number of bits of the accessed bit range
        template<vfc::uint32_t StartBitValue, vfc::uint32_t LengthValue>
        struct TBitArrayViewConstants<StartBitValue, LengthValue, CBitArrayViewLittleEndianPolicy> :
            public TBitArrayViewBaseConstants<StartBitValue,LengthValue>
        {
            static constexpr vfc::uint32_t FirstByteToRead = StartBitValue / CHAR_BIT;
        };

        /// constants class for big endian representation
        /// @tparam StartBitValue  first bit of the accessed bit range
        /// @tparam LengthValue  number of bits of the accessed bit range
        template<vfc::uint32_t StartBitValue, vfc::uint32_t LengthValue>
        struct TBitArrayViewConstants<StartBitValue, LengthValue, CBitArrayViewBigEndianPolicy> :
            public TBitArrayViewBaseConstants<StartBitValue,LengthValue>
        {
            using Base_t = TBitArrayViewBaseConstants<StartBitValue,LengthValue>;
            // BigEndian -> subsequent bytes have _lower_ addresses than byte with lsb
            static constexpr vfc::uint32_t FirstByteToRead = (StartBitValue / CHAR_BIT) - (((LengthValue + Base_t::LSBBitPosInByte) - 1U) / CHAR_BIT);
        };

        /// View class for bit ranges in memory
        ///
        /// Example on big endian system:
        /// For uint32_t testvalue = 0x55d6ea8d
        /// Memory layout on little endian system:
        /// Represent the memory layout with LSB first
        /// 01234567012345670123456701234567 (bits index)
        /// 0       1       2       3        (bytes index)
        /// 5   5   6   d   a   e   d   8    (hex value)
        /// To access the following bits in a bit array of little endian representation:
        /// ....xxxxxxxxxxxxxxxx............ StartBitValue = 4,  LengthValue = 16
        ///     \------  ------/
        ///            \/
        ///          0xad65                  (bit array value)
        /// Represent the memory layout with MSB first
        /// 76543210765432107654321076543210 (bits index)
        /// 0       1       2       3        (bytes index)
        /// 5   5   d   6   e   a   8   d    (hex value)
        /// To access the following bits in a bit array of big endian representation:
        /// ....xxxxxxxxxxxxxxxx............ StartBitValue = 20,  LengthValue = 16
        ///     \------  ------/
        ///            \/
        ///          0x5d6e                  (bit array value)
        ///
        /// Example on little endian system:
        /// For uint32_t testvalue = 0x55d6ea8d
        /// Memory layout on little endian system:
        /// Represent the memory layout with LSB first
        /// 01234567012345670123456701234567 (bits index)
        /// 0       1       2       3        (bytes index)
        /// d   8   a   e   6   d   5   5    (hex value)
        /// To access the following bits in a bit array of little endian representation:
        /// ....xxxxxxxxxxxxxxxx............ StartBitValue = 4,  LengthValue = 16
        ///     \------  ------/
        ///            \/
        ///          0x6ea8                  (bit array value)
        /// Represent the memory layout with MSB first
        /// 76543210765432107654321076543210 (bits index)
        /// 0       1       2       3        (bytes index)
        /// 8   d   e   a   d   6   5   5    (hex value)
        /// To access the following bits in a bit array of big endian representation:
        /// ....xxxxxxxxxxxxxxxx............ StartBitValue = 20,  LengthValue = 16
        ///     \------  ------/
        ///            \/
        ///          0xdead                  (bit array value)
        /// @tparam ValueType of the source or destination type represented in the bit range
        /// @tparam StartBitValue first bit of the bit array to be accessed
        /// @tparam LengthValue number of bits of the accessed bit range
        /// @tparam EndianessPolicyType Polycy class for big/little endian representations
        template<class ValueType, vfc::uint32_t StartBitValue, vfc::uint32_t LengthValue, class EndianessPolicyType>
        class TBitArrayView
        {
        private:
            static constexpr vfc::uint32_t LengthVal = LengthValue;
            static_assert( LengthVal <= (sizeof(ValueType) * CHAR_BIT), "Desired number of bits do not fit in return value type.");
            static_assert( true == vfc::TIsPOD<ValueType>::value, "Complex data types are not supported with single bit access.");

            using Consts_t = TBitArrayViewConstants<StartBitValue, LengthVal, EndianessPolicyType>;

            static constexpr vfc::uint32_t TotalNumBytesToRead = Consts_t::TotalNumBytesToRead;
            static constexpr vfc::uint32_t LSBBitPosInByte = Consts_t::LSBBitPosInByte;
            static constexpr vfc::uint32_t FirstByteToRead  = Consts_t::FirstByteToRead;

            using raw_result_t = typename TUnsignedAccessType<TotalNumBytesToRead>::type; // Chooses uint32_t or uint64_t

        public:

            /// get the value represented in the bit range at the given data pointer
            /// @tparam StorageType pointer to the start of the memory
            /// @return[ValueType] decoded value as specified by class template parameters
            template<typename StorageType>
            static inline
            ValueType getValue(const StorageType* f_data_p)
            {
                constexpr uint32_t StorageAlignment = TAlignmentOf<StorageType>::value;
                using AlignmentIsStatic_t = typename TIf<largestPow2(TotalNumBytesToRead) <= StorageAlignment,
                                                  true_t, false_t>::type;

                const raw_result_t raw_value = readBytesAligned<StorageType>(f_data_p, AlignmentIsStatic_t());

                const ValueType mask = genMask<ValueType>(LengthVal);
                return signExtend(raw_value & static_cast<raw_result_t>(mask), typename vfc::TInt2Boolean<vfc::TIsUnsignedArithmetic<ValueType>::value>::type());
            }

            /// set the value in the bit range at the given data pointer to the given value
            /// @tparam StorageType pointer to the start of the memory
            /// @param[in] f_value value to encode
            /// @param[in] f_data_p pointer to the start of the memory
            template<typename StorageType>
            static inline
            void setValue(ValueType f_value, StorageType* f_data_p)
            {
                constexpr uint32_t StorageAlignment = TAlignmentOf<StorageType>::value;
                using AlignmentIsStatic_t = typename TIf<largestPow2(TotalNumBytesToRead) <= StorageAlignment,
                                      true_t, false_t>::type;
                const ValueType mask = genMask<ValueType>(LengthVal);
                writeBytesAligned<StorageType>(f_value & mask, f_data_p, AlignmentIsStatic_t()); // PRQA S 3003 # Technical debt L2 id=00c151a502b3589e4dab-9bc9624616fb2106 // PRQA S 3006 # Technical debt L2 id=00c14065bc425f054b1b-7976f81c318bb739 // PRQA S 3010 # Technical debt L2 id=00c1e90d8d3ec3c14b54-84f7dfeccd12db87
            }

        private:

            /// read aligned bytes from storage, static alignment case
            /// @param StorageType pointer to the start of the memory
            /// @param[in] f_data_p pointer to the start of the storage memory
            /// @return[raw_result_t] decoded raw (unsigned) bits
            template<typename StorageType>
            static inline
            raw_result_t readBytesAligned(const StorageType* f_data_p, true_t)
            {
                using Loop_t = TLoop<FirstByteToRead % MaxAlignedReadBytes, TotalNumBytesToRead>;
                const void* const f_void_data_p = static_cast<const void*>(f_data_p);
                const uint8_t* const l_firstByte_p = static_cast<const uint8_t*>(f_void_data_p) + FirstByteToRead; // PRQA S 3705 # Technical debt L2 id=01c04bf589e9e6654b0f-8bdd48648d7d21a5
                return Loop_t::read_first(l_firstByte_p);
            }

            /// read aligned bytes from storage, dynamic alignment case (must check address bits)
            /// @param StorageType pointer to the start of the memory
            /// @param[in] f_data_p pointer to the start of the storage memory
            /// @return[raw_result_t] decoded raw (unsigned) bits
            template<typename StorageType>
            static inline
            raw_result_t readBytesAligned(const StorageType* f_data_p, false_t)
            {
                const void* const f_void_data_p = static_cast<const void*>(f_data_p);
                const uint8_t* const l_firstByte_p = static_cast<const uint8_t*>(f_void_data_p) + FirstByteToRead; // PRQA S 3705 # Technical debt L2 id=01c082cf69fb7f1e47e9-8bdd48648d7d21a5

                // must use reinterpret_cast here to convert pointer to integer type
                const uint32_t l_lowBits = (reinterpret_cast<uint64_t>(f_void_data_p) & 0x7U) + FirstByteToRead; // PRQA S 3044 # Technical debt L2 id=01c0776a956da14846eb-08980c7c683cdc84 // PRQA S 3010 # Technical debt L2 id=01c011bb1617159c4a30-1c9a0297e61d53ae
                raw_result_t res = 0;
                switch(l_lowBits % 8U)
                {
                    case 0:
                    {
                        res = TLoop<0, TotalNumBytesToRead>::read_first(l_firstByte_p);
                        break;
                    }
                    case 1:
                    {
                        res = TLoop<1, TotalNumBytesToRead>::read_first(l_firstByte_p);
                        break;
                    }
                    case 2:
                    {
                        res = TLoop<2, TotalNumBytesToRead>::read_first(l_firstByte_p);
                        break;
                    }
                    case 3:
                    {
                        res = TLoop<3, TotalNumBytesToRead>::read_first(l_firstByte_p);
                        break;
                    }
                    case 4:
                    {
                        res = TLoop<4, TotalNumBytesToRead>::read_first(l_firstByte_p);
                        break;
                    }
                    case 5:
                    {
                        res = TLoop<5, TotalNumBytesToRead>::read_first(l_firstByte_p);
                        break;
                    }
                    case 6:
                    {
                        res = TLoop<6, TotalNumBytesToRead>::read_first(l_firstByte_p);
                        break;
                    }
                    case 7:
                    {
                        res = TLoop<7, TotalNumBytesToRead>::read_first(l_firstByte_p);
                        break;
                    }
                    default:
                    {
                        break; // PRQA S 2880 # Technical debt L2 id=00c1e6dec3e0aa0f40e8-619148898b1df507
                    }
                }
                return res;
            }

            /// extend the sign from unsigned raw value to signed ValueType
            /// @param[in] f unsigned input value
            /// @return sign extended value
            static inline
            ValueType signExtend(raw_result_t f, vfc::false_t)
            {
                using unsigned_valuetype = typename TSigned2Unsigned<ValueType>::type;

                const unsigned_valuetype ShiftValue = (sizeof(unsigned_valuetype) * CHAR_BIT) - LengthVal;
                const unsigned_valuetype f_leftShift= static_cast<unsigned_valuetype>(f) << ShiftValue; // PRQA S 3010 # Technical debt L2 id=00c1768e8ef88d94475b-f01e17aa4d866ac3

                return static_cast<ValueType>(f_leftShift) >> ShiftValue; // PRQA S 3003 # Technical debt L2 id=00c17d2f175205f54948-b5766001fedf3ced // PRQA S 3010 # Technical debt L2 id=00c1f7c3f9a4a68a4a4b-49d434f54e88a9cb
            }

            /// extend the sign from unsigned raw value to unsigned ValueType, i.e. pass value unchanged
            /// @param[in] f unsigned input value
            /// @return unsigned output value
            static inline
            ValueType signExtend(raw_result_t f, vfc::true_t)
            {
                return static_cast<ValueType>(f);
            }

            /// write aligned bytes to storage, static alignment case
            /// @param StorageType pointer to the start of the memory
            /// @param[in] f_value value to be stored
            /// @param[in] f_data_p pointer to the start of the storage memory
            template<typename StorageType>
            static inline
            void writeBytesAligned(const ValueType f_value, StorageType* f_data_p, true_t)
            {
                using Loop_t = TLoop<FirstByteToRead % MaxAlignedReadBytes, TotalNumBytesToRead>;
                void* const f_void_data_p = static_cast<void*>(f_data_p);
                uint8_t* const l_firstByte_p = static_cast<uint8_t*>(f_void_data_p) + FirstByteToRead; // PRQA S 3705 # Technical debt L2 id=01c0f622d7db8ea64694-0741f64d9060b8c6
                Loop_t::write_first(f_value, l_firstByte_p);
            }

            /// write aligned bytes to storage, dynamic alignment case (must check address bits)
            /// @param StorageType pointer to the start of the memory
            /// @param[in] f_value value to be stored
            /// @param[in] f_data_p pointer to the start of the storage memory
            template<typename StorageType>
            static inline
            void writeBytesAligned(const ValueType f_value, StorageType* f_data_p, false_t)
            {
                void* const f_void_data_p = static_cast<void*>(f_data_p);
                uint8_t* const l_firstByte_p = static_cast<uint8_t*>(f_void_data_p) + FirstByteToRead; // PRQA S 3705 # Technical debt L2 id=01c0cbad760fbf914183-0741f64d9060b8c6

                // must use reinterpret_cast here to convert pointer to integer type
                const uint32_t l_lowBits = (reinterpret_cast<uint64_t>(f_void_data_p) & 0x7U) + FirstByteToRead; // PRQA S 3044 # Technical debt L2 id=01c0ce482cecdfce4ab1-08980c7c683cdc84 // PRQA S 3010 # Technical debt L2 id=01c0cde01a9893194304-1c9a0297e61d53ae
                switch(l_lowBits % 8U) {
                    case 0:
                    {
                        TLoop<0, TotalNumBytesToRead>::write_first(f_value, l_firstByte_p);
                        break;
                    }
                    case 1:
                    {
                        TLoop<1, TotalNumBytesToRead>::write_first(f_value, l_firstByte_p);
                        break;
                    }
                    case 2:
                    {
                        TLoop<2, TotalNumBytesToRead>::write_first(f_value, l_firstByte_p);
                        break;
                    }
                    case 3:
                    {
                        TLoop<3, TotalNumBytesToRead>::write_first(f_value, l_firstByte_p);
                        break;
                    }
                    case 4:
                    {
                        TLoop<4, TotalNumBytesToRead>::write_first(f_value, l_firstByte_p);
                        break;
                    }
                    case 5:
                    {
                        TLoop<5, TotalNumBytesToRead>::write_first(f_value, l_firstByte_p);
                        break;
                    }
                    case 6:
                    {
                        TLoop<6, TotalNumBytesToRead>::write_first(f_value, l_firstByte_p);
                        break;
                    }
                    case 7:
                    {
                        TLoop<7, TotalNumBytesToRead>::write_first(f_value, l_firstByte_p);
                        break;
                    }
                    default:
                    {
                        break; // PRQA S 2880 # Technical debt L2 id=00c115a313c1e2d443e5-619148898b1df507
                    }
                }
            }

            //=========================================================================
            // TLoop<>
            //-------------------------------------------------------------------------
            /// @struct vfc::TLoop<>
            /// Loop over the data accessing parts with the largest datatype that
            /// allows aligned access.
            ///
            /// Address mod8: 0123456701234567
            /// Read Bytes : .xxxxxxxxxx.....
            /// Bytes/read : .1224444221.....
            ///
            /// The read is split into 4 reads of 1 byte, 2 bytes, 4 bytes, and 1 byte each.
            ///
            /// Shift each part to the correct position within the
            /// target type and merge the parts together.
            ///
            /// Example for 7 Bytes access (Little Endian: StartBit 4 / Length 56; Big Endian: StartBit 52 / Length 56)
            /// Values in memory : 8877665544332211
            /// Read three parts :  11111111222233     1 - uint32; 2 - uint16; 3 - uint8
            ///
            /// Little Endian interpretation:
            ///             0000000011111111 start at lowest byte
            ///             0000222200000000 <<- shift sizeof(1st part)
            ///             0033000000000000 <<- shift sizeof(1st part) + sizeof (2nd part)
            /// merged      0012233445566778
            /// Big Endian interpretation:
            ///             0011111111000000 <<- shift readbytes - sizeof(1st part)
            ///             0000000000222200 <<- shift readbytes - (sizeof(1st part) + sizeof(2nd part))
            ///             0000000000000033 <<- shift readbytes - (sizeof(1st part) + sizeof(2nd part) + sizeof(3rd part))
            /// merged      0087766554433221
            /// (every part is of course also shifted according to the LSB bit amount)
            ///
            /// @tparam AlignOffsetModulus the current alignment offset modulus
            /// @tparam NumBytesRemaining number of bytes still have to be processed
            //=========================================================================
            template<vfc::uint32_t AlignOffsetModulus,    //< initial alignment
                     vfc::uint32_t NumBytesRemaining = TotalNumBytesToRead >
            class TLoop
            {
            public:
                /// number of bytes that still need to be processed
                static constexpr uint32_t NumBytesRemainingToRead = NumBytesRemaining;
                /// proper type for aligned access at this position
                using access_type = typename TAlignedAccessType<AlignOffsetModulus, NumBytesRemaining>::type;
                /// number of bytes processed in this loop
                static constexpr uint32_t numReadBytes = sizeof(access_type);

                static_assert(true == vfc::TIsPOD<access_type>::value, "Only POD types can be accessed.");

                /// read first bytes, which fit to the type of aligned access
                /// @param[in] f pointer to read position
                /// @return read, converted and shifted value
                static inline
                raw_result_t read_first(const void* f)
                {
                    // Runtime alignment check: the address f should be dividable by the alignment requirement of `access_type`.
                    VFC_ASSERT2(0U == (reinterpret_cast<uintptr_t>(f) % TAlignmentOf<access_type>::value), // PRQA S 3044 # Technical debt L2 id=00c1579083615fda440e-ba6c64c725e9532e
                        "Alignment error!");
                    const access_type* const f_ptr = static_cast<const access_type*>(f); // PRQA S 3038 # Technical debt L2 id=00c1e70ba30580bf4aa0-261155900d997bc6

                    const raw_result_t read_head = readAndShift(f_ptr);
                    // read the next part
                    const raw_result_t read_rest = TLoop<(AlignOffsetModulus + numReadBytes)%8,
                                                        NumBytesRemaining - numReadBytes>::read_first(f_ptr + 1); // PRQA S 3705 # Technical debt L2 id=00c15a2feebfa6b34920-208ea2a75089db4f

                    // combine both parts
                    return read_head | read_rest;
                }

                /// Write first bytes, which fit to the type of aligned access
                /// @param f_value the value to be written to the pointer
                /// @param[in] f pointer to write position
                static inline
                void write_first(ValueType f_value, void* f)
                {
                    access_type* const f_ptr = static_cast<access_type*>(f); // PRQA S 3038 # Technical debt L2 id=00c19439be7ec3c547a0-4535d1f9e929712f
                    // Runtime alignment check: the address f should be dividable by the alignment requirement of `access_type`.
                    VFC_ASSERT2(0U == (reinterpret_cast<uintptr_t>(f) % TAlignmentOf<access_type>::value), // PRQA S 3044 # Technical debt L2 id=00c1f1dac9a656244122-ba6c64c725e9532e
                        "Alignment error!");

                    // read old value
                    access_type read_head = EndianessPolicyType::convToSystemOrder(*f_ptr);

                    // shift access mask
                    constexpr vfc::uint32_t shiftBytes = EndianessPolicyType::calcShiftBytes(TotalNumBytesToRead, NumBytesRemainingToRead, sizeof(access_type));
                    constexpr vfc::uint32_t shiftBits = shiftBytes * CHAR_BIT;
                    using Shifter = LeftRightShift<raw_result_t, LSBBitPosInByte, shiftBits>;
                    const raw_result_t mask = Shifter::shift(static_cast<raw_result_t>(genMask<ValueType>(LengthVal)));

                    read_head &= ~mask; // PRQA S 3010 # Technical debt L2 id=00c10a4293a4f2fd4887-f130ed40ce4bc1ab
                    const raw_result_t valInRaw = static_cast<raw_result_t>(f_value);
                    VFC_ASSERT2( f_value == static_cast<ValueType>(valInRaw), "Integer truncation happened." );
                    const raw_result_t shiftResult = Shifter::shift(valInRaw);
                    read_head = static_cast<access_type>(read_head | static_cast<access_type>(shiftResult));

                    // writeback
                    *f_ptr = EndianessPolicyType::convFromSystemOrder(read_head);

                    // write the rest
                    TLoop<(AlignOffsetModulus + numReadBytes)%8,
                        NumBytesRemaining - numReadBytes>::write_first(f_value, f_ptr + 1); // PRQA S 3705 # Technical debt L2 id=00c1a3964c74aae74f29-b67b8ba42726e6e2
                }

            private:
                /// read, endianess-convert and shift the value
                /// @param[in] f pointer to read position
                /// @return read, converted and shifted value
                static inline
                raw_result_t readAndShift(const access_type* f)
                {

                    // read the actual value with the fitting size
                    const raw_result_t this_read = EndianessPolicyType::convToSystemOrder(*f);

                    constexpr vfc::uint32_t shiftBytes = EndianessPolicyType::calcShiftBytes(TotalNumBytesToRead, NumBytesRemaining, numReadBytes);
                    constexpr vfc::uint32_t shiftBits = shiftBytes * CHAR_BIT;
                    using Shifter = LeftRightShift<raw_result_t, shiftBits, LSBBitPosInByte>;
                    const raw_result_t shifted_this_read = Shifter::shift(this_read);

                    return shifted_this_read;
                }

            };

            /// specialization of loop to end iteration (no more bytes to read)
            template<vfc::uint32_t DummyAlignmentVal>
            class TLoop<DummyAlignmentVal, 0>
            {
            public:
                static inline
                raw_result_t read_first(const void*)
                {
                    return static_cast<raw_result_t>(0U);
                    // terminate
                }

                static inline
                void write_first(ValueType, void*)
                {
                    return;
                    // terminate
                }

            };


        };

    }

}

#endif //VFC_BIT_ARRAY_VIEW_INTERN_HPP_INCLUDED

//=============================================================================
