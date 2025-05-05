#define STM_LOG_CONTEXT ALL

#include "logging.hpp"


#include "fgutils.hpp"
#include "fgm/functiongroupproject.hpp"

#include "ara/exec/IStateClient.hpp"
#include "global_config.hpp"


namespace stm
{
namespace fgm
{

static constexpr  ara::core::ErrorDomain::CodeType g_noError = 0;
#ifdef VRTE_R2408
CFunctionGroupProject::CFunctionGroupProject(
    const std::string&                                         f_fgName,
    const std::string&                                         f_fgARPath,
    const std::string&                                         f_initstate,
    const std::string&                                         f_pluginName,
    msg_loop::EventHelper &event_helper,
    pluginmanager::CIPluginManager&                            f_pluginManager,
    const std::shared_ptr<ara::exec::IStateClient> &exm_state_client,
    const std::function<void(const ara::exec::ExecutionErrorEvent&)>& f_undefinedStateCallback)
    : CFunctionGroup(f_fgName, f_pluginName, event_helper, f_pluginManager)
    , _exm_state_client(exm_state_client)
    , m_arpath(f_fgARPath)
    , m_initstate(f_initstate)
    , m_laststate()
    , m_fgroup(nullptr)
    , m_undefinedStateCallback(f_undefinedStateCallback)
{
    auto preconstruct = ara::exec::FunctionGroup::Create(f_fgARPath);
    if (preconstruct.HasValue())
    {
        m_fgroup = stm_make_shared<ara::exec::FunctionGroup>(std::move(preconstruct).Value());
    }
    else
    {
        const auto error = preconstruct.Error().Value();
        LOG_ERROR << "Cannot Init ExM State Client " << quote(m_name) << " (error: " << error << ").";
    }
}
#else
CFunctionGroupProject::CFunctionGroupProject(
    const std::string&                                         f_fgName,
    const std::string&                                         f_initstate,
    const std::string&                                         f_pluginName,
    msg_loop::EventHelper &event_helper,
    pluginmanager::CIPluginManager&                            f_pluginManager,
    const std::shared_ptr<ara::exec::IStateClient> &exm_state_client,
    const std::function<void(const ara::exec::ExecutionErrorEvent&)>& f_undefinedStateCallback)
    : CFunctionGroup(f_fgName, f_pluginName, event_helper, f_pluginManager)
    , _exm_state_client(exm_state_client)
    , m_initstate(f_initstate)
    , m_laststate()
    , m_fgroup(nullptr)
    , m_undefinedStateCallback(f_undefinedStateCallback)
{
    const auto preconstruct = ara::exec::FunctionGroup::Create(ara::core::String(m_name.c_str()));
    if (preconstruct.HasValue())
    {
        m_fgroup = std::make_shared<ara::exec::FunctionGroup>(ara::exec::FunctionGroup(preconstruct.Value().short_name));
    }
    else
    {
        const auto error = preconstruct.Error().Value();
        LOG_ERROR << "Cannot Init ExM State Client " << quote(m_name) << " (error: " << error << ").";
    }
}
#endif


void CFunctionGroupProject::setState(const std::string &fg_state)
{
    LOG_INFO << "Set function group " << quote(m_name) << " to state " << quote(fg_state);

    // auto resultEvent = EV_FGM_SET_FG_STATE_FAIL;
    if (m_fgroup == nullptr)
    {
        LOG_ERROR << "Function Group instance not created.";
    }
    else if (_exm_state_client == nullptr)
    {
        LOG_ERROR << "IStateClient not created.";
    }
    else
    {
        ara::core::ErrorDomain::CodeType error = g_noError;
        do
        {
            const auto state = createState(error, fg_state);
            if (state == nullptr)
            {
                break;
            }

            error = setStateInternal(state, fg_state);
            if (g_noError == error)
            {
                break;
            }

            const auto result = _exm_state_client->GetExecutionError(*m_fgroup);
            if (result.HasValue() == false)
            {
                LOG_ERROR << "GetExecutionError for " << quote(m_name) << " failed (error: " << result.Error() << ") "
                            << " Sending error report.";
                break;
            }
            LOG_INFO << "calling undefined-state-callback function for FG "
                       << quote(m_name); /** \note Log used for QT */
            if (fg_state != m_laststate)
            {
                m_undefinedStateCallback(result.Value());
            }
            else
            {
                LOG_ERROR << "setState for " << quote(m_name) << " already failed, recall not done."
                            << " Sending error report.";

            }
        } while (false);

        if (g_noError == error)
        {
            // Inform the FSM plugin about the result.
            acceptEvent(evt::EV_FGM_SET_FG_STATE_SUCCESS, fg_state);
            notifyFunctionGroupSetResult(evt::EV_FGM_SET_FG_STATE_SUCCESS, m_name,fg_state);
        }
        else
        {
            LOG_ERROR << "Setting function group " << quote(m_name) << " to state " << quote(fg_state)
                        << " failed (error: " << error << ") "
                        << " Sending error report.";
            notifyFunctionGroupSetResult(evt::EV_FGM_SET_FG_STATE_FAIL, m_name,fg_state);
        }
    }


    m_laststate = fg_state;
}

void CFunctionGroupProject::notifyFunctionGroupSetResult(const uint64_t fg_result, const std::string &fg_name,const std::string& fg_state)  const
{
    _event_helper.SendEventTo<EventId::EventLauncher>(
        std::make_unique<evt::FgmFGStateSetResult>(fg_result,getName() + FUNCTION_GROUP_STATE_ADD_DELIMITER + fg_state));
    _event_helper.SendEventTo<EventId::EventStartUpManager>(
        std::make_unique<evt::FgmFGStateSetResult>(fg_result,getName() + FUNCTION_GROUP_STATE_ADD_DELIMITER + fg_state));
    if (fg_name == FunctionGroupSysModeFG::NAME)
    {
        _event_helper.SendEventTo<EventId::EventTriggerInOutSysModeFg>(
            std::make_unique<evt::FgmFGStateSetResult>(fg_result,getName() + FUNCTION_GROUP_STATE_ADD_DELIMITER + fg_state));
    }
    else if (fg_name == FunctionGroupHlAppFG::NAME)
    {
        _event_helper.SendEventTo<EventId::EventTriggerInOutHlAppFg>(
            std::make_unique<evt::FgmFGStateSetResult>(fg_result,getName() + FUNCTION_GROUP_STATE_ADD_DELIMITER + fg_state));
    }
    else
    {
    }
}
#ifdef VRTE_R2408
std::unique_ptr<ara::exec::FunctionGroupState>
CFunctionGroupProject::createState(ara::core::ErrorDomain::CodeType& f_error, const std::string &fg_state) const
{
    std::unique_ptr<ara::exec::FunctionGroupState> ret;
    LOG_DEBUG;
    if (m_fgroup)
    {
        const std::string stateWithPath{m_arpath + "/" + fg_state};
        auto token = ara::exec::FunctionGroupState::Create(*m_fgroup, stateWithPath);

        if (!token.HasValue())
        {
            f_error = token.Error().Value();
            LOG_ERROR << "Cannot construct state " << quote(fg_state) << " (" << quote(m_name) << "): " << f_error;
        }
        else
        {
            ret = std::make_unique<ara::exec::FunctionGroupState>(std::move(token).Value());
        }
    }

    return ret;
}
#else
std::unique_ptr<ara::exec::FunctionGroupState>
CFunctionGroupProject::createState(ara::core::ErrorDomain::CodeType& f_error, const std::string &fg_state) const
{
    std::unique_ptr<ara::exec::FunctionGroupState> ret;
    LOG_DEBUG;
    if (m_fgroup)
    {
        const auto token = ara::exec::FunctionGroupState::Create(*m_fgroup, ara::core::String(fg_state.c_str()));

        if (!token.HasValue())
        {
            f_error = token.Error().Value();
            LOG_ERROR << "Cannot construct state " << quote(fg_state) << " (" << quote(m_name) << "): " << f_error;
        }
        else
        {
            ret = std::make_unique<ara::exec::FunctionGroupState>(token.Value().short_name_fg,
                                                                  token.Value().short_name_state);
        }
    }

    return ret;
}
#endif

ara::core::ErrorDomain::CodeType
CFunctionGroupProject::setStateInternal(const std::unique_ptr<ara::exec::FunctionGroupState> &fg_state,
                                        const std::string&                              f_stateName) const
{
    ara::core::ErrorDomain::CodeType ret = g_noError;

    if (fg_state != nullptr && _exm_state_client != nullptr)
    {
        auto future = _exm_state_client->SetState(*fg_state);
        if (f_stateName == FunctionGroupMachineFGState::SHUTDOWNOS)
        {
            LOG_INFO << "bypass ShutdownOS";
        }
        else
        {
            future.wait();
            const auto result = future.GetResult();

            if (result.HasValue())
            {
                LOG_INFO << "Setting function group " << quote(m_name) << " to state " << quote(f_stateName)
                        << " succeeded.";
            }
            else
            {
                ret = result.Error().Value();
                LOG_WARN << "Setting function group " << quote(m_name) << " to state " << quote(f_stateName)
                        << " failed (error: " << ret << ")";
            }
        }
    }
    else
    {
        ret = static_cast<ara::core::ErrorDomain::CodeType>(ara::exec::ExecErrc::kInvalidArguments);
    }

    return ret;
}

}  // namespace fgm
}  // namespace stm
