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

/// @file      Dependency.hpp
/// @brief     Define Dependency class and DependecyType
/// @author    Avnish Kasbi

#ifndef UTILS_DEPENDENCY_HPP_INCLUDED
#define UTILS_DEPENDENCY_HPP_INCLUDED

#include "PrimaryConfig.hpp"

namespace exm
{
namespace utils
{

/// @brief Enum Class to define the states of a dependency
/// @details The Dependency class defines a public enumerated type, Dependency::Type, which defines the dependency
///          relationship between two processes. The process defining the dependency is the successor process as it
///          defines its execution relationship with the dependent process.
enum class DependencyType : uint8_t
{
    RUNNING = 0, ///< predecessor process must be in the kRunning state before the successor process is started
    TERMINATED   ///< predecessor process must have terminated before the successor process is started.
};

/// @brief Application Dependency class
/// @details Internal class for managing Execution Dependencies between Adaptive Application Instances.
///          This class is created in response to add_dependency API and should not be instantiated otherwise.
template <typename AttrType>
class Dependency
{
public:
    Dependency() = delete;

    /// @brief Constructor
    /// @param[in]  app_    Application Instance ID
    /// @param[in]  type_   Dependency type
    Dependency(AttrType app_, DependencyType type_) : app(app_), type(type_) {}

    ///@brief Application Attribute type
    AttrType app;

    /// @brief Dependency type
    DependencyType type;
};

} // namespace utils
} // namespace exm

#endif // UTILS_DEPENDENCY_HPP_INCLUDED
