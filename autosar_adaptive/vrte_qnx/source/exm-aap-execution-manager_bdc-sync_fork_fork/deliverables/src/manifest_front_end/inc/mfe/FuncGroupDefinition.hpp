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
/// @file      FuncGroupDefinition.hpp
/// @brief     Declaration/Definition of FuncGroupDefinition
/// @author    baetz
//====================================================================================
#ifndef FUNCGROUPDEFINITION_HPP_
#define FUNCGROUPDEFINITION_HPP_

#include "mfe/ManifestFrontEndConfig.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"
#include "mfe/FuncGroupStateDefinition.hpp"
#include "utils/PrimaryConfig.hpp"

#include "fga/FuncGroupName.hpp"

namespace exm
{

namespace mfe
{

/// @brief Definition to hold Function Group configuration data.
///
/// To make the class as storage efficient as possible, it is "final"
/// i.e. it is not possible to derive from this class.
class FuncGroupDefinition final
{
public:
    /// @brief Default constructor.
    FuncGroupDefinition();
    /// @brief Default destructor.
    ~FuncGroupDefinition() = default;

    /// @brief No copy constructor / assignment operator needed.
    FuncGroupDefinition(const FuncGroupDefinition&) = delete;

    /// @brief No copy constructor / assignment operator needed.
    FuncGroupDefinition& operator=(const FuncGroupDefinition&) = delete;

    // rule of five
    FuncGroupDefinition(FuncGroupDefinition&&) = delete;
    FuncGroupDefinition& operator=(FuncGroupDefinition&&) = delete;

    /// @brief Allocates a FuncGroupState for this FG or returns an existing one.
    ///
    /// @param[in] funcGroupStateName   Name of the state.
    /// @return A valid FGState ID on success,
    /// @retval INVALID if no new group could be allocated, or inputs are invalid.
    FuncGroupStateId AddStateToGroup(const char* funcGroupStateName);

    /// @brief Remove a FuncGroupState from this FG
    ///
    /// @param[in] funcGroupStateName   Name of the state.
    /// @return OK on success, any other code indicates an error.
    StdReturnType RemoveStateFromGroup(const char* funcGroupStateName);

    /// @brief Add an application reference to an existing Function Group State.
    /// @param[in] state        ID of the state to which the application shall be added.
    /// @param[in] application  ID of the application to add.
    /// @return OK on success, any other code indicates an error.
    StdReturnType AddApplicationToState(FuncGroupStateId state, AppInstId application);

    /// @brief Remove an application reference from an existing Function Group State.
    /// @param[in] state        ID of the state from which the application shall be removed from.
    /// @param[in] application  ID of the application to add.
    /// @return OK on success, any other code indicates an error.
    StdReturnType RemoveApplicationFromState(FuncGroupStateId state, AppInstId application);

    /// @brief Remove all application reference from an existing Function Group State.
    /// @param[in] application  ID of the application to add.
    /// @return OK on success, any other code indicates an error.
    StdReturnType AllRemoveApplicationFromState(AppInstId application);

    /// @brief Return the list of Application Instances which are configured for a certain state.
    ///
    /// @param[in] funcGroupStateId         The state for which the application list shall be retrieved.
    /// @param[out] appInstIdList           Pointer to a list in which the requested values are stored.
    /// @param[out] appInstIdListSize       The copied amount of entries.
    /// @param[in] appInstIdListMaxSize     Maximum amount of entries that fit into AppInstIdList.
    /// @return OK on success, any other code indicates an error.
    StdReturnType GetListOfAppInstanceIDs(
            FuncGroupStateId funcGroupStateId, AppInstId* const appInstIdList, uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize);

    /// @brief Return the list of all Application Instances which are configured.
    ///
    /// @param[out] appInstIdList           Pointer to a list in which the requested values are stored.
    /// @param[out] appInstIdListSize       The copied amount of entries.
    /// @param[in] appInstIdListMaxSize     Maximum amount of entries that fit into AppInstIdList.
    /// @return OK on success, any other code indicates an error.
    StdReturnType GetListOfAllAppInstanceIDs(
            AppInstId* const appInstIdList, uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize);

    /// @brief Return the name string for a Function Group State from its ID.
    ///
    /// @param[in] funcGroupStateId ID of the FuncGroupState
    /// @param[out] funcGroupState  Reference to a char array to copy the name to.
    /// @return OK on success, any other code indicates an error.
    StdReturnType GetFuncGroupState(FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupState);

    /// @brief Return FuncGroupStateId for a given Func Group State Name string.
    ///
    /// @param[in] funcGroupStateName   The name string to look for. Must be a NULL-terminated string!
    /// @return A valid FuncGroupStateId on success, INVALID in case of an error.
    FuncGroupStateId GetFuncGroupStateId(const char* const funcGroupStateName);

    /// @brief Return the list of FuncGroupState Ids.
    ///
    /// @param[out] stateIdList           Pointer to a list in which the requested values are stored.
    /// @param[out] stateIdListSize       The copied amount of entries.
    /// @param[in]  stateIdListMaxSize    Maximum amount of entries that fit into StateIdList.
    /// @return OK on success, any other code indicates an error.
    StdReturnType GetListOfStateIDs(FuncGroupStateId stateIdList[], uint32_t* stateIdListSize, uint32_t stateIdListMaxSize);

    /// @brief Sets the name of this element
    ///
    /// @param[in] funcGroupName The new name. Must be a NULL terminated string.
    /// @return OK on success, INVALID_ARGUMENTS if funcGroupName is too long.
    StdReturnType SetFuncGroupName(const char* funcGroupName);

    /// @brief Return the name string of this Function Group.
    ///
    /// @param[out] funcGroup   Reference to a char array to copy the name to.
    /// @return OK on success, any other code indicates an error.
    StdReturnType GetFuncGroupName(fga::FuncGroupArPath& funcGroupName);

    /// @brief Check if the name of this group is equal to groupName.
    ///
    /// @param[in] groupName The name to compare with. Must be a NULL-terminated string!
    /// @return true if groupName equals the name of this FG, false else.
    bool HasName(const char* groupName);

    /// @brief Resets all relevant variables to their initial value
    void ResetAllFields();

    /// @brief Retrive state ID index
    /// @param[in] state                    Function Group State ID
    /// @param[in] application              Dependent application
    /// @traceid{SWS_EM_01001}
    /// @uptrace{RS_EM_00100}
    StdReturnType CheckDependencyError(FuncGroupStateId state, AppInstId application);

private:
    /// @brief Conversion between FuncGroupStateId and array index.
    ///
    /// @param[in] id   The id to convert.
    /// @return The index to the requested FuncGroupStateDefinition. If id is invalid MAX_STATE_PER_FG is returned.
    static uint32_t GetIndexFromStateId(FuncGroupStateId id);

    /// @brief Conversion between FuncGroupStateId and array index.
    ///
    /// @param[in] index_value The index to convert.
    /// @return A valid FuncGroupStateId or INVALID if the index was out of range.
    FuncGroupStateId GetStateIdFromIndex(uint32_t index_value);

    fga::FuncGroupArPath name;            ///< String name of the Function Group.
    fga::FuncGroupStateArPath fgStateOff; ///< String name of the Function Group State OFF

    FuncGroupStateDefinition states[MAX_STATES_PER_FG]; ///< Array of FunctionGroupStates of this FG.
    uint32_t usedStates;                                ///< Actual number of used states.
};

} // namespace mfe
} // namespace exm

#endif // FUNCGROUPDEFINITION_HPP_
