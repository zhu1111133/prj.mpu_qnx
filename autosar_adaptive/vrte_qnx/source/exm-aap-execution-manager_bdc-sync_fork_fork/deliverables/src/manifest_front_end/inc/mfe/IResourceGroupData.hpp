//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      IResourceGroupData.hpp
/// @brief     Declaration/Definition of IResourceGroupData
/// @author    Jyothi Kuntegowda
//====================================================================================
#ifndef IRESOURCEGROUPDATA_HPP
#define IRESOURCEGROUPDATA_HPP

#include "utils/ResourceGroupId.hpp"
#include "utils/PrimaryConfig.hpp"
namespace exm
{

/// @class    IResourceGroupData
/// @brief    Create or Get a Resource Group
class IResourceGroupData
{
public:
    virtual ~IResourceGroupData() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IResourceGroupData() = default;
    IResourceGroupData(const IResourceGroupData&) = delete;
    IResourceGroupData(IResourceGroupData&&) = delete;
    IResourceGroupData& operator=(const IResourceGroupData&) = delete;
    IResourceGroupData& operator=(IResourceGroupData&&) = delete;

    /// @brief create a new resource group or retrieve it if exists
    /// @param[in] ResGrp_name = Resource Group name
    /// @return Resource Group id

    virtual ResourceGroupId ResourceGroup_GetOrCreate(const char* ResGrp_name) = 0;

    /// @brief Sets budget for the resource group
    /// @param[in] rgid = Resource Group Id
    /// @param[in] min_guarantee_ = minimum guaranteed cpu time requested
    /// @param[in] max_budget_  = max budget requested
    /// @return StdReturnType::OK on success, StdReturnType::GNENERAL_ERROR during error scenarios
    virtual StdReturnType ResourceGroup_SetBudget(ResourceGroupId rgid, uint8_t min_guarantee_, uint8_t max_budget_) = 0;
};

} // namespace exm

#endif // IRESOURCEGROUPDATA_HPP
