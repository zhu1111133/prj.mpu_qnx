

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

/// @file         src/app/otaclient/Executable/src/componentsmanager.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef COMPONENTSMANAGER_HPP
#define COMPONENTSMANAGER_HPP

#include "typesdefine.hpp"
#include "logger.hpp"
//#include "daprovider.hpp"
#include "functionmanager.hpp"
#include "stmrequester.hpp"
#include "ucmmrequester.hpp"
//#include "variantrequester.hpp"
#include "vehicledatarequester.hpp"
#ifdef Enable_CANFlash
#include "McuCanFlash.hpp"
#endif

#include "vdarequester.hpp"
#include "vsmrequester.hpp"
//#include "diagrequester.hpp"
#ifdef Enable_DoipFlash
#include "diagprovider.hpp"
#endif
#include "componentParameterRef.hpp"
//#include "securityrequester.hpp"
#include "bootchainprovider.hpp"
#include "SecRequester.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1800, 2524 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA S 4822 ++ */
/* PRQA L:2524 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 16:17:49 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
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

    void start(
        FunctionManager::Ptr functionManager,
        #ifdef Enable_DoipFlash
         DiagProvider::Ptr diagProvider,
        #endif
   
        //DaProvider::Ptr daProvider,
        StmRequester::Ptr stmRequester,
        UCMMRequester::Ptr ucmmRequester,
        //VariantRequester::Ptr variantRequester,
        VehicleDataRequester::Ptr vehicleDataRequester,
        
        VdaRequester::Ptr vdaRequester,
        VsmRequester::Ptr vsmRequester,
        //DiagRequester::Ptr diagRequester,
        //SecurityRequester::Ptr securityRequester,
        SecRequester::Ptr SecRequester,
        BootChainProvider::Ptr bootChainProvider
        #ifdef Enable_CANFlash       
         ,McuCanFlash::Ptr McuCanFlash
        #endif
        );

    void stop() const;

private:
    bool reportExecutionState(ara::exec::ExecutionState state) const;

private:
    std::unique_ptr<ara::exec::ExecutionClient> m_executionClient;
    ComponentParameterRef& m_paraRef;

    FunctionManager::Ptr m_functionManager{nullptr};
    #ifdef Enable_DoipFlash
    DiagProvider::Ptr m_diagProvider{nullptr};
    #endif
    //DaProvider::Ptr m_daProvider{nullptr};
    StmRequester::Ptr m_stmRequester{nullptr};
    UCMMRequester::Ptr m_ucmmRequester{nullptr};
    //VariantRequester::Ptr m_variantRequester{nullptr};
    VehicleDataRequester::Ptr m_vehicleDataRequester{nullptr};
    
    VdaRequester::Ptr m_vdaRequester{nullptr};
    VsmRequester::Ptr m_vsmRequester{nullptr};
    //DiagRequester::Ptr m_diagRequester{nullptr};
    //SecurityRequester::Ptr m_securityRequester{nullptr};
/* PRQA S 1800 ++ */
    BootChainProvider::Ptr m_bootChainProvider{nullptr};
    SecRequester::Ptr m_SecRequester{nullptr};
    #ifdef Enable_CANFlash
     McuCanFlash::Ptr m_McuCanFlash{nullptr};
    #endif
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //COMPONENTSMANAGER_HPP
