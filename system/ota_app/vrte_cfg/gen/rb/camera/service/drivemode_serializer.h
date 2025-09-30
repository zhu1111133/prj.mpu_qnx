

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/ 
/**
 * \\file  drivemode_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

#ifndef RB_CAMERA_SERVICE_DRIVEMODE_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_DRIVEMODE_SERIALIZER_HPP_INCLUDED

#include "rb/camera/service/drivemode_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/SerializeBasicTypes.hpp"
#include "serializer/DeserializeBasicTypes.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>

namespace rb {
namespace camera {
namespace service {
namespace drivemode_SD {




// It is not specified in SWS_CM what is the default value. It is assumed to be 4.
// Also, it is not specified what to do if the sizeOfUnionLengthField is 0

// In the SWS_CM it is mentioned that this value can be 0, 1, 2 or 4, but it is not 
// mentioned based on what transformation props setting
// There is also a desyncronization between SWS_CM and SOMEIP protocol. In the SOMEIP 
// protocol the type selector field can have the values 1, 2 or 4.
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is required when using a parameter of type Variant.", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
static constexpr uint8_t sizeUnionTypeField{1U};
static constexpr ::com::serializer::SerializerSettings someipSettings {
    ::com::serializer::ByteOrder::kBigEndian,
    4U,
    4U,
    4U,
    4U,
    0U,
    4U,
    false};

static constexpr ::com::serializer::SerializerSettings ipcSettings {
    ::com::serializer::ByteOrder::kOpaque,
    4U,
    0U,
    4U,
    4U,
    0U,
    4U,
    false};


class Serializer_EventNotifyDriveModeStatus : public ::com::serializer::ISerializer<DriveMode_u8>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_EventNotifyDriveModeStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<DriveMode_u8>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_EventNotifyDriveModeStatus : public ::com::serializer::IDeserializer<DriveMode_u8>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_EventNotifyDriveModeStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<DriveMode_u8>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_EventNotifyFailureRemind : public ::com::serializer::ISerializer<FailureRemind>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_EventNotifyFailureRemind(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<FailureRemind>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_EventNotifyFailureRemind : public ::com::serializer::IDeserializer<FailureRemind>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_EventNotifyFailureRemind(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<FailureRemind>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_EventNotifyPropulsionModeStatus : public ::com::serializer::ISerializer<PropulsionMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_EventNotifyPropulsionModeStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<PropulsionMode>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_EventNotifyPropulsionModeStatus : public ::com::serializer::IDeserializer<PropulsionMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_EventNotifyPropulsionModeStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<PropulsionMode>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_EventNotifySteeringModeStatus : public ::com::serializer::ISerializer<SteeringMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_EventNotifySteeringModeStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<SteeringMode>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_EventNotifySteeringModeStatus : public ::com::serializer::IDeserializer<SteeringMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_EventNotifySteeringModeStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<SteeringMode>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_EventNotifySuspensionDamping : public ::com::serializer::ISerializer<SuspensionDamping>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_EventNotifySuspensionDamping(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<SuspensionDamping>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_EventNotifySuspensionDamping : public ::com::serializer::IDeserializer<SuspensionDamping>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_EventNotifySuspensionDamping(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<SuspensionDamping>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_EventNotifySuspensionHeight : public ::com::serializer::ISerializer<SuspensionHeight>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_EventNotifySuspensionHeight(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<SuspensionHeight>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_EventNotifySuspensionHeight : public ::com::serializer::IDeserializer<SuspensionHeight>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_EventNotifySuspensionHeight(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<SuspensionHeight>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_EventNotifyESPMode : public ::com::serializer::ISerializer<ESPMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_EventNotifyESPMode(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<ESPMode>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_EventNotifyESPMode : public ::com::serializer::IDeserializer<ESPMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_EventNotifyESPMode(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<ESPMode>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_EventNotifyAirconditionMode : public ::com::serializer::ISerializer<AirconditionMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_EventNotifyAirconditionMode(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<AirconditionMode>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_EventNotifyAirconditionMode : public ::com::serializer::IDeserializer<AirconditionMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_EventNotifyAirconditionMode(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<AirconditionMode>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_EventNotifyBrakePedalFeelMode : public ::com::serializer::ISerializer<BrakePedalFeel>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_EventNotifyBrakePedalFeelMode(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<BrakePedalFeel>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_EventNotifyBrakePedalFeelMode : public ::com::serializer::IDeserializer<BrakePedalFeel>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_EventNotifyBrakePedalFeelMode(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<BrakePedalFeel>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_EventNotifySetBrakePedalFeelMode : public ::com::serializer::ISerializer<BrakePedalFeel>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_EventNotifySetBrakePedalFeelMode(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<BrakePedalFeel>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_EventNotifySetBrakePedalFeelMode : public ::com::serializer::IDeserializer<BrakePedalFeel>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_EventNotifySetBrakePedalFeelMode(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<BrakePedalFeel>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};


class Serializer_getDriveModetStatus_ret : public ::com::serializer::ISerializer<DriveMode_u8>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_getDriveModetStatus_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<DriveMode_u8>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_getDriveModetStatus_ret : public ::com::serializer::IDeserializer<DriveMode_u8>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_getDriveModetStatus_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<DriveMode_u8>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_getDriveModetStatus : public ::com::serializer::ISerializer<OutputgetDriveModetStatus> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_getDriveModetStatus_ret arg0s;

public:
    Serializer_Output_getDriveModetStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputgetDriveModetStatus>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputgetDriveModetStatus* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->ret));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputgetDriveModetStatus* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->ret));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->ret)))
        {
            return false;
        }
        // Rationale for the Coverity comment below (cpp14_m5_0_15_violation):
        // A potential fix for the pointer arithmetic issue could involve using STL arrays 
        // or vectors alongside their iterator methods. However, since these are not currently 
        // utilized in the code, there are no suitable workarounds for the existing C-style arrays.
        
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;

        return true;
    }
};

class Deserializer_Output_getDriveModetStatus : public ::com::serializer::IDeserializer<OutputgetDriveModetStatus>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_getDriveModetStatus_ret arg0d;

public:
    Deserializer_Output_getDriveModetStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputgetDriveModetStatus>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputgetDriveModetStatus* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->ret), subReadBytes))
        {
            return false;
        }
        readLength += subReadBytes;
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readLength;
        return true;
    }
};
class Serializer_getFailureRemind_ret : public ::com::serializer::ISerializer<FailureRemind>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_getFailureRemind_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<FailureRemind>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_getFailureRemind_ret : public ::com::serializer::IDeserializer<FailureRemind>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_getFailureRemind_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<FailureRemind>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_getFailureRemind : public ::com::serializer::ISerializer<OutputgetFailureRemind> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_getFailureRemind_ret arg0s;

public:
    Serializer_Output_getFailureRemind(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputgetFailureRemind>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputgetFailureRemind* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->ret));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputgetFailureRemind* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->ret));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->ret)))
        {
            return false;
        }
        // Rationale for the Coverity comment below (cpp14_m5_0_15_violation):
        // A potential fix for the pointer arithmetic issue could involve using STL arrays 
        // or vectors alongside their iterator methods. However, since these are not currently 
        // utilized in the code, there are no suitable workarounds for the existing C-style arrays.
        
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;

        return true;
    }
};

class Deserializer_Output_getFailureRemind : public ::com::serializer::IDeserializer<OutputgetFailureRemind>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_getFailureRemind_ret arg0d;

public:
    Deserializer_Output_getFailureRemind(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputgetFailureRemind>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputgetFailureRemind* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->ret), subReadBytes))
        {
            return false;
        }
        readLength += subReadBytes;
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readLength;
        return true;
    }
};
class Serializer_getPropulsionMode_ret : public ::com::serializer::ISerializer<PropulsionMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_getPropulsionMode_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<PropulsionMode>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_getPropulsionMode_ret : public ::com::serializer::IDeserializer<PropulsionMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_getPropulsionMode_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<PropulsionMode>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_getPropulsionMode : public ::com::serializer::ISerializer<OutputgetPropulsionMode> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_getPropulsionMode_ret arg0s;

public:
    Serializer_Output_getPropulsionMode(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputgetPropulsionMode>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputgetPropulsionMode* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->ret));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputgetPropulsionMode* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->ret));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->ret)))
        {
            return false;
        }
        // Rationale for the Coverity comment below (cpp14_m5_0_15_violation):
        // A potential fix for the pointer arithmetic issue could involve using STL arrays 
        // or vectors alongside their iterator methods. However, since these are not currently 
        // utilized in the code, there are no suitable workarounds for the existing C-style arrays.
        
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;

        return true;
    }
};

class Deserializer_Output_getPropulsionMode : public ::com::serializer::IDeserializer<OutputgetPropulsionMode>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_getPropulsionMode_ret arg0d;

public:
    Deserializer_Output_getPropulsionMode(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputgetPropulsionMode>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputgetPropulsionMode* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->ret), subReadBytes))
        {
            return false;
        }
        readLength += subReadBytes;
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readLength;
        return true;
    }
};
class Serializer_getSteeringModeMode_ret : public ::com::serializer::ISerializer<SteeringMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_getSteeringModeMode_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<SteeringMode>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_getSteeringModeMode_ret : public ::com::serializer::IDeserializer<SteeringMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_getSteeringModeMode_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<SteeringMode>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_getSteeringModeMode : public ::com::serializer::ISerializer<OutputgetSteeringModeMode> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_getSteeringModeMode_ret arg0s;

public:
    Serializer_Output_getSteeringModeMode(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputgetSteeringModeMode>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputgetSteeringModeMode* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->ret));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputgetSteeringModeMode* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->ret));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->ret)))
        {
            return false;
        }
        // Rationale for the Coverity comment below (cpp14_m5_0_15_violation):
        // A potential fix for the pointer arithmetic issue could involve using STL arrays 
        // or vectors alongside their iterator methods. However, since these are not currently 
        // utilized in the code, there are no suitable workarounds for the existing C-style arrays.
        
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;

        return true;
    }
};

class Deserializer_Output_getSteeringModeMode : public ::com::serializer::IDeserializer<OutputgetSteeringModeMode>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_getSteeringModeMode_ret arg0d;

public:
    Deserializer_Output_getSteeringModeMode(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputgetSteeringModeMode>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputgetSteeringModeMode* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->ret), subReadBytes))
        {
            return false;
        }
        readLength += subReadBytes;
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readLength;
        return true;
    }
};
class Serializer_getSuspensionDamping_ret : public ::com::serializer::ISerializer<SuspensionDamping>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_getSuspensionDamping_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<SuspensionDamping>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_getSuspensionDamping_ret : public ::com::serializer::IDeserializer<SuspensionDamping>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_getSuspensionDamping_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<SuspensionDamping>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_getSuspensionDamping : public ::com::serializer::ISerializer<OutputgetSuspensionDamping> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_getSuspensionDamping_ret arg0s;

public:
    Serializer_Output_getSuspensionDamping(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputgetSuspensionDamping>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputgetSuspensionDamping* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->ret));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputgetSuspensionDamping* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->ret));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->ret)))
        {
            return false;
        }
        // Rationale for the Coverity comment below (cpp14_m5_0_15_violation):
        // A potential fix for the pointer arithmetic issue could involve using STL arrays 
        // or vectors alongside their iterator methods. However, since these are not currently 
        // utilized in the code, there are no suitable workarounds for the existing C-style arrays.
        
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;

        return true;
    }
};

class Deserializer_Output_getSuspensionDamping : public ::com::serializer::IDeserializer<OutputgetSuspensionDamping>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_getSuspensionDamping_ret arg0d;

public:
    Deserializer_Output_getSuspensionDamping(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputgetSuspensionDamping>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputgetSuspensionDamping* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->ret), subReadBytes))
        {
            return false;
        }
        readLength += subReadBytes;
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readLength;
        return true;
    }
};
class Serializer_getSuspensionHeight_ret : public ::com::serializer::ISerializer<SuspensionHeight>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_getSuspensionHeight_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<SuspensionHeight>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_getSuspensionHeight_ret : public ::com::serializer::IDeserializer<SuspensionHeight>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_getSuspensionHeight_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<SuspensionHeight>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_getSuspensionHeight : public ::com::serializer::ISerializer<OutputgetSuspensionHeight> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_getSuspensionHeight_ret arg0s;

public:
    Serializer_Output_getSuspensionHeight(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputgetSuspensionHeight>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputgetSuspensionHeight* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->ret));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputgetSuspensionHeight* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->ret));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->ret)))
        {
            return false;
        }
        // Rationale for the Coverity comment below (cpp14_m5_0_15_violation):
        // A potential fix for the pointer arithmetic issue could involve using STL arrays 
        // or vectors alongside their iterator methods. However, since these are not currently 
        // utilized in the code, there are no suitable workarounds for the existing C-style arrays.
        
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;

        return true;
    }
};

class Deserializer_Output_getSuspensionHeight : public ::com::serializer::IDeserializer<OutputgetSuspensionHeight>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_getSuspensionHeight_ret arg0d;

public:
    Deserializer_Output_getSuspensionHeight(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputgetSuspensionHeight>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputgetSuspensionHeight* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->ret), subReadBytes))
        {
            return false;
        }
        readLength += subReadBytes;
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readLength;
        return true;
    }
};
class Serializer_getESPMode_ret : public ::com::serializer::ISerializer<ESPMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_getESPMode_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<ESPMode>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_getESPMode_ret : public ::com::serializer::IDeserializer<ESPMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_getESPMode_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<ESPMode>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_getESPMode : public ::com::serializer::ISerializer<OutputgetESPMode> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_getESPMode_ret arg0s;

public:
    Serializer_Output_getESPMode(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputgetESPMode>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputgetESPMode* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->ret));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputgetESPMode* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->ret));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->ret)))
        {
            return false;
        }
        // Rationale for the Coverity comment below (cpp14_m5_0_15_violation):
        // A potential fix for the pointer arithmetic issue could involve using STL arrays 
        // or vectors alongside their iterator methods. However, since these are not currently 
        // utilized in the code, there are no suitable workarounds for the existing C-style arrays.
        
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;

        return true;
    }
};

class Deserializer_Output_getESPMode : public ::com::serializer::IDeserializer<OutputgetESPMode>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_getESPMode_ret arg0d;

public:
    Deserializer_Output_getESPMode(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputgetESPMode>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputgetESPMode* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->ret), subReadBytes))
        {
            return false;
        }
        readLength += subReadBytes;
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readLength;
        return true;
    }
};
class Serializer_getAirconditionMode_ret : public ::com::serializer::ISerializer<AirconditionMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_getAirconditionMode_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<AirconditionMode>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_getAirconditionMode_ret : public ::com::serializer::IDeserializer<AirconditionMode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_getAirconditionMode_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<AirconditionMode>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_getAirconditionMode : public ::com::serializer::ISerializer<OutputgetAirconditionMode> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_getAirconditionMode_ret arg0s;

public:
    Serializer_Output_getAirconditionMode(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputgetAirconditionMode>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputgetAirconditionMode* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->ret));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputgetAirconditionMode* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->ret));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->ret)))
        {
            return false;
        }
        // Rationale for the Coverity comment below (cpp14_m5_0_15_violation):
        // A potential fix for the pointer arithmetic issue could involve using STL arrays 
        // or vectors alongside their iterator methods. However, since these are not currently 
        // utilized in the code, there are no suitable workarounds for the existing C-style arrays.
        
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;

        return true;
    }
};

class Deserializer_Output_getAirconditionMode : public ::com::serializer::IDeserializer<OutputgetAirconditionMode>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_getAirconditionMode_ret arg0d;

public:
    Deserializer_Output_getAirconditionMode(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputgetAirconditionMode>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputgetAirconditionMode* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->ret), subReadBytes))
        {
            return false;
        }
        readLength += subReadBytes;
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readLength;
        return true;
    }
};
class Serializer_getBrakePedalFeelMode_ret : public ::com::serializer::ISerializer<BrakePedalFeel>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_getBrakePedalFeelMode_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<BrakePedalFeel>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint8_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint8_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_getBrakePedalFeelMode_ret : public ::com::serializer::IDeserializer<BrakePedalFeel>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_getBrakePedalFeelMode_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<BrakePedalFeel>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_getBrakePedalFeelMode : public ::com::serializer::ISerializer<OutputgetBrakePedalFeelMode> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_getBrakePedalFeelMode_ret arg0s;

public:
    Serializer_Output_getBrakePedalFeelMode(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputgetBrakePedalFeelMode>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputgetBrakePedalFeelMode* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->ret));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputgetBrakePedalFeelMode* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->ret));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->ret)))
        {
            return false;
        }
        // Rationale for the Coverity comment below (cpp14_m5_0_15_violation):
        // A potential fix for the pointer arithmetic issue could involve using STL arrays 
        // or vectors alongside their iterator methods. However, since these are not currently 
        // utilized in the code, there are no suitable workarounds for the existing C-style arrays.
        
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;

        return true;
    }
};

class Deserializer_Output_getBrakePedalFeelMode : public ::com::serializer::IDeserializer<OutputgetBrakePedalFeelMode>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_getBrakePedalFeelMode_ret arg0d;

public:
    Deserializer_Output_getBrakePedalFeelMode(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputgetBrakePedalFeelMode>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputgetBrakePedalFeelMode* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->ret), subReadBytes))
        {
            return false;
        }
        readLength += subReadBytes;
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readLength;
        return true;
    }
};


} // namespace drivemode_SD
} // namespace service
} // namespace camera
} // namespace rb

#endif // RB_CAMERA_SERVICE_DRIVEMODE_SERIALIZER_HPP_INCLUDED

