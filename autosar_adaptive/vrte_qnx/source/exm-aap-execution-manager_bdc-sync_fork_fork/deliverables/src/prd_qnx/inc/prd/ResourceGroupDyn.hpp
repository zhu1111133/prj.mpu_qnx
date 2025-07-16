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
/// @file      ResourceGroupDyn.hpp
/// @brief     Declaration/Definition of ResourceGroup
/// @author    Jyothi Kuntegowda
//====================================================================================
#ifndef RESOURCEGROUPDYN_HPP
#define RESOURCEGROUPDYN_HPP

#include "ResourceGroupDynId.hpp"
#include "utils/ResourceGroup.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/String.hpp"

namespace exm
{

namespace prd
{

/// @brief Container for Resource Group runtime id.
///
/// Stores ResourceGroupDefinitions
class ResourceGroupDyn : public utils::ResourceGroup
{
public:
    ResourceGroupDyn() : utils::ResourceGroup(), runtime_id(ResourceGroupDynId::INVALID) {}

    ~ResourceGroupDyn() override = default;

    /// @brief Copy constructor
    ResourceGroupDyn(const ResourceGroupDyn& other) : utils::ResourceGroup(other), runtime_id(other.runtime_id) {}

    /// @brief No copy assignment operator needed.
    ResourceGroupDyn& operator=(const ResourceGroupDyn&) = delete;

    // rule of five
    ResourceGroupDyn(ResourceGroupDyn&&) = delete;
    ResourceGroupDyn& operator=(ResourceGroupDyn&&) = delete;

    /// @brief Function to set runtime id of resource group
    /// @param runtime_id runtime_id of resource group
    void SetRuntimeId(const ResourceGroupDynId id)
    {
        runtime_id = id;
    }

    /// @brief Function to get runtime id of resource group
    /// @return runtime id of resource group
    ResourceGroupDynId GetRuntimeId() const
    {
        return runtime_id;
    }

private:
    ResourceGroupDynId runtime_id; ///< holds runtime id of resource group
};

} // namespace prd
} // namespace exm

#endif
