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

/// \file         ucm/ara/lib/araconv.h
/// \brief
/// \copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// \author       dsh8cob
/// \version
/// \remarks

#ifndef UCM_AAP_PKGMANAGER_ARA_LIB_ARACONV_H_
#define UCM_AAP_PKGMANAGER_ARA_LIB_ARACONV_H_

#include "ucm/lib/types.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/ara/api/aracom_includes.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace lib {

using ARATypes = bosch::vrte::ucm::lib::ara::ARATypes;
using Status   = ARATypes::PackageManagementStatusType;

/// \brief AraConv provides methods to coovert internal types to ara defined types and vice-versa.
#ifndef UCMS_GMOCK_TESTING
class Araconv : virtual protected ucm::mock::Sequence
{

public:
    /// Default constructor
    Araconv() = default;

    /// Copy Semantics
    Araconv(Araconv&&) = delete;

    /// Copy Semantics
    Araconv(Araconv const&) = delete;

    /// Move Semantics
    Araconv& operator=(Araconv&&) = delete;

    /// Move Semantics
    Araconv& operator=(Araconv const&) = delete;

    /// Default virtual destructor
    virtual ~Araconv() = default;

    /// \brief Convert array to native type.
    /// \param [IN] Transfer ID array
    /// \return Transfer Id of native type
    static bool
    arraytonll(::ara::ucm::TransferIdType, ARATypes::TransferIdType&)
    {
        return pop<bool>();
    }

    /// \brief Convert native type to array type.
    /// \param [IN] Transfer ID native type
    /// \return Transfer Id of array type
    static void nlltoarray(ARATypes::TransferIdType, uint8_t*)
    {
        return pop<void>();
    }

    /// \brief Convert status from enum to string.
    /// \param [IN] status of type enum class PackageManagementStatusType : std::uint8_t
    /// \return Status in the form of string
    static const char* status_cstr(Status) { return pop<char const*>(); }

    static ARATypes::SwPackageStateType
    swp_state_to_ara_state(const ucm::lib::fsm::SWPStateName)
    {
        return pop<ARATypes::SwPackageStateType>();
    }
};
#else
class Araconv
{
public:
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class Araconv_Mock
    {
    public:
        MOCK_METHOD(bool, arraytonll, ());
        MOCK_METHOD(const char*, status_cstr, ());
        MOCK_METHOD(ARATypes::SwPackageStateType, swp_state_to_ara_state, ());
        Araconv_Mock()
        {
            using testing::ByMove;
            using testing::Return;
            using testing::ReturnRef;
            ON_CALL(*this, arraytonll()).WillByDefault(Return(true));
            ON_CALL(*this, status_cstr())
                .WillByDefault(Return("default_status"));
            ON_CALL(*this, swp_state_to_ara_state())
                .WillByDefault(
                    Return(ARATypes::SwPackageStateType::kTransferred));
        }

        virtual ~Araconv_Mock() = default;
    };

#pragma GCC diagnostic pop

    using Araconv_NiceMock = ::testing::NiceMock<Araconv_Mock>;
    using Araconv_MockPtr  = std::unique_ptr<Araconv_NiceMock>;
    static Araconv_MockPtr Araconv_mock;

    static void make_mock()
    {
        if (not Araconv_mock) {
            Araconv_mock = std::make_unique<Araconv_NiceMock>();
        }
    }

    static Araconv_Mock& mock() { return *Araconv_mock; }

public:
    /// Default constructor
    Araconv() { make_mock(); };

    /// Copy Semantics
    Araconv(Araconv&&) = delete;

    /// Copy Semantics
    Araconv(Araconv const&) = delete;

    /// Move Semantics
    Araconv& operator=(Araconv&&) = delete;

    /// Move Semantics
    Araconv& operator=(Araconv const&) = delete;

    /// Default virtual destructor
    virtual ~Araconv() = default;

    static void nlltoarray(ARATypes::TransferIdType, uint8_t*) {}

    static bool
    arraytonll(::ara::ucm::TransferIdType, ARATypes::TransferIdType&)
    {
        return mock().arraytonll();
    }

    static const char* status_cstr(Status) { return mock().status_cstr(); }

    static ARATypes::SwPackageStateType
    swp_state_to_ara_state(const ucm::lib::fsm::SWPStateName)
    {
        return mock().swp_state_to_ara_state();
    }
};
#endif

}  // namespace lib
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_PKGMANAGER_ARA_LIB_ARACONV_H_
