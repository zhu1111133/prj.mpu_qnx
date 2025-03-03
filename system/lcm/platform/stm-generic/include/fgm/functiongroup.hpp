#ifndef BOSCH_VRTE_STM_FGM_FUNCTIONGROUP_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_FUNCTIONGROUP_HPP_INCLUDED

#include <memory>
#include <string>
#include <vector>

#include "fgm/ifunctiongroup.hpp"
#include "EventHelper.hpp"
#include "utilitymacros.hpp"


namespace stm
{

namespace eh
{

}  // namespace eh

namespace pluginmanager
{
class CIPluginManager;
}  // namespace pluginmanager

namespace fgm
{

class CIFunctionGroupPlugin;

/// @brief This class acts as a proxy to the FSM plugin of a function group.
class CFunctionGroup : public CIFunctionGroup
{
public:
    /// @brief Constructor
    ///
    /// @param [in] f_name             Function group name
    /// @param [in] f_pluginName       Plugin name related to function group
    /// @param [in] f_pluginManager    Reference to plugin manager
    /// @param [in] f_fgm              Reference to FunctionGroupManager
    CFunctionGroup(const std::string&              f_name,
                   const std::string&              f_pluginName,
                   msg_loop::EventHelper &event_helper,
                   pluginmanager::CIPluginManager& f_pluginManager);

    /// @brief Destructor
    virtual ~CFunctionGroup() noexcept;

    void unload() noexcept;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFunctionGroup);

    /// @brief See documentation in CIFunctionGroup
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;

    /// @brief See documentation in CIFunctionGroup
    const std::string& getName() const override;

protected:
    msg_loop::EventHelper &_event_helper;
    std::string                          m_name;
    std::string                          m_pluginName;
    pluginmanager::CIPluginManager&      m_pluginManager;
    std::weak_ptr<CIFunctionGroupPlugin> m_plugin;
};  // class CFunctionGroup

}  // namespace fgm
}  // namespace stm

#endif  // BOSCH_VRTE_STM_FGM_FUNCTIONGROUP_HPP_INCLUDED
