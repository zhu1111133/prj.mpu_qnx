/* PRQA S 2442,5003 ++ */
/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/jsonstore.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef JSONSTORER_HPP
#define JSONSTORER_HPP

#include "typesdefine.hpp"
#include "interface/json_storer_interface.h"
#include "componentParameterRef.hpp"

#include "configstorer.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace mnf_parser
{
constexpr const std::uint32_t MAXIMUM_CALLER_DEEPNESS = 32U;

///
/// \brief Class for parsing the Vehicle package manifest
///
class JsonStorer final : public swupdate::json::JsonStorerInterface
{
protected:
    /// Parser state of type uint8_t
    enum class ParserState : std::uint8_t
    {
        STATE_PREFIX = 0U,
        STATE_UCM_ARRAY,
        STATE_DRIVER_NOTIFICATION_ARRAY,
        STATE_DRIVER_NOTIFICATION_OBJECT,
        STATE_UCMM_FALLBACK_ARRAY,
        STATE_ROLLOUT_QUALIFICATION_ARRAY,
        STATE_ROLLOUT_QUALIFICATION_OBJECT,
        STATE_SAFETY_POLICY_ARRAY,
        STATE_UCM_PROCESSING_ARRAY,
        STATE_UCM_PROCESSING_OBJECT,
        STATE_SOFTWARE_PACKAGE_STEP_ARRAY,
        STATE_SOFTWARE_PACKAGE_STEP_OBJECT,
        STATE_TRANSFER_ARRAY,
        STATE_TRANSFER_OBJECT,
        STATE_SOFTWARE_PACKAGE_ARRAY,
        STATE_SOFTWARE_PACKAGE_OBJECT
    };

public:
    /// Constructor.
    explicit JsonStorer(ComponentParameterRef& paraRef)
        : JsonStorerInterface{}
        , m_paraRef{paraRef}
    {
    }

    ///
    /// \brief create and enter a subnode of type "array" to current object.
    /// \param[in] name : name of the array
    /// \return false -> some error occurred while storing
    ///
    /// \brief create and enter a subnode of type "array" to current object.
    /// \param[in] name : name of the array
    /// \return false -> some error occurred while storing
    ///
    bool CreateAndEnterSubnodeArrayToObject(const char* name) noexcept override final; /*PRQA S 2654 EOF*/

    ///
    /// \brief create and enter a subnode of type "object" to current object.
    /// \param[in] name : name of the object
    /// \return false -> some error occurred while storing
    ///
    bool CreateAndEnterSubnodeObjectToObject(const char* name) noexcept override final;

    ///
    /// \brief create and enter a subnode of type "object" to current array.
    /// \return false -> some error occurred while storing
    ///
    bool CreateAndEnterSubnodeObjectToArray() noexcept override final;

    ///
    /// \brief add string item to current array
    /// \return false -> some error occurred while storing
    ///
    bool AddStringToArray(const char* value) noexcept override final;

    ///
    /// \brief add string item to current object with the given name
    /// \param[in] name : name of the item to store
    /// \param[in] value : value to store
    /// \return false -> some error occurred while storing
    ///
    bool AddStringToObject(const char* name, const char* value) noexcept override final;

    ///
    /// \brief add bool item to current object with the given name
    /// \param[in] name : name of the item to store
    /// \param[in] value : value to store
    /// \return false -> some error occurred while storing
    ///
    bool AddBoolToObject(const char* name, const bool value) noexcept override final;

    ///
    /// \brief add double item to current object with the given name
    /// \param[in] name : name of the item to store
    /// \param[in] value : value to store
    /// \return false -> some error occurred while storing
    ///
    bool AddDoubleToObject(const char* name, const Double value) noexcept override final;

    ///
    /// \brief add "int32_t" item to current object with the given name
    /// \param[in] name : name of the item to store
    /// \param[in] value : value to store
    /// \return false -> some error occurred while storing
    ///
    bool AddInt32ToObject(const char* name, const int32_t value) noexcept override final;

    ///
    /// \brief close and leave the current subnode of type "array".
    /// \return false -> some error occurred while calling
    ///
    bool CloseArrayAndLeaveSubnode() noexcept override final;

    ///
    /// \brief close and leave the current subnode of type "object".
    /// \return false -> some error occurred while calling
    ///
    bool CloseObjectAndLeaveSubnode() noexcept override final;

    ///
    /// \brief create and enter a subnode of type "array" to current array.
    /// \return true
    ///
    bool CreateAndEnterSubnodeArrayToArray() noexcept override final
    {
        //Log_Debug(m_paraRef.log) << "create and enter array added to array";
        return true;
    }

    ///
    /// \brief add bool item to current array
    /// \param[in] value : value to store
    /// \return true
    ///
    bool AddBoolToArray(const bool value) noexcept override final
    {
        try {
            Log_Debug(m_paraRef.log) << "add array bool item: " << value;
        }
        catch (...) {
        }
        return true;
    }

    ///
    /// \brief add double item to current array
    /// \param[in] value : value to store
    /// \return true
    ///
    bool AddDoubleToArray(const Double value) noexcept override final
    {
        try {
            Log_Debug(m_paraRef.log) << "add array double item: " << value;
        }
        catch (...) {
        }
        return true;
    }

    ///
    /// \brief add "int32_t" item to current array
    /// \param[in] value : value to store
    /// \return true
    ///
    bool AddInt32ToArray(const int32_t value) noexcept override final
    {
        try {
            Log_Debug(m_paraRef.log) << "add array int item: " << value;
        }
        catch (...) {
        }
        return true;
    }

    ///
    /// \brief add "null" item to current array
    /// \param[in] value : value to store
    /// \return true
    ///
    bool AddNullToArray() noexcept override final
    {
        try {
            Log_Debug(m_paraRef.log) << "add array null item";
        }
        catch (...) {
        }
        return true;
    }

    ///
    /// \brief  add "null" item  to current object with the given name
    /// \param[in] name : name of the item to store
    /// \param[in] value : value to store
    /// \return true
    ///
    bool AddNullToObject(const char* name) noexcept override final
    {
        try {
            Log_Debug(m_paraRef.log) << "add object null item: " << name;
        }
        catch (...) {
        }
        return true;
    }

private:
    ComponentParameterRef& m_paraRef;

    /// \brief currently parsed items of each parsed element. Uses bit defined above
    std::uint32_t m_parsed_mask{0U};

    /// \brief stack to hold older values of "m_parsed_mask"
    Array<std::uint32_t, MAXIMUM_CALLER_DEEPNESS> m_mask_stack{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U}};

    /// \brief current state of the parsed
    ParserState m_parser_state{ParserState::STATE_PREFIX};

    /// \brief stack to hold older values of "m_parser_state"
    Array<ParserState, MAXIMUM_CALLER_DEEPNESS> m_state_stack{{ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX, ParserState::STATE_PREFIX}};

    /// \brief stack index
    std::size_t m_stack_index{0UL};

    ///
    /// \brief Change the state of the parser
    /// \param[in] new_state the next state
    /// \return false: in case the maximum caller deepness has been reached or else true
    ///
    /* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    bool push_state(const ParserState new_state) noexcept
    {
        if (m_stack_index >= MAXIMUM_CALLER_DEEPNESS - 1U) {
            Log_Error(m_paraRef.log) << "Max depthness reached " << m_stack_index; /*PRQA S 4632 EOF*/
            return false;
        }
        m_mask_stack[m_stack_index] = m_parsed_mask;
        m_state_stack[m_stack_index] = m_parser_state;
        m_stack_index += 1U;
        m_parsed_mask = 0U;
        m_parser_state = new_state;
        return true;
    }

    ///
    /// \brief Exit the current state of the parser
    /// \return false: in case the stack index is 0 or else true
    ///
    /* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    bool pop_state() noexcept
    {
        if (m_stack_index == 0U) {
            Log_Error(m_paraRef.log) << "Cannot pop state " << static_cast<std::uint32_t>(m_state_stack[m_stack_index]);
            return false;
        }
        m_mask_stack[m_stack_index] = m_parsed_mask;
        m_stack_index -= 1U;
        m_parser_state = m_state_stack[m_stack_index];
        m_parsed_mask = m_mask_stack[m_stack_index];
        return true;
    }

//#if 0 
//    /// \brief check if a bit of given bitmask was set before
//    /// \param[in] mask : mask
//    /// \return true : at least one bit of the mask was set in m_parsed_mask before
//    ///
//    inline bool check_set_before(const std::uint32_t mask) const noexcept
//    {
//        return (m_parsed_mask & mask) != 0U;
//    }
//
//    /// \brief check if all bits of a given bitmask was set
//    /// \param[in] required_mask : mask bits that have to be set
//    /// \param[in] optional_mask : mask bits that can be set or not
//    /// \return true -> all bits of "required_mask" are set
//    ///
//    inline bool check_parsed_mask(const std::uint32_t required_mask, const std::uint32_t optional_mask = 0U) const noexcept
//    {
//        return ((m_parsed_mask & (~(optional_mask))) == required_mask);
//    }
//#endif

    static String toString(ParserState value);
};

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
