// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef FLATCFG_H_
#define FLATCFG_H_

#include <gmock/gmock.h>

#include <memory>

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include <flatcfg/flatcfg_error.h>

#include <iostream>
namespace flatcfg {
class Mock_Flatcfg {
   public:
    MOCK_METHOD0(getSwClusterList, ara::core::Result<ara::core::Vector<ara::core::String>>());
    MOCK_METHOD1(load, ara::core::Result<std::shared_ptr<void>>(const ara::core::String&));
};

class FlatCfg {
   public:
    static Mock_Flatcfg* mock_flat_cfg_;

    template <typename T>
    FlatCfg(const T&) {
    }
    ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterList() {
        return mock_flat_cfg_->getSwClusterList();
    }
    ara::core::Result<std::shared_ptr<void>> load(const ara::core::String& swcl) {
        return mock_flat_cfg_->load(swcl);
    }
};

}  // namespace flatcfg
#endif  // FLATCFG_H_
