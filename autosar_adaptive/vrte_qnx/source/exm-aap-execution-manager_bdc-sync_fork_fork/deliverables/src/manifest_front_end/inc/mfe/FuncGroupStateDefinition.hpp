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
/// @file      FuncGroupStateDefinition.hpp
/// @brief     Declaration/Definition of FuncGroupStateDefinition
/// @author    baetz
//====================================================================================
#ifndef FUNCGROUPSTATEDEFINITION_HPP_
#define FUNCGROUPSTATEDEFINITION_HPP_

#include "utils/FuncGroupStateId.hpp"
#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"
#include "mfe/ManifestFrontEndConfig.hpp"
#include "fga/FuncGroupName.hpp"

namespace exm
{

namespace mfe
{

/// @brief Definition to hold Function Group State configuration data.
///
/// Is declared final to avoid vtable and minimize memory footprint.
class FuncGroupStateDefinition final
{
public:
    ///@brief Default constructor.
    FuncGroupStateDefinition();
    ///@brief Default destructor.
    ~FuncGroupStateDefinition() = default;

    /// @brief No copy constructor / assignment operator needed.
    FuncGroupStateDefinition(const FuncGroupStateDefinition&) = delete;

    /// @brief No copy constructor / assignment operator needed.
    FuncGroupStateDefinition& operator=(const FuncGroupStateDefinition&) = delete;

    // rule of five
    FuncGroupStateDefinition(FuncGroupStateDefinition&&) = delete;
    FuncGroupStateDefinition& operator=(FuncGroupStateDefinition&&) = delete;

    /// @brief Sets the name of this element
    ///
    /// @param[in] funcGroupStateName The new name. Must be a NULL terminated string.
    /// @return OK on success, INVALID_ARGUMENTS if funcGroupStateName is too long.
    StdReturnType SetFuncGroupStateName(const char* funcGroupStateName);

    /// @brief Return the name string of this Function Group State.
    ///
    /// @param[out] nameCopy    Reference to a fga::FuncGroupStateName, where to store the name.
    /// @return OK on success, any other code indicates an error.
    StdReturnType GetFuncGroupStateName(fga::FuncGroupStateArPath& funcGroupStateName);

    /// @brief Return the index of the application from the given Id
    ///
    /// @param[in]  id       Id of the application.
    /// @param[out] index    Reference to a integer, where to store the index.
    /// @return OK on success, any other code indicates an error.
    StdReturnType GetAppIndexById(AppInstId id, int& index);

    /// @brief Check if the name of this group is equal to groupName.
    ///
    /// @param[in] stateName The name to compare with. Must be a NULL-terminated string!
    /// @return true if stateName equals the name of this FG, false else.
    bool HasName(const char* stateName);

    /// @brief Add an application to the list of referenced applications.
    ///
    /// @param[in] application The new application to start in this FG State.
    /// @return OK on success, any other code indicates an error.
    StdReturnType AddApplication(AppInstId application);

    /// @brief Remove an application from the list of referenced applications.
    ///
    /// @param[in] application The application to be removed from this FG State.
    /// @return OK on success, any other code indicates an error.
    StdReturnType RemoveApplication(AppInstId application);

    /// @brief Return the list of Application Instances which are configured for this state.
    ///
    /// @param[out] appInstIdList           Pointer to a list in which the requested values are stored.
    /// @param[out] appInstIdListSize       The copied amount of entries.
    /// @param[in] appInstIdListMaxSize     Maximum amount of entries that fit into AppInstIdList.
    /// @return OK on success, any other code indicates an error.
    StdReturnType GetListOfAppInstanceIDs(AppInstId* const appInstIdList, uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize);

    /// @brief Return the list of Unique Application Instances configured for this state.
    ///
    /// @param[out] appInstIdList           Pointer to a list in which the requested values are stored.
    /// @param[out] appInstIdListSize       The copied amount of entries.
    /// @param[in] appInstIdListMaxSize     Maximum amount of entries that fit into AppInstIdList.
    /// @return OK on success, any other code indicates an error.
    StdReturnType GetUniqueListOfAppInstanceIDs(AppInstId appInstIdList[], uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize);

    bool ApplicationInFunctionGroupState(AppInstId application);
    /// @brief Resets all relevant variables to their initial value
    void ResetAllFields();

    /// @brief checks the  dependent Application Instance is  configured for this state.
    /// @param[in] application The dependent application to check whether it is there or not  in this FG State
    /// @return OK on success, if dependent application is available in this state
    /// @traceid{SWS_EM_01001}
    /// @uptrace{RS_EM_00100}
    StdReturnType CheckDependencyError(AppInstId application);

private:
    fga::FuncGroupStateArPath name;                                    ///< String name of the Function Group State.
    AppInstId referencedApplications[MAX_APPLICATIONS_PER_FG_STATE]; ///< List of application instances to start in this state.
    uint32_t usedAppInstances;                                       ///< Configured amount of App Instances.
};

} // namespace mfe
} // namespace exm

#endif // FUNCGROUPSTATEDEFINITION_HPP_
