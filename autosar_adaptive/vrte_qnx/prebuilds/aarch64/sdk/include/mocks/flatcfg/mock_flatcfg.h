//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/mocks/flatcfg/mock_flatcfg.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#include "flatcfg/flatcfg_error.h"

#include "flatbuffers/vrte.h"

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/core/vector.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <mutex>

#include "gmock/gmock.h"

#include "ucm/mock/sequence.h"

using namespace std;

namespace flatcfg {
class FlatCfg : protected ::bosch::vrte::ucm::mock::Sequence
{
public:
    template <typename T>
    FlatCfg(const T&)
    {}
    ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterList()
    {
        cout << "entered mock getswclusterlist" << endl;
        return pop<ara::core::Result<ara::core::Vector<ara::core::String>>>();
    }
    ara::core::Result<std::shared_ptr<void>> load(const ara::core::String&)
    {
        cout << "entered mock load" << endl;
        return pop<ara::core::Result<std::shared_ptr<void>>>();
    }
};
}  // namespace flatcfg
