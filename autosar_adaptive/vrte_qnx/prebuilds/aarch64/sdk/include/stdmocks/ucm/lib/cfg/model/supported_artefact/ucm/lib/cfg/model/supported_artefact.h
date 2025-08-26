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

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/supported_artefact/ucm/lib/cfg/model/supported_artefact.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__SUPPORTEDARTEFACTFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__SUPPORTEDARTEFACTFBS_H_

#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"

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
class SupportedArtefact final : protected virtual mock::Sequence
{
public:
    using SupportedArtefactType = UCMSFlatBuffer::SupportedArtefacts;

    explicit SupportedArtefact(const SupportedArtefactType&) noexcept {};
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    SupportedArtefact(SupportedArtefact&&)      = default;
    SupportedArtefact(const SupportedArtefact&) = delete;

    SupportedArtefact& operator=(SupportedArtefact&&)      = delete;
    SupportedArtefact& operator=(const SupportedArtefact&) = delete;

    ~SupportedArtefact() = default;

    lib::err::Error parse() const noexcept { return pop<lib::err::Error>(); };

    UCMSFlatBuffer::ArtefactTypeEnum type() const noexcept
    {
        return pop<UCMSFlatBuffer::ArtefactTypeEnum>();
    };
};
#else
class SupportedArtefact final
{
public:
    using SupportedArtefactType = UCMSFlatBuffer::SupportedArtefacts;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class SupportedArtefact_Mock
    {
    public:
        MOCK_METHOD(lib::err::Error, parse, (), (const, noexcept));
        MOCK_METHOD(UCMSFlatBuffer::ArtefactTypeEnum, type, (),
                    (const, noexcept));

        SupportedArtefact_Mock()
        {
            using ::testing::ByMove;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, parse())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, type())
                .WillByDefault(Return(UCMSFlatBuffer::ArtefactTypeEnum{}));
        }
    };
#pragma GCC diagnostic pop
    using SupportedArtefact_NiceMock =
        ::testing::NiceMock<SupportedArtefact_Mock>;
    using SupportedArtefact_MockPtr =
        std::unique_ptr<SupportedArtefact_NiceMock>;
    static SupportedArtefact_MockPtr SupportedArtefact_mock;

    static void make_mock()
    {
        if (not SupportedArtefact_mock) {
            SupportedArtefact_mock =
                std::make_unique<SupportedArtefact_NiceMock>();
        }
    }

    static SupportedArtefact_Mock& mock() { return *SupportedArtefact_mock; }

    explicit SupportedArtefact(const SupportedArtefactType&) noexcept
    {
        make_mock();
    };
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    SupportedArtefact(SupportedArtefact&&)      = default;
    SupportedArtefact(const SupportedArtefact&) = delete;

    SupportedArtefact& operator=(SupportedArtefact&&)      = delete;
    SupportedArtefact& operator=(const SupportedArtefact&) = delete;

    ~SupportedArtefact() = default;

    lib::err::Error parse() const noexcept { return mock().parse(); }

    UCMSFlatBuffer::ArtefactTypeEnum type() const noexcept
    {
        return mock().type();
    }
};
#endif
}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__AUTOSARSETFBS_H_
