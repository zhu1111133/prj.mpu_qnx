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
/// @file      FuncGroupRequestContainer.hpp
/// @brief     Declaration/Definition of FuncGroupRequestContainer
/// @author    baetz
//====================================================================================
#ifndef EXM_FUNCGROUPREQUESTCONTAINER_HPP_INCLUDED
#define EXM_FUNCGROUPREQUESTCONTAINER_HPP_INCLUDED

#include "fgctrl/FuncGroupRequest.hpp"
#include "fgctrl/FuncGroupControllerConfig.hpp"

namespace exm
{

/// @brief Container to manage all currently pending Function Group Requests.
///
/// The container allows finding currently active FuncGroupRequest objects by ID or allocating a free object.
/// The entire implementation is not thread-safe, users must ensure that methods are called sequentially.
class FuncGroupRequestContainer
{
public:
    /// @brief Empty default constructor.
    FuncGroupRequestContainer();

    /// @brief Empty default destructor.
    virtual ~FuncGroupRequestContainer() = default;

    /// @brief No copy constructor needed.
    FuncGroupRequestContainer(const FuncGroupRequestContainer&) = delete;

    /// @brief No copy assignment operator needed.
    FuncGroupRequestContainer& operator=(const FuncGroupRequestContainer&) = delete;

    // rule of five
    FuncGroupRequestContainer(FuncGroupRequestContainer&&) = delete;
    FuncGroupRequestContainer& operator=(FuncGroupRequestContainer&&) = delete;

    /// @brief Return a unused element from the container.
    ///
    /// Searches the container for a free element (i.e. one which is in UNUSED state), and returns it.
    /// @param[out] request The found FuncGroupRequest object.
    /// @return OK on success, INSUFFICIENT_RESOURCES of no free request object is available anymore.
    StdReturnType GetFreeElement(FuncGroupRequest** request);

    /// @brief Finds a request with a certain Function Group ID.
    ///
    /// Only finds requests which are not in Unused state.
    ///
    /// @param[in] fgId     The Function Group ID of the set state request.
    /// @param[out] request The found FuncGroupRequest object.
    /// @return OK on success, GENERAL_ERROR if the object could not be found.
    StdReturnType GetRequest(FuncGroupId fgId, FuncGroupRequest** request);

    /// @brief Returns the first element in the container.
    ///
    /// Returns the element regardless of the state it is in.
    ///
    /// @return The first element in the container.
    FuncGroupRequest* begin();

    /// @brief Indicates the end of the container.
    ///
    /// Does not contain a valid element anymore.
    ///
    /// @return A pointer to the end of the container.
    FuncGroupRequest* end();

private:
    FuncGroupRequest requests[fgctrl::config::maxNrOfRequests]; //!< Pre-allocated array of FuncGroupRequests.

    /// @brief Method to find a request object by Function Group ID.
    ///
    /// @param[in] id     The Function Group ID of the set state request.
    /// @return The found FuncGroupRequest object, or nullptr if no object was found.
    FuncGroupRequest* findRequest(FuncGroupId id);
};

} // namespace exm

#endif // EXM_FUNCGROUPREQUESTCONTAINER_HPP_INCLUDED
