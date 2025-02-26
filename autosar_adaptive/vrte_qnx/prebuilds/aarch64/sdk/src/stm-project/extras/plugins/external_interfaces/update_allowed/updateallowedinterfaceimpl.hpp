//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/update_allowed/updateallowedinterfaceimpl.hpp
/// @brief     UpdateAllowed interface implementation header file
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam EM/STM Team
//
//=============================================================================

#ifndef UPDATEALLOWEDINTERFACEIMPL_HPP_INCLUDED
#define UPDATEALLOWEDINTERFACEIMPL_HPP_INCLUDED

#include "ara/sm/updateallowedservice_skeleton.h"

#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace eh
{

class CIEventHandler;

/// @brief CUpdateAllowedSkeletonImpl is the implementation class of the UpdateAllowed
///        ara::com interface.
/*RULECHECKER_comment(2, 1, check_multiple_non_interface_bases,
 "False Positive, CIExternalInterface is an interface class ", false); */
/* RULECHECKER_comment(2, 1, check_class_inconsistent_definitions,
"The class is defined nowhere else", false);*/
class CUpdateAllowedSkeletonImpl : public CIExternalInterface
{
public:
    /// @brief Constructor
    ///
    /// @param f_eh             Reference to EH
    explicit CUpdateAllowedSkeletonImpl(CIEventHandler& f_eh);

    /// @brief Destructor
    ~CUpdateAllowedSkeletonImpl() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CUpdateAllowedSkeletonImpl);

    /// @brief See description in CIExternalInterface
    ///
    /// @details: Make sure to call this method from a different thread context than the interface methods.
    ///           This will be the case in STM, as acceptEventFromEh() will be called by the EH handleEvent()
    ///           thread and the interface methods by ara:com threads.
    void acceptEventFromEh(const uint64_t f_event, const String& f_data = String()) override;

    /// @brief      Method to set the value of m_updateAllowed flag
    /// @details    This method is designed to be called by an SmControlApplication that can manipulate the flag and
    /// change its value before an update session starts
    /// @param f_updateAllowed: Received 64-bit event
    ara::core::Future<ara::sm::UpdateAllowedType> setUpdateAllowed(ara::sm::UpdateAllowedType f_updateAllowed);

private:
    CIEventHandler& m_eh;

    // ara::com interface related variable
    ara::sm::UpdateAllowedType m_updateAllowed{ara::sm::UpdateAllowedType::kUpdateNotAllowed};

    // Object of UpdateAllowedServiceSkeleton Skeleon class
    ara::sm::skeleton::UpdateAllowedServiceSkeleton m_updateAllowedSkeleton;

    // We define a memory resource to be used for the allocator. Roughly, this is the memory location
    // where the data will be stored. 
    ara::core::pmr::safe_memory_resource promiseResource_{
        ara::core::pmr::get_storage_requirement_of_promise<ara::sm::UpdateAllowedType, 80>()};

    // We define an allocator used later to allocate the promise. 
    ara::core::pmr::polymorphic_allocator<ara::sm::UpdateAllowedType> promiseAllocator_{&promiseResource_};
};  // class CUpdateAllowedSkeletonImpl

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // UPDATEALLOWEDINTERFACEIMPL_HPP_INCLUDED
