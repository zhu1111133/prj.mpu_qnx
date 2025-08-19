//==============================================================================
//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef MOCK_FLATCFG_H
#define MOCK_FLATCFG_H

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "dltd_flatcfg_generated.h"
#include "flatcfg/flatcfg.h"

class MockFlatCfg : public flatcfg::FlatCfg {
   public:
    MockFlatCfg() : flatcfg::FlatCfg(flatbuffers::vrte::DLTD{}) {
    }
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::String>>), getSwClusterList, (), (noexcept));
    MOCK_METHOD((ara::core::Result<std::shared_ptr<void>>), load, (const ara::core::String&), (noexcept));
};

static MockFlatCfg* mockFlatCfgPtr = nullptr;

namespace flatcfg {

ara::core::Result<ara::core::Vector<ara::core::String>> FlatCfg::getSwClusterList(void) noexcept {
    return mockFlatCfgPtr->getSwClusterList();
}

ara::core::Result<std::shared_ptr<void>> FlatCfg::load(const ara::core::String& SwClusterName) noexcept {
    return mockFlatCfgPtr->load(SwClusterName);
}

}  // namespace flatcfg

#endif /* MOCK_FLATCFG_H */
