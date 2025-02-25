#ifndef BOSCH_VRTE_STM_SM_FGSTARTUPCONFIGURATION_HPP_INCLUDED
#define BOSCH_VRTE_STM_SM_FGSTARTUPCONFIGURATION_HPP_INCLUDED

#include <string>
#include <vector>


namespace stm
{
namespace sm
{

/// @brief FG synchronisation point definition
struct FGSyncPoint
{
    enum class SyncPointType : uint16_t
    {
        kFGActivated = 0,
        kFreeDefined
    };

    // Name of function group whose activation is a syncronization point
    std::string fgName;

    // Type of synchronisation
    SyncPointType syncType{SyncPointType::kFGActivated};
};

/// @brief Internal startup configuration struct
class FGStartupConfiguration
{
public:
    /// @brief      Constructor
    /// @param f_name Name of function group (FG) which is being configured
    /// @param f_event Event to send for the activation of this FG
    /// @param f_eventData Data part of the event for the activation of this FG
    /// @param f_fgDependencies List of function groups start of whom is
    /// prerequisite for the activation of this FG
    FGStartupConfiguration(const std::string&              f_name,
                           const std::string&              f_eventData,
                           const std::vector<FGSyncPoint>& f_fgDependencies = {}) /*PRQA S 2966*/
        : activation{f_eventData}
        , name{f_name}
        , fgDependencies{f_fgDependencies}
    {
    }

    struct Activation
    {
        // Data part of the event for activation
        std::string eventData;
    } ;
    Activation activation;
    // Function group name
    std::string name;

    // List of function groups that have to be started before requesting
    // initial state change of this function group.
    std::vector<FGSyncPoint> fgDependencies;

};

}  // namespace sm
}  // namespace stm

#endif /* BOSCH_VRTE_STM_SM_FGSTARTUPCONFIGURATION_HPP_INCLUDED */
