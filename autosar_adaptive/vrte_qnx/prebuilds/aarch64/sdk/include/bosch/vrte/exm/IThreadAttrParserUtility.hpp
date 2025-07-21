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
/// @file         IThreadAttrParserUtility.hpp
/// @brief        Abstract interface for thread atribute parser utility.
/// @author

#ifndef _ITHREADATTRPARSERUTILITY_HPP_INCLUDED
#define _ITHREADATTRPARSERUTILITY_HPP_INCLUDED

#include "utils/StdReturnType.hpp"
#include "utils/String.hpp"
#include "utils/memory.hpp"

#include "json/json_storer_interface.h"
#include "json/json_input_interface.h"

namespace bosch
{
namespace vrte
{
namespace exm
{

using SchedulingPolicyName = ::exm::utils::String<32U>; ///< alias for the scheduling policy

using ThreadNamePrefix = ::exm::utils::String<100U>; ///< alias for the thread name

using RunMask = uint32_t; ///< alias for the execution permission mask

/// @brief Abstract interface for thread atribute parser utility
 /* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "WI 48449 - The class from which it is inherited is not recognized as an interface class.", false) */
class IThreadAttrParserUtility : public json::JsonStorerInterface, public json::JsonInputInterface
{
public:
    /// @brief Destructor
    ~IThreadAttrParserUtility() noexcept override = default;

    /// @brief Constructor
    IThreadAttrParserUtility() noexcept : json::JsonStorerInterface{}, json::JsonInputInterface{} {}

    /// @brief prevent copy construction
    /// @private
    IThreadAttrParserUtility(const IThreadAttrParserUtility& other) = delete;

    /// @brief prevent copy assignment
    /// @private
    IThreadAttrParserUtility& operator=(const IThreadAttrParserUtility& other) = delete;

    /// @brief Function to set the input string, which has to be parsed
    /// @param[in] inputString Input string
    /// @return StdReturnType::OK success, otherwise an error occurred.
    virtual ::exm::StdReturnType setInputString(const char* inputString) = 0;

    ::exm::utils::placed_ptr<ThreadNamePrefix> threadNamePrefix{};   // Thread name
    ::exm::utils::placed_ptr<RunMask> threadRunmask{};               // Thread cpu affinity
    ::exm::utils::placed_ptr<int32_t> threadSchedPrio{};             // Thread scheduling priority
    ::exm::utils::placed_ptr<SchedulingPolicyName> threadSchedPol{}; // Thread scheduling policy
    ::exm::utils::placed_ptr<uint32_t> threadStackSize{};            // Thread scheduling priority
};
} // namespace exm
} // namespace vrte
} // namespace bosch

#endif // _ITHREADATTRPARSERUTILITY_HPP_INCLUDED
