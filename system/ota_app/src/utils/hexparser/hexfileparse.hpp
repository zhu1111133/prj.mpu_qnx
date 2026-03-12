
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

/// @file         src/lib/hexparser/hexfileparse.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Tang Bo(bo.tang2@cn.bosch.com)
/// @version
/// @remarks

#ifndef LIB_HEX_FILE_PARSER_H__
#define LIB_HEX_FILE_PARSER_H__

#include <fcntl.h>
#include <stdint.h>
//#include <stdio.h>
//#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include <iostream>
#include <string>
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace hexparse
{
/* PRQA S 2113 EOF #RB_DEVIATION_PJ-W3_qacpp_2113 */
class FileLoader
{
public:
    FileLoader();
    FileLoader(const FileLoader& that) /*PRQA S 2634 EOF*/
        : fl_raw_data_ptr_{that.fl_raw_data_ptr_}
        , fl_raw_data_size_{that.fl_raw_data_size_}
    {
    }
    FileLoader& operator=(const FileLoader& that) &
    {
        if (this == &that) {
            return *this;
        }
        fl_raw_data_ptr_ = that.fl_raw_data_ptr_;
        fl_raw_data_size_ = that.fl_raw_data_size_;
        return *this;
    }
    virtual ~FileLoader()
    {
        try {
            UnloadFile();
        }
        // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
        catch (const std::exception& e) {
            //std::cerr << e.what() << '\n';
        }
        catch (...) {
            //std::cerr << "Unknown exception caught in destructor.'\n'";
        }
    }

    Int32 LoadFile(const char* file);
    void UnloadFile();
    const char* GetContent() const { return fl_raw_data_ptr_; }
    uint32_t GetVolume() const { return fl_raw_data_size_; }

private:
    char* fl_raw_data_ptr_;
    uint32_t fl_raw_data_size_;
};

class HexFileParser
{
public:
    HexFileParser()
        : parser_addr_{0}, parser_volume_{0}, parser_raw_size_{0} {};

    virtual ~HexFileParser() = default;
    uint32_t GetAddress() const { return parser_addr_; }
    uint32_t GetVolume() const { return parser_volume_; }

    virtual void ParseData(const FileLoader* loader) = 0;
    virtual uint8_t* GetDataRecord(uint8_t* const size) = 0;
    virtual uint32_t GetDataRecord(uint8_t* buffer, uint32_t size) = 0;

protected:
    uint32_t parser_addr_;    // start address
    uint32_t parser_volume_;  // total data size

    const char* parser_raw_ptr_{nullptr};
    uint32_t parser_raw_size_;
};

}  // namespace hexparse
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  // LIB_HEX_FILE_PARSER_H__
