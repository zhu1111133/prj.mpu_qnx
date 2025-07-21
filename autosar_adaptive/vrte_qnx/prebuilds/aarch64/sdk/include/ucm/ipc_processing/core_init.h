//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024-2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc_processing/core_init.cpp
/// @brief
/// @copyright    ETAS GmbH 2024-2025
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING_H
#define UCMS_IPC__UCM_IPC_PROCESSING_H

// RULECHECKER_comment(1, 6, check_pragma_usage, "suppressed warning as error from imported files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wmissing-braces"
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#include <ara/core/initialization.h>
#pragma GCC diagnostic pop

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

/// @brief Function called by ara-core during initialization
/// @param features Features provided by the library
/// @param result Result of the initalization
extern "C" void ara_core_fcinit(
    ara::core::Vector<ara::core::String>* features,
    ara::core::Result<ara::core::InitializationStatus>* result);

/// @brief Function called by ara-core during deinitialization
/// @param result Result of the deinitalization
extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result);

/// @}

#endif