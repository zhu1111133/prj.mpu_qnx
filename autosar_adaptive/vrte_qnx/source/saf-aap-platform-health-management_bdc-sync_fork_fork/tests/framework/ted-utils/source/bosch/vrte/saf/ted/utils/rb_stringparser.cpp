//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "bosch/vrte/saf/ted/utils/rb_stringparser.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ted
{
namespace utils
{

// *************************************************************************************************
// *************************************************************************************************
CStringParser::CStringParser(const std::vector<std::string>& f_stringVector_r, uint16_t f_startPosition_u16)
{
    m_stringVector_p = &f_stringVector_r;
    m_position_u16 = f_startPosition_u16;
    m_parseError_b = false;
}

// *************************************************************************************************
// *************************************************************************************************
CStringParser::~CStringParser()
{
}

// *************************************************************************************************
// *************************************************************************************************
uint32_t CStringParser::getUnsignedInteger(bool& f_error_rb, uint32_t f_min_u32, uint32_t f_max_u32)
{
    unsigned long val_u = 0UL;

    f_error_rb = false;
    if (m_stringVector_p->size() > m_position_u16)
    {
        try
        {
            val_u = std::stoul((*m_stringVector_p)[m_position_u16], nullptr, 10);
        }
        // Catch all exceptions
        catch (...)
        {
            // *** Conversion not possible

            f_error_rb = true;
        }
        m_position_u16++;
    }
    else
    {
        f_error_rb = true;
    }
    if (false == f_error_rb)
    {
        if ((val_u < f_min_u32) || (val_u > f_max_u32))
        {
            f_error_rb = true;
        }
    }
    if (true == f_error_rb)
    {
        m_parseError_b = true;
    }

    return static_cast<uint32_t>(val_u);
}

// *************************************************************************************************
// *************************************************************************************************
uint64_t CStringParser::getUnsignedInteger64(bool& f_error_rb, uint64_t f_min_u64, uint64_t f_max_u64)
{
    uint64_t val_u64 = 0ULL;

    f_error_rb = false;
    if (m_stringVector_p->size() > m_position_u16)
    {
        try
        {
            val_u64 = static_cast<uint64_t>(std::stoull((*m_stringVector_p)[m_position_u16], nullptr, 10));
        }
        // Catch all exceptions
        catch (...)
        {
            // *** Conversion not possible

            f_error_rb = true;
        }
        m_position_u16++;
    }
    else
    {
        f_error_rb = true;
    }
    if (false == f_error_rb)
    {
        if ((val_u64 < f_min_u64) || (val_u64 > f_max_u64))
        {
            f_error_rb = true;
        }
    }
    if (true == f_error_rb)
    {
        m_parseError_b = true;
    }

    return val_u64;
}

// *************************************************************************************************
// *************************************************************************************************
int32_t CStringParser::getInteger(bool& f_error_rb, int32_t f_min_i32, int32_t f_max_i32)
{
    long val_i = 0L;

    f_error_rb = false;
    if (m_stringVector_p->size() > m_position_u16)
    {
        try
        {
            val_i = std::stol((*m_stringVector_p)[m_position_u16], nullptr, 10);
        }
        // Catch all exceptions
        catch (...)
        {
            // *** Conversion not possible

            f_error_rb = true;
        }
        m_position_u16++;
    }
    else
    {
        f_error_rb = true;
    }
    if (false == f_error_rb)
    {
        if ((val_i < f_min_i32) || (val_i > f_max_i32))
        {
            f_error_rb = true;
        }
    }
    if (true == f_error_rb)
    {
        m_parseError_b = true;
    }

    return static_cast<int32_t>(val_i);
}

// *************************************************************************************************
// *************************************************************************************************
int64_t CStringParser::getInteger64(bool& f_error_rb, int64_t f_min_i64, int64_t f_max_i64)
{
    int64_t val_i64 = 0LL;

    f_error_rb = false;
    if (m_stringVector_p->size() > m_position_u16)
    {
        try
        {
            val_i64 = static_cast<int64_t>(std::stoll((*m_stringVector_p)[m_position_u16], nullptr, 10));
        }
        // Catch all exceptions
        catch (...)
        {
            // *** Conversion not possible

            f_error_rb = true;
        }
        m_position_u16++;
    }
    else
    {
        f_error_rb = true;
    }
    if (false == f_error_rb)
    {
        if ((val_i64 < f_min_i64) || (val_i64 > f_max_i64))
        {
            f_error_rb = true;
        }
    }
    if (true == f_error_rb)
    {
        m_parseError_b = true;
    }

    return val_i64;
}

// *************************************************************************************************
// *************************************************************************************************
bool CStringParser::getBoolean(bool& f_error_rb)
{
    bool val_b = false;

    if (m_stringVector_p->size() > m_position_u16)
    {
        if (("0" == (*m_stringVector_p)[m_position_u16]) || ("f" == (*m_stringVector_p)[m_position_u16]) ||
            ("F" == (*m_stringVector_p)[m_position_u16]))
        {
            val_b = false;
            f_error_rb = false;
        }
        else if (("1" == (*m_stringVector_p)[m_position_u16]) || ("t" == (*m_stringVector_p)[m_position_u16]) ||
                 ("T" == (*m_stringVector_p)[m_position_u16]))
        {
            val_b = true;
            f_error_rb = false;
        }
        else
        {
            f_error_rb = true;
            m_parseError_b = true;
        }
        m_position_u16++;
    }
    else
    {
        f_error_rb = true;
        m_parseError_b = true;
    }

    return val_b;
}

// *************************************************************************************************
// *************************************************************************************************
const std::string* CStringParser::getString(bool& f_error_rb)
{
    const std::string* val_p;

    if (m_stringVector_p->size() > m_position_u16)
    {
        val_p = &((*m_stringVector_p)[m_position_u16]);
        f_error_rb = false;
        m_position_u16++;
    }
    else
    {
        val_p = nullptr;
        f_error_rb = true;
        m_parseError_b = true;
    }

    return val_p;
}

// *************************************************************************************************
// *************************************************************************************************
void CStringParser::setPosition(uint16_t f_startPosition_u16)
{
    m_position_u16 = f_startPosition_u16;
}

// *************************************************************************************************
// *************************************************************************************************
void CStringParser::clearError(void)
{
    m_parseError_b = false;
}

// *************************************************************************************************
// *************************************************************************************************
bool CStringParser::isOkEndPosition(void) const
{
    bool status_b = true;

    status_b = !m_parseError_b;
    if (m_stringVector_p->size() > m_position_u16)
    {
        status_b = false;
    }

    return status_b;
}

// *************************************************************************************************
// *************************************************************************************************
bool CStringParser::isEndPosition(void) const
{
    bool endPosition_b;

    if (m_stringVector_p->size() > m_position_u16)
    {
        endPosition_b = false;
    }
    else
    {
        endPosition_b = true;
    }

    return endPosition_b;
}

// *************************************************************************************************
// *************************************************************************************************
bool CStringParser::isError(void) const
{
    return m_parseError_b;
}

}  // End of namespace utils
}  // End of namespace ted
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch
