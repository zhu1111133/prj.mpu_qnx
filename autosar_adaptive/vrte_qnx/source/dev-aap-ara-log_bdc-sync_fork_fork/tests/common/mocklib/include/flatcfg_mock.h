//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// This file is property of ETAS GmbH and DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/common/mocklib/include/flatcfg_mock.h
/// @brief     Mock class for Flatcfg
/// @copyright ETAS GmbH and DENSO CORPORATION 2024
/// @author    VRTE FUN team
//
//=============================================================================

#ifndef BOSCH_VRTE_LOG_FLATCFG_MOCK_H_
#define BOSCH_VRTE_LOG_FLATCFG_MOCK_H_

#include <memory>

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "gmock/gmock.h"
#include "log_flatcfg_generated.h"

class FlatCfgMock {
   public:
    MOCK_METHOD0(getSwClusterList, ara::core::Result<ara::core::Vector<ara::core::String>>());
    MOCK_METHOD1(load, ara::core::Result<std::shared_ptr<void>>(const ara::core::String& SwClusterName));
};

static FlatCfgMock* mockFlatCfgPtr = nullptr;

namespace flatcfg {
ara::core::Result<ara::core::Vector<ara::core::String>> FlatCfg::getSwClusterList(void) noexcept {
    return mockFlatCfgPtr->getSwClusterList();
}

ara::core::Result<std::shared_ptr<void>> FlatCfg::load(const ara::core::String& SwClusterName) noexcept {
    return mockFlatCfgPtr->load(SwClusterName);
}
template <typename T>
inline FlatCfg fcfg(const T log) {
}
}  // namespace flatcfg

#endif  // BOSCH_VRTE_LOG_FLATCFG_MOCK_H_