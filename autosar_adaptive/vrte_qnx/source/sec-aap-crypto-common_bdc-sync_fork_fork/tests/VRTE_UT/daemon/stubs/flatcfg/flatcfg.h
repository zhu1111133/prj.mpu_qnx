/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DAEMON_STUBS_FLATCFG_FLATCFG
#define TESTS_VRTE_UT_DAEMON_STUBS_FLATCFG_FLATCFG

#include "Mock_flatcfg.h"
#include "flatbuffers/flatbuffers.h"
#include "flatbuffers/vrte.h"

#include <iostream>
#include <string>

namespace flatcfg
{
class FlatCfg
{
public:
    static testing::Mock_Flatcfg* global_mockFlatcfg;

    template<typename T>
    FlatCfg(const flatbuffers::vrte::FcBase<T>& fcInfo) noexcept
    {
        static_cast<T>(fcInfo);
    }
    /// @brief     Constructor
    /// @details   Default constructor is not allowed as the FC-name is needed
    FlatCfg() = delete;
    /// @brief     Destructor
    virtual ~FlatCfg() = default;

    /// @brief     Copying of FlatCfg objects is not allowed
    FlatCfg(const FlatCfg& obj) = delete;
    FlatCfg& operator=(const FlatCfg&) = delete;

    /// @brief     Move semantics, deleted because we have a mutex as a member
    FlatCfg(FlatCfg&& obj) = delete;
    FlatCfg& operator=(FlatCfg&&) = delete;

    ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterList() noexcept;
    ara::core::Result<std::shared_ptr<void>> load(const ara::core::String& SwClusterName) noexcept;
};

} // namespace flatcfg

#endif /* TESTS_VRTE_UT_DAEMON_STUBS_FLATCFG_FLATCFG */
