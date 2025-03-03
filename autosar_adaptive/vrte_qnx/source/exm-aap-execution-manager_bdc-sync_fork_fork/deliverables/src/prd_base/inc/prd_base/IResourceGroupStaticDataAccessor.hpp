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

/// @file      IResourceGroupStaticData/Accessor.hpp
/// @brief     Interface Definition: EXE <-> MFE IResourceGroupstaticDataAccessor
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef _IRESOURCEGROUPSTATICDATAACCESSOR_HPP_INCLUDED
#define _IRESOURCEGROUPSTATICDATAACCESSOR_HPP_INCLUDED

#include "utils/StdReturnType.hpp"
#include "utils/ResourceGroup.hpp"

namespace exm
{
namespace prd
{

/// @class    IResourceGroupStaticDataAccessor
/// @brief    Abstract class which defines the Interface between the EXE and the MFE
class IResourceGroupStaticDataAccessor
{
public:
    /// @brief Destructor
    virtual ~IResourceGroupStaticDataAccessor() =
            default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    IResourceGroupStaticDataAccessor() = default;
    IResourceGroupStaticDataAccessor(const IResourceGroupStaticDataAccessor&) = delete;
    IResourceGroupStaticDataAccessor(IResourceGroupStaticDataAccessor&&) = delete;
    IResourceGroupStaticDataAccessor& operator=(const IResourceGroupStaticDataAccessor&) = delete;
    IResourceGroupStaticDataAccessor& operator=(IResourceGroupStaticDataAccessor&&) = delete;

    /// @brief Get the Global Window size for adaptive partitioning
    /// @retval  Window size
    virtual uint16_t GetWindowSize() = 0;

    /// @brief Get the number of resource group
    /// @return  No.of Resource Group
    virtual uint32_t GetNumberOfResourceGroups() = 0;

    /// @brief Get the Resource Group Information
    /// @param[in]    index_value          Index to get ResGrp Information
    /// @param[out]   rgroup               Resource Group Information based on the index
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetResourceGroup(uint32_t index_value, utils::ResourceGroup& rgroup) = 0;
}; // class IResourceGroupStaticDataAccessor
} // namespace prd
} // namespace exm

#endif
