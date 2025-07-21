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

/// @file      Arguments.hpp
/// @brief     Public header of the execution manager for ldr::StringTable
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef LDR_ARGUMENTS_HPP_INCLUDED
#define LDR_ARGUMENTS_HPP_INCLUDED

#include "ldr/StringTable.hpp"
#include "ldr/LoaderConfig.hpp"

namespace exm
{
namespace ldr
{
/// @class Arguments
/// @brief class responsible to create a derived class  for Arguments based on ldr::StringTable class
///        Define command-line arguments for an Adaptive Application Instance.
class Arguments
{
public:
    /// @brief Constructor
    ///    - passes table pointer to base class
    ///    - Initializes the table to empty strings
    Arguments() {}

    /// @brief destructor
    ~Arguments() = default;

    /// @brief No copy constructor needed.
    Arguments(const Arguments&) = delete;

    /// @brief No copy assignment operator needed.
    Arguments& operator=(const Arguments&) = delete;

    /// @brief Adding arguments to the executable
    /// @details Add a single command-line argument for an Adaptive Application Instance.
    /// @param[in] string    Argument string
    /// @retval -1   error
    /// @retval 0    succesful
    int32_t add_arg(const char* string)
    {
        return arg_table.add_string(string);
    }

    /// @brief Clear arguments to the executable
    /// @details Clear a single command-line argument for an Adaptive Application Instance.
    void clear_arg()
    {
        arg_table.clear_string();
    }

    /// @brief Returns the arguments of an instance
    /// @return     Argument of the instance
    const char** get_argv()
    {
        return arg_table.get_ptrtable();
    }

    /// @brief Returns the argument count  of an instance
    /// @return     Argument count of the instance
    uint32_t get_argc() const
    {
        return arg_table.get_count();
    }

    /// @brief Returns the argument based on index
    /// @param[in]  index    Index of the table
    /// @return     Returns the argument based on the index
    const char* get_arg(uint32_t index)
    {
        return arg_table.get_string(index);
    }

private:
    /// @brief effective maximum number of arguments
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
    static constexpr uint16_t EFF_ARG_STR_MAX = static_cast<uint16_t>(ARG_STR_MAX) + 1U; // +1 for argv[0]

    ldr::StringTable<EFF_ARG_STR_MAX, ARG_ENV_SIZE> arg_table{};
};

} /* namespace ldr */
} /* namespace exm */
#endif
