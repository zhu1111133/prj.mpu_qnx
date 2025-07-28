//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_STRINGPARSER_HPP_INCLUDED
#define RB_STRINGPARSER_HPP_INCLUDED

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

class CStringParser
{
public:
    CStringParser(const std::vector<std::string>& f_stringVector_r, uint16_t f_startPosition_u16);
    ~CStringParser();
    int32_t getInteger(bool& f_error_rb, int32_t f_min_i32 = INT32_MIN, int32_t f_max_i32 = INT32_MAX);
    int64_t getInteger64(bool& f_error_rb, int64_t f_min_i64 = INT64_MIN, int64_t f_max_i64 = INT64_MAX);
    uint32_t getUnsignedInteger(bool& f_error_rb, uint32_t f_min_u32 = 0U, uint32_t f_max_u32 = UINT32_MAX);
    uint64_t getUnsignedInteger64(bool& f_error_rb, uint64_t f_min_u64 = 0U, uint64_t f_max_u64 = UINT64_MAX);
    bool getBoolean(bool& f_error_rb);
    const std::string* getString(bool& f_error_rb);
    void setPosition(uint16_t f_startPosition_u16);
    void clearError(void);
    bool isOkEndPosition(void) const;
    bool isEndPosition(void) const;
    bool isError(void) const;

private:
    const std::vector<std::string>* m_stringVector_p;
    uint16_t m_position_u16;
    bool m_parseError_b;
};

}  // End of namespace utils
}  // End of namespace ted
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

#endif  // RB_STRINGPARSER_HPP_INCLUDED
