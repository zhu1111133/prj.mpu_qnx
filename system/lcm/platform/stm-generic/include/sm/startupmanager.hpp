#ifndef BOSCH_VRTE_STM_SM_STARTUPMANAGER_HPP_INCLUDED
#define BOSCH_VRTE_STM_SM_STARTUPMANAGER_HPP_INCLUDED


#include "sm/fgstartupconfiguration.hpp"
#include "utilitymacros.hpp"

#include <list>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "EventHelper.hpp"


namespace stm
{

namespace persistency
{
class CIPersistencyHandler;
}
namespace sm
{

class CStartupManager
{
public:
    /// @brief      Constructor
    /// @param f_eventLoopPushTimeout Maximum amount of time to wait for an event queue of the eventloop
    explicit CStartupManager(
        persistency::CIPersistencyHandler &f_persistency);

    /// @brief SM destructor
    ~CStartupManager() noexcept = default;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CStartupManager);

    //// @brief Establishes all communications with other components.
    ///         Register to receive information from CM via two interfaces
    ///         AllComponentsOfExecutableRegistered and AllComponentsOfExecutableReachedFirstState
    ///         Get state of MachineFG from FGM
    void Run() const;
    void Stop() const;
private:
    void handleInitialMachineStsRspMsg(Message &msg);
    void handleFGStateSetResultMsg(Message &msg);

    /// @brief   Check and activate FGs having no unresolved dependency to start
    /// @return  void
    /// @details Activates all FG having no unresolved dependency
    ///          Traverses m_listOfFGRemainingToStart from head to end
    ///          If an FG is OK to activate then request FGM to activate FG.
    ///          Update m_databaseFG and m_listOfFGRemainingToStart after activating
    ///          If m_listOfFGRemainingToStart gets empty, ends SM startup procedure
    ///          No check against conditions SM startup and initial machine startup
    void activateNextFGs();

    /// @brief Add new Function Group to list
    ///
    /// @param [in] f_fgInfo Function Group information
    bool addToFGDatabase(const FGStartupConfiguration& f_fgInfo);

    /// @brief Check Function Group has any unresolved dependency
    ///
    /// @param [in] f_fgInfo: Function Group information
    /// @return  true if given FG has at least one unresolved dependency
    //           Calls outside EventLoop thread context shall be synchronized
    bool hasUnresolvedDependencies(const FGStartupConfiguration& f_fgInfo) const;

    /// @brief Sends activation request events for given FG
    ///
    /// @param [in] f_fgInfo: Function Group information
    /// @details Sets activation status of this FG to requested
    //           Calls outside EventLoop thread context shall be synchronized
    void activateFG(const FGStartupConfiguration& f_fgInfo) const;

    /// @brief Triggers a new activation check after checking pre conditions
    ///
    /// @details Active if SM startup has not been reached and initial machine state startup has been reached
    ///          Invokes checkFGToActivate
    //           Calls outside EventLoop thread context shall be synchronized
    void processRemainingFGs();

    /// @brief Sets internally machine state startup reached to true and triggers a new activation check
    ///
    /// @details Active if SM startup has not been reached and initial machine startup has been reached
    ///          Invokes processRemainingFGs
    //           Calls outside EventLoop thread context shall be synchronized
    void machineStateStartupReached();

    /// @brief Resolves given sync point if configured
    ///
    /// @param [in] f_syncPoint: SyncPoint information to be checked against configured ones
    /// @details Calls outside EventLoop thread context shall be synchronized
    /// Does not initiate new activation check (processRemainingFGs() shall be called explicitly)
    void resolveFGSyncPoint(const FGSyncPoint& f_syncPoint);

    /// @brief  Check an FG is in database or not
    ///
    /// @param [in] f_FgName: Function Group name
    /// @return  true if the FG in database
    /// @details Calls outside EventLoop thread context shall be synchronized
    bool inDatabase(std::string f_fgName) const;

    /// @brief Notify to client of SM that StartupFinished reached
    /// @details Calls outside EventLoop thread context shall be synchronized
    void onStartupFinishedReached();

    void configureStartupFG();

private:
    msg_loop::EventHelper _event_helper;
    bool m_startupFinished;

    bool m_isMachineStateStartupReached;  /// true if MachineFG reached Startup already

    std::map<std::string, FGStartupConfiguration> m_databaseFG;

    std::list<std::string> m_listOfFGRemainingToStart;

    struct SyncPointCompare
    {
        bool operator()(const FGSyncPoint& lhs, const FGSyncPoint& rhs) const /*PRQA S 3293*/
        {
            return (lhs.fgName < rhs.fgName) || ((!(rhs.fgName < lhs.fgName)) && (lhs.syncType < rhs.syncType));
        }
    };

    std::set<FGSyncPoint, SyncPointCompare> m_setUnresolvedFGSyncPoints;

    persistency::CIPersistencyHandler &m_persistency;
};

}  // namespace sm
}  // namespace stm

#endif /* BOSCH_VRTE_STM_SM_STARTUPMANAGER_HPP_INCLUDED */
