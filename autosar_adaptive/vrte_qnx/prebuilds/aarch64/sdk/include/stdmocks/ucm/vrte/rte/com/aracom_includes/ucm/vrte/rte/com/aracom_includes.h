//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/vrte/rte/stm/aracom_includes.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__ARACOM_INCLUDES_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__ARACOM_INCLUDES_H_

#include <memory>
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wswitch-enum"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wswitch-default"
#pragma GCC diagnostic ignored "-Wold-style-cast"
#pragma GCC diagnostic ignored "-Wstack-protector"
#pragma GCC diagnostic ignored "-Wstrict-overflow"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#include "ara/core/result.h"
#include "packagemanagement_skeleton.h"
#include "triggerinout_statemachinestate_proxy.h"
#include "types.hpp"
#pragma GCC diagnostic pop

#include "ucm/mock/sequence.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/string.h"

template <typename HandleType>
using ServiceHandleContainer = ::ara::core::Vector<HandleType>;

namespace ara {
namespace sm {

using FGNameType                  = ::bosch::vrte::ucm::lib::fun::string;
using stmStateManagementErrorType = uint8_t;
using FunctionGroupList = ::bosch::vrte::ucm::lib::fun::vector<FGNameType>;

namespace default_fg {
namespace proxy {

struct TriggerInOut_StateDefaultFGProxy
{};

}  // namespace proxy
}  // namespace default_fg

namespace update_request {

using FunctionGroupList_t = ara::sm::FunctionGroupList;

#ifndef ARA_VERSION_20_11
struct OutputStopUpdateSession
{
    ara::sm::stmStateManagementErrorType stmerror;
};
#endif

struct OutputResetMachine
{
    ara::sm::stmStateManagementErrorType stmerror;
};

#ifdef ARA_VERSION_20_11
struct OutputStartUpdateSession
{
    ara::sm::stmStateManagementErrorType stmerror;
};
#else
struct OutputRequestUpdateSession
{
    ara::sm::stmStateManagementErrorType stmerror;
};
#endif

struct OutputPrepareUpdate
{
    ara::sm::stmStateManagementErrorType stmerror;
};

struct OutputVerifyUpdate
{
    ara::sm::stmStateManagementErrorType stmerror;
};

struct OutputPrepareRollback
{
    ara::sm::stmStateManagementErrorType stmerror;
};

namespace proxy {

struct UpdateRequestProxy
{
    struct HandleType
    {
        explicit HandleType() = default;

        const ::ara::com::InstanceIdentifier& GetInstanceId() const
        {
            return m_instance;
        }

        inline bool operator==(const HandleType&) const { return true; }

    private:
        ::ara::com::InstanceIdentifier m_instance{::bosch::vrte::ucm::lib::fun::string("bahur")};
    };

    explicit UpdateRequestProxy(const HandleType&) {}

    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>>
        FindService(::ara::com::InstanceIdentifier)
    {
        ::ara::com::ServiceHandleContainer<HandleType> l_handleContainer;

        size_t nums = bosch::vrte::ucm::mock::Sequence::pop<size_t>();
        for (size_t i = 0; i < nums; ++i) {
            l_handleContainer.emplace_back(HandleType{});
        }

        return ara::core::Result<ara::com::ServiceHandleContainer<HandleType>>::
            FromValue(std::move(l_handleContainer));
    }

    ara::core::Future<OutputResetMachine> ResetMachine()
    {
        return ara::core::Future<OutputResetMachine>{};
    }

#ifdef ARA_VERSION_20_11
    ara::core::Future<OutputStartUpdateSession> StartUpdateSession()
    {
        return ara::core::Future<OutputStartUpdateSession>{};
    }
#else
    ara::core::Future<OutputRequestUpdateSession> RequestUpdateSession()
    {
        return ara::core::Future<OutputRequestUpdateSession>{};
    }
#endif
#ifdef ARA_VERSION_20_11
    void StopUpdateSession() {}
#else
    ara::core::Future<OutputStopUpdateSession> StopUpdateSession()
    {
        return ara::core::Future<OutputStopUpdateSession>{};
    }
#endif

    ara::core::Future<OutputPrepareUpdate> PrepareUpdate(FunctionGroupList_t)
    {
        return ara::core::Future<OutputPrepareUpdate>{};
    }

    ara::core::Future<OutputVerifyUpdate> VerifyUpdate(FunctionGroupList_t)
    {
        return ara::core::Future<OutputVerifyUpdate>{};
    }

    ara::core::Future<OutputPrepareRollback>
    PrepareRollback(FunctionGroupList_t)
    {
        return ara::core::Future<OutputPrepareRollback>{};
    }
};

}  // namespace proxy
}  // namespace update_request

}  // namespace sm
}  // namespace ara

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__ARACOM_INCLUDES_H_
