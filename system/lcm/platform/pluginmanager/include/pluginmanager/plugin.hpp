#ifndef BOSCH_VRTE_STM_PLUGINMANAGER_PLUGIN_HPP_INCLUDED
#define BOSCH_VRTE_STM_PLUGINMANAGER_PLUGIN_HPP_INCLUDED
#include <tuple>

#include "pluginmanager/iplugin.hpp"

namespace stm
{
namespace pluginmanager
{

/// @brief Base class for all plugins.
class CPlugin : public virtual CIPlugin /*PRQA S 2650*/
{
public:
    /// @brief Constructor
    explicit CPlugin(uint32_t f_version, const std::string& f_name, EPluginType f_type, EServerPlugin f_server);

    /// @brief Destructor
    ~CPlugin() noexcept override
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }

    CPlugin(const CPlugin&) = delete;
    CPlugin(CPlugin&& that) = delete;
    CPlugin& operator=(const CPlugin& that) = delete;
    CPlugin& operator=(CPlugin&&) = delete;

    /// See documentation at IPlugin
    uint32_t           getVersion() const override;
    const std::string& getName() const override;
    EPluginType        getType() const override;
    EServerPlugin      getServer() const override;

protected:
    uint32_t          m_version;
    const std::string m_name;
    EPluginType       m_type;
    EServerPlugin     m_server;
};

}  // namespace pluginmanager
}  // namespace stm

#endif  // BOSCH_VRTE_STM_PLUGINMANAGER_PLUGIN_HPP_INCLUDED
