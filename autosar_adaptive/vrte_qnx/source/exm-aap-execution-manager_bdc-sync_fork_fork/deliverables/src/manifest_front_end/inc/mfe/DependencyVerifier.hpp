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
/// @file      DependencyVerifier.hpp
/// @brief     Declaration/Definition of DependencyVerifier
/// @author    Avnish Kasbi
//====================================================================================

#ifndef DEPENDENCYVERIFIER_HPP
#define DEPENDENCYVERIFIER_HPP

#include "ldr/ILoaderRegistrar.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{
namespace mfe
{
/// @brief Class to verify the Dependencies.
///
/// This class can be used to check the allowed dependencies
/// between processes.
/// The algorithm here performs depth-first traversal of the dependency graph.
/// However, to prevent stack overflow due to circular references, each instance is traversed only once.

class DependencyVerifier
{
public:
    /// @brief Constructor
    DependencyVerifier(ldr::ILoaderRegistrar& mfe_);

    /// @brief Destructor
    ~DependencyVerifier() = default;

    /// @brief No copy constructor needed.
    DependencyVerifier(const DependencyVerifier&) = delete;

    /// @brief No copy assignment operator needed
    DependencyVerifier& operator=(const DependencyVerifier&) = delete;

    // rule of five
    DependencyVerifier(DependencyVerifier&&) = delete;
    DependencyVerifier& operator=(DependencyVerifier&&) = delete;

    /// @brief Checks the dependencies of all processes for circular
    /// dependencies. Those are not allowed, so an error is returned if there
    /// are any.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Circular Dependencies were found
    /// @retval  FATAL_ERROR     Non-existing dependencies were found
    StdReturnType Verify();

private:
    /// @brief Traverse Multiple times for each instance
    /// @param visitStack: Holds the instances need to traverse
    ///        visited: Holds status of instances visited.
    ///        rootId: Holds instance Id.
    /// @return StdReturnType
    /// @retval OK             OK
    /// @retval GENERAL_ERROR   Error occurred
    /// @retval FATAL_ERROR   Error occurred

    StdReturnType DependencyTraversal(
            utils::vector<ldr::InstanceIf*, utils::PROCESS_MAX>& visitStack,
            utils::vector<bool, utils::PROCESS_MAX>& visited,
            const ldr::id_t& rootId);
    ldr::ILoaderRegistrar& mfe;

}; /* class DependencyVerifier*/
} /* namespace mfe */
} /* namespace exm */
#endif