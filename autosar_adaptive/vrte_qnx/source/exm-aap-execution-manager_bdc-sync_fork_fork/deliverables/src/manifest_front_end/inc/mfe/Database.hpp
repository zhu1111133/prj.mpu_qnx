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

/// @file      Database.hpp
/// @brief     Responsible for allocating, initializing executable and instances
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef DATABASE_HPP_INCLUDED
#define DATABASE_HPP_INCLUDED

#include "ldr/Defs.hpp"
#include "ldr/IAppInstanceFuncGroupRegistration.hpp"
#include "mfe/Getter.hpp"
#include "mfe/InstancePriv.hpp"
#include "mfe/ManifestFrontEndConfig.hpp"

namespace exm
{
namespace mfe
{

/// @class Database
/// @brief Class to hold all the information about executables and instances.
class Database
{

private:
    InstancePriv instanceObj[MAX_INSTANCES]; ///< @brief Array of Instance objects to hold Instance
                                             ///< information
    uint32_t n_of_inst;                      ///< @brief Variable to hold the number of instances
    
public:
    Database(); ///< @brief Default constructor for database class initializes getters

    ~Database() = default; // Not covered: Only the deleting destructor is not covered. We don't use the heap.

    /// @brief No copy constructor / assignment operator needed.
    Database(const Database&) = delete;

    /// @brief No copy constructor / assignment operator needed.
    Database& operator=(const Database&) = delete;

    // rule of five
    Database(Database&&) = delete;
    Database& operator=(Database&&) = delete;

    ldr::id_t instance_alloc(); ///< @brief Allocate instance of an executable

    /// @brief Initiate an instance for an executable
    /// @param[in]  ins_id         ID of the instance
    /// @param[in]  appRegistration     Pointer to the function group register to work on
    /// @retval  StdReturnType::OK  success
    /// @retval StdReturnType::GENERAL_ERROR  failure
    StdReturnType instance_init(const ldr::id_t ins_id, ldr::IAppInstanceFuncGroupRegistration* appRegistration);

    /// @brief Remove an instance
    /// @param[in]  instance_id         ID of the instance
    /// @param[in]  appRegistration     Pointer to the function group register to work on
    /// @retval  StdReturnType::OK  success
    /// @retval StdReturnType::GENERAL_ERROR  failure
    StdReturnType instance_remove(ldr::id_t ins_id, ldr::IAppInstanceFuncGroupRegistration* appRegistration);

    /// @brief Clear an instance
    /// @param[in]  instance_id         ID of the instance
    /// @param[in]  appRegistration     Pointer to the function group register to work on
    /// @retval  StdReturnType::OK  success
    /// @retval StdReturnType::GENERAL_ERROR  failure
    StdReturnType instance_clear(ldr::id_t ins_id, ldr::IAppInstanceFuncGroupRegistration* appRegistration);

    InstanceGetter instance_getter; ///< @brief Object of InstanceGetter


};
} /* namespace mfe */
} /* namespace exm */
#endif
