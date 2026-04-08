#ifndef COMPONENTSMANAGER_HPP
#define COMPONENTSMANAGER_HPP

#include "typesdefine.hpp"
#include "logger.hpp"
#include "functionmanager.hpp"
#include "ucmprovider.hpp"
#include "driveupdaterprovider.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::log::Logger;

class ComponentsManager
{
public:
    using Ptr = std::shared_ptr<ComponentsManager>;

    ComponentsManager(std::unique_ptr<ara::exec::ExecutionClient> executionClient, ComponentParameterRef& paraRef);

    ComponentsManager(const ComponentsManager&) = delete;
    ComponentsManager(ComponentsManager&& that) noexcept = delete;
    ComponentsManager& operator=(const ComponentsManager& that) = delete;
    ComponentsManager& operator=(ComponentsManager&&) = delete;

    virtual ~ComponentsManager() = default;

    void start(FunctionManager::Ptr functionManager,
               UCMProvider::Ptr ucmProvider,
               DriveUpdaterProvider::Ptr driveUpdaterProvider);

    void stop() const;

private:
    bool reportExecutionState(ara::exec::ExecutionState state) const;

    inline const Char* logComponentName() const { return "ComponentsManager"; }

private:
    std::unique_ptr<ara::exec::ExecutionClient> m_executionClient;
    ComponentParameterRef& m_paraRef;

    FunctionManager::Ptr m_functionManager{nullptr};
    UCMProvider::Ptr m_ucmProvider{nullptr};
    DriveUpdaterProvider::Ptr m_driveUpdaterProvider{nullptr};
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
