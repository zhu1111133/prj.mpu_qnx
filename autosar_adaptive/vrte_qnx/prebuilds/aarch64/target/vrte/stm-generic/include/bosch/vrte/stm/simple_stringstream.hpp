//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/include/bosch/vrte/stm/simple_stringstream.hpp
/// @brief     simple stringstream template class
///            This class is used as replacmenet for std::stringstream
///            with limit range of charaters to prevent additional allocations
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SIMPLE_STRINGSTREAM_HPP_INCLUDED
#define BOSCH_VRTE_STM_SIMPLE_STRINGSTREAM_HPP_INCLUDED

#include "ara/core/error_code.h"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"
#include <cinttypes>
#include <cstdio>
#include <cstring>

namespace bosch
{
namespace vrte
{
namespace stm
{

/// @brief An allocation free string stream.
/// @tparam N     Max string length (not counting trailing '\0')
/// @note : default of N is zero. The default is for getting
///         "MaxLogNumSizeAsChar" and "MaxLogNumSizeAsCharBuflen"
///         without calling the template with an size (which is very confusing)
template <size_t N = 0U> class SimpleStringStream final
{
public:
    SimpleStringStream()
        : m_position(0U)
        , m_buffer{}
    {
        m_buffer[0] = '\0';
    }
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(SimpleStringStream);

    // maximum legtn of an 64 bit value is 20 digits (including "-", without "\0" at end)
    // coverity[autosar_cpp14_a0_1_1_violation]
    static const size_t MaxLogNumSizeAsChar{20U};
    // coverity[autosar_cpp14_a0_1_1_violation]
    static const size_t MaxLogNumSizeAsCharBuflen{MaxLogNumSizeAsChar + 1U};
    SimpleStringStream& operator<<(const char* s)
    {
        if (m_position == N)
        {
            return *this;
        }
        auto len{strlen(s)};
        if (len <= N - m_position)
        {
            // #58889: the length of buffer s has been checked above the conditional statement
            // coverity[cert_str31_c_violation:FALSE]
            // coverity[cert_str50_cpp_violation:FALSE]
            // coverity[fixed_size_dest:FALSE]
            strcpy(&(m_buffer[m_position]), s);
            m_position += len;
        }
        else
        {
            // "strncpy" result in a compiler warning because of
            // string truncation, so "memcpy" is used here because
            // the truncation is expected here
            memcpy(&(m_buffer[m_position]), s, N - m_position);
            m_position  = N;
            m_buffer[N] = '\0';
        }
        return *this;
    }
    SimpleStringStream& operator<<(const int64_t value)
    {
        char buffer[MaxLogNumSizeAsCharBuflen];
        static_cast<void>(snprintf(buffer, sizeof(buffer), "%" PRId64, value));
        return this->operator<<(buffer);
    }
    SimpleStringStream& operator<<(const uint64_t value)
    {
        char buffer[MaxLogNumSizeAsCharBuflen];
        static_cast<void>(snprintf(buffer, sizeof(buffer), "%" PRIu64, value));
        return this->operator<<(buffer);
    }
    SimpleStringStream& operator<<(const long long int value)
    {
        char buffer[MaxLogNumSizeAsCharBuflen];
        static_cast<void>(snprintf(buffer, sizeof(buffer), "%lld", value));
        return this->operator<<(buffer);
    }
    SimpleStringStream& operator<<(const int32_t value)
    {
        char buffer[MaxLogNumSizeAsCharBuflen];
        static_cast<void>(snprintf(buffer, sizeof(buffer), "%" PRId32, value));
        return this->operator<<(buffer);
    }
    SimpleStringStream& operator<<(const uint32_t value)
    {
        char buffer[MaxLogNumSizeAsCharBuflen];
        static_cast<void>(snprintf(buffer, sizeof(buffer), "%" PRIu32, value));
        return this->operator<<(buffer);
    }
    SimpleStringStream& operator<<(const std::string& s)
    {
        return this->operator<<(s.c_str());
    }
    SimpleStringStream& operator<<(const bosch::vrte::stm::String& s)
    {
        return this->operator<<(s.c_str());
    }
    SimpleStringStream& operator<<(const ara::core::StringView& s)
    {
        return this->operator<<(s.data());
    }
    SimpleStringStream& operator<<(const ara::core::ErrorCode& e)
    {
        return this->operator<<(e.Message().data());
    }

    const char* c_str()
    {
        return m_buffer;
    }
    void reset()
    {
        m_buffer[0] = '\0';
        m_position  = 0U;
    }

private:
    size_t m_position;
    char   m_buffer[N + 1U];
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SIMPLE_STRINGSTREAM_HPP_INCLUDED
