//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/update_allowed/updateallowedinterfaceimpl.cpp
/// @brief     RequestUpdate interface implementation header file
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam EM/STM Team
//
//=============================================================================
// This file implements skeleton parts of UpdateAllowed interface, defined for
// STM-UCM communication purpose. So that UCM requests the needed function group
// states in order to perform an update of a software package.

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/aracominstanceidentifier.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eventids.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "updateallowedinterfaceimpl.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

// Unique name of the interface plugin
static constexpr const char* g_InterfacePluginName{"PLUGIN_UPDATE_ALLOWED"};

CUpdateAllowedSkeletonImpl::CUpdateAllowedSkeletonImpl(CIEventHandler& f_eh)
    : CIExternalInterface()
    , m_eh(f_eh)
    , m_updateAllowedSkeleton(ara::core::InstanceSpecifier(ARACOM_INSTANCESPECIFIER_UPDATE_ALLOWED),
                              ara::com::MethodCallProcessingMode::kEventSingleThread)
{
    static_cast<void>(LOG_DEBUG());

    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, g_InterfacePluginName, true))
    {
        LOG_VERBOSE() << "UpdateAllowed Interface registered at EH";
    }
    else
    {
        LOG_ERROR() << "UpdateAllowed Interface failed to register at EH";
    }

    auto result{m_updateAllowedSkeleton.UpdateAllowed.RegisterSetHandler(
        std::function<ara::core::Future<ara::sm::UpdateAllowedType>(ara::sm::UpdateAllowedType)>(
            std::bind(&CUpdateAllowedSkeletonImpl::setUpdateAllowed, this, std::placeholders::_1)))};
    if (!result)
    {
        ara::core::ErrorCode error{result.Error()};
        LOG_ERROR() << "RegisterSetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    result = m_updateAllowedSkeleton.UpdateAllowed.Update(m_updateAllowed);
    if (!result)
    {
        ara::core::ErrorCode error{result.Error()};
        LOG_WARN() << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    auto res{m_updateAllowedSkeleton.OfferService()};
    if (res)
    {
        LOG_DEBUG() << "OfferService successful";
    }
    else
    {
        ara::core::ErrorCode error{res.Error()};
        LOG_ERROR() << "OfferService failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

CUpdateAllowedSkeletonImpl::~CUpdateAllowedSkeletonImpl()
{
    static_cast<void>(LOG_DEBUG());

    m_updateAllowedSkeleton.StopOfferService();
    // Since we're already dead, can't do much if deregistration fails.
    static_cast<void>(m_eh.intRemoveClientAtEventHandler(*this, g_InterfacePluginName, true));
}

void CUpdateAllowedSkeletonImpl::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    static_cast<void>(f_data);

    if (EV_EH_START_UPDATE == f_event)
    {
        if (m_updateAllowed == ara::sm::UpdateAllowedType::kUpdateAllowed)
        {
            m_eh.acceptEvent(EV_EH_START_UPDATE_OK);
        }
        else
        {
            LOG_WARN() << "RequestUpdate not allowed";
            m_eh.acceptEvent(EV_EH_START_UPDATE_NOK);
        }
    }
    else if (EV_SH_ALIVE_TOKEN == f_event)
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, g_InterfacePluginName);
    }
}

ara::core::Future<ara::sm::UpdateAllowedType>
CUpdateAllowedSkeletonImpl::setUpdateAllowed(ara::sm::UpdateAllowedType f_updateAllowed)
{
    m_updateAllowed = f_updateAllowed;
    if ( m_updateAllowed == ara::sm::UpdateAllowedType::kUpdateAllowed)
    {
        LOG_INFO() << "UpdateAllowed field has been updated to kUpdateAllowed";
    }
    else
    {
        LOG_INFO() << "UpdateAllowed field has been updated to kUpdateNotAllowed";
    }
    ara::core::Promise<ara::sm::UpdateAllowedType> f_promise(std::allocator_arg, promiseAllocator_);
    f_promise.set_value(ara::sm::UpdateAllowedType{f_updateAllowed});
    return f_promise.get_future();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
