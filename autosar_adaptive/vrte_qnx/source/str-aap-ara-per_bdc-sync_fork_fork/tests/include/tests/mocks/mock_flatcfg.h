/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_FLATCFG_H
#define MOCK_FLATCFG_H

#include <gmock/gmock.h>

#include <flatcfg/flatcfg.h>

#include <memory>

class MockFlatCfgFields : public flatbuffers::vrte::FcBase<MockFlatCfgFields>
{
private:
    static constexpr std::int32_t
    _versionMajor() noexcept
    {
        return static_cast<int32_t>(-1L);
    }

    static constexpr std::int32_t
    _versionMinor() noexcept
    {
        return static_cast<int32_t>(-1L);
    }

    static constexpr const char*
    _name() noexcept
    {
        return "MOCK";
    }

    friend FcBase<MockFlatCfgFields>;
};

class MockFlatCfg : public flatcfg::FlatCfg
{
public:
    // need custom constructor
    MockFlatCfg() noexcept : flatcfg::FlatCfg(MockFlatCfgFields {})
    { }

    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::String>>), getSwClusterList, (), (noexcept, override));
    MOCK_METHOD((ara::core::Result<std::shared_ptr<void>>), load, (const ara::core::String&), (noexcept, override));
};

// Pointer needs to be created and deleted like this:
// static void SetUpTestSuite()    { mockFlatCfgPtr = new MockFlatCfg(); }
// static void TearDownTestSuite() { delete mockFlatCfgPtr; }
// void TearDown() override       { Mock::VerifyAndClearExpectations(mockFlatCfgPtr); }
static std::unique_ptr<MockFlatCfg> mockFlatCfgPtr = nullptr;

namespace flatcfg
{
ara::core::Result<ara::core::Vector<ara::core::String>>
FlatCfg::getSwClusterList(void) noexcept
{
    return mockFlatCfgPtr->getSwClusterList();
}

ara::core::Result<std::shared_ptr<void>>
FlatCfg::load(const ara::core::String& SwClusterName) noexcept
{
    return mockFlatCfgPtr->load(SwClusterName);
}
}  // namespace flatcfg

#endif  // MOCK_FLATCFG_H
