//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      DependencyVerifier.hpp
/// @brief     Declaration/Definition of DependencyVerifier
/// @author    Avnish Kasbi
//=============================================================================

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
   
class DependencyVerifier
{
public:
    /// @brief Constructor
    DependencyVerifier(ldr::ILoaderRegistrar& mfe_);

    /// @brief Destructor
    ~DependencyVerifier();

    /// @brief No copy constructor needed.
    DependencyVerifier(const DependencyVerifier&) = delete;

    /// @brief No copy assignment operator needed
    DependencyVerifier &operator=(const DependencyVerifier&) = delete;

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
    
    StdReturnType DependencyTraversal(utils::vector<ldr::InstanceIf*, utils::PROCESS_MAX> &visitStack, 
                                                            utils::vector<bool, utils::PROCESS_MAX> &visited, const ldr::id_t &rootId);
    ldr::ILoaderRegistrar& mfe;
    
}; /* class DependencyVerifier*/
} /* namespace mfe */
} /* namespace exm */
#endif