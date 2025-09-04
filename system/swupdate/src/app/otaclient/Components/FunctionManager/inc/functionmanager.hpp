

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

/// @file         src/app/otaclient/Components/FunctionManager/functionmanager.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef FUNCTIONMANAGER_HPP
#define FUNCTIONMANAGER_HPP

#include "typesdefine.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/otaclient/Common/message_da.hpp
#include "otaclient/Common/message_da.hpp"
#include "eventservice.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/otaclient/Components/FunctionManager/inc/functionbase.hpp
#include "otaclient/Components/FunctionManager/inc/functionbase.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/otaclient/Components/FunctionManager/inc/datamgr.hpp
#include "otaclient/Components/FunctionManager/inc/datamgr.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/otaclient/Components/FunctionManager/inc/pkgmgr.hpp
#include "otaclient/Components/FunctionManager/inc/pkgmgr.hpp"
#include "logger.hpp"
namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class FunctionManager : public EventService
{
public:
    using Ptr = std::unique_ptr<FunctionManager>;

    /// Explicit parameterized constructor
    explicit FunctionManager(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    FunctionManager(const FunctionManager&) = delete;
    /// Move Semantics
    FunctionManager(FunctionManager&& that) noexcept = delete;
    /// Copy Semantics
    FunctionManager& operator=(const FunctionManager& that) = delete;
    /// Move Semantics
    FunctionManager& operator=(FunctionManager&&) = delete;

    /// Virtual destructor
    ~FunctionManager() override = default;

    void start() override;
    void stop() override;

protected:
    /**
     * @brief Function change, the event will not lost.
     */
    void Recv() override;

private:
    bool changeFunc(FuncId funcId);
    FunctionBase::Ptr buildFunc(const FuncId funcId);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "OTA_C FunManager"; } /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */

private:
    FuncId m_funcId;
    FunctionBase::Ptr m_currentFunction;
    ComponentParameterRef& m_paraRef;
    PkgMgr::Ptr m_pkgMgr;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCTIONMANAGER_HPP
