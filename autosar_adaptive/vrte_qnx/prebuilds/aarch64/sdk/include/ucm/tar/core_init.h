//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc/core_init.cpp
/// @brief
/// @copyright    2024 by ETAS GmbH
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_SAFE_TAR__UCM_TAR_H
#define UCMS_SAFE_TAR__UCM_TAR_H

#include <ara/core/initialization.h>

extern "C" void
ara_core_fcinit(ara::core::Vector<ara::core::String>& features,
                ara::core::Result<ara::core::InitializationStatus>& result);
extern "C" void
ara_core_fcdeinit(ara::core::Result<void>& result);

#endif
