// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMEXCLUSIVECONTROLOBJECT_H_INCLUDED
#define NMEXCLUSIVECONTROLOBJECT_H_INCLUDED

#include <mutex>

namespace nm
{
extern std::mutex s_serviceInterfaceUpdateMutex;
extern std::mutex s_sentCallbackMutex;
extern std::mutex s_receivedCallbackMutex;
extern std::mutex s_sendBufferMutex;
extern std::mutex s_timerUpdateMutex;
} // namespace nm

#endif
