//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      statemachinestateproxy.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "statemachinestateproxy.hpp"

#include "aracomutils.hpp"
#include "stringutils.hpp"

StateMachineStateProxy::StateMachineStateProxy(const std::string& f_name,
                                               const std::string& f_fwSetPath,
                                               const std::string& f_fwGetPath)
    : m_name(f_name)
    , m_fwSet(f_fwSetPath)
    , m_fwGet(f_fwGetPath)
{
    LOG_INFO() << "ConnectSync<ara::sm::machine_state::proxy::TriggerInOut_StateMachineStateProxy>()";
    m_proxy = ConnectSync<proxy_t>(ara::com::InstanceIdentifier::Any);

    Subscribe<ara::sm::machine_state::proxy::fields::Notifier, notifier_t>(
        m_proxy->Notifier, [this](const notifier_t& t_value) {
            LOG_INFO() << m_name
                       << ": Notifier received (FGStateinResult: " << quote(ToStdString(t_value.FGStateinResult))
                       << ", FGError: " << static_cast<int>(t_value.FGError) << ")";
        });

    m_fwSet.start([this](const std::string& f_content) { m_proxy->Trigger.Set(f_content); });

    m_fwGet.start([this](const std::string& /*f_content*/) {
        notifier_t value;
        if (NotifierGet(m_proxy, value))
        {
            LOG_DEBUG() << m_name << ": Current function group state is: " << quote(ToStdString(value.FGStateinResult));
        }
    });
}

StateMachineStateProxy::~StateMachineStateProxy()
{
    if (m_proxy)
    {
        m_proxy->Notifier.Unsubscribe();
    }
}
