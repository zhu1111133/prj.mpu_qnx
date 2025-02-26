//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/com/types.h"
#include "radar_activity.h"

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstring>
#include <stdlib.h>
#include <string.h>
#include <thread>

using namespace ara::log;

const int loopInterval = 1000; // loop interval

std::atomic_bool stop_application(false);

void stop_act(int);
void ThreadAct(uint32_t, ara::core::String);
int run(int, uint32_t, uint32_t, std::string);