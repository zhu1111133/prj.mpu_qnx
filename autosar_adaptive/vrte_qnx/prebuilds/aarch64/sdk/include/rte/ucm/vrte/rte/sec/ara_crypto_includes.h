//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         src/ucm/vrte/sec/ara_crypto_includes.h
/// @brief        Implements both keys_impl.h and verify_impl.h
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Hans Berghaell
/// @version
/// @remarks

#ifndef UCM_AAP_PROCESSING_VRTE_UCM_VRTE_SEC_ARA_CRYPTO_INCLUDES_H_
#define UCM_AAP_PROCESSING_VRTE_UCM_VRTE_SEC_ARA_CRYPTO_INCLUDES_H_

// RULECHECKER_comment(1, 8, check_pragma_usage, "AZB-59047 - suppressed warnings from other FCs", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#pragma GCC diagnostic ignored "-Weffc++"
#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/x509/x509_public_key_info.h"
#pragma GCC diagnostic pop

#endif  // UCM_AAP_PROCESSING_VRTE_UCM_VRTE_SEC_ARA_CRYPTO_INCLUDES_H_
