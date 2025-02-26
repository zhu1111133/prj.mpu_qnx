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
/// @file      Credentials.hpp
/// @brief     Declaration/Definition of Credentials
/// @author
//====================================================================================
#ifndef UTILS_CREDENTIALS_HPP_INCLUDED
#define UTILS_CREDENTIALS_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"
#include "utils/Try.hpp"
#include "utils/Types.hpp"
#include "utils/vector.hpp"
#include <unistd.h>

namespace exm
{
namespace utils
{
/// @brief public class which holds the credentials (UID, GID and supplementary groups) of a Process
class Credentials
{
public:
    using Groups = utils::vector<gid_t, MAX_SUPPLEMENTARY_GROUPS>;

    /// @brief Constructor
    Credentials() : uid(0), gid(0), groups(), secureId_configured(false) {}

    /// @brief Destructor
    ~Credentials() = default;

    /// @brief No copy constructor needed.
    Credentials(const Credentials&) = delete;

    /// @brief Copy assignment operator
    Credentials& operator=(const Credentials& other)
    {
        if (this != &other)
        {
            this->uid = other.uid;
            this->gid = other.gid;
            this->groups = other.groups;
            this->secureId_configured = other.secureId_configured;
        }

        return *this;
    }

    /// @brief Function to get the GID
    /// @return GID
    gid_t getGid() const
    {
        return gid;
    }

    /// @brief Function to get the UID
    /// @return UID
    uid_t getUid() const
    {
        return uid;
    }

    /// @brief Function to get the number of supplementary groups
    /// @return number of supplementary groups
    uint32_t getNgroups() const
    {
        return groups.size();
    }

    /// @brief Function to get the vector of gids
    /// @return vector of gids
    Groups& getGlist()
    {
        return groups;
    }

    /// @brief Function to set the UID and GID (without using supplementary groups)
    /// @param uid_ UID
    /// @param gid_ GID
    void setCredentials(uid_t uid_, gid_t gid_)
    {
        uid = uid_;
        gid = gid_;
        secureId_configured = true;
    }

    /// @brief Function to push the suppl group id provided to the existing vector of gids
    /// @param suppl_gid gid of suppl group
    /// @return StdReturnType::OK
    StdReturnType push_suppl_group(const gid_t suppl_gid)
    {
        return groups.try_push_back(suppl_gid);
    }

    /// @brief Function to clear the suppl group
    void clear_suppl_group(void)
    {
        groups.clear();
    }

    /// @brief Function to all of the credentials
    /// @param uid_ UID
    /// @param gid_ GID
    /// @param ngroups_ number of supplementary groups
    /// @param[in] glist_ list of supplementary groups
    /// @return StdReturnType::GENERAL_ERROR if the provided array ptr is null, else StdReturnType::OK
    /* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
    StdReturnType setCredentials(uid_t uid_, gid_t gid_, Integer ngroups_, const gid_t glist_[])
    {
        uid = uid_;
        gid = gid_;
        secureId_configured = true;
        if (nullptr == glist_)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        for (Integer i = 0; i < ngroups_; ++i)
        {
            TRY_MSG(push_suppl_group(glist_[i]), "Failed to push supplementary group");
        }
        return StdReturnType::OK;
    }

    /// @brief Function to convert the UID
    /// @param[in] value Value before conversion
    /// @note To convert variables that have difference type depanding on the OS
    /// @return value Value after conversion
    static uid_t ConvertUID(unsigned int value)
    {
#ifdef __QNX__
        return static_cast<uid_t>(value);
#else
        return value;
#endif
    }

    /// @brief Function to convert the GID
    /// @param[in] value Value before conversion
    /// @note To convert variables that have difference type depanding on the OS
    /// @return value Value after conversion
    static gid_t ConvertGID(unsigned int value)
    {
#ifdef __QNX__
        return static_cast<gid_t>(value);
#else
        return value;
#endif
    }
    /// @brief Function to check whether uid, gid was configured for a Process
    /// @retval TRUE  uid, gid for Process is configured
    /// @retval FALSE  uid, gid for Process is NOT configured
    bool IsSecureIdConfigured() const
    {
        return secureId_configured;
    }

    /// @brief Function to clear the uid , gid , is set flag
    void clear_credentials()
    {
#ifdef __QNX__
        uid = 0;
        gid = 0;
#else
        uid = 0U;
        gid = 0U;
#endif
        secureId_configured = false;
    }

private:
    uid_t uid; ///< @brief UID
    gid_t gid; ///< @brief GID
    Groups groups;
    /// @brief Flag that indicates whether uid ,gid of a Process was configure
    bool secureId_configured;
};
} // namespace utils
} // namespace exm

#endif // UTILS_CREDENTIALS_HPP_INCLUDED