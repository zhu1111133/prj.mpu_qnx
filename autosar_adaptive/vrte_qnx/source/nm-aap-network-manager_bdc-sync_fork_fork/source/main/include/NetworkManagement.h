// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NETWORKMANAGEMENT_H_INCLUDED
#define NETWORKMANAGEMENT_H_INCLUDED

#include <atomic>

namespace nm
{
extern std::atomic<bool> s_killSwitch;
} // namespace nm

#endif
