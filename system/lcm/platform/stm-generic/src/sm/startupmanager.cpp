#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "fgutils.hpp"
#include "sm/startupmanager.hpp"
#include "global_config.hpp"
#include "processconfig.hpp" /*PRQA S 1060*/

#include "evt/message_fgm.hpp"
#include "evt/message_osm.hpp" /*PRQA S 1060*/

#include "persistency/ipersistencyhandler.hpp"

#include "stringutils.hpp" /*PRQA S 1060*/

#include <algorithm>
#include <string> 


namespace stm
{
namespace sm
{

///@brief SM constructor
CStartupManager::CStartupManager(
    persistency::CIPersistencyHandler &f_persistency)
    : _event_helper{EventId::EventStartUpManager}
    , m_startupFinished{false}
    , m_isMachineStateStartupReached{false}
    , m_databaseFG()
    , m_listOfFGRemainingToStart()
    , m_setUnresolvedFGSyncPoints()
    , m_persistency{f_persistency}
{
    LOG_DEBUG;
    _event_helper.RegisterEventCallback(MsgId::kInitialMachineStsRsp,
                          std::bind(&CStartupManager::handleInitialMachineStsRspMsg, this, std::placeholders::_1));
    _event_helper.RegisterEventCallback(MsgId::kFgmFGStateSetResult,
                          std::bind(&CStartupManager::handleFGStateSetResultMsg, this, std::placeholders::_1));
    _event_helper.Start();

    configureStartupFG();
}

void CStartupManager::Stop() const
{
    _event_helper.Stop();
}

void CStartupManager::Run() const
{
    LOG_DEBUG;
    _event_helper.SendEventTo<EventId::EventFgmManager>(std::make_unique<evt::InitialMachineStateReq>());
}

void CStartupManager::handleInitialMachineStsRspMsg(Message &msg)
{
    LOG_DEBUG;

    const auto& msgInitialMachineStsRsp = static_cast<evt::InitialMachineStateRsp&>(msg);     /*PRQA S 3076*/
    const auto& state = msgInitialMachineStsRsp.getMachineInitStatus();
    if (state == evt::MachineInitStatus::MACHINESTATE_TRANSITION_SUCCESS)
    {
        machineStateStartupReached();
    }
}

void CStartupManager::onStartupFinishedReached()
{
    if (m_startupFinished)
    {
        return;
    }

    m_startupFinished = true;

    LOG_INFO << "StartupFinished Reached. Sending notification to clients now";
    _event_helper.SendEventTo<EventId::EventFgmManager>(std::make_unique<evt::StartUpFinishSts>());
}

bool CStartupManager::addToFGDatabase(const FGStartupConfiguration& f_fgInfo)
{
    bool success{true};

    if (inDatabase(f_fgInfo.name))
    {
        LOG_ERROR << "Could not add function group " << quote(f_fgInfo.name)
                    << " to database, because it already exists.";
        success = false;
    }
    else
    {
        LOG_INFO << "add function group " << quote(f_fgInfo.name) << " to database";
        m_listOfFGRemainingToStart.push_back(f_fgInfo.name);

        static_cast<void>(m_databaseFG.insert(std::make_pair(f_fgInfo.name, f_fgInfo)));

        static_cast<void>(std::copy(std::begin(f_fgInfo.fgDependencies), std::end(f_fgInfo.fgDependencies),
                                    std::inserter(m_setUnresolvedFGSyncPoints, std::end(m_setUnresolvedFGSyncPoints))));
    }

    return success;
}

void CStartupManager::activateNextFGs()
{
    m_listOfFGRemainingToStart.remove_if([this](const std::string& fg) -> bool
    {
        bool activated{false};
        LOG_DEBUG << "activateNextFGs: " << fg;
        if (inDatabase(fg))
        {
            auto& fgInfo = m_databaseFG.at(fg);

            if (!hasUnresolvedDependencies(fgInfo))
            {
                activateFG(fgInfo);

                activated = true;
            }
        }
        else
        {
            LOG_WARN << "Function group " << quote(fg) << " does not exist";
        }
        return activated;
    });

    if (m_listOfFGRemainingToStart.empty())
    {
        // Nothing left to activate
        onStartupFinishedReached();
    }
}

void CStartupManager::activateFG(const FGStartupConfiguration& f_fgInfo) const
{
    std::vector<std::string> tmp{f_fgInfo.name};
    std::string              data = CreateFGRequestData(std::move(tmp), f_fgInfo.activation.eventData);
    LOG_DEBUG << "Sending fginfo " <<  data << " to FGM in order to activate function group " << quote(f_fgInfo.name);

    _event_helper.SendEventTo<EventId::EventFgmManager>(std::make_unique<evt::FgmSetFGState>(data));
}

bool CStartupManager::inDatabase(std::string f_fgName) const    /*PRQA S 2009*/
{
    return (0 < m_databaseFG.count(f_fgName));
}

bool CStartupManager::hasUnresolvedDependencies(const FGStartupConfiguration& f_fgInfo) const
{
    const std::string fgName{f_fgInfo.name};

    // Check any Function Group dependency is unresolved
    return std::any_of(std::cbegin(f_fgInfo.fgDependencies), std::cend(f_fgInfo.fgDependencies),
        [this, &fgName](const FGSyncPoint& syncPoint) -> bool
        {
            const bool hasDependency = m_setUnresolvedFGSyncPoints.count(syncPoint);
            if (hasDependency)
            {
                LOG_DEBUG << "Function group " << quote(fgName) << "is waiting for sync point {"
                            << quote(syncPoint.fgName) << ";"
                            << static_cast<uint32_t>(syncPoint.syncType) << "}";
            }

            return hasDependency;
        });
}

void CStartupManager::machineStateStartupReached()
{
    LOG_DEBUG;

    if (!m_isMachineStateStartupReached)
    {
        m_isMachineStateStartupReached = true;
        processRemainingFGs();  // activate FGs having no dependency
    }
}

void CStartupManager::processRemainingFGs()
{
    LOG_DEBUG;
    
    if (m_startupFinished)
    {
        return;
    }

    if (!m_isMachineStateStartupReached)
    {
        LOG_DEBUG << "Waiting for MachineFG startup.";
        return;
    }

    activateNextFGs();
}

void CStartupManager::resolveFGSyncPoint(const FGSyncPoint& f_syncPoint)
{
    if (m_setUnresolvedFGSyncPoints.erase(f_syncPoint) > 0)
    {
        LOG_DEBUG << "Sync point function group " << quote(f_syncPoint.fgName) << " reached successfully.";
    }
}

void CStartupManager::handleFGStateSetResultMsg(Message &msg)
{
    //LOG_DEBUG;

    auto& msgFGStateSetResult = static_cast<evt::FgmFGStateSetResult&>(msg);    /*PRQA S 3076*/

    const auto type = msgFGStateSetResult.getFgmResultType();
    if (type != evt::EV_FGM_SET_FG_STATE_SUCCESS)
    {
        LOG_DEBUG << "ignore it";
        return;
    }

    const auto info = msgFGStateSetResult.getFgmResultInfo();
    const auto data = SplitString(info, FUNCTION_GROUP_STATE_ADD_DELIMITER);
    if (data.size() > 1U)
    {
        const auto& fgName    = data[0];
        const auto& eventData = data[1];
        if (inDatabase(fgName) && (eventData == m_databaseFG.at(fgName).activation.eventData))
        {
            resolveFGSyncPoint(FGSyncPoint{fgName, FGSyncPoint::SyncPointType::kFGActivated});
            processRemainingFGs();  // activate FGs waiting for this sync point
        }
    }

}

void CStartupManager::configureStartupFG()
{
    static_cast<void>(addToFGDatabase(FGStartupConfiguration{FunctionGroupPlatformFG::NAME, "On"}));
}


}  // namespace sm
}  // namespace stm
