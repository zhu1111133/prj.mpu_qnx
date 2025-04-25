/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/hexparser/hexfileparseintel.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Tang Bo(bo.tang2@cn.bosch.com)
/// @version
/// @remarks

#ifndef LIB_HEX_FILE_PARSER_INTEL_H__
#define LIB_HEX_FILE_PARSER_INTEL_H__

#include <fcntl.h>
#include <stdint.h>
//#include <stdio.h>
//#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include <string>

#include "hexfileparse.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace hexparse
{
enum class IntelHexRecordType : std::uint8_t
{
    INTEL_RT_DATA = 0x00,
    INTEL_RT_END_OF_FILE = 0x01,
    INTEL_RT_EXTENDED_SEG_ADDR = 0x02,
    INTEL_RT_START_SEG_ADDR = 0x03,
    INTEL_RT_EXTEND_LINEAR_ADDR = 0x04,
    INTEL_RT_START_LINEAR_ADDR = 0x05
};

struct IntelHexRecord
{
    uint8_t ihr_bytes_count;
    uint16_t ihr_addr_offset;
    uint8_t ihr_record_type;
    uint8_t ihr_data[255];
    uint8_t ihr_checksum;
    IntelHexRecord()
        : ihr_bytes_count{0}
        , ihr_addr_offset{0}
        , ihr_record_type{0}
        , ihr_data{0}
        , ihr_checksum{0}
    {
    }
};

class HexFileParser_Intel : public HexFileParser
{
public:
    HexFileParser_Intel() = delete;
    explicit HexFileParser_Intel(const FileLoader* loader);
    ~HexFileParser_Intel() override = default; /*PRQA S 0204 EOF*/

    /* load data into parser and quickly traveling for retriving volume
     * information */
    void ParseData(const FileLoader* loader) override;
    void ParseData(const char* data, uint32_t size);

    /* batch data will be returned based on the bytes count in data type record */
    uint8_t* GetDataRecord(uint8_t* const size) override;

    uint32_t GetDataRecord(uint8_t* buffer, uint32_t size) override;

private:
    static constexpr char intel_start_code_ = ':';
    static constexpr uint8_t intel_head_size_ = 9;
    static constexpr uint8_t intel_tail_size_ = 2;
    static constexpr uint32_t intel_max_segment_ = 502;

    IntelHexRecord intel_record_{};
    uint16_t intel_addr_arr_[intel_max_segment_];
    uint32_t intel_size_arr_[intel_max_segment_];
    uint32_t intel_addr_idx_;

    char intel_data_buff_[256];
    uint32_t intel_walker_;
    uint32_t intel_buff_idx0_;
    uint32_t intel_buff_idx1_;

    /* complicated check may decrease parser's efficiency, so we assert the input
     * is valid */
    Int32 RecordCheck(uint32_t start, uint16_t bytes_count) const;

    Int32 ParseRecord();
    /* parse record except INTEL_RT_DATA for quickly traveling. */
    Int32 ParseRecordWithoutData();
};

}  // namespace hexparse
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  // LIB_HEX_FILE_PARSER_INTEL_H__
