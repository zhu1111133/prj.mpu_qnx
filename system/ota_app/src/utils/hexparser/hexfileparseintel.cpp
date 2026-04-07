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

/// @file         src/lib/hexparser/hexfileparseintel.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Tang Bo(bo.tang2@cn.bosch.com)
/// @version
/// @remarks

#include "hexfileparseintel.hpp"
#include <cstring>

// PRQA S 2841, 2869 EOF # 2841, 2869 data flow analysis

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace hexparse
{
/* PRQA S 3705 EOF #RB_DEVIATION_PJ-W3_qacpp_3705 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
HexFileParser_Intel::HexFileParser_Intel(const FileLoader* loader)
    : HexFileParser{}
    , intel_addr_arr_{}
    , intel_size_arr_{}
    , intel_addr_idx_{0}
    , intel_data_buff_{}
    , intel_walker_{0}
    , intel_buff_idx0_{0}
    , intel_buff_idx1_{0}
{
    // std::cout << " HexFileParser_Intel(FileLoader*)" << std::endl;
    HexFileParser_Intel::ParseData(loader);
}

/* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
Int32 HexFileParser_Intel::RecordCheck(uint32_t start, uint16_t bytes_count) const
{
    // coco begin validated: RecordCheck is a private method never called by any public API path
    if (parser_raw_ptr_[start] != intel_start_code_) {
        return -1;
    }

    /* PRQA S 3133 EOF #RB_DEVIATION_PJ-W3_qacpp_3133 */
    const uint32_t record_tail = start + static_cast<uint32_t>(intel_head_size_) + static_cast<uint32_t>(bytes_count * 2) + static_cast<uint32_t>(intel_tail_size_);
    if (record_tail > parser_raw_size_) {
        return -1;
    }
    else {
        return 0;
    }
    // coco end
}

void HexFileParser_Intel::ParseData(const char* data, uint32_t size)
{
    parser_raw_ptr_ = data;
    parser_raw_size_ = size;
    intel_walker_ = 0;

    intel_addr_idx_ = 0;

    for (Int32 i = 0; i < 255; i++) {
        intel_size_arr_[i] = 0;
        intel_addr_arr_[i] = 0;
    }

    /* PRQA S 4290 EOF #RB_DEVIATION_PJ-W3_qacpp_4290 */
    while (ParseRecordWithoutData() >= 0) {
    }

    parser_addr_ = static_cast<uint32_t>(intel_addr_arr_[1] << 16); /* PRQA S 3133 EOF #RB_DEVIATION_PJ-W3_qacpp_3133 */
    parser_volume_ = 0;
    for (uint32_t i = 0; i <= intel_addr_idx_; i++) {
        parser_volume_ += intel_size_arr_[i];
    }

    intel_walker_ = 0;
    intel_buff_idx0_ = 0;
    intel_buff_idx1_ = 0;
    // ParseRecord();
}

void HexFileParser_Intel::ParseData(const FileLoader* loader)
{
    if (loader == nullptr) {
        return;
    }
    ParseData(loader->GetContent(), loader->GetVolume());
}

Int32 HexFileParser_Intel::ParseRecordWithoutData()
{
    if (intel_walker_ < parser_raw_size_) {
        intel_record_.ihr_bytes_count = static_cast<uint8_t>(std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 1, 2), nullptr, 16));
        intel_record_.ihr_addr_offset = static_cast<uint16_t>(std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 3, 4), nullptr, 16));
        intel_record_.ihr_record_type = static_cast<uint8_t>(std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 7, 2), nullptr, 16));

        intel_record_.ihr_checksum = static_cast<uint8_t>(std::stoi(
            std::string(parser_raw_ptr_ + intel_walker_ + intel_head_size_ + intel_record_.ihr_bytes_count * 2, 2), nullptr, 16));
    }
    else {
        return -1;
    }

    /* PRQA S 4899 EOF # RB_DEVIATION_PJ-W3_dataflow_4899 */
    if (static_cast<IntelHexRecordType>(intel_record_.ihr_record_type) ==
        IntelHexRecordType::INTEL_RT_EXTEND_LINEAR_ADDR) {
        Int32 data_idx = 0; /* PRQA S 3360 EOF #RB_DEVIATION_PJ-W3_qacpp_3360 */
        /* PRQA S 3361 EOF #RB_DEVIATION_PJ-W3_qacpp_3361 */
        for (Int32 i = 0; i < intel_record_.ihr_bytes_count * 2; i += 2) { /*PRQA S 3001 EOF*/
            intel_record_.ihr_data[data_idx++] = static_cast<uint8_t>(std::stoi(
                std::string(parser_raw_ptr_ + intel_walker_ + intel_head_size_ + i, 2), nullptr, 16));  // PRQA S 3010 #RB_DEVIATION_PJ-W3_qacpp_3010
        }

        const uint16_t addr = static_cast<uint16_t>(((intel_record_.ihr_data[0] << 8) + intel_record_.ihr_data[1])); /*PRQA S 3133 EOF*/
        intel_addr_idx_++;
        intel_addr_arr_[intel_addr_idx_] = addr;
    }
    else if (static_cast<IntelHexRecordType>(intel_record_.ihr_record_type) == IntelHexRecordType::INTEL_RT_DATA) {
        intel_size_arr_[intel_addr_idx_] += (intel_record_.ihr_bytes_count);
    }
    else {
    }

    intel_walker_ += static_cast<uint32_t>(intel_head_size_) + static_cast<uint32_t>(intel_record_.ihr_bytes_count * 2) + static_cast<uint32_t>(intel_tail_size_);  // PRQA S 3361 #RB_DEVIATION_PJ-W3_qacpp_3361
    while (intel_walker_ < parser_raw_size_) {
        if (parser_raw_ptr_[intel_walker_] == intel_start_code_) {
            break;
        }

        intel_walker_++;
    }

    return 0;
}

Int32 HexFileParser_Intel::ParseRecord()
{
    if (intel_walker_ < parser_raw_size_) {
        intel_record_.ihr_bytes_count = static_cast<uint8_t>(std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 1, 2), nullptr, 16));
        intel_record_.ihr_addr_offset = static_cast<uint16_t>(std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 3, 4), nullptr, 16));
        intel_record_.ihr_record_type = static_cast<uint8_t>(std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 7, 2), nullptr, 16));

        Int32 data_idx = 0;
        for (Int32 i = 0; i < intel_record_.ihr_bytes_count * 2; i += 2) {
            intel_record_.ihr_data[data_idx++] = static_cast<uint8_t>(std::stoi(
                std::string(parser_raw_ptr_ + intel_walker_ + intel_head_size_ + i, 2), nullptr, 16));
        }

        intel_record_.ihr_checksum = static_cast<uint8_t>(std::stoi(
            std::string(parser_raw_ptr_ + intel_walker_ + intel_head_size_ + intel_record_.ihr_bytes_count * 2, 2), nullptr, 16));
    }
    else {
        return -1;
    }

    intel_walker_ += static_cast<uint32_t>(intel_head_size_) + static_cast<uint32_t>(intel_record_.ihr_bytes_count * 2) + static_cast<uint32_t>(intel_tail_size_);  // PRQA S 3361 #RB_DEVIATION_PJ-W3_qacpp_3361
    while (intel_walker_ < parser_raw_size_) {
        if (parser_raw_ptr_[intel_walker_] == intel_start_code_) {
            break;
        }

        intel_walker_++;
    }
    /*
     printf("INFO: count = %02X, offset = %04X, type = %02X, checksum = %02X,
     data = ", intel_record_.ihr_bytes_count, intel_record_.ihr_addr_offset,
     intel_record_.ihr_record_type, intel_record_.ihr_checksum);

     for(Int32 i = 0; i < intel_record_.ihr_bytes_count; i++)
     {
         printf("%02X ", static_cast<uint8_t>((intel_record_.ihr_data[i])));
     }
     printf("\n");
 */
    return 0;
}

/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
/* PRQA S 4677 EOF #RB_DEVIATION_PJ-W3_qacpp_4677 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
uint8_t* HexFileParser_Intel::GetDataRecord(uint8_t* const size)
{
    std::ignore = ParseRecord();
    while (static_cast<IntelHexRecordType>(intel_record_.ihr_record_type) != IntelHexRecordType::INTEL_RT_DATA) {
        if (ParseRecord() < 0) {
            return nullptr;
        }
    }

    *size = intel_record_.ihr_bytes_count;
    return intel_record_.ihr_data;
}

uint32_t HexFileParser_Intel::GetDataRecord(uint8_t* buffer, uint32_t size)
{
    uint32_t counter = 0;
    uint32_t idx1_idx0_len = 0;

    if (intel_buff_idx1_ > 0) {
        idx1_idx0_len = intel_buff_idx1_ - intel_buff_idx0_;
        if (size >= idx1_idx0_len) {
            /* PRQA S 2849 EOF # RB_DEVIATION_PJ-W3_qacpp_2849 */
            /* PRQA S 5017 EOF # RB_DEVIATION_PJ-W3_certcppcm_5017 */
            std::ignore = memcpy(buffer, intel_data_buff_ + intel_buff_idx0_, idx1_idx0_len); /*PRQA S 4884 EOF*/
            counter += idx1_idx0_len;
            intel_buff_idx0_ = 0; /*PRQA S 3902 EOF*/
            intel_buff_idx1_ = 0;
        }
        else {
            std::ignore = memcpy(buffer, intel_data_buff_ + intel_buff_idx0_, size);
            counter += size;
            intel_buff_idx0_ += size;
        }
    }

    uint8_t batch_size = 0;
    uint8_t* batch_data = nullptr;
    while (counter < size) {
        batch_data = GetDataRecord(&batch_size);
        if (nullptr == batch_data) {
            break;
        }

        if (counter + batch_size < size) {
            std::ignore = memcpy(buffer + counter, batch_data, batch_size);
            counter += batch_size;
        }
        else {
            std::ignore = memcpy(buffer + counter, batch_data, size - counter);
            std::ignore = memcpy(intel_data_buff_, batch_data + size - counter, batch_size - size + counter); /*PRQA S 3840 ++*/

            intel_buff_idx1_ = batch_size - size + counter;
            counter = size;
        }
    }
    return counter;
}

}  // namespace hexparse
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
