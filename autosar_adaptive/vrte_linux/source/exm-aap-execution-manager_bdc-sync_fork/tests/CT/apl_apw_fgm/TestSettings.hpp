//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef TESTSETTINGS_HPP_
#define TESTSETTINGS_HPP_

#include "utils/PrimaryConfig.hpp"
namespace exm {
namespace testing {
constexpr uint32_t EXMD_MAXTIMEOUTS = exm::utils::PROCESS_MAX + 1; // + 1 is for internal purpose
}  // namespace testing
}  // namespace exm
#endif /* TESTSETTINGS_HPP_ */

