//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_UTILS_HPP_INCLUDED
#define RB_UTILS_HPP_INCLUDED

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
// \brief Compare the two C char string str1 and str2 against each other.
// \param[in] f_strA_pc First C-string (terminated by \0).
// \param[in] f_strB_pc Second C-string (terminated by \0).
// \return True if strings are identical in value and length, false otherwise.
// *************************************************************************************************
bool compareString(const char *f_strA_pc, const char *f_strB_pc);

// *************************************************************************************************
// TODO
// *************************************************************************************************
void showDataBlock(void * f_data_p, uint32_t f_length_u32);

} // End of namespace utils
} // End of namespace ted
} // End of namespace saf
} // End of namespace vrte
} // End of namespace bosch

#endif // RB_UTILS_HPP_INCLUDED
