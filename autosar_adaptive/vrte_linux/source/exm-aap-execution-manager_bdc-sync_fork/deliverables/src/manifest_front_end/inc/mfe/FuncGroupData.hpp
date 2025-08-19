//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FuncGroupData.hpp
/// @brief     Declaration/Definition of FuncGroupData
/// @author    baetz
//=============================================================================
#ifndef FUNCGROUPDATA_HPP_
#define FUNCGROUPDATA_HPP_

#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "fga/IFuncGroupStaticDataAccessor.hpp"
#include "mfe/IFuncGroupData.hpp"
#include "mfe/FuncGroupDefinition.hpp"
#include "../../ldr/inc/ldr/IAppInstanceFuncGroupRegistration.hpp"
#include "utils/PrimaryConfig.hpp"

namespace exm
{

namespace mfe
{

/// @brief Container for Function Group Configuration data.
///
/// Stores FuncGroupDefinitions and makes them accessible to users.
class FuncGroupData : public fga::IFuncGroupUniqueIdTranslator,
                      public IFuncGroupData,
                      public ldr::IAppInstanceFuncGroupRegistration
{
public:
    FuncGroupData();
    ~FuncGroupData() override;

    /// @brief No copy constructor / assignment operator needed.
    FuncGroupData(const FuncGroupData&) = delete;

    /// @brief No copy constructor / assignment operator needed.
    FuncGroupData& operator=(const FuncGroupData&) = delete;

    // rule of five
    FuncGroupData(FuncGroupData&&) = delete;
    FuncGroupData& operator=(FuncGroupData&&) = delete;

    /// @brief Retrieve the list of application instance ids of a function group state
    ///
    /// @param[in]   id                  Function Group ID
    /// @param[in]   funcGroupStateId    Function Group State ID
    /// @param[out]  appInstIdList       Pointer to store the retrieved application instance id list
    /// @param[out]  appInstIdListSize   Size of appInstIdList
    /// @param[in]   appInstIdListMaxSize Number of app instances in appInstIdList
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetListOfAppInstanceIDs(const FuncGroupId &id,
            const FuncGroupStateId& funcGroupStateId,
            AppInstId * const appInstIdList, uint32_t *appInstIdListSize,
            uint32_t appInstIdListMaxSize);

    /// @brief Get the Function Group Name
    /// @param[in]  funcGroupId         Id of the Function Group
    /// @param[out] funcGroup           Reference to the buffer to hold the Function Group name
    /// @return     StdReturnType
    StdReturnType GetFuncGroup(FuncGroupId funcGroupId, fga::FuncGroupName& funcGroupName) override;

    /// @brief Get the Function Group Id
    /// @param[in]  functionGroup   Name of the Function Group
    /// @return     FuncGroupId     ID of the Function Group
    FuncGroupId GetFuncGroupId(const char* const functionGroup) override;

    /// @brief Get the Function Group State name
    /// @param[in]  funcGroupId             Id of the Function Group
    /// @param[in]  funcGroupStateId        Id of the Function Group State
    /// @param[out] funcGroupState          Reference to Function Group State
    /// @return     StdReturnType
    StdReturnType GetFuncGroupState(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateName& funcGroupState) override;

    /// @brief Get the Function Group State Id
    /// @param[in]  funcGroupId         Id of the Function Group
    /// @param[in]  funcGroupState      Name of the Function Group
    /// @return     FuncGroupStateId    ID of the Function Group State
    FuncGroupStateId GetFuncGroupStateId(FuncGroupId funcGroupId, const char* const funcGroupState) override;

    /// @brief Creates a new or gets an existing function group.
    /// @param[in]  FG_name         Name of the Function Group
    /// @return     FuncGroupId     ID of the Function Group
    FuncGroupId FuncGroup_GetOrCreate(const char* FG_name) override;

    /// @brief Removes an already existing function group.
    /// @param[in]  FG_name           Name of the Function Group
    /// @return     StdReturnType
    StdReturnType FuncGroup_Remove(const char* FG_name) override;

    /// @brief Creates a new or gets an existing function group state into an existing function group
    /// @param[in]  FGState_name        Name of the Function Group State
    /// @param[in]  foundId             Id of the Function Group
    /// @return     FuncGroupStateId    ID of the Function Group State
    FuncGroupStateId FuncGroupState_GetOrCreate(const char* FGState_name, FuncGroupId foundId) override;

    /// @brief Remove an already existing function group state from an existing function group
    /// @param[in]  FGState_name        Name of the Function Group State
    /// @param[in]  foundId             Id of the Function Group
    /// @return     StdReturnType
    StdReturnType FuncGroupState_Remove(const char* FGState_name, FuncGroupId foundId) override;

    /// @brief Add an application reference to an existing Function Group and Function Group State.
    /// @param[in]  fgId            Id of the Function Group
    /// @param[in]  state           ID of the Function Group State
    /// @param[in]  application     ID of the application reference
    /// @return     StdReturnType
    StdReturnType AddApplicationToState(FuncGroupId fgId, FuncGroupStateId state, AppInstId application) override;

    /// @brief Remove an application reference from an existing Function Group and Function Group State.
    /// @param[in]  fgId            Id of the Function Group
    /// @param[in]  state           ID of the Function Group State
    /// @param[in]  application     ID of the application reference
    /// @return     StdReturnType
    StdReturnType RemoveApplicationFromState(FuncGroupId fgId, FuncGroupStateId state, AppInstId application) override;

    /// @brief Retrieve the list of function group Id's
    ///
    /// @param[out] f_pFuncGroupIdList Pointer to store the retrieved function group id list
    /// @param[out] f_pFuncGroupIdListSize Size of funcGroupIdList
    /// @param[in] f_funcGroupIdListMaxSize  Max number of function group Id's in funcGroupIdList
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetListOfFuncGroupIds(FuncGroupId f_pFuncGroupIdList[],
            uint32_t *f_pFuncGroupIdListSize, uint32_t f_funcGroupIdListMaxSize) const;

    /// @brief Retrieve the list of function group state ids of a function group state
    /// @param[in]   f_funcGroupId                 Function Group ID
    /// @param[out]  f_pFuncGroupStateIdList        Pointer to store the retrieved function group state id list
    /// @param[out]  f_pFuncGroupStateIdListSize    Size of funcGroupStateIdList
    /// @param[in]   f_funcGroupStateIdListMaxSize Maximum number of elements possible to retrieve
    /// @retval  StdReturnType::OK or any other StdReturnType on error
    StdReturnType GetListOfStateIds(FuncGroupId f_funcGroupId, FuncGroupStateId* f_pFuncGroupStateIdList,
            uint32_t* f_pFuncGroupStateIdListSize, uint32_t f_funcGroupStateIdListMaxSize);

    /// @brief Retrieve function group id index
    /// @param[in]   funcGroupId                  Function Group ID
    /// @param[in]   state                        Function Group STATE ID
    /// @param[in]   application                  Dependent Application ID
    /// @return  StdReturnType  OK
    // retval  GENERAL_ERROR   Error occurred
    /// @traceid{SWS_EM_01001}
    /// @uptrace{RS_EM_00100}
    StdReturnType CheckDependencyError(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application);

private:
    /// @brief Conversion between FuncGroup and array index.
    ///
    /// @param[in] id   The id to convert.
    /// @return The index to the requested FuncGroupDefinition. If id is invalid noOfSupportedFunctionGroups is returned.
    static uint32_t GetIndexFromGroupId(FuncGroupId id);

    /// @brief Conversion between FuncGroupStateId and array index.
    ///
    /// @param[in] index The index to convert.
    /// @return A valid FuncGroupStateId or INVALID if the index was out of range.
    static FuncGroupId GetGroupIdFromIndex(uint32_t index);
    FuncGroupDefinition data[utils::MAX_FUNC_GROUP]; ///< List of definition data for Function Groups.
    uint32_t m_usedFunctionGroups;     ///< Actual number of used function groups.
};

}  // namespace mfe
} // namespace exm

#endif // FUNCGROUPDATA_HPP_
