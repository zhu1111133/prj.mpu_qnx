//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      SecurityPolicy.cpp
/// @brief     clSecurityPolicy class interface Implementation
/// @copyright Robert Bosch GmbH  2019
/// @author    Andrey Minkevich

#include "SecurityPolicy.hpp"
#include "utils/MutexGuard.hpp"

namespace exm {
namespace utils {

clSecurityPolicy::clSecurityPolicy() : ISecurityPolicy() {}

clSecurityPolicy::~clSecurityPolicy() {}

StdReturnType clSecurityPolicy::getQNXSecpol(utils::IMutex &guard,
                                             const char *secpolname,
                                             uint32_t &type_id) {
  StdReturnType ret = StdReturnType::OK;

  // It is important to always open/read/close under the guard,
  // so that the libsecpol internal file descriptor doesn't collide with
  // exm handling of file descriptors.

  const utils::MutexGuard mguard(
      guard); /* creates the guard and checks for an */
  if (mguard.GetMutexReturnType() !=
      StdReturnType::OK) /* error. This is useful enough to */
  {                      /* keep. */
    return StdReturnType::FATAL_ERROR;
  }

#ifdef __QNX__
  secpolFileHandler = secpol_open(NULL, 0);
  if (nullptr == secpolFileHandler) {
    ret = StdReturnType::FATAL_ERROR;
  }

  type_id = secpol_get_type_id(secpolFileHandler, secpolname);
  if (SECPOL_INVALID_TYPE == type_id) {
    ret = StdReturnType::FATAL_ERROR;
  }

  if (nullptr != secpolFileHandler) {
    secpol_close(secpolFileHandler);
  }
#else
  static_cast<void>(secpolname);
  static_cast<void>(type_id);
#endif

  return ret;
}

} /* namespace utils */
} /* namespace exm */
