//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "fusion_activity.h"
#include "stdio.h"

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <chrono>
#include <cstring>
#include <future>
#include <signal.h>
#include <stdint.h>
#include <thread>

using namespace ara::log;

const int loopInterval = 1000; // loop interval

bool stop_application = false;

/**
 * @brief Handle signal to stop this application
 * @param signal [in] signal for Exit by SIGTERM
 */
void stop_act(int);
void ThreadAct(uint32_t, ara::core::String);
int run(int, uint32_t, uint32_t, std::string);