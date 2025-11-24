/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Bosch Global Software Technologies Company Limited. 
/// All rights reserved.
/// ==============================================================================

/// @brief
/// @copyright  Bosch Global Software Technologies Company Limited
/// @author             Nguyen Huu Nghia (MS/EDS12-XC)
/// @remarks

#include "event.hpp"
#include "eventservice.hpp"
#include "Common/otapersistence.hpp"

// #include "componentParameterRef.hpp"
// ignore mock componentParameterRef.hpp - prevent redefinition 

// Include real header of FunctionManager 
#include "../../src/app/otaclient/Components/FunctionManager/inc/functionmanager.hpp"

// otaclient ctor (shared_ptr<Event>)
namespace bosch { namespace bsw { namespace otaclient {
FunctionManager::FunctionManager(ComponentParameterRef& paraRef,
                                 std::shared_ptr<swupdate::com::Event> ev)
    : EventService(ev, "OTACLIENT_FUNCTIONMANAGER")
    , m_paraRef(paraRef)
    , m_funcId(FuncId{})
    , m_currentFunction(nullptr)
    , m_pkgMgr(nullptr) {}
void FunctionManager::start() {}
void FunctionManager::stop() {}
void FunctionManager::Recv() {}
}}}

// ucm ctor (unique_ptr<Event> --> convert to shared_ptr)
namespace bosch { namespace bsw { namespace ucm {
FunctionManager::FunctionManager(ComponentParameterRef& /*paraRef*/,
                                 std::unique_ptr<bosch::bsw::swupdate::com::Event> ev)
    : EventService(std::shared_ptr<swupdate::com::Event>(std::move(ev)), "UCM_FUNCTIONMANAGER") {}
void FunctionManager::start() {}
void FunctionManager::stop() {}
void FunctionManager::Recv() {}
}}}

// ucmm ctor (unique_ptr<Event> --> convert to shared_ptr)
namespace bosch { namespace bsw { namespace ucmm {
FunctionManager::FunctionManager(ComponentParameterRef& /*paraRef*/,
                                 std::unique_ptr<bosch::bsw::swupdate::com::Event> ev)
    : EventService(std::shared_ptr<swupdate::com::Event>(std::move(ev)), "UCMM_FUNCTIONMANAGER") {}
void FunctionManager::start() {}
void FunctionManager::stop() {}
void FunctionManager::Recv() {}
}}}
