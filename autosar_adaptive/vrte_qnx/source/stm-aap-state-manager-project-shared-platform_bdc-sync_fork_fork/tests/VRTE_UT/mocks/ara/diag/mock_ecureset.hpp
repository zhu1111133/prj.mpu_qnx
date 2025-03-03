//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/diag/mock_ecureset.h
/// @brief     MockDelegatee for ara::diag::EcuResetRequestImpl class
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCK_ECURESET_HPP_INCLUDED
#define MOCK_ECURESET_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "ara/core/mock_instance_specifier.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "ara/diag/ecu_reset_request.h"

namespace ara
{
namespace diag
{

class MockEcuReset
{
public:
    MOCK_CONST_METHOD0(Offer, ara::core::Result<void>());
    MOCK_CONST_METHOD0(StopOffer, void());
    MOCK_METHOD4(RequestReset,
                 ara::core::Future<void>(ResetRequestType resetType,
                                         ara::core::Optional<std::uint8_t>,
                                         const MetaInfo& metaInfo,
                                         CancellationHandler));
    MOCK_METHOD3(EnableRapidShutdown, ara::core::Future<void>(bool, const MetaInfo&, CancellationHandler));
    MOCK_METHOD1(ExecuteReset, void(const MetaInfo&));
};

MockEcuReset* g_MockEcuResetPtr = nullptr;

CREATE_MOCK_INSTANCE(MockEcuReset, g_MockEcuResetPtr);

EcuResetRequest::EcuResetRequest(const ara::core::InstanceSpecifier& /*specifier*/) {}

EcuResetRequest::~EcuResetRequest() {}

ara::core::Result<void> EcuResetRequest::Offer() const
{
    return g_MockEcuResetPtr->Offer();
}

void EcuResetRequest::StopOffer() const
{
    g_MockEcuResetPtr->StopOffer();
}

class EcuResetRequestDelegatee : public EcuResetRequest
{
public:
    EcuResetRequestDelegatee()
        : EcuResetRequest(core::InstanceSpecifier::CreateOriginal("test").Value())
    {
    }
    ara::core::Future<void>
    EnableRapidShutdown(bool enable, const MetaInfo& metaInfo, CancellationHandler cancellationHandler) override
    {
        return g_MockEcuResetPtr->EnableRapidShutdown(enable, metaInfo, cancellationHandler);
    }
    ara::core::Future<void> RequestReset(ResetRequestType                  resetType,
                                         ara::core::Optional<std::uint8_t> id,
                                         const MetaInfo&                   metaInfo,
                                         CancellationHandler               cancellationHandler) override
    {
        return g_MockEcuResetPtr->RequestReset(resetType, id, metaInfo, cancellationHandler);
    }
    void ExecuteReset(const MetaInfo& metaInfo) override
    {
        g_MockEcuResetPtr->ExecuteReset(metaInfo);
    }
};

}  // namespace diag
}  // namespace ara

#endif  // MOCK_ECURESET_HPP_INCLUDED
