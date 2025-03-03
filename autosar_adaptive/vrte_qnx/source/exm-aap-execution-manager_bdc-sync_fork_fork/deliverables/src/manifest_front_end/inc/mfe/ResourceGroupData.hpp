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
/// @file      ResourceGroupData.hpp
/// @brief     Declaration/Definition of ResourceGroupData
/// @author    Jyothi Kuntegowda
//====================================================================================
#ifndef RESOURCEGROUPDATA_HPP
#define RESOURCEGROUPDATA_HPP

#include "mfe/IResourceGroupData.hpp"
#include "utils/ResourceGroup.hpp"

namespace exm
{
namespace mfe
{

/// @brief Container for Resource Group Configuration data.
///
/// Stores ResourceGroupDefinitions and makes them accessible to users.
class ResourceGroupData : public IResourceGroupData
{
public:
    ResourceGroupData();
    ~ResourceGroupData() override = default; // Not covered: Only the deleting destructor is not covered. We don't use the heap.

    /// @brief No copy constructor / assignment operator needed.
    ResourceGroupData(const ResourceGroupData&) = delete;

    /// @brief No copy constructor / assignment operator needed.
    ResourceGroupData& operator=(const ResourceGroupData&) = delete;

    // rule of five
    ResourceGroupData(ResourceGroupData&&) = delete;
    ResourceGroupData& operator=(ResourceGroupData&&) = delete;

    /// @brief create a new resource group or retrieve it if exists
    /// @param[in] ResGrp_name = Resource Group name
    /// @return Resource Group id

    ResourceGroupId ResourceGroup_GetOrCreate(const char* ResGrp_name) override;

    /// @brief Sets budget for the resource group
    /// @param[in] rgid = Resource Group Id
    /// @param[in] min_guarantee_ = minimum guaranteed cpu time requested
    /// @param[in] max_budget_  = max budget requested
    /// @return StdReturnType::OK on success, StdReturnType::GNENERAL_ERROR during error scenarios
    StdReturnType ResourceGroup_SetBudget(ResourceGroupId rgid, uint8_t min_guarantee_, uint8_t max_budget_) override;

    /// @brief Set Resource Group Global window size
    /// @param[in] _windowSize = Resource Group name
    /// @return  StdReturnType::OK on success StdReturnType::GNENERAL_ERROR during error scenarios
    StdReturnType ResourceGroup_SetWindowSize(uint16_t _windowSize);

    /// @brief Get the Global Window size for adaptive partioning
    /// @retval  Window size
    uint16_t GetWindowSize();

    /// @brief Get the number of resource group
    /// @return  No.of Resource Group
    uint32_t GetNumberOfResourceGroups();

    /// @brief Get the Resource Group Information
    /// @param[in]    index_value                Index to get ResGrp Information
    /// @param[out]   rgroup               Resource Group Information based on the index
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetResourceGroup(uint32_t index_value, utils::ResourceGroup& rgroup);

private:
    /// @brief Conversion between ResourceGroup and array index.
    ///
    /// @param[in] rgid   The resource id to convert.
    /// @return The index to the requested ResourceGroup. If id is invalid utils::MAX_RESOURCE_GROUP is returned.
    static uint32_t GetResGrpIndexFromGroupId(ResourceGroupId rgid);

    /// @brief Conversion between ResourceGroup and array index.
    ///
    /// @param[in] index The index to convert.
    /// @return A valid ResourceGroupId or INVALID if the index was out of range.
    static ResourceGroupId GetResGrpGroupIdFromIndex(uint32_t index_value);

    /// @brief Get the Resource Group Id
    /// @param[in]  groupName   Name of the Resource Group
    /// @return     ResourceGroupId     ID of the Resource Group
    ResourceGroupId GetResourceGroupId(const char* const groupName) const;

    utils::ResourceGroup resGrp[utils::MAX_RESOURCE_GROUP]; ///< List of definition data for Resource Groups
    uint32_t usedResourceGroups;                            ///< Actual number of used resource groups.
    uint16_t window_size;                                   ///< Global window size applicable for all resource groups
};

} // namespace mfe
} // namespace exm

#endif // RESOURCEGROUPDATA_HPP_
