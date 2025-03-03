//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <iomanip>
#include <iostream>
#include "bosch/vrte/saf/ted/utils/rb_utils.hpp"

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

static const char hexmap_ac[] = "0123456789abcdef";

// *************************************************************************************************
// \note For details refer to header file.
// \note Clarify why this workaround for strcmp seems to be necessary
// *************************************************************************************************
bool compareString(const char *f_strA_pc, const char *f_strB_pc)
{
    int pos_i = 0;
    bool equal_b = true;

    while ((f_strA_pc[pos_i] != '\0') && (f_strB_pc[pos_i] != '\0'))
    {
        if (f_strA_pc[pos_i] != f_strB_pc[pos_i])
        {
            equal_b = false;
            break;
        }
        pos_i++;
    }
    if (f_strA_pc[pos_i] != f_strB_pc[pos_i])
    {
        // End of one string reached -> strings do not have the same length
        equal_b = false;
    }

    return equal_b;
}

// *************************************************************************************************
// \note For details refer to header file.
// *************************************************************************************************
void showDataBlock(void * f_data_p, uint32_t f_length_u32)
{
    // Data buffer for output on stdout (holds 16 byte of data block content converted to hexadecimal format)
    // NOTE: 4 block of each 4 bytes -> +3 for spaces between the block and +1 for 0-terminator!
    char data_ac[16 * 2 + 3 + 1];
    uint32_t indexEnd_au32[2];
    uint32_t pos_u32;
    uint32_t index_u32;
    uint32_t offset_u32;

    if (f_data_p != nullptr)
    {
        std::cout << "Offset (in hex): Memory content (in hex)" << "\n";
        indexEnd_au32[0] = 0U;
        indexEnd_au32[1] = 0U;
        index_u32 = 0U;
        offset_u32 = 0U;
        while (index_u32 < f_length_u32)
        {
            pos_u32 = 0U;
            indexEnd_au32[0] += 16U;
            if (indexEnd_au32[0] > f_length_u32)
            {
                indexEnd_au32[0] = f_length_u32;
            }

            while (index_u32 < indexEnd_au32[0])
            {
                indexEnd_au32[1] += 4U;
                if (indexEnd_au32[1] > f_length_u32)
                {
                    indexEnd_au32[1] = f_length_u32;
                }

                while (index_u32 < indexEnd_au32[1])
                {
                    data_ac[pos_u32] = hexmap_ac[((unsigned char *)f_data_p)[index_u32] >> 4U];
                    pos_u32++;
                    data_ac[pos_u32] = hexmap_ac[((unsigned char *)f_data_p)[index_u32] & 0xFu];
                    pos_u32++;

                    index_u32++;
                }
                data_ac[pos_u32] = ' ';
                pos_u32++;
            }
            data_ac[pos_u32] = '\0';
            std::cout << std::right << std::setfill('0') << std::setw(6) << std::hex << offset_u32
                    << ": " << std::dec << data_ac << "\n";
            offset_u32 += 16U;
        }
        std::cout.flush();
    }
}

} // End of namespace utils
} // End of namespace ted
} // End of namespace saf
} // End of namespace vrte
} // End of namespace bosch
