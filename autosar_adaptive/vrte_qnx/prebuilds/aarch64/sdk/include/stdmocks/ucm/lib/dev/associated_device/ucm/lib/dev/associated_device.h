// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lip/dev/device.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_DEV_ASSOCIATED_DEVICE_H_
#define UCM_AAP_LIBRARY_LIB_DEV_ASSOCIATED_DEVICE_H_

#include "ucm/lib/types.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/model/associated_device.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {
#ifndef UCMS_GMOCK_TESTING
class AssociatedDevice final : virtual protected ucm::mock::Sequence
{

public:
    using SupportedArtefactType = ::UCMSFlatBuffer::ArtefactTypeEnum;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const id_type devid_invalid{id_type_max};

    constexpr static const id_type& invalid_devid() noexcept
    {
        return devid_invalid;
    }

    using AccessMode = ::UCMSFlatBuffer::AccessModeEnum;

    struct Specs
    {
        id_type devid_{devid_invalid};  // associated_device id
        AccessMode access_mode_{};
    };

    // copy semantics
    AssociatedDevice(const AssociatedDevice&)            = delete;
    AssociatedDevice& operator=(const AssociatedDevice&) = delete;

    // move semantic
    AssociatedDevice(AssociatedDevice&&) noexcept   = default;
    AssociatedDevice& operator=(AssociatedDevice&&) = default;

    virtual ~AssociatedDevice() = default;

    const id_type& devid() const noexcept
    {
        return mock::Sequence::pop<id_type const&>();
    }
    const AccessMode& access_mode() const noexcept
    {
        return mock::Sequence::pop<const AccessMode&>();
    }

    static lib::fun::Result<AssociatedDevice, lib::err::Error>
    create(Specs&&) noexcept
    {
        using Res_t = lib::fun::Result<AssociatedDevice, lib::err::Error>;
        bool has_val{pop<bool>()};
        if (has_val) {
            return Res_t(AssociatedDevice{{}});
        }
        lib::err::Error err{pop<lib::err::Error>()};

        return Res_t{std::move(err)};
    }

    void add_supported_artefact_type(SupportedArtefactType) noexcept {}

    const fun::vector<SupportedArtefactType>&
    supported_artefact_types() const noexcept
    {
        return mock::Sequence::pop<const fun::vector<SupportedArtefactType>&>();
    }

    AssociatedDevice(Specs&&) {}
};
#else

class AssociatedDevice final
{

public:
    using SupportedArtefactType = ::UCMSFlatBuffer::ArtefactTypeEnum;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const id_type devid_invalid{id_type_max};

    constexpr static const id_type& invalid_devid() noexcept
    {
        return devid_invalid;
    }

    using AccessMode = ::UCMSFlatBuffer::AccessModeEnum;

    struct Specs
    {
        id_type devid_{devid_invalid};  // associated_device id
        AccessMode access_mode_{};
    };

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class AssociatedDevice_Mock
    {
    public:
        MOCK_METHOD(const id_type&, devid, (), (const, noexcept));
        MOCK_METHOD(const AccessMode&, access_mode, (), (const, noexcept));
        MOCK_METHOD((lib::fun::Result<AssociatedDevice, lib::err::Error>),
                    create, (), (noexcept));
        MOCK_METHOD((const fun::vector<SupportedArtefactType>&),
                    supported_artefact_types, (), (const, noexcept));

        AssociatedDevice_Mock()
        {
            using ::testing::ByMove;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, devid()).WillByDefault(ReturnRef(sp_.devid_));
            ON_CALL(*this, access_mode())
                .WillByDefault(ReturnRef(sp_.access_mode_));
            ON_CALL(*this, create())
                .WillByDefault(Return(
                    ByMove(lib::fun::Result<AssociatedDevice, lib::err::Error>{
                        lib::err::no_ucm_error()})));
            ON_CALL(*this, supported_artefact_types())
                .WillByDefault(ReturnRef(sat_));
        }

    private:
        Specs sp_{};
        fun::vector<SupportedArtefactType> sat_{};
    };
#pragma GCC diagnostic pop
    using AssociatedDevice_NiceMock =
        ::testing::NiceMock<AssociatedDevice_Mock>;
    using AssociatedDevice_MockPtr = std::unique_ptr<AssociatedDevice_NiceMock>;
    static AssociatedDevice_MockPtr AssociatedDevice_mock;

    static void make_mock()
    {
        if (not AssociatedDevice_mock) {
            AssociatedDevice_mock =
                std::make_unique<AssociatedDevice_NiceMock>();
        }
    }

    static AssociatedDevice_Mock& mock() { return *AssociatedDevice_mock; }

    AssociatedDevice() { make_mock(); }
    // copy semantics
    AssociatedDevice(const AssociatedDevice&)            = delete;
    AssociatedDevice& operator=(const AssociatedDevice&) = delete;

    // move semantic
    AssociatedDevice(AssociatedDevice&&) noexcept   = default;
    AssociatedDevice& operator=(AssociatedDevice&&) = default;

    virtual ~AssociatedDevice() = default;

    const id_type& devid() const noexcept { return mock().devid(); }
    const AccessMode& access_mode() const noexcept
    {
        return mock().access_mode();
    }

    static lib::fun::Result<AssociatedDevice, lib::err::Error>
    create(Specs&&) noexcept
    {
        return mock().create();
    }

    const fun::vector<SupportedArtefactType>&
    supported_artefact_types() const noexcept
    {
        return mock().supported_artefact_types();
    }

    void add_supported_artefact_type(SupportedArtefactType) noexcept {}
    AssociatedDevice(Specs&&) { make_mock(); }
};

#endif

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_DEV_DEVICE_H_
