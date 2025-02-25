

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Executable/src/componentsmanager.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef COMPONENTSMANAGER_HPP
#define COMPONENTSMANAGER_HPP

#include "typesdefine.hpp"
#include "logger.hpp"

#include "functionmanager.hpp"
#include "ucmprovider.hpp"
#include "esmrequester.hpp"
#include "ethernetupdater.hpp"
// #include "mcuupdater.hpp"
#include "variantrequester.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::log::Logger;

class ComponentsManager
{
public:
    using Ptr = std::shared_ptr<ComponentsManager>;

    /// Explicit parameterized constructor
    ComponentsManager(std::unique_ptr<ara::exec::ExecutionClient> executionClient, ComponentParameterRef& paraRef);

    /// Copy Semantics
    ComponentsManager(const ComponentsManager&) = delete;
    /// Move Semantics
    ComponentsManager(ComponentsManager&& that) noexcept = delete;
    /// Copy Semantics
    ComponentsManager& operator=(const ComponentsManager& that) = delete;
    /// Move Semantics
    ComponentsManager& operator=(ComponentsManager&&) = delete;

    /// Virtual destructor
    virtual ~ComponentsManager() = default;

    // void start(
    //     FunctionManager::Ptr functionManager,
    //     UCMProvider::Ptr ucmProvider,
    //     McuUpdater::Ptr masterMcuUpdater,
    //     McuUpdater::Ptr slaveMcuUpdater,
    //     EthernetUpdater::Ptr ethernetUpdater,
    //     EsmRequester::Ptr esmRequester,
    //     VariantRequester::Ptr variantRequester);

    void start(
        FunctionManager::Ptr functionManager,
        UCMProvider::Ptr ucmProvider,
        // McuUpdater::Ptr masterMcuUpdater,
        // McuUpdater::Ptr slaveMcuUpdater,
        EthernetUpdater::Ptr ethernetUpdater,
        EsmRequester::Ptr esmRequester,
        VariantRequester::Ptr variantRequester);

    void stop() const;

private:
    bool reportExecutionState(ara::exec::ExecutionState state) const;

private:
    std::unique_ptr<ara::exec::ExecutionClient> m_executionClient;
    ComponentParameterRef& m_paraRef;

    FunctionManager::Ptr m_functionManager{nullptr};
    UCMProvider::Ptr m_ucmProvider{nullptr};
    // McuUpdater::Ptr m_masterMcuUpdater{nullptr};
    // McuUpdater::Ptr m_slaveMcuUpdater{nullptr};
    EthernetUpdater::Ptr m_ethernetUpdater{nullptr};
    EsmRequester::Ptr m_esmRequester{nullptr};
    VariantRequester::Ptr m_variantRequester{nullptr};
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  //COMPONENTSMANAGER_HPP
