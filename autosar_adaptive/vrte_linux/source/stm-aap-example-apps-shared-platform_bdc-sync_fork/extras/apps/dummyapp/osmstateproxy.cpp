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
/// @file      osmstateproxy.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "osmstateproxy.hpp"

#include "aracomutils.hpp"

static const std::map<ara::sm::OsmStateType, std::string> g_state2string = {
    {ara::sm::OsmStateType::kOsmInit, "OsmInit"},
    {ara::sm::OsmStateType::kOsmRunEntered, "OsmRunEntered"},
    {ara::sm::OsmStateType::kOsmRunReached, "OsmRunReached"},
    {ara::sm::OsmStateType::kOsmPrepareShutdownEntered, "OsmPrepareShutdownEntered"},
    {ara::sm::OsmStateType::kOsmPrepareShutdownReached, "OsmPrepareShutdownReached"},
    {ara::sm::OsmStateType::kOsmUpdateEntered, "OsmUpdateEntered"},
    {ara::sm::OsmStateType::kOsmUpdateReached, "OsmUpdateReached"},
    {ara::sm::OsmStateType::kOsmShutdownEntered, "OsmShutdownEntered"},
    {ara::sm::OsmStateType::kOsmShutdownReached, "OsmShutdownReached"},
    {ara::sm::OsmStateType::kOsmPointOfNoReturnReached, "OsmPointOfNoReturnReached"},
    {ara::sm::OsmStateType::kOsmShutdownReachedTrue, "OsmShutdownReachedTrue"},
    {ara::sm::OsmStateType::kOsmDiagnosticEntered, "OsmDiagnosticEntered"},
    {ara::sm::OsmStateType::kOsmDiagnosticReached, "OsmDiagnosticReached"},
    {ara::sm::OsmStateType::kOsmCalibrateEntered, "OsmCalibrateEntered"},
    {ara::sm::OsmStateType::kOsmCalibrateReached, "OsmCalibrateReached"},
};

OsmStateProxy::OsmStateProxy(const std::string& f_name, const std::string& f_fwPath)
    : m_name(f_name)
    , m_fileWatcher(f_fwPath)
{
    LOG_INFO() << "ConnectSync<ara::sm::proxy::TriggerOut_OsmStateProxy>()";
    m_proxy = ConnectSync<proxy_t>(ara::com::InstanceIdentifier::Any);

    Subscribe<ara::sm::proxy::fields::Notifier, notifier_t>(m_proxy->Notifier, [this](const notifier_t& t_value) {
        LOG_INFO() << m_name << ": Notifier received (OsmStateType: " << quote(g_state2string.at(t_value)) << ")";
    });

    m_fileWatcher.start([this](const std::string& /*f_content*/) {
        notifier_t value;
        if (NotifierGet(m_proxy, value))
        {
            LOG_DEBUG() << m_name << ": Current OSM state is: " << quote(g_state2string.at(value));
        }
    });
}

OsmStateProxy::~OsmStateProxy()
{
    if (m_proxy)
    {
        m_proxy->Notifier.Unsubscribe();
    }
}
