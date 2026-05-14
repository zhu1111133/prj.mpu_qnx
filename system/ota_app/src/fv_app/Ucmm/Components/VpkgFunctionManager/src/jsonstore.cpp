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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/src/jsonstore.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include <memory>
#include <sstream>
#include <iostream>
#include <fstream>

#include "jsonstore.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

/* UT hook: when stub jsonstore_throw_hook.hpp is on include path (UT builds only),
   JSON_TRY_GUARD throws to exercise catch(...) blocks. In production, it's a no-op. */
/* PRQA S 1165 1 # __has_include required to conditionally include UT hook header */
#if __has_include("jsonstore_throw_hook.hpp")
#include "jsonstore_throw_hook.hpp"
#else
#define JSON_TRY_GUARD do {} while(false)
#endif


namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace mnf_parser
{
String JsonStorer::toString(ParserState value)
{
    Map<ParserState, String> parserStateToStringMap = {
        {ParserState::STATE_PREFIX, "STATE_PREFIX"},
        {ParserState::STATE_UCM_ARRAY, "STATE_UCM_ARRAY"},
        {ParserState::STATE_DRIVER_NOTIFICATION_ARRAY, "STATE_DRIVER_NOTIFICATION_ARRAY"},
        {ParserState::STATE_DRIVER_NOTIFICATION_OBJECT, "STATE_DRIVER_NOTIFICATION_OBJECT"},
        {ParserState::STATE_UCMM_FALLBACK_ARRAY, "STATE_UCMM_FALLBACK_ARRAY"},
        {ParserState::STATE_ROLLOUT_QUALIFICATION_ARRAY, "STATE_ROLLOUT_QUALIFICATION_ARRAY"},
        {ParserState::STATE_ROLLOUT_QUALIFICATION_OBJECT, "STATE_ROLLOUT_QUALIFICATION_OBJECT"},
        {ParserState::STATE_SAFETY_POLICY_ARRAY, "STATE_SAFETY_POLICY_ARRAY"},
        {ParserState::STATE_UCM_PROCESSING_ARRAY, "STATE_UCM_PROCESSING_ARRAY"},
        {ParserState::STATE_UCM_PROCESSING_OBJECT, "STATE_UCM_PROCESSING_OBJECT"},
        {ParserState::STATE_SOFTWARE_PACKAGE_STEP_ARRAY, "STATE_SOFTWARE_PACKAGE_STEP_ARRAY"},
        {ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT, "STATE_SOFTWARE_PACKAGE_STEP_OBJECT"},
        {ParserState::STATE_TRANSFER_ARRAY, "STATE_TRANSFER_ARRAY"},
        {ParserState::STATE_TRANSFER_OBJECT, "STATE_TRANSFER_OBJECT"},
        {ParserState::STATE_SOFTWARE_PACKAGE_ARRAY, "STATE_SOFTWARE_PACKAGE_ARRAY"},
        {ParserState::STATE_SOFTWARE_PACKAGE_OBJECT, "STATE_SOFTWARE_PACKAGE_OBJECT"}};

    if (parserStateToStringMap.count(value) == 0UL) {
        return String("Undefined ParserState");
    }
    else {
        return parserStateToStringMap[value];
    }
}

/* Removed #ifndef UNIT_TEST guards from all try/catch blocks in this file:
   the guards prevented catch blocks from compiling in UT, making exception-path
   coverage impossible. The try/catch code now compiles unconditionally. */
bool JsonStorer::CreateAndEnterSubnodeArrayToObject(const char* name) noexcept
{
    try {
        JSON_TRY_GUARD;
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_PREFIX,
             // // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
             [this, name]() -> void {
                 if (name == String("ucm")) {
                     std::ignore = push_state(ParserState::STATE_UCM_ARRAY);
                 }
                 if (name == String("driverNotification")) {
                     std::ignore = push_state(ParserState::STATE_DRIVER_NOTIFICATION_ARRAY);
                 }
                 if (name == String("ucmMasterFallback")) {
                     std::ignore = push_state(ParserState::STATE_UCMM_FALLBACK_ARRAY);
                 }
                 if (name == String("rolloutQualification")) {
                     std::ignore = push_state(ParserState::STATE_ROLLOUT_QUALIFICATION_ARRAY);
                 }
             }},
            {ParserState::STATE_UCM_PROCESSING_OBJECT,
             [this, name]() -> void {
                 if (name == String("softwarePackageStep")) {
                     std::ignore = push_state(ParserState::STATE_SOFTWARE_PACKAGE_STEP_ARRAY);
                 }
             }},
            {ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT,
             [this, name]() -> void {
                 if (name == String("transfer")) {
                     std::ignore = push_state(ParserState::STATE_TRANSFER_ARRAY);
                 }
             }},
            {ParserState::STATE_TRANSFER_OBJECT,
             [this, name]() -> void {
                 if (name == String("transfer")) {
                     std::ignore = push_state(ParserState::STATE_TRANSFER_ARRAY);
                 }
                 if (name == String("softwarePackage")) {
                     std::ignore = push_state(ParserState::STATE_SOFTWARE_PACKAGE_ARRAY);
                 }
             }},
            {ParserState::STATE_ROLLOUT_QUALIFICATION_OBJECT, [this, name]() -> void {
                 if (name == String("safetyPolicy")) {
                     std::ignore = push_state(ParserState::STATE_SAFETY_POLICY_ARRAY);
                 }
                 if (name == String("ucmProcessing")) {
                     std::ignore = push_state(ParserState::STATE_UCM_PROCESSING_ARRAY);
                 }
             }}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << "JsonStorer: wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
    }
    catch (...) {
        return false;
    }
}
bool JsonStorer::CreateAndEnterSubnodeObjectToObject(const char* name) noexcept
{
    try {
        JSON_TRY_GUARD;
        std::ignore = name;

        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_PREFIX, [this]() -> void { std::ignore = push_state(ParserState::STATE_PREFIX); }}
        };

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << "JsonStorer: wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
    }
    catch (...) {
        return false;
    }
}
bool JsonStorer::CreateAndEnterSubnodeObjectToArray() noexcept
{
    try {
        JSON_TRY_GUARD;
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_SOFTWARE_PACKAGE_STEP_ARRAY,
             [this]() -> void { std::ignore = push_state(ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT); }},
            {ParserState::STATE_DRIVER_NOTIFICATION_ARRAY,
             [this]() -> void { std::ignore = push_state(ParserState::STATE_DRIVER_NOTIFICATION_OBJECT); }},
            {ParserState::STATE_ROLLOUT_QUALIFICATION_ARRAY,
             [this]() -> void { std::ignore = push_state(ParserState::STATE_ROLLOUT_QUALIFICATION_OBJECT); }},
            {ParserState::STATE_UCM_PROCESSING_ARRAY,
             [this]() -> void { std::ignore = push_state(ParserState::STATE_UCM_PROCESSING_OBJECT); }},
            {ParserState::STATE_TRANSFER_ARRAY, [this]() -> void { std::ignore = push_state(ParserState::STATE_TRANSFER_OBJECT); }},
            {ParserState::STATE_PREFIX, [this]() -> void {}},
            {ParserState::STATE_SOFTWARE_PACKAGE_ARRAY,
             [this]() -> void { std::ignore = push_state(ParserState::STATE_SOFTWARE_PACKAGE_OBJECT); }}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << "JsonStorer: wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
    }
    catch (...) {
        return false;
    }
}
bool JsonStorer::AddStringToArray(const char* value) noexcept
{
    try {
        JSON_TRY_GUARD;
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_SAFETY_POLICY_ARRAY,
             [this, value]() -> void { std::ignore = ConfigStorer::get_instance()->AddSafetyPolicyValue(value); }},
            {ParserState::STATE_UCM_ARRAY, [this]() -> void {}},
            {ParserState::STATE_UCMM_FALLBACK_ARRAY, [this]() -> void {}}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << "JsonStorer: wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
    }
    catch (...) {
        return false;
    }
}

bool JsonStorer::AddStringToObject(const char* name, const char* value) noexcept
{
    try {
        JSON_TRY_GUARD;
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT,
             [this, name, value]() -> void {
                 if (name == String("process")) {
                     std::ignore = ConfigStorer::get_instance()->AddProcessValue(value);
                 }
             }},
            {ParserState::STATE_PREFIX,
             [this, name]() -> void {
                 if (name == String("minimumSupportedUcmMasterVersion")) {
                 }
                 if (name == String("maximumSupportedUcmMasterVersion")) {
                 }
             }},
            {ParserState::STATE_DRIVER_NOTIFICATION_OBJECT,
             [this, name, value]() -> void {
                 if (name == String("notificationState")) {
                     std::ignore = ConfigStorer::get_instance()->AddNotificationStateValue(value);
                 }
             }},
            {ParserState::STATE_UCM_PROCESSING_OBJECT,
             [this, name, value]() -> void {
                 if (name == String("ucm")) {
                     std::ignore = ConfigStorer::get_instance()->AddUcmValue(value);
                 }
             }},
            {ParserState::STATE_TRANSFER_OBJECT,
             [this, name, value]() -> void {
                 if (name == String("storing")) {
                     std::ignore = ConfigStorer::get_instance()->AddStoringValue(value);
                 }
             }},
            {ParserState::STATE_SOFTWARE_PACKAGE_OBJECT, [this, name, value]() -> void {
                 if (name == String("name")) {
                     std::ignore = ConfigStorer::get_instance()->AddSoftwarePackageNameValue(value);
                 }
             }}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << "JsonStorer: wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
    }
    catch (...) {
        return false;
    }
}
bool JsonStorer::AddBoolToObject(const char* name, const bool value) noexcept
{
    try {
        JSON_TRY_GUARD;
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT,
             [this, name, value]() -> void {
                 if (name == String("activationSwitch")) {
                     std::ignore = ConfigStorer::get_instance()->AddActivationSwitchValue(value);
                 }
             }},
            {ParserState::STATE_DRIVER_NOTIFICATION_OBJECT, [this, name, value]() -> void {
                 if (name == String("approvalRequired")) {
                     std::ignore = ConfigStorer::get_instance()->AddApprovalRequiredValue(value);
                 }
             }}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << "JsonStorer: wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
    }
    catch (...) {
        return false;
    }
}
bool JsonStorer::AddDoubleToObject(const char* name, const Double value) noexcept
{
    try {
        JSON_TRY_GUARD;
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_PREFIX,
             [this, name]() -> void {
                 if (name == String("estimatedDurationOfCampaign")) {
                 }
             }},
            {ParserState::STATE_SOFTWARE_PACKAGE_OBJECT, [this, name, value]() -> void {
                 if (name == String("size")) {
                     std::ignore = ConfigStorer::get_instance()->AddSoftwarePackageSizeValue(value);
                 }
             }}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << "JsonStorer: wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
    }
    catch (...) {
        return false;
    }
}

bool JsonStorer::AddInt32ToObject(const char* name, const int32_t value) noexcept
{
    try {
        JSON_TRY_GUARD;
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_SOFTWARE_PACKAGE_OBJECT, [this, name, value]() -> void {
                 if (name == String("size")) {
                     std::ignore = ConfigStorer::get_instance()->AddSoftwarePackageSizeValue(value);
                 }
             }}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << "JsonStorer: wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
    }
    catch (...) {
        return false;
    }
}

bool JsonStorer::CloseArrayAndLeaveSubnode() noexcept
{
    try {
        JSON_TRY_GUARD;
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_SAFETY_POLICY_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_UCM_PROCESSING_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_SOFTWARE_PACKAGE_STEP_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_UCM_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_DRIVER_NOTIFICATION_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_UCMM_FALLBACK_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_SOFTWARE_PACKAGE_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_TRANSFER_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_ROLLOUT_QUALIFICATION_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_ROLLOUT_QUALIFICATION_OBJECT, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_PREFIX, [this]() -> void {}}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << "JsonStorer: wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
    }
    catch (...) {
        return false;
    }
}

bool JsonStorer::CloseObjectAndLeaveSubnode() noexcept
{
    try {
        JSON_TRY_GUARD;
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_PREFIX, [this]() -> void { Log_Debug(m_paraRef.log) << "JsonStorer: PARSING FINISHED"; }}, // PRQA S 3722 # Lambda in map initialization, not nested
            {ParserState::STATE_DRIVER_NOTIFICATION_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_ROLLOUT_QUALIFICATION_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_UCM_PROCESSING_OBJECT,
             [this]() -> void {
                 std::ignore = pop_state();
                 ConfigStorer::get_instance()->PushBackUcmStepObj();
             }},
            {ParserState::STATE_SOFTWARE_PACKAGE_STEP_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            {ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT,
             [this]() -> void {
                 std::ignore = pop_state();
                 ConfigStorer::get_instance()->PushBackSoftwarePackageStepObj();
             }},
            {ParserState::STATE_DRIVER_NOTIFICATION_OBJECT,
             [this]() -> void {
                 std::ignore = pop_state();
                 ConfigStorer::get_instance()->PushBackDriverNotificationObj();
             }},
            {ParserState::STATE_TRANSFER_OBJECT,
             [this]() -> void {
                 std::ignore = pop_state();
                 ConfigStorer::get_instance()->PushBackSoftwarePackageStoringObj();
             }},
            {ParserState::STATE_ROLLOUT_QUALIFICATION_OBJECT,
             [this]() -> void {
                 std::ignore = pop_state();
                 ConfigStorer::get_instance()->PushBackVehicleRolloutStepObj();
             }},
            {ParserState::STATE_SOFTWARE_PACKAGE_OBJECT, [this]() -> void {
                 std::ignore = pop_state();
                 ConfigStorer::get_instance()->PushBackSoftwarePackageObj();
             }}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << "JsonStorer: wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
    }
    catch (...) {
        return false;
    }
}

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
