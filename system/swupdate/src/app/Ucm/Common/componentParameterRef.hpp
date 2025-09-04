/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Common/componentParameterRef.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef COMPONENT_PARAMETER_REF_HPP_UCM
#define COMPONENT_PARAMETER_REF_HPP_UCM
#include "logcontextcapturer.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucm/Common/otapersistence.hpp
#include "Ucm/Common/otapersistence.hpp"
#include "Ucm/Components/PkgFunctionManager/inc/datamgr.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucm/Components/PkgFunctionManager/inc/datamgr.hpp
namespace bosch
{
namespace bsw
{
namespace ucm
{
struct ComponentParameterRef
{
    ComponentParameterRef(bosch::bsw::swupdate::log::Logger::Ptr& log, bosch::bsw::swupdate::per::Persistence::Ptr& per, DataMgr::Ptr& dataMgr)
        : log(log)
        , persistence(per)
        , dataMgr(dataMgr)
    {
    }
    bosch::bsw::swupdate::log::Logger::Ptr& log;
    bosch::bsw::swupdate::per::Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};
}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
#endif  // COMPONENT_PARAMETER_REF_HPP
