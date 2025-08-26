// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/model/ucm/lib/cfg/model/model.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__MODELFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__MODELFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string_view.h"
#include "ucm/lib/cfg/model/autosar_settings.h"
#include "ucm/lib/cfg/model/extended_settings.h"
#include "ucm/lib/cfg/model/security_settings.h"
#include "ucm/lib/dev/memslot.h"
#include "ucm/lib/dev/device.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {
#ifndef UCMS_GMOCK_TESTING
class Model final : protected virtual mock::Sequence
{
public:
    using FBuffType  = ucm::lib::cfg::fbs::Flatcfg;
    using EcuCfgType = FBuffType::EcuCfgType;

    explicit Model() noexcept {}
    explicit Model(FBuffType&&) noexcept {}

    Model(Model&&)      = default;
    Model(const Model&) = delete;

    Model& operator=(Model&&)      = default;
    Model& operator=(const Model&) = delete;

    virtual ~Model() = default;

    bool is_loaded() const noexcept { return pop<bool>(); }

    lib::fun::string_view function_cluster() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    uint8_t version_major() const noexcept { return pop<uint8_t>(); }

    uint8_t version_minor() const noexcept { return pop<uint8_t>(); }

    AutosarSettings autosar_settings() const noexcept
    {
        return pop<AutosarSettings>();
    }

    ExtendedSettings extended_settings() const noexcept
    {
        return pop<ExtendedSettings>();
    }

    SecuritySettings security_settings() const noexcept
    {
        return pop<SecuritySettings>();
    }

    ImagesList images() const noexcept { return pop<ImagesList>(); }

    ucm::lib::fun::vector<lib::dev::Device::Specs> device_specs() const noexcept
    {
        return pop<fun::vector<lib::dev::Device::Specs>>();
    }

    const EcuCfgType& flatcfg() const noexcept
    {
        return pop<const EcuCfgType&>();
    }
};
#else

class Model final
{
public:

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class Model_Mock
    {
    public:
        MOCK_METHOD(bool, is_loaded, (), (noexcept));
        MOCK_METHOD(lib::fun::string_view, function_cluster, (), (const, noexcept));
        MOCK_METHOD(uint8_t, version_major, (), (const, noexcept));
        MOCK_METHOD(uint8_t, version_minor, (), (const, noexcept));
        MOCK_METHOD(AutosarSettings, autosar_settings, (), (const, noexcept));
        MOCK_METHOD(ExtendedSettings, extended_settings, (), (const, noexcept));
        MOCK_METHOD(ImagesList, images, (), (const, noexcept));
        MOCK_METHOD(ucm::lib::fun::vector<lib::dev::Device::Specs>, device_specs,
                    (), (const, noexcept));
        MOCK_METHOD(const ucm::lib::cfg::fbs::Flatcfg::EcuCfgType&, flatcfg, (),
                    (const, noexcept));

        fun::string dummy_string_{};
        fun::string_view dummy_string_view_{dummy_string_};

        Model_Mock()
        {
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, is_loaded()).WillByDefault(Return(true));
            ON_CALL(*this, function_cluster())
                .WillByDefault(Return(dummy_string_view_));
            ON_CALL(*this, version_major()).WillByDefault(Return(0));
            ON_CALL(*this, version_minor()).WillByDefault(Return(0));
            //ON_CALL(*this, autosar_settings()).WillByDefault(Return());
            //ON_CALL(*this, extended_settings()).WillByDefault(Return());
            //ON_CALL(*this, images()).WillByDefault(Return(ImagesList{}));
            ON_CALL(*this, device_specs())
                .WillByDefault(
                    Return(ucm::lib::fun::vector<lib::dev::Device::Specs>{}));
        }
    };

#pragma GCC diagnostic pop

    using Model_NiceMock = ::testing::NiceMock<Model_Mock>;
    using Model_MockPtr  = std::unique_ptr<Model_NiceMock>;
    static Model_MockPtr Model_mock;

    static void make_mock()
    {
        if (not Model_mock) {
            Model_mock = std::make_unique<Model_NiceMock>();
        }
    }

    static Model_Mock& mock() { return *Model_mock; }

public:
    using FBuffType  = ucm::lib::cfg::fbs::Flatcfg;
    using EcuCfgType = FBuffType::EcuCfgType;

    explicit Model() noexcept {}
    explicit Model(FBuffType&&) noexcept {}

    Model(Model&&)      = default;
    Model(const Model&) = delete;

    Model& operator=(Model&&)      = default;
    Model& operator=(const Model&) = delete;

    virtual ~Model() = default;

    bool is_loaded() const noexcept { return mock().is_loaded(); }

    lib::fun::string_view function_cluster() const noexcept
    {
        return mock().function_cluster();
    }

    uint8_t version_major() const noexcept { return mock().version_major(); }

    uint8_t version_minor() const noexcept { return mock().version_minor(); }

    AutosarSettings autosar_settings() const noexcept
    {
        return mock().autosar_settings();
    }

    ExtendedSettings extended_settings() const noexcept
    {
        return mock().extended_settings();
    }

    ImagesList images() const noexcept { return mock().images(); }

    ucm::lib::fun::vector<lib::dev::Device::Specs> device_specs() const noexcept
    {
        return mock().device_specs();
    }

    const EcuCfgType& flatcfg() const noexcept { return mock().flatcfg(); }
};

#endif
}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_CFG__MODELFBS_H_
