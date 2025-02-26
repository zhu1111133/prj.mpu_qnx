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

/// @file      ExecInstanceAttr.hpp
/// @brief     class to hold instance attributes
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef UTILS_EXECINSTANCEATTR_HPP_INCLUDED
#define UTILS_EXECINSTANCEATTR_HPP_INCLUDED

#include "utils/Credentials.hpp"
#include "utils/NumCores.hpp"
#include "utils/PrimaryConfig.hpp"
#include "utils/ProcessLimits.hpp"
#include "utils/ResourceGroupId.hpp"
#include "utils/SchedulingParameters.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/String.hpp"
#include "utils/Try.hpp"

namespace exm
{
namespace utils
{

/// @class    ExecInstanceAttr
/// @brief    Class to hold instance attributes
/// @details  Defines instance execution attributes – core affinity and scheduling algorithm – for an Adaptive Application Instance.
class ExecInstanceAttr
{

public:
    /// @brief destructor
    virtual ~ExecInstanceAttr() = default; // Not covered: Only the deleting destructor is not covered. We don't use the heap.

    /// @brief constructor
    ExecInstanceAttr(void)
            : cpumask(NumCores().ToMask()),
              schedulingParam(),
              credentials(),
              qnx_secpol_type_name(),
              registeredResourceGroup(ResourceGroupId::MACHINE_RESOURCEGROUP_ID),
              plimits()
    {
    }

    /// @brief Copy constructor
    ExecInstanceAttr(const ExecInstanceAttr& execInsattr)
            : cpumask(), schedulingParam(), credentials(), qnx_secpol_type_name(), registeredResourceGroup(), plimits()
    {
        *this = execInsattr;
    }

    /// @brief Copy assignment operator
    ExecInstanceAttr& operator=(const ExecInstanceAttr& other)
    {
        if (this != &other)
        {
            this->cpumask = other.cpumask;
            this->schedulingParam = other.schedulingParam;
            this->credentials = other.credentials;
            this->qnx_secpol_type_name = other.qnx_secpol_type_name;
            this->registeredResourceGroup = other.registeredResourceGroup;
            this->plimits = other.plimits;
        }

        return *this;
    }

    /// @brief set the cpu affinity
    /// @details Set core affinity for an instance.
    ///          The cpu_mask is a binary bitmask and not an integer, e.g., if the thirdcore of a quad-core system
    ///          is to be specified then the cpu_mask will be 2 n − 1 where n is the core number, i.e. 0100b = 2(3 − 1) = 4.
    ///          Multiple cores can be specified within a bitmask by ORing the values together.
    ///          set_cpumask should be called only once per instance.
    ///          Any subsequent calls will overwrite the previous value
    ///          default value: EXM cores
    /// @param mask : the cpu mask
    /// @return StdReturnType
    StdReturnType set_cpumask(uint32_t const mask)
    {
        TRY(NumCores().ValidateMask(mask));
        cpumask = mask;
        return StdReturnType::OK;
    }

    /// @brief clear the cpu affinity
    /// @details Clear core affinity for an instance.
    void clear_cpumask(void)
    {
        cpumask = 0U;
    }

    /// @brief get the cpu affinity settings
    /// @details Return core affinity for an instance. This method is supported for QNX OS optionally.
    /// @return cpu affinity settings
    uint32_t get_cpumask() const
    {
        return cpumask;
    }

    /// @brief set the scheduling policy and priority
    /// @details default value: ExM scheduling settings
    /// @param policy the scheduling policy
    /// @param priority the scheduling priority
    /// @return OK : policy and priority are set
    ///         INVALID_ARGUMENTS : arguments invalid
    StdReturnType set_sched(Integer const policy, Integer const priority)
    {
        schedulingParam.Set_SchedulingParameters(policy, priority);
        return StdReturnType::OK;
    }

    /// @brief Sets the default scheduling policy and priority.
    /// This will overtake the calling thread policy and priority.
    StdReturnType set_sched_default()
    {
        return schedulingParam.SetDefault();
    }

    /// @brief Passes the scheduling policy and priority
    /// @param[in] schedulingParam_ Reference to the SchedulingParameters object
    void get_SchedulingParameters(SchedulingParameters& schedulingParam_) const
    {
        schedulingParam_ = schedulingParam;
    }

    /// @brief Get the UID
    /// @return UID
    uid_t get_uid() const
    {
        return credentials.getUid();
    }

    /// @brief Get the GID
    /// @return GID
    gid_t get_gid() const
    {
        return credentials.getGid();
    }

    /// @brief Get the number of supplementary groups
    /// @return Number of supplementary groups
    uint32_t get_ngroups() const
    {
        return credentials.getNgroups();
    }

    /// @brief Get the list of supplementary groups
    /// @return List of supplementary groups
    Credentials::Groups& get_glist()
    {
        return credentials.getGlist();
    }

    /// @brief Set the UID and GID
    /// @param uid_ UID
    /// @param gid_ GID
    void set_credentials(const uid_t uid_, const gid_t gid_)
    {
        credentials.setCredentials(uid_, gid_);
    }

    /// @brief Set the UID, GID, number of supplementary groups and the list supplementary groups
    /// @param uid_ UID
    /// @param gid_ GID
    /// @param ngroups_ number of supplementary groups
    /// @param[in] glist_ list of supplementary groups
    /// @return StdReturnType::OK if the credentials were set successfully, else StdReturnType::GENERAL_ERROR
    /* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
    StdReturnType set_credentials(const uid_t uid_, const gid_t gid_, Integer ngroups_, const gid_t* const glist_)
    {
        return credentials.setCredentials(uid_, gid_, ngroups_, glist_);
    }

    /// @brief Function to push the suppl group id provided to the existing vector of gids
    /// @param suppl_grp_id gid of suppl group
    /// @return StdReturnType::OK
    StdReturnType push_supplementary_group(const gid_t suppl_grp_id)
    {
        return credentials.push_suppl_group(suppl_grp_id);
    }

    /// @brief Clear the number of supplementary groups and the list supplementary groups
    void clear_supplementary_group(void)
    {
        credentials.clear_suppl_group();
    }

    /// @brief get the QNX type name for the security policy
    /// @return The QNX type name for the security policy
    utils::String<MAXSIZE_SECPOL_TYPE_NAME> const& get_qnx_secpol_type_name() const
    {
        return qnx_secpol_type_name;
    }

    /// @brief set the QNX type name for the security policy
    /// @param secpol_type_name_ The QNX type name for the security policy
    /// @return StdReturnType::OK on success
    StdReturnType set_qnx_secpol_type(const char* secpol_type_name_)
    {
        return qnx_secpol_type_name.TrySetNonEmptyStr(secpol_type_name_);
    }

    /// @brief clear the QNX type name for the security policy
    /// @return StdReturnType::OK on success
    StdReturnType clear_qnx_secpol_type()
    {
        return qnx_secpol_type_name.TrySetStr("");
    }

    /// @brief Setting Resource Group to resGrpId
    /// @param[in] resGrpId    The Resource Group ID for the Instance.
    /// @return StdReturnType::OK on success, INVALID_ARGUMENTS on failure
    StdReturnType SetResourceGroup(ResourceGroupId resGrpId)
    {
        if (ResourceGroupId::INVALID == resGrpId)
        {
            return StdReturnType::INVALID_ARGUMENTS;
        }

        registeredResourceGroup = resGrpId;
        return StdReturnType::OK;
    }

    /// @brief Getting resGrpId
    /// @return resGrpId    The Resource Group ID for the Instance.
    ResourceGroupId GetResourceGroupId()
    {
        log::Log(Severity::CT_DEBUG, "ExecInstanceAttr::GetResourceGroupId successfully executed");
        return registeredResourceGroup;
    }

    /// @brief Sets a process limit
    /// @param[in] plimit Process limit
    /// @return StdReturnType::OK on success
    StdReturnType SetProcessLimit(const ProcessLimit& plimit)
    {
        return plimits.PushLimit(plimit);
    }

    /// @brief Clears a process limit
    void ClearProcessLimit(void)
    {
        plimits.ClearLimit();
    }

    /// @brief Gets the process limits
    /// @return Const reference to process limits
    const utils::ProcessLimits& GetProcessLimits()
    {
        return plimits;
    }

    /// @brief Function to check whether uid, gid was configured for a Process
    /// @retval TRUE  uid, gid for Process is configured
    /// @retval FALSE  uid, gid for Process is NOT configured
    bool IsSecureIdConfigured() const
    {
        return credentials.IsSecureIdConfigured();
    }

    /// @brief Clears the uid , gid and is set flag
    void clear_credentials(void)
    {
        credentials.clear_credentials();
    }

private:
    /// @brief cpu mask
    uint32_t cpumask;

    /// @brief Scheduling parameters
    SchedulingParameters schedulingParam;

    /// @brief Credentials
    Credentials credentials;

    /// @brief qnx type name. If null, then no type is configured.
    String<MAXSIZE_SECPOL_TYPE_NAME> qnx_secpol_type_name;

    ResourceGroupId registeredResourceGroup; ///< The Resource GroupId.

    ProcessLimits plimits; ///< The process limits
};                         // class ExecInstanceAttr

} // namespace utils
} // namespace exm

#endif
