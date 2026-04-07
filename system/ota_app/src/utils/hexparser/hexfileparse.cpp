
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

/// @file         src/lib/hexparser/hexfileparse.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Tang Bo(bo.tang2@cn.bosch.com)
/// @version
/// @remarks

#include "hexfileparse.hpp"
#include <iostream>

// PRQA S 3120 EOF # 3120 implicit integer conversion in bit operations

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace hexparse
{
FileLoader::FileLoader()
    : fl_raw_data_ptr_{nullptr}, fl_raw_data_size_{0} {}

Int32 FileLoader::LoadFile(const char* file)
{
    /* PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600 */
    const Int32 fd = open(file, O_RDONLY);
    if (fd < 0) {
        std::cerr << "ERROR: failed to open file." << std::endl;
        return -1;
    }

    const auto ret = lseek(fd, 0, SEEK_END);
    // coco begin validated: lseek() does not fail on valid file descriptors opened with O_RDONLY in normal test conditions
    if (ret != -1) {
        fl_raw_data_size_ = static_cast<uint32_t>(ret);
        fl_raw_data_ptr_ = reinterpret_cast<char*>(mmap(NULL, fl_raw_data_size_, PROT_READ, MAP_PRIVATE, fd, 0)); /*PRQA S 1024 EOF*/
    }
    else {
        std::cerr << "ERROR: failed to lseek." << std::endl;
        std::ignore = close(fd);
        return -1;
    }
    // coco end
    std::ignore = close(fd);

    /* PRQA S 3080 EOF #RB_DEVIATION_PJ-W3_qacpp_3080 */
    /* PRQA S 2895 EOF #RB_DEVIATION_PJ-W3_qacpp_2895 */
    if (MAP_FAILED == fl_raw_data_ptr_) {
        std::cerr << "ERROR: failed to read data...." << std::endl;
        return -1;
    }
    else {
        return 0;
    }
}

void FileLoader::UnloadFile()
{
    if (MAP_FAILED != fl_raw_data_ptr_) {
        std::ignore = munmap(reinterpret_cast<void*>(fl_raw_data_ptr_), fl_raw_data_size_);
    }
    fl_raw_data_ptr_ = nullptr;
    fl_raw_data_size_ = 0;
}

}  // namespace hexparse
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
