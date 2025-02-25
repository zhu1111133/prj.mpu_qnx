/// @copyright Copyright (C) 2018-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file

#ifndef VFC_LINALG_CHUNKED_HPP_INCLUDED
#define VFC_LINALG_CHUNKED_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/container/vfc_carray.hpp"
#include "vfc/core/vfc_metaprog.hpp"    // for TEnableIf
#include "vfc/core/vfc_type_traits.hpp" // for TIsFundamental
#include "vfc/core/vfc_util.hpp"        // for nop
#include "vfc/core/vfc_limits.hpp"      // for numeric_limits
#include "vfc/core/vfc_checked_iterator.hpp"     //checkable_iterator

#include <type_traits>

namespace vfc
{  // namespace vfc opened

    namespace linalg
    {  // namespace linalg opened

        //-------------------------------------------------------------------------
        // conditional doxygen documentation
        /// @cond VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        namespace intern
        {  // namespace intern opened

            template<vfc::uint32_t ChunkSize>
            struct PickChunkType
            {
            };

            template<>
            struct PickChunkType<8>
            {
                using type = vfc::uint64_t;
            };

            template<>
            struct PickChunkType<4>
            {
                using type = vfc::uint32_t;
            };

            template<>
            struct PickChunkType<2>
            {
                using type = vfc::uint16_t;
            };

            template<>
            struct PickChunkType<1>
            {
                using type = vfc::uint8_t;
            };

            /// template to switch to optimized path
            /// @tparam ValueType  type to be stored
            /// @tparam Enable     enable_if switch parameter
            template<typename ValueType, typename Enable = uint32_t>
            struct TUseOptimizedChunks
            {
                using type = false_t;
            };

            /// base template for ChunkedArray, only declaration and template default type needed
            /// ChunkedArray shall provide a means to access its contents with optimized instructions
            /// to reduce runtime. For alignment and efficiency reasons, more memory may be used and
            /// the alignment restrictions may become more strict.
            /// @tparam ValueType  type to be stored
            /// @tparam Size       number of items to be stored
            /// @tparam Enable     flag type (true_t/false_t) if optimizations shall be used
            template<typename ValueType, vfc::uint32_t Size,
                     typename Enable = typename TUseOptimizedChunks<ValueType>::type >
            class ChunkedArray;

            /// specialization for unoptimized case, derives from plain TCArray
            template<typename ValueType, vfc::uint32_t Size>
            class ChunkedArray<ValueType, Size, false_t> : public vfc::TCArray<ValueType, Size>
            {
            public:
                /// This constructor behaves like the constructor of TCArray
                ChunkedArray();
                explicit ChunkedArray(const ValueType& initValue);

                void Fill(const ValueType& initValue);

                using value_type = ValueType;

                /// define specialized_type to enable checking if specialized class was selected
                using specialized_type = false_t;
            };

// the following code heavily relies on C++11 features (type_traits)
#if defined(VFC_PROCESSOR_TRICORE)

            /// specialization for small fundamental types
            /// @tparam ValueType - value type to be checked
            /// If ValueType is a fundamental type and its size is smaller than 8 an
            /// optimized version will be used.
            template<typename ValueType>
            struct TUseOptimizedChunks<ValueType, typename TEnableIf<TIsFundamental<ValueType>::value
                                                           && (sizeof(ValueType[1]) < 8), uint32_t>::type>
            {
                using type = true_t;
            };

            /// specialization for optimized (chunked) case
            /// we choose the chunk sizes to be larger than strictly needed
            /// to ensure efficient access, i.e. we may write to "padding" data
            template<typename ValueType, vfc::uint32_t Size>
            class ChunkedArray<ValueType, Size, vfc::true_t>
            {
            public:
                /// this constructor always initializes via Fill()
                ChunkedArray();
                ChunkedArray(const ChunkedArray& rhs);
                ChunkedArray(ValueType initValue);

                ~ChunkedArray() = default;

                ChunkedArray& operator=(const ChunkedArray& rhs);

                //---------------------------------------------------------------------
                /// For new usages assertion must be added to check if index smaller than size.
                //---------------------------------------------------------------------
                ValueType& operator[](vfc::int32_t idx);
                //---------------------------------------------------------------------
                /// For new usages assertion must be added to check if index smaller than size.
                //---------------------------------------------------------------------
                const ValueType& operator[](vfc::int32_t idx) const;

                void Fill(ValueType initValue);

                static uint32_t size() { return Size; }

                using value_type = ValueType;
                /// define specialized_type to enable checking if specialized class was selected
                using specialized_type = true_t;

                /// A type that provides a iterator for TCArray which is used for traversing
                /// the elements.
                using iterator = vfc::intern::checkable_iterator<ValueType*, ChunkedArray>;

                /// A type that provides a const iterator for TCArray which is used for traversing
                /// the elements.
                using const_iterator = vfc::intern::checkable_iterator<const ValueType*, ChunkedArray>;

                static_assert( Size <= numeric_limits<int32_t>::max(), "Size is limited by operator[]()." );


                /// Returns pointer to the first stored element.
                iterator begin();

                /// Returns const pointer to the first stored element.
                const_iterator begin() const;

                /// Returns pointer after the last stored element.
                iterator end();

                /// Returns const pointer after the last stored element.
                const_iterator end() const;

            private:

                /// generalized union for aligned data access
                union ChunkedData
                {
                    enum
                    {
                        ValueSize = sizeof(ValueType[1]),
                        DataSize = sizeof(ValueType[Size]),
                        ChunkSize = (DataSize >= 16 || DataSize == 8) ? 8 : 4,
                        ChunkCount = (DataSize + ChunkSize - 1) / ChunkSize
                    };

                    ChunkedData()
                    {
                        // intentionally left blank
                        // Depending on ValueType this may be a generalized union, no initialization is done
                    }

                    static_assert(ChunkSize * ChunkCount >= DataSize, "error in ChunkCount calculation");
                    static_assert(7 >= ChunkSize * ChunkCount - DataSize, "maximum loss exceeded");
                    static_assert(0 == ChunkSize % ValueSize, "mismatch in chunk/value alignment");


                    using ChunkType = typename PickChunkType<ChunkSize>::type;

                    ChunkType m_chunks[ChunkCount];
                    ValueType m_value[Size];
                };
                /// Fill function overload without unrolling
                /// @tparam DataType ChunkedData template type
                template<typename DataType>
                static void
                Fill(typename DataType::ChunkType* target, typename DataType::ChunkType chunk, false_t);
                /// Fill function overload with unrolling
                /// @tparam DataType ChunkedData template type
                template<typename DataType>
                static void
                Fill(typename DataType::ChunkType* target, typename DataType::ChunkType chunk, true_t);

                /// copy function overload without unrolling
                /// @tparam DataType ChunkedData template type
                template<typename DataType>
                static typename TEnableIf<(DataType::ChunkCount >= 8), void>::type
                Copy(typename DataType::ChunkType* target, const typename DataType::ChunkType* source);
                /// copy function overload with unrolling
                /// @tparam DataType ChunkedData template type
                template<typename DataType>
                static typename TEnableIf<(DataType::ChunkCount < 8), void>::type
                Copy(typename DataType::ChunkType* target, const typename DataType::ChunkType* source);

                /// convert values of ValueType to values of the used ChunkType
                static typename PickChunkType<sizeof(ValueType[1])>::type
                Convert(ValueType value);

                /// init uint32_t chunk value from an uint8_t value
                static void InitValue(vfc::uint32_t& chunk, vfc::uint8_t value);
                /// init uint64_t chunk value from an uint8_t value
                static void InitValue(vfc::uint64_t& chunk, vfc::uint8_t value);
                /// init uint32_t chunk value from an uint16_t value
                static void InitValue(vfc::uint32_t& chunk, vfc::uint16_t value);
                /// init uint64_t chunk value from an uint16_t value
                static void InitValue(vfc::uint64_t& chunk, vfc::uint16_t value);
                /// init uint32_t chunk value from an uint32_t value
                static void InitValue(vfc::uint32_t& chunk, vfc::uint32_t value);
                /// init uint64_t chunk value from an uint32_t value
                static void InitValue(vfc::uint64_t& chunk, vfc::uint32_t value);

                /// specialized FillN function for Count == 0
                template<typename ChunkType, vfc::uint32_t Count>
                static typename TEnableIf<Count == 0, void>::type
                FillN(ChunkType* target, ChunkType value);
                /// specialized FillN function for Count == 1
                template<typename ChunkType, vfc::uint32_t Count>
                static typename TEnableIf<Count == 1, void>::type
                FillN(ChunkType* target, ChunkType value);
                /// specialized FillN function for Count == 2
                template<typename ChunkType, vfc::uint32_t Count>
                static typename TEnableIf<Count == 2, void>::type
                FillN(ChunkType* target, ChunkType value);
                /// specialized FillN function for Count == 3
                template<typename ChunkType, vfc::uint32_t Count>
                static typename TEnableIf<Count == 3, void>::type
                FillN(ChunkType* target, ChunkType value);
                /// specialized FillN function for Count == 4
                template<typename ChunkType, vfc::uint32_t Count>
                static typename TEnableIf<Count == 4, void>::type
                FillN(ChunkType* target, ChunkType value);

                /// specialized FillN function for Count > 4
                template<typename ChunkType, vfc::uint32_t Count>
                static typename TEnableIf<(Count > 4), void>::type
                FillN(ChunkType* target, ChunkType value);

                /// specialized CopyN function for Count == 0
                template<typename ChunkType, vfc::uint32_t Count>
                static typename TEnableIf<Count == 0, void>::type
                CopyN(ChunkType* target, const ChunkType* source);

                /// specialized CopyN function for Count != 0
                template<typename ChunkType, vfc::uint32_t Count>
                static typename TEnableIf<Count != 0, void>::type
                CopyN(ChunkType* target, const ChunkType* source);

                ChunkedData m_data;
            };
#endif // defined(VFC_PROCESSOR_TRICORE)

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed

#include "vfc_linalg_chunked.inl"

#endif // VFC_LINALG_CHUNKED_HPP_INCLUDED
