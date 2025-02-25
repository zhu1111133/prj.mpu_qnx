#ifndef BOSCH_VRTE_STM_FGM_FUNCTIONGROUPPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_FUNCTIONGROUPPROJECT_HPP_INCLUDED

// stdlib c++
#include <functional>
#include <memory>

#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_error_event.h"

#include "EventHelper.hpp"
#include "evt/message_fgm.hpp"
// fgm
#include "fgm/functiongroup.hpp"

namespace ara
{
namespace exec
{
class IStateClient;
class FunctionGroup;
class FunctionGroupState;
}  // namespace exec
}  // namespace ara


namespace stm
{
namespace fgm
{

/// @brief The project class of FGM - CFunctionGroupProject
class CFunctionGroupProject : public CFunctionGroup
{
public:
#ifdef VRTE_R2408
    /// @brief Parameterized Constructor.
    ///
    /// @param [in] f_fgName         FunctionGroup name
    /// @param [in] f_initstate      Initial state of FunctionGroup
    /// @param [in] f_pluginName     Plugin name
    /// @param [in] f_eh             Reference to EventHandler
    /// @param [in] f_pluginManager  Reference to PluginManager
    /// @param [in] f_client         StateClient object
    CFunctionGroupProject(const std::string&                                         f_fgName,
                          const std::string&                                         f_fgARPath,
                          const std::string&                                         f_initstate,
                          const std::string&                                         f_pluginName,
                          msg_loop::EventHelper &event_helper,
                          pluginmanager::CIPluginManager&                            f_pluginManager,
                          const std::shared_ptr<ara::exec::IStateClient> &exm_state_client,
                          const std::function<void(const ara::exec::ExecutionErrorEvent&)>& f_undefinedStateCallback);
#else
    CFunctionGroupProject(
        const std::string&                                         f_fgName,
        const std::string&                                         f_initstate,
        const std::string&                                         f_pluginName,
        msg_loop::EventHelper &event_helper,
        pluginmanager::CIPluginManager&                            f_pluginManager,
        const std::shared_ptr<ara::exec::IStateClient> &exm_state_client,
        const std::function<void(const ara::exec::ExecutionErrorEvent&)>& f_undefinedStateCallback); /*PRQA S 2427*/
#endif
    /// @brief Destructor
    ~CFunctionGroupProject() override = default;

    /// @brief See documentation in CIFunctionGroup
    void setState(const std::string &fg_state) override;
private:
    void notifyFunctionGroupSetResult(const uint64_t fg_result, const std::string &fg_name,const std::string& fg_state) const;

    /// @brief Create an ara::exec::FunctionGroupState from a state name.
    ///
    /// @param [out] f_error            Error code when return value is null
    /// @param [in]  fg_state            State name
    /// @return                         pointer to ara::exec::FunctionGroupState or null
    std::unique_ptr<ara::exec::FunctionGroupState> createState(ara::core::ErrorDomain::CodeType& f_error,
                                                               const std::string &fg_state) const;

    /// @brief Request state change on _exm_state_client.
    ///
    /// @param [in] fg_state             Requested state
    /// @param [in] f_stateName         Name of the requested state
    /// @return                         0 on success, a value of ara::exec::ExecErrc on error
    ara::core::ErrorDomain::CodeType setStateInternal(const std::unique_ptr<ara::exec::FunctionGroupState> &fg_state,    /*PRQA S 2662 */
                                                      const std::string&                              f_stateName) const;
private:
    // StateClient
    std::shared_ptr<ara::exec::IStateClient> _exm_state_client;
#ifdef VRTE_R2408
    std::string                                                m_arpath;
#endif
    std::string                                                m_initstate;
    std::string                                                m_laststate;
    std::shared_ptr<ara::exec::FunctionGroup>                  m_fgroup;
    std::function<void(const ara::exec::ExecutionErrorEvent&)> m_undefinedStateCallback;
};  // class CFunctionGroupProject

}  // namespace fgm
}  // namespace stm

#endif  // BOSCH_VRTE_STM_FGM_FUNCTIONGROUPPROJECT_HPP_INCLUDED
