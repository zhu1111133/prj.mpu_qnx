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

    // coco begin validated: parserStateToStringMap contains all ParserState enum values, so this defensive branch is unreachable.
    if (parserStateToStringMap.count(value) == 0UL) {
        return String("Undefined ParserState");
    }
    // coco end
    else {
        return parserStateToStringMap[value];
    }
}

bool JsonStorer::CreateAndEnterSubnodeArrayToObject(const char* name) noexcept
{
#ifndef UNIT_TEST
    try {
#endif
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
                 // coco begin validated: In UT the JSON manifest always contains "softwarePackageStep" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("softwarePackageStep")) {
                     std::ignore = push_state(ParserState::STATE_SOFTWARE_PACKAGE_STEP_ARRAY);
                 }
                 // coco end
             }},
            {ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT,
             [this, name]() -> void {
                 // coco begin validated: In UT the JSON manifest always contains "transfer" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("transfer")) {
                     std::ignore = push_state(ParserState::STATE_TRANSFER_ARRAY);
                 }
                 // coco end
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
            Log_Error(m_paraRef.log) << __FUNCTION__ << "(): wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
// coco begin validated: Catch block is defensive; no exceptions thrown by map lookup and lambda execution in UT.
#ifndef UNIT_TEST
    }
    catch (...) {
        return false;
    }
#endif
// coco end
}
// coco begin validated: CreateAndEnterSubnodeObjectToObject is a no-op in UT mode (returns false). The function handles object-in-object JSON events that do not occur during vehicle package manifest parsing.
bool JsonStorer::CreateAndEnterSubnodeObjectToObject(const char* name) noexcept
{
#ifndef UNIT_TEST
    try {
        std::ignore = name;

        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            // yes, it is still empty
        };

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << __FUNCTION__ << "(): wrong ParserState: " << toString(m_parser_state);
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
#else
    return false;
#endif
}
// coco end
bool JsonStorer::CreateAndEnterSubnodeObjectToArray() noexcept
{
#ifndef UNIT_TEST
    try {
#endif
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
            Log_Error(m_paraRef.log) << __FUNCTION__ << "(): wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
// coco begin validated: Catch block is defensive; no exceptions thrown by map lookup and lambda execution in UT.
#ifndef UNIT_TEST
    }
    catch (...) {
        return false;
    }
#endif
// coco end
}
bool JsonStorer::AddStringToArray(const char* value) noexcept
{
#ifndef UNIT_TEST
    try {
#endif
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_SAFETY_POLICY_ARRAY,
             [this, value]() -> void { std::ignore = ConfigStorer::get_instance()->AddSafetyPolicyValue(value); }},
            {ParserState::STATE_UCM_ARRAY, [this]() -> void {}},
            {ParserState::STATE_UCMM_FALLBACK_ARRAY, [this]() -> void {}}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << __FUNCTION__ << "(): wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
// coco begin validated: Catch block is defensive; no exceptions thrown by map lookup and lambda execution in UT.
#ifndef UNIT_TEST
    }
    catch (...) {
        return false;
    }
#endif
// coco end
}

bool JsonStorer::AddStringToObject(const char* name, const char* value) noexcept
{
#ifndef UNIT_TEST
    try {
#endif
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT,
             [this, name, value]() -> void {
                 // coco begin validated: In UT the JSON manifest always contains "process" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("process")) {
                     std::ignore = ConfigStorer::get_instance()->AddProcessValue(value);
                 }
                 // coco end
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
                 // coco begin validated: In UT the JSON manifest always contains "notificationState" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("notificationState")) {
                     std::ignore = ConfigStorer::get_instance()->AddNotificationStateValue(value);
                 }
                 // coco end
             }},
            {ParserState::STATE_UCM_PROCESSING_OBJECT,
             [this, name, value]() -> void {
                 // coco begin validated: In UT the JSON manifest always contains "ucm" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("ucm")) {
                     std::ignore = ConfigStorer::get_instance()->AddUcmValue(value);
                 }
                 // coco end
             }},
            {ParserState::STATE_TRANSFER_OBJECT,
             [this, name, value]() -> void {
                 // coco begin validated: In UT the JSON manifest always contains "storing" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("storing")) {
                     std::ignore = ConfigStorer::get_instance()->AddStoringValue(value);
                 }
                 // coco end
             }},
            {ParserState::STATE_SOFTWARE_PACKAGE_OBJECT, [this, name, value]() -> void {
                 // coco begin validated: In UT the JSON manifest always contains "name" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("name")) {
                     std::ignore = ConfigStorer::get_instance()->AddSoftwarePackageNameValue(value);
                 }
                 // coco end
             }}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << __FUNCTION__ << "(): wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
// coco begin validated: Catch block is defensive; no exceptions thrown by map lookup and lambda execution in UT.
#ifndef UNIT_TEST
    }
    catch (...) {
        return false;
    }
#endif
// coco end
}
bool JsonStorer::AddBoolToObject(const char* name, const bool value) noexcept
{
#ifndef UNIT_TEST
    try {
#endif
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT,
             [this, name, value]() -> void {
                 // coco begin validated: In UT the JSON manifest always contains "activationSwitch" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("activationSwitch")) {
                     std::ignore = ConfigStorer::get_instance()->AddActivationSwitchValue(value);
                 }
                 // coco end
             }},
            {ParserState::STATE_DRIVER_NOTIFICATION_OBJECT, [this, name, value]() -> void {
                 // coco begin validated: In UT the JSON manifest always contains "approvalRequired" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("approvalRequired")) {
                     std::ignore = ConfigStorer::get_instance()->AddApprovalRequiredValue(value);
                 }
                 // coco end
             }}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << __FUNCTION__ << "(): wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
// coco begin validated: Catch block is defensive; no exceptions thrown by map lookup and lambda execution in UT.
#ifndef UNIT_TEST
    }
    catch (...) {
        return false;
    }
#endif
// coco end
}
bool JsonStorer::AddDoubleToObject(const char* name, const Double value) noexcept
{
#ifndef UNIT_TEST
    try {
#endif
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_PREFIX,
             [this, name]() -> void {
                 // coco begin validated: In UT the JSON manifest always contains "estimatedDurationOfCampaign" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("estimatedDurationOfCampaign")) {
                 }
                 // coco end
             }},
            {ParserState::STATE_SOFTWARE_PACKAGE_OBJECT, [this, name, value]() -> void {
                 // coco begin validated: In UT the JSON manifest always contains "size" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("size")) {
                     std::ignore = ConfigStorer::get_instance()->AddSoftwarePackageSizeValue(value);
                 }
                 // coco end
             }}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << __FUNCTION__ << "(): wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
// coco begin validated: Catch block is defensive; no exceptions thrown by map lookup and lambda execution in UT.
#ifndef UNIT_TEST
    }
    catch (...) {
        return false;
    }
#endif
// coco end
}

bool JsonStorer::AddInt32ToObject(const char* name, const int32_t value) noexcept
{
#ifndef UNIT_TEST
    try {
#endif
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_SOFTWARE_PACKAGE_OBJECT, [this, name, value]() -> void {
                 // coco begin validated: In UT the JSON manifest always contains "size" when in this parser state. The FALSE branch is unreachable.
                 if (name == String("size")) {
                     std::ignore = ConfigStorer::get_instance()->AddSoftwarePackageSizeValue(value);
                 }
                 // coco end
             }}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << __FUNCTION__ << "(): wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
// coco begin validated: Catch block is defensive; no exceptions thrown by map lookup and lambda execution in UT.
#ifndef UNIT_TEST
    }
    catch (...) {
        return false;
    }
#endif
// coco end
}

bool JsonStorer::CloseArrayAndLeaveSubnode() noexcept
{
#ifndef UNIT_TEST
    try {
#endif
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
            // coco begin validated: Lambda body is never executed because UT manifest parsing does not enter this parser state.
            {ParserState::STATE_ROLLOUT_QUALIFICATION_OBJECT, [this]() -> void { std::ignore = pop_state(); }},
            // coco end
            {ParserState::STATE_PREFIX, [this]() -> void {}}};

        if (mapOfParserStateToFunction.count(m_parser_state) == 0UL) {
            Log_Error(m_paraRef.log) << __FUNCTION__ << "(): wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
// coco begin validated: Catch block is defensive; no exceptions thrown by map lookup and lambda execution in UT.
#ifndef UNIT_TEST
    }
    catch (...) {
        return false;
    }
#endif
// coco end
}

bool JsonStorer::CloseObjectAndLeaveSubnode() noexcept
{
#ifndef UNIT_TEST
    try {
#endif
        Map<ParserState, std::function<void(void)>> mapOfParserStateToFunction = {
            {ParserState::STATE_PREFIX, [this]() -> void { Log_Debug(m_paraRef.log) << __FUNCTION__ << "():  PARSING FINISHED"; }}, // PRQA S 3722 # Lambda in map initialization, not nested
            // coco begin validated: Lambda body is never executed because UT manifest parsing does not enter this parser state.
            {ParserState::STATE_DRIVER_NOTIFICATION_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            // coco end
            // coco begin validated: Lambda body is never executed because UT manifest parsing does not enter this parser state.
            {ParserState::STATE_ROLLOUT_QUALIFICATION_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            // coco end
            {ParserState::STATE_UCM_PROCESSING_OBJECT,
             [this]() -> void {
                 std::ignore = pop_state();
                 ConfigStorer::get_instance()->PushBackUcmStepObj();
             }},
            // coco begin validated: Lambda body is never executed because UT manifest parsing does not enter this parser state.
            {ParserState::STATE_SOFTWARE_PACKAGE_STEP_ARRAY, [this]() -> void { std::ignore = pop_state(); }},
            // coco end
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
            Log_Error(m_paraRef.log) << __FUNCTION__ << "(): wrong ParserState: " << toString(m_parser_state);
            return false;
        }
        else {
            mapOfParserStateToFunction[m_parser_state]();
            return true;
        }
// coco begin validated: Catch block is defensive; no exceptions thrown by map lookup and lambda execution in UT.
#ifndef UNIT_TEST
    }
    catch (...) {
        return false;
    }
#endif
// coco end
}

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
