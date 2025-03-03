/// @copyright Copyright (C) 2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains API implementation of TFixedString container.
/// @author Maharatha Anil Kumar (MS/ESW1-TM-XC)
#ifndef RB_VFC_FIXEDSTRING_INL_INCLUDED
#define RB_VFC_FIXEDSTRING_INL_INCLUDED

#include "vfc/container/vfc_span.hpp"
#include "vfc/core/vfc_algorithm.hpp"   // For vfc::copy and vfc::move
#include "vfc/core/vfc_assert.hpp"      // For VFC_REQUIRE()

namespace vfc
{ // namespace vfc opened
    namespace intern
    {
        // FindSubStr is a helper class for computing a running hash value
        // used for find().
        class FindSubStr
        {
            public:
            // Default constructor.
            FindSubStr() = default;

            // Calculate hash value of substring and the given string.
            // It returns hash value of the string.
            inline vfc::int32_t calculateStrHashVal(const TSpan<const char> &f_rawstring,
                                                    const TSpan<const char> &f_subStr,
                                                    const vfc::int32_t f_pos)
            {
                vfc::int32_t strHashVal = 0;
                const vfc::int32_t subStrSize{f_subStr.size()};
                vfc::int32_t subStrIdx{0};
                vfc::int32_t rawStringIdx{0};
                // The value of h would be "pow(d, subStrSize-1)%q".
                // m_hashMultiplicator is assigned to m_hashAdjustmentFactor to reduce
                // number of iteration.
                for( ; subStrIdx < (subStrSize - 1); subStrIdx++ )
                {
                    m_hashAdjustmentFactor = (m_hashAdjustmentFactor * m_hashMultiplicator) % m_prime;
                }

                // Calculate the hash value of substring and first window
                // of given string, starting from given position.
                subStrIdx = rawStringIdx;
                for( rawStringIdx = f_pos; (rawStringIdx < f_rawstring.size())
                    && (subStrIdx<subStrSize); rawStringIdx++, subStrIdx++ )
                {
                        m_subStrHashVal = (m_hashMultiplicator * m_subStrHashVal + 
                                           static_cast<vfc::int32_t>(f_subStr[subStrIdx])) % m_prime;
                        strHashVal = (m_hashMultiplicator * strHashVal + 
                                      static_cast<vfc::int32_t>(f_rawstring[rawStringIdx])) % m_prime;
                }
                return strHashVal;
            }

            // Calculate hash value for next window:
            // It returns npos::value if hash computation failed, otherwise it
            // will return strHashVal.
            vfc::int32_t calculateNextWindowHash(const TSpan<const char> &f_rawstring,
                                                 const TSpan<const char> &f_subStr,
                                                 const vfc::int32_t &f_rawStringIdx,
                                                 vfc::int32_t strHashVal) const
            {
                const vfc::int32_t rawStringSize{f_rawstring.size()};
                const vfc::int32_t subStrSize{f_subStr.size()};
                // It used to check whether its last window or not, if it is not the last window of
                // the given string then continue the hash computation otherwise returns npos::value.
                if( f_rawStringIdx < (rawStringSize - subStrSize) )
                {
                    // Calculate hash value for next window of text:
                    // Remove leading digit, add trailing digit to compute running hash value
                    // of the given source TFixedString.
                    strHashVal = (m_hashMultiplicator *
                                 (strHashVal - static_cast<vfc::int32_t>(f_rawstring[f_rawStringIdx]) *
                                  m_hashAdjustmentFactor) +
                                  static_cast<vfc::int32_t>(f_rawstring[f_rawStringIdx + subStrSize])) % m_prime;
                    // We might get negative value of strHashVal, converting it to positive.
                    // Example: strHashVal = (256 * ( 100 - 32 * 68) + 70) % 101  = -25;
                    //          in this case we need to add m_prime to get positive value.
                    if( strHashVal < 0 )
                    {
                        strHashVal = (strHashVal + m_prime);
                    }
                    return strHashVal;
                }
                return npos::value;
            }

            // It compares given substring and the given TFixedString.
            vfc::int32_t compareString(const TSpan<const char> &f_rawstring,
                                       const TSpan<const char> &f_subStr,
                                       const vfc::int32_t &f_rawStringIdx,
                                       const vfc::int32_t strHashVal) const
            {
                const vfc::int32_t subStrSize= f_subStr.size();
                vfc::int32_t subStrIdx{0};
                if( m_subStrHashVal != strHashVal )
                {
                    return npos::value;
                }
                for( ; subStrIdx < subStrSize; subStrIdx++ )
                {
                    if( f_rawstring[f_rawStringIdx + subStrIdx] != f_subStr[subStrIdx] )
                    {
                        return npos::value;
                    }
                }
                return f_rawStringIdx;
            }

            // Used Rabin-Karp Algorithm for substring Search. Return raw string index
            // if given substring is found.
            vfc::int32_t findSubstringRabinKarp(const TSpan<const char> &f_rawstring,
                                                const TSpan<const char> &f_subStr,
                                                const vfc::int32_t f_pos) &&
            {
                // strHashVal is the hash value of given string.
                vfc::int32_t strHashVal = calculateStrHashVal(f_rawstring, f_subStr, f_pos);
                const vfc::int32_t rawStringSize{f_rawstring.size()};
                const vfc::int32_t subStrSize{f_subStr.size()};
                // Slide the pattern over text one by one started from f_pos.
                for( vfc::int32_t rawStringIdx = f_pos; rawStringIdx <= (rawStringSize - subStrSize); rawStringIdx++ )
                {
                    // strCompVal is return type of compareString().
                    const vfc::int32_t strCompVal = compareString(f_rawstring, f_subStr, rawStringIdx, strHashVal);
                    if( strCompVal != npos::value )
                    {
                        return rawStringIdx;
                    }
                    strHashVal = calculateNextWindowHash(f_rawstring, f_subStr, rawStringIdx, strHashVal);
                    if( strHashVal == npos::value )
                    {
                        return npos::value;
                    }
                }
                return npos::value;
            }
            private:
            /// Substr hash value.
            vfc::int32_t m_subStrHashVal{0};
            /// Its used to avoid spurious hit situation. If substring hash
            /// value and given string hash value matches, but both strings
            /// are not same which is known as spurious hit.
            vfc::int32_t m_hashAdjustmentFactor{1};
            /// Its a constant prime number used to compute hash value. sometimes
            /// calculated hash value is very complex. m_prime is used to reduce
            /// its complexity.
            static constexpr vfc::int32_t m_prime{101};
            /// Number of characters in input alphabet used to calculate hash value.
            static constexpr vfc::int32_t m_hashMultiplicator{256};
        };
    }

    // naiveSearchFunction() used to search substring when parent string size is small(less than 40).
    inline vfc::int32_t naiveSearchFunction(const TSpan<const char> &f_rawstring,
                                            const TSpan<const char> &f_subStr,
                                            const vfc::int32_t f_pos)
    {
        vfc::int32_t rawStringSize{f_rawstring.size()};
        vfc::int32_t subStrSize{f_subStr.size()};
        for( vfc::int32_t rawStringIdx = f_pos; rawStringIdx < (rawStringSize - subStrSize);
            rawStringIdx++ )
        {
            vfc::int32_t subStrIdx = 0;
            for( ; subStrIdx < subStrSize; subStrIdx++ )
            {
                if( f_rawstring[rawStringIdx + subStrIdx] != f_subStr[subStrIdx] )
                {
                    break;
                }
            }
            if(subStrIdx == subStrSize)
            {
                return rawStringIdx;
            }
        }
        return npos::value;
    }

    template<vfc::int32_t CapacityValue>
    inline vfc::TFixedString<CapacityValue>:: TFixedString(): TFixedString{""}
    {
    }

    template<vfc::int32_t CapacityValue>
    template<vfc::int32_t CapacityValueSrc>
    inline vfc::TFixedString<CapacityValue>
        ::TFixedString(const TFixedString<CapacityValueSrc>& f_source) VFC_NOEXCEPT
    {
        *this = f_source;
    }

    template<vfc::int32_t CapacityValue>
    inline vfc::TFixedString<CapacityValue>::TFixedString(const TFixedString& f_source) VFC_NOEXCEPT
    {
        *this = f_source;
    }

    template<vfc::int32_t CapacityValue>
    inline vfc::TFixedString<CapacityValue>::TFixedString(TFixedString&& f_source) VFC_NOEXCEPT
    {
        *this = vfc::move(f_source);
    }

    template<vfc::int32_t CapacityValue>
    inline vfc::TFixedString<CapacityValue>& vfc::TFixedString<CapacityValue>
        ::operator=(const TFixedString& f_source) VFC_NOEXCEPT
    {
        if( this == &f_source )
        {
            return *this;
        }
        m_rawstring =  f_source.m_rawstring;
        return *this;
    }

    template<vfc::int32_t CapacityValue>
    template<vfc::int32_t CapacityValueRhs>
    inline vfc::TFixedString<CapacityValue>& vfc::TFixedString<CapacityValue>
        ::operator=(const TFixedString<CapacityValueRhs>& f_source) VFC_NOEXCEPT
    {
        static_assert(CapacityValueRhs <= CapacityValue,
                    "Assignment failed. The given fixed string is larger than the capacity of the raw fixed string.");
        m_rawstring.clear();
        for(vfc::int32_t idx{0}; idx < (f_source.size()) ; idx++)
        {
            m_rawstring.push_back(f_source[idx]);
        }
        m_rawstring.push_back('\0');
        return *this;
    }

    template<vfc::int32_t CapacityValue>
    inline vfc::TFixedString<CapacityValue>& vfc::TFixedString<CapacityValue>::
        operator=(TFixedString&& f_source) VFC_NOEXCEPT
    {
        if( this == &f_source )
        {
            return *this;
        }
        m_rawstring =vfc::move(f_source.m_rawstring);
        f_source.clear();
        return *this;
    }

    template<vfc::int32_t CapacityValue>
    template<vfc::int32_t strSize>
    inline vfc::TFixedString<CapacityValue>::
        TFixedString(const vfc::char_t (&f_other)[strSize]) VFC_NOEXCEPT
    {
        *this = f_other;
    }

    template<vfc::int32_t CapacityValue>
    template<vfc::int32_t strSize>
    inline vfc::TFixedString<CapacityValue>& vfc::TFixedString<CapacityValue>::
        operator=(const vfc::char_t (&f_rhs)[strSize]) VFC_NOEXCEPT
    {
        static_assert(strSize <= CapacityValue,
                    "Assignment failed. The given char array is larger than the capacity of the raw fixed string.");
        m_rawstring.clear();
        for( vfc::int32_t idx = 0; idx < strSize; idx++ )
        {
            if( f_rhs[idx]=='\0' )
            {
                break;
            }
            m_rawstring.push_back(f_rhs[idx]);
        }
        m_rawstring.push_back('\0');
        return *this;
    }

    template<vfc::int32_t CapacityValue>
    template<vfc::int32_t CapacityValueRhs>
    inline vfc::TFixedString<CapacityValue>& vfc::TFixedString<CapacityValue>::
        operator+=( const TFixedString<CapacityValueRhs>& f_other )
    {
        // As its failure leads to memory corruption, it was decided to mark in QM rather than Asil-B.
        vfc::attributes::SoftwareQualification::Qm();
        VFC_REQUIRE2((this->size() + f_other.size()) <= CapacityValue,
            "Concatenation failed. The given fixed string is larger than the capacity of the raw fixed string.");
        return this->append(f_other);
    }

    template<vfc::int32_t CapacityValue>
    inline auto vfc::TFixedString<CapacityValue>::operator[](vfc::int32_t f_pos) const -> const vfc::char_t&
    {
        VFC_ASSERT2((f_pos < m_rawstring.size()) && (f_pos >= 0), "position is out of range");
        return m_rawstring[f_pos];
    }

    template<vfc::int32_t CapacityValue>
    inline auto vfc::TFixedString<CapacityValue>::operator[](vfc::int32_t f_pos) -> vfc::char_t&
    {
        VFC_ASSERT2((f_pos < size()) && (f_pos >= 0), "position is out of range");
        // qacpp-4024-R1: Providing full access to internal private member is by design and intentional.
        return m_rawstring[f_pos]; // PRQA S 4024 # R1
    }

    template<vfc::int32_t CapacityValueLhs>
    template<vfc::int32_t CapacityValueRhs>
    auto TFixedString<CapacityValueLhs>::
	    compare(const TFixedString<CapacityValueRhs> &f_other) const VFC_NOEXCEPT -> vfc::int32_t
    {
        auto result = strncmp(c_str(), f_other.c_str(),
                              vfc::min(static_cast<vfc::size_t>(size()), static_cast<vfc::size_t>(f_other.size())));
        if( result != 0 )
        {
            return result;
        }
        if( size() < f_other.size() )
        {
            result =  -1;
        }
        if( size() > f_other.size() )
        {
            result = 1;
        }
        return result;
    }

    template<vfc::int32_t CapacityValue>
    template<vfc::int32_t CapacityValueRhs>
    inline auto vfc::TFixedString<CapacityValue>::
        append(const TFixedString<CapacityValueRhs>& f_other) -> vfc::TFixedString<CapacityValue>&
    {
        vfc::int32_t otherStringSize = f_other.size() ;
        VFC_ASSERT2(((m_rawstring.size() -1) + otherStringSize) <= CapacityValue,
            "Assignment failed. Size is out of vector bounds..");
        // This iter will always points to End of the string('\0').
        m_rawstring.pop_back();
        for( vfc::int32_t idx = 0; idx < otherStringSize; idx++ )
        {
            m_rawstring.push_back(f_other[idx]);
        }
        m_rawstring.push_back('\0');
        return *this;
    }

    template<vfc::int32_t CapacityValue>
    auto vfc::TFixedString<CapacityValue>::
        substr(vfc::int32_t f_pos, vfc::int32_t f_count) const -> vfc::TFixedString<CapacityValue>
    {
        TFixedString<CapacityValue> result_str{};
        result_str.m_rawstring.clear();
        VFC_ASSERT2((f_pos < (m_rawstring.size()-1)) && (f_pos >= 0), "position is out of range");
        VFC_ASSERT2((f_pos+f_count) <= m_rawstring.size(), "position and count must be less than capacity");
        if( f_count < 0 )
        {
            f_count = (m_rawstring.size() - f_pos);
        }
        else
        {
            f_count += 1; // Added 1 due to vector type.
        }
        for(vfc::int32_t strIdx = f_pos; strIdx < f_pos+(f_count-1); strIdx++)
        {
            result_str.m_rawstring.push_back(m_rawstring[strIdx]);
        }
        result_str.m_rawstring.push_back('\0');
        return result_str;
    }

    template<vfc::int32_t CapacityValue>
    template<vfc::int32_t CapacityValueSubStr>
    auto vfc::TFixedString<CapacityValue>::
        substr(vfc::int32_t f_pos) const -> vfc::TFixedString<CapacityValueSubStr>
    {
        TFixedString<CapacityValueSubStr> result_str{};
        VFC_ASSERT2((f_pos < (m_rawstring.size()-1)) && (f_pos >= 0), "position is out of range");
        VFC_ASSERT2(((f_pos+CapacityValueSubStr) < (m_rawstring.size())), "out of bound access detected");
        result_str.m_rawstring.clear();

        for(vfc::int32_t strIdx{f_pos}; strIdx < (f_pos + CapacityValueSubStr); strIdx++)
        {
            result_str.m_rawstring.push_back(m_rawstring[strIdx]);
        }
        result_str.m_rawstring.push_back('\0');
        return result_str;
    }

    template<vfc::int32_t CapacityValue>
    template<vfc::int32_t CapacityValueSubStr>
    auto vfc::TFixedString<CapacityValue>::
        find(const TFixedString<CapacityValueSubStr> &f_subStr, vfc::int32_t f_pos) const VFC_NOEXCEPT -> vfc::int32_t
    {
        auto sourceStr = vfc::TSpan<const char>::from_pointer_and_size(&m_rawstring[0],
                                                                        static_cast<vfc::size_t>(m_rawstring.size()));
        auto subStr = vfc::TSpan<const char>::from_pointer_and_size(&f_subStr[0],
                                                                     static_cast<vfc::size_t>(f_subStr.size()));
        using minThresholdForOptimalSearch = TIntegralConstant<vfc::int32_t, 40>;
        if( m_rawstring.size() >= minThresholdForOptimalSearch::value )
        {
            return intern::FindSubStr{}.findSubstringRabinKarp(sourceStr, subStr, f_pos);
        }
        else
        {
            return naiveSearchFunction(sourceStr, subStr, f_pos);
        }
    }

    template<vfc::int32_t CapacityValue>
    inline auto vfc::TFixedString<CapacityValue>::c_str() const VFC_NOEXCEPT -> const vfc::char_t*
    {
        return m_rawstring.c_array();
    }

    template<vfc::int32_t CapacityValue>
    inline auto vfc::TFixedString<CapacityValue>::size() const VFC_NOEXCEPT -> vfc::int32_t
    {
        return m_rawstring.size() - 1;
    }

    template<vfc::int32_t CapacityValue>
    // qacpp-4212-R3: This method is part of a conceptual API across several classes and not static for consistency.
    inline constexpr auto vfc::TFixedString<CapacityValue>::capacity() const VFC_NOEXCEPT -> vfc::int32_t // PRQA S 4212 # R3
    {
        return CapacityValue;
    }

    template<vfc::int32_t CapacityValue>
    inline void vfc::TFixedString<CapacityValue>::clear() VFC_NOEXCEPT
    {
        m_rawstring.clear();
        m_rawstring.push_back('\0');
    }

    template<vfc::int32_t CapacityValue>
    inline constexpr bool vfc::TFixedString<CapacityValue>::empty() const VFC_NOEXCEPT
    {
        return size() == 0;
    }

    template<vfc::int32_t CapacityValue>
    inline constexpr bool vfc::TFixedString<CapacityValue>::isFull() const VFC_NOEXCEPT
    {
        return (size() == this->capacity());
    }

    template<vfc::int32_t CapacityValue>
    inline constexpr bool vfc::TFixedString<CapacityValue>::notFull() const VFC_NOEXCEPT
    {
        return (size() != this->capacity());
    }

    template<vfc::int32_t CapacityValueLhs, vfc::int32_t CapacityValueRhs>
    inline bool operator==(const TFixedString<CapacityValueLhs>& f_lhs,
                           const TFixedString<CapacityValueRhs>& f_rhs)
    {
        return (f_lhs.compare(f_rhs) == 0);
    }

    template<vfc::int32_t CapacityValueLhs, vfc::int32_t CapacityValueRhs>
    inline bool operator!=(const TFixedString<CapacityValueLhs>& f_lhs,
                           const TFixedString<CapacityValueRhs>& f_rhs)
    {
        return !(f_lhs == f_rhs);
    }

    template<vfc::int32_t CapacityValueLhs, vfc::int32_t CapacityValueRhs>
    inline bool operator<(const TFixedString<CapacityValueLhs>& f_lhs,
                          const TFixedString<CapacityValueRhs>& f_rhs)
    {
        return (f_lhs.compare(f_rhs)<0);
    }
}

#endif // RB_VFC_FIXEDSTRING_INL_INCLUDED
