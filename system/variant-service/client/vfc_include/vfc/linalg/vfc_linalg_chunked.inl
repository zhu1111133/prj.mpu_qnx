/// @copyright Copyright (C) 2018-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef VFC_LINALG_CHUNKED_INL_INCLUDED
#define VFC_LINALG_CHUNKED_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"

namespace vfc
{  // namespace vfc opened

    namespace linalg
    {  // namespace linalg opened

        namespace intern
        {  // namespace intern opened

            template<typename ValueType, vfc::uint32_t Size>
            inline
                ChunkedArray<ValueType, Size, false_t>::ChunkedArray() : // PRQA S 2628 # Technical debt L2 id=00c13499b43cc34447d8-d29bad5ac7c20fac
                    vfc::TCArray<ValueType, Size>()
            {
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline
                ChunkedArray<ValueType, Size, false_t>::ChunkedArray( // PRQA S 4054 # Technical debt L4 id=00c1057832a303c44c58-2fd6cdb7e6fd27f6
                    const ValueType& initValue)
            {
                Fill(initValue);
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline void
                ChunkedArray<ValueType, Size, false_t>::Fill(
                    const ValueType& initValue)
            {
                ValueType* const target = vfc::TCArray<ValueType, Size>::m_value;
                for (vfc::uint32_t i = 0; i < Size; ++i)
                {
                    target[i] = initValue;
                }
            }

#if defined(VFC_PROCESSOR_TRICORE)

            template<typename ValueType, vfc::uint32_t Size>
            inline
            auto ChunkedArray<ValueType, Size, true_t>::begin() -> iterator
            {
                return vfc::intern::make_checkable_iterator(&m_data.m_value[0], *this);
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline
            auto ChunkedArray<ValueType, Size, true_t>::begin() const -> const_iterator
            {
                return vfc::intern::make_checkable_iterator(&m_data.m_value[0], *this);
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline
            auto ChunkedArray<ValueType, Size, true_t>::end() -> iterator
            {
                return vfc::intern::make_checkable_iterator(&m_data.m_value[0] + Size, *this);
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline
            auto ChunkedArray<ValueType, Size, true_t>::end() const -> const_iterator
            {
                return vfc::intern::make_checkable_iterator(&m_data.m_value[0] + Size, *this);
            }

            template<typename ValueType, vfc::uint32_t Size>
            template<typename DataType>
            inline void
                ChunkedArray<ValueType, Size, true_t>::Fill(
                    typename DataType::ChunkType* target,
                    typename DataType::ChunkType chunk, false_t)
            {
                for (vfc::uint32_t i = 0; i < static_cast<vfc::uint32_t>(DataType::ChunkCount); ++i)
                {
                    target[i] = chunk;
                }
            }

            template<typename ValueType, vfc::uint32_t Size>
            template<typename DataType>
            inline void
                ChunkedArray<ValueType, Size, true_t>::Fill(
                    typename DataType::ChunkType* target,
                    typename DataType::ChunkType chunk, true_t)
            {
                FillN<typename DataType::ChunkType, DataType::ChunkCount>(target, chunk);
            }

            template<typename ValueType, vfc::uint32_t Size>
            template<typename DataType>
            inline typename TEnableIf<(DataType::ChunkCount >= 8), void>::type
                ChunkedArray<ValueType, Size, true_t>::Copy(
                    typename DataType::ChunkType* target,
                    const typename DataType::ChunkType* source)
            {
                for (vfc::uint32_t i = 0; i < static_cast<vfc::uint32_t>(DataType::ChunkCount); ++i)
                {
                    target[i] = source[i];
                }
            }

            template<typename ValueType, vfc::uint32_t Size>
            template<typename DataType>
            inline typename TEnableIf<(DataType::ChunkCount < 8), void>::type
                ChunkedArray<ValueType, Size, true_t>::Copy(
                    typename DataType::ChunkType* target,
                    const typename DataType::ChunkType* source)
            {
                CopyN<typename DataType::ChunkType, DataType::ChunkCount>(target, source);
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline typename PickChunkType<sizeof(ValueType[1])>::type
                ChunkedArray<ValueType, Size, true_t>::Convert(
                    ValueType value)
            {
                union ConverterUnion
                {
                    ConverterUnion()
                    {
                        // intentionally left blank
                    }
                    typename PickChunkType<sizeof(ValueType[1])>::type i;
                    ValueType v;
                };
                ConverterUnion converter;

                converter.v = value;
                return converter.i;
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline void
                ChunkedArray<ValueType, Size, true_t>::InitValue(
                    vfc::uint32_t& chunk,
                    vfc::uint8_t value)
            {
                const vfc::uint32_t tmp = value;
                chunk = tmp | (tmp << 8) | (tmp << 16) | (tmp << 24);
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline void
                ChunkedArray<ValueType, Size, true_t>::InitValue(
                    vfc::uint64_t& chunk,
                    vfc::uint8_t value)
            {
                vfc::uint32_t tmp = value;
                tmp = tmp | (tmp << 8) | (tmp << 16) | (tmp << 24);
                chunk = (vfc::uint64_t(tmp) << 32) | tmp;
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline void
                ChunkedArray<ValueType, Size, true_t>::InitValue(
                    vfc::uint32_t& chunk,
                    vfc::uint16_t value)
            {
                const vfc::uint32_t tmp = value;
                chunk = tmp | (tmp << 16);
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline void
                ChunkedArray<ValueType, Size, true_t>::InitValue(
                    vfc::uint64_t& chunk,
                    vfc::uint16_t value)
            {
                vfc::uint32_t tmp = value;
                tmp = tmp | (tmp << 16);
                chunk = (vfc::uint64_t(tmp) << 32) | tmp;
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline void
                ChunkedArray<ValueType, Size, true_t>::InitValue(
                    vfc::uint32_t& chunk,
                    vfc::uint32_t value)
            {
                chunk = value;
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline void
                ChunkedArray<ValueType, Size, true_t>::InitValue(
                    vfc::uint64_t& chunk,
                    vfc::uint32_t value)
            {
                chunk = (vfc::uint64_t(value) << 32) | value;
            }

            template<typename ValueType, vfc::uint32_t Size>
            template<typename ChunkType, vfc::uint32_t Count>
            inline typename TEnableIf<Count == 0, void>::type
                ChunkedArray<ValueType, Size, true_t>::FillN(
                    ChunkType* target,
                    ChunkType value)
            {
                vfc::nop(target);
                vfc::nop(value);
            }

            template<typename ValueType, vfc::uint32_t Size>
            template<typename ChunkType, vfc::uint32_t Count>
            inline typename TEnableIf<Count == 1, void>::type
                ChunkedArray<ValueType, Size, true_t>::FillN(
                    ChunkType* target,
                    ChunkType value)
            {
                target[0] = value;
            }

            template<typename ValueType, vfc::uint32_t Size>
            template<typename ChunkType, vfc::uint32_t Count>
            inline typename TEnableIf<Count == 2, void>::type
                ChunkedArray<ValueType, Size, true_t>::FillN(
                    ChunkType* target,
                    ChunkType value)
            {
                target[0] = value;
                target[1] = value;
            }

            template<typename ValueType, vfc::uint32_t Size>
            template<typename ChunkType, vfc::uint32_t Count>
            inline typename TEnableIf<Count == 3, void>::type
                ChunkedArray<ValueType, Size, true_t>::FillN(
                    ChunkType* target,
                    ChunkType value)
            {
                target[0] = value;
                target[1] = value;
                target[2] = value;
            }

            template<typename ValueType, vfc::uint32_t Size>
            template<typename ChunkType, vfc::uint32_t Count>
            inline typename TEnableIf<Count == 4, void>::type
                ChunkedArray<ValueType, Size, true_t>::FillN(
                    ChunkType* target,
                    ChunkType value)
            {
                target[0] = value;
                target[1] = value;
                target[2] = value;
                target[3] = value;
            }

            template<typename ValueType, vfc::uint32_t Size>
            template<typename ChunkType, vfc::uint32_t Count>
            inline typename TEnableIf<(Count > 4), void>::type
                ChunkedArray<ValueType, Size, true_t>::FillN(
                    ChunkType* target,
                    ChunkType value)
            {
                *target = value;
                FillN<ChunkType, Count - 1>(target + 1, value);
            }


            template<typename ValueType, vfc::uint32_t Size>
            template<typename ChunkType, vfc::uint32_t Count>
            inline typename TEnableIf<Count == 0, void>::type
                ChunkedArray<ValueType, Size, true_t>::CopyN(
                    ChunkType* target,
                    const ChunkType* source)
            {
                vfc::nop(target);
                vfc::nop(source);
            }

            template<typename ValueType, vfc::uint32_t Size>
            template<typename ChunkType, vfc::uint32_t Count>
            inline typename TEnableIf<Count != 0, void>::type
                ChunkedArray<ValueType, Size, true_t>::CopyN(
                    ChunkType* target,
                    const ChunkType* source)
            {
                *target = *source;
                CopyN<ChunkType, Count - 1>(target + 1, source + 1);
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline
                ChunkedArray<ValueType, Size, true_t>::ChunkedArray()
            {
                Fill(ValueType());
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline
                ChunkedArray<ValueType, Size, true_t>::ChunkedArray(
                    const ChunkedArray& rhs)
            {
                operator=(rhs);
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline
                ChunkedArray<ValueType, Size, true_t>::ChunkedArray(
                    ValueType initValue)
            {
                Fill(initValue);
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline ChunkedArray<ValueType, Size, true_t>&
                ChunkedArray<ValueType, Size, true_t>::operator=(
                    const ChunkedArray& rhs)
            {
                Copy<ChunkedData>(&m_data.m_chunks[0], &rhs.m_data.m_chunks[0]);
                return *this;
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline ValueType&
                ChunkedArray<ValueType, Size, true_t>::operator[](
                    vfc::int32_t idx)
            {
                VFC_REQUIRE2( (idx >=0) && (idx < Size), "Out-of-bounds access." );
                return m_data.m_value[idx];
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline const ValueType&
                ChunkedArray<ValueType, Size, true_t>::operator[](
                    vfc::int32_t idx) const
            {
                VFC_REQUIRE2( (idx >=0) && (idx < Size), "Out-of-bounds access." );
                return m_data.m_value[idx];
            }

            template<typename ValueType, vfc::uint32_t Size>
            inline void
                ChunkedArray<ValueType, Size, true_t>::Fill(
                    ValueType initValue)
            {
                typename ChunkedData::ChunkType chunk{};
                InitValue(chunk, Convert(initValue));

                Fill<ChunkedData>(m_data.m_chunks, chunk,
                                  typename TIf<ChunkedData::ChunkCount >= 8, false_t, true_t>::type());
            }

#endif // defined(VFC_PROCESSOR_TRICORE)

        }   // namespace intern closed

    }   // namespace linalg closed

}   // namespace vfc closed

#endif // VFC_LINALG_CHUNKED_INL_INCLUDED
