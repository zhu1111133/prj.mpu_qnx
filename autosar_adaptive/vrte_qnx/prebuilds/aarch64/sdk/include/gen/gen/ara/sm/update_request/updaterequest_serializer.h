

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/ 
/**
 * \\file  updaterequest_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

#ifndef ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_SERIALIZER_HPP_INCLUDED
#define ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_SERIALIZER_HPP_INCLUDED

#include "ara/sm/update_request/updaterequest_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/SerializeBasicTypes.hpp"
#include "serializer/DeserializeBasicTypes.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>

namespace ara {
namespace sm {
namespace update_request {
namespace updaterequest_SD {
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Variable used for possible creation of interface components.", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Variable used for possible creation of interface components.
static constexpr uint8_t sizeUnionTypeField{1U};
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Variable used for possible creation of interface components.", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Variable used for possible creation of interface components.
static constexpr ::com::serializer::SerializerSettings someipSettings {
    ::com::serializer::ByteOrder::kBigEndian,
    4U,
    4U,
    4U,
    4U,
    0U,
    4U,
    false};

// Note: For TLV-enabled IPC deployments where struct data types are used, the value of the size of the struct length
// field will be overwritten to 4 bytes. This is done to include a length field for handling optional members,
// simplifying the implementation by using a 4-byte length field for all TLV-structs. Even though the value is set to 0
// here, it will be modified during runtime if the conditions for TLV serialization are met.
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Variable used for possible creation of interface components.", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Variable used for possible creation of interface components.
static constexpr ::com::serializer::SerializerSettings ipcSettings {
    ::com::serializer::ByteOrder::kOpaque,
    4U,
    0U,
    4U,
    4U,
    0U,
    4U,
    false};


class Serializer_ResetMachine_stmerror : public ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Serializer_ResetMachine_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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

class Deserializer_ResetMachine_stmerror : public ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Deserializer_ResetMachine_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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
class Serializer_Output_ResetMachine : public ::com::serializer::ISerializer<OutputResetMachine> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Serializer_ResetMachine_stmerror arg0s;

public:
    Serializer_Output_ResetMachine(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<OutputResetMachine>(), settings_(settings), deploymentType_(deploymentType), arg0s(settings, deploymentType)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputResetMachine* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->stmerror));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputResetMachine* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->stmerror));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->stmerror)))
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

class Deserializer_Output_ResetMachine : public ::com::serializer::IDeserializer<OutputResetMachine>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Deserializer_ResetMachine_stmerror arg0d;

public:
    Deserializer_Output_ResetMachine(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<OutputResetMachine>(), settings_(settings), deploymentType_(deploymentType), arg0d(settings, deploymentType)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputResetMachine* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->stmerror), subReadBytes))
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
class Serializer_StopUpdateSession_stmerror : public ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Serializer_StopUpdateSession_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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

class Deserializer_StopUpdateSession_stmerror : public ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Deserializer_StopUpdateSession_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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
class Serializer_Output_StopUpdateSession : public ::com::serializer::ISerializer<OutputStopUpdateSession> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Serializer_StopUpdateSession_stmerror arg0s;

public:
    Serializer_Output_StopUpdateSession(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<OutputStopUpdateSession>(), settings_(settings), deploymentType_(deploymentType), arg0s(settings, deploymentType)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputStopUpdateSession* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->stmerror));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputStopUpdateSession* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->stmerror));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->stmerror)))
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

class Deserializer_Output_StopUpdateSession : public ::com::serializer::IDeserializer<OutputStopUpdateSession>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Deserializer_StopUpdateSession_stmerror arg0d;

public:
    Deserializer_Output_StopUpdateSession(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<OutputStopUpdateSession>(), settings_(settings), deploymentType_(deploymentType), arg0d(settings, deploymentType)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputStopUpdateSession* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->stmerror), subReadBytes))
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
class Serializer_RequestUpdateSession_stmerror : public ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Serializer_RequestUpdateSession_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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

class Deserializer_RequestUpdateSession_stmerror : public ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Deserializer_RequestUpdateSession_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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
class Serializer_Output_RequestUpdateSession : public ::com::serializer::ISerializer<OutputRequestUpdateSession> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Serializer_RequestUpdateSession_stmerror arg0s;

public:
    Serializer_Output_RequestUpdateSession(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<OutputRequestUpdateSession>(), settings_(settings), deploymentType_(deploymentType), arg0s(settings, deploymentType)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputRequestUpdateSession* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->stmerror));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputRequestUpdateSession* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->stmerror));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->stmerror)))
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

class Deserializer_Output_RequestUpdateSession : public ::com::serializer::IDeserializer<OutputRequestUpdateSession>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Deserializer_RequestUpdateSession_stmerror arg0d;

public:
    Deserializer_Output_RequestUpdateSession(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<OutputRequestUpdateSession>(), settings_(settings), deploymentType_(deploymentType), arg0d(settings, deploymentType)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputRequestUpdateSession* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->stmerror), subReadBytes))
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
class Serializer_PrepareUpdate_FunctionGroupList : public ::com::serializer::ISerializer<ara::sm::FunctionGroupList>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Serializer_PrepareUpdate_FunctionGroupList(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<ara::sm::FunctionGroupList>(), settings_(settings), deploymentType_(deploymentType)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<ara::core::String>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeVectorLengthField;

        for (uint32_t i = 0U; i < objectp->size(); i++)
        {

            // rational for the rulechecker comment below (cpp14_m5_0_15_violation): the potential fix for
            // the pointer arithmetic would have been consisted of using, as an alternative, the STL arrays
            // or vectors with their iterators methods. But, as they are not currently used, there is no
            // possible workaround for the classic C-style arrays.
            
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is arithmetic happens here in order to facilitate the usage of std::copy, which manages the source and the destination memory areas.
            length += ::com::serializer::computeSerializedSize((objectp->data())[i], settings_, lengthFieldSize, hasTlvTag);
        }

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<ara::core::String>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<ara::core::String>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<ara::core::String>* objectp, const bool hasTlvTag)
    {
        uint32_t total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeVectorLengthField;
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint8_t lengthFieldSize{0U};

        for (uint32_t i = 0U; i < objectp->size(); i++)
        {
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = ::com::serializer::computeSerializedSize((objectp->data())[i], settings_, lengthFieldSize, hasTlvTag);
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (total_written + length > maxsize)
            {
                return false;
            }
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::serialize((objectp->data())[i], &targetbuffer[total_written], length, settings_, hasTlvTag))
            {
                return false;
            }
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            total_written += length;
        }

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeVectorLengthField)
        {
            lengthFieldSize = settings_.sizeVectorLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<ara::core::String>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<ara::core::String>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_PrepareUpdate_FunctionGroupList : public ::com::serializer::IDeserializer<ara::sm::FunctionGroupList>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Deserializer_PrepareUpdate_FunctionGroupList(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<ara::sm::FunctionGroupList>(), settings_(settings), deploymentType_(deploymentType)
    {
    }


private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<ara::core::String>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t vectorlength{0U};

        if (settings_.sizeVectorLengthField > length)
        {
            return false;
        }

        ::com::serializer::readLengthField(settings_.sizeVectorLengthField, vectorlength, &receivebuffer, settings_.byteOrder);
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        length -= settings_.sizeVectorLengthField;

        if (vectorlength > length)
        {
            return false;
        }

        uint32_t totalReadFromVector{0U};
        objectp->clear();

        while (totalReadFromVector < vectorlength)
        {
            ara::core::String tempObj;
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::deserialize(tempObj, &receivebuffer[totalReadFromVector], vectorlength - totalReadFromVector, settings_, subreadbytes))
            {
                return false;
            }
            objectp->push_back(std::move(tempObj));
            totalReadFromVector += subreadbytes;
        }
        readbytes = vectorlength + settings_.sizeVectorLengthField;
        return true;
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<ara::core::String>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<ara::core::String>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};
class Serializer_PrepareUpdate_stmerror : public ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Serializer_PrepareUpdate_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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

class Deserializer_PrepareUpdate_stmerror : public ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Deserializer_PrepareUpdate_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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
class Serializer_Output_PrepareUpdate : public ::com::serializer::ISerializer<OutputPrepareUpdate> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Serializer_PrepareUpdate_stmerror arg0s;

public:
    Serializer_Output_PrepareUpdate(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<OutputPrepareUpdate>(), settings_(settings), deploymentType_(deploymentType), arg0s(settings, deploymentType)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputPrepareUpdate* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->stmerror));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputPrepareUpdate* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->stmerror));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->stmerror)))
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

class Deserializer_Output_PrepareUpdate : public ::com::serializer::IDeserializer<OutputPrepareUpdate>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Deserializer_PrepareUpdate_stmerror arg0d;

public:
    Deserializer_Output_PrepareUpdate(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<OutputPrepareUpdate>(), settings_(settings), deploymentType_(deploymentType), arg0d(settings, deploymentType)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputPrepareUpdate* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->stmerror), subReadBytes))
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
class Serializer_VerifyUpdate_FunctionGroupList : public ::com::serializer::ISerializer<ara::sm::FunctionGroupList>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Serializer_VerifyUpdate_FunctionGroupList(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<ara::sm::FunctionGroupList>(), settings_(settings), deploymentType_(deploymentType)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<ara::core::String>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeVectorLengthField;

        for (uint32_t i = 0U; i < objectp->size(); i++)
        {

            // rational for the rulechecker comment below (cpp14_m5_0_15_violation): the potential fix for
            // the pointer arithmetic would have been consisted of using, as an alternative, the STL arrays
            // or vectors with their iterators methods. But, as they are not currently used, there is no
            // possible workaround for the classic C-style arrays.
            
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is arithmetic happens here in order to facilitate the usage of std::copy, which manages the source and the destination memory areas.
            length += ::com::serializer::computeSerializedSize((objectp->data())[i], settings_, lengthFieldSize, hasTlvTag);
        }

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<ara::core::String>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<ara::core::String>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<ara::core::String>* objectp, const bool hasTlvTag)
    {
        uint32_t total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeVectorLengthField;
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint8_t lengthFieldSize{0U};

        for (uint32_t i = 0U; i < objectp->size(); i++)
        {
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = ::com::serializer::computeSerializedSize((objectp->data())[i], settings_, lengthFieldSize, hasTlvTag);
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (total_written + length > maxsize)
            {
                return false;
            }
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::serialize((objectp->data())[i], &targetbuffer[total_written], length, settings_, hasTlvTag))
            {
                return false;
            }
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            total_written += length;
        }

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeVectorLengthField)
        {
            lengthFieldSize = settings_.sizeVectorLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<ara::core::String>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<ara::core::String>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_VerifyUpdate_FunctionGroupList : public ::com::serializer::IDeserializer<ara::sm::FunctionGroupList>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Deserializer_VerifyUpdate_FunctionGroupList(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<ara::sm::FunctionGroupList>(), settings_(settings), deploymentType_(deploymentType)
    {
    }


private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<ara::core::String>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t vectorlength{0U};

        if (settings_.sizeVectorLengthField > length)
        {
            return false;
        }

        ::com::serializer::readLengthField(settings_.sizeVectorLengthField, vectorlength, &receivebuffer, settings_.byteOrder);
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        length -= settings_.sizeVectorLengthField;

        if (vectorlength > length)
        {
            return false;
        }

        uint32_t totalReadFromVector{0U};
        objectp->clear();

        while (totalReadFromVector < vectorlength)
        {
            ara::core::String tempObj;
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::deserialize(tempObj, &receivebuffer[totalReadFromVector], vectorlength - totalReadFromVector, settings_, subreadbytes))
            {
                return false;
            }
            objectp->push_back(std::move(tempObj));
            totalReadFromVector += subreadbytes;
        }
        readbytes = vectorlength + settings_.sizeVectorLengthField;
        return true;
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<ara::core::String>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<ara::core::String>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};
class Serializer_VerifyUpdate_stmerror : public ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Serializer_VerifyUpdate_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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

class Deserializer_VerifyUpdate_stmerror : public ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Deserializer_VerifyUpdate_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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
class Serializer_Output_VerifyUpdate : public ::com::serializer::ISerializer<OutputVerifyUpdate> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Serializer_VerifyUpdate_stmerror arg0s;

public:
    Serializer_Output_VerifyUpdate(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<OutputVerifyUpdate>(), settings_(settings), deploymentType_(deploymentType), arg0s(settings, deploymentType)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputVerifyUpdate* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->stmerror));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputVerifyUpdate* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->stmerror));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->stmerror)))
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

class Deserializer_Output_VerifyUpdate : public ::com::serializer::IDeserializer<OutputVerifyUpdate>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Deserializer_VerifyUpdate_stmerror arg0d;

public:
    Deserializer_Output_VerifyUpdate(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<OutputVerifyUpdate>(), settings_(settings), deploymentType_(deploymentType), arg0d(settings, deploymentType)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputVerifyUpdate* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->stmerror), subReadBytes))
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
class Serializer_PrepareRollback_FunctionGroupList : public ::com::serializer::ISerializer<ara::sm::FunctionGroupList>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Serializer_PrepareRollback_FunctionGroupList(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<ara::sm::FunctionGroupList>(), settings_(settings), deploymentType_(deploymentType)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<ara::core::String>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeVectorLengthField;

        for (uint32_t i = 0U; i < objectp->size(); i++)
        {

            // rational for the rulechecker comment below (cpp14_m5_0_15_violation): the potential fix for
            // the pointer arithmetic would have been consisted of using, as an alternative, the STL arrays
            // or vectors with their iterators methods. But, as they are not currently used, there is no
            // possible workaround for the classic C-style arrays.
            
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is arithmetic happens here in order to facilitate the usage of std::copy, which manages the source and the destination memory areas.
            length += ::com::serializer::computeSerializedSize((objectp->data())[i], settings_, lengthFieldSize, hasTlvTag);
        }

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<ara::core::String>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<ara::core::String>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<ara::core::String>* objectp, const bool hasTlvTag)
    {
        uint32_t total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeVectorLengthField;
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint8_t lengthFieldSize{0U};

        for (uint32_t i = 0U; i < objectp->size(); i++)
        {
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = ::com::serializer::computeSerializedSize((objectp->data())[i], settings_, lengthFieldSize, hasTlvTag);
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (total_written + length > maxsize)
            {
                return false;
            }
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::serialize((objectp->data())[i], &targetbuffer[total_written], length, settings_, hasTlvTag))
            {
                return false;
            }
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            total_written += length;
        }

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeVectorLengthField)
        {
            lengthFieldSize = settings_.sizeVectorLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<ara::core::String>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<ara::core::String>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_PrepareRollback_FunctionGroupList : public ::com::serializer::IDeserializer<ara::sm::FunctionGroupList>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Deserializer_PrepareRollback_FunctionGroupList(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<ara::sm::FunctionGroupList>(), settings_(settings), deploymentType_(deploymentType)
    {
    }


private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<ara::core::String>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t vectorlength{0U};

        if (settings_.sizeVectorLengthField > length)
        {
            return false;
        }

        ::com::serializer::readLengthField(settings_.sizeVectorLengthField, vectorlength, &receivebuffer, settings_.byteOrder);
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        length -= settings_.sizeVectorLengthField;

        if (vectorlength > length)
        {
            return false;
        }

        uint32_t totalReadFromVector{0U};
        objectp->clear();

        while (totalReadFromVector < vectorlength)
        {
            ara::core::String tempObj;
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::deserialize(tempObj, &receivebuffer[totalReadFromVector], vectorlength - totalReadFromVector, settings_, subreadbytes))
            {
                return false;
            }
            objectp->push_back(std::move(tempObj));
            totalReadFromVector += subreadbytes;
        }
        readbytes = vectorlength + settings_.sizeVectorLengthField;
        return true;
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<ara::core::String>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<ara::core::String>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};
class Serializer_PrepareRollback_stmerror : public ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Serializer_PrepareRollback_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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

class Deserializer_PrepareRollback_stmerror : public ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Deserializer_PrepareRollback_stmerror(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<ara::sm::stmStateManagementErrorType>(), settings_(settings), deploymentType_(deploymentType)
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
class Serializer_Output_PrepareRollback : public ::com::serializer::ISerializer<OutputPrepareRollback> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Serializer_PrepareRollback_stmerror arg0s;

public:
    Serializer_Output_PrepareRollback(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<OutputPrepareRollback>(), settings_(settings), deploymentType_(deploymentType), arg0s(settings, deploymentType)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputPrepareRollback* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->stmerror));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputPrepareRollback* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->stmerror));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->stmerror)))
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

class Deserializer_Output_PrepareRollback : public ::com::serializer::IDeserializer<OutputPrepareRollback>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
    Deserializer_PrepareRollback_stmerror arg0d;

public:
    Deserializer_Output_PrepareRollback(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<OutputPrepareRollback>(), settings_(settings), deploymentType_(deploymentType), arg0d(settings, deploymentType)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputPrepareRollback* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->stmerror), subReadBytes))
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


} // namespace updaterequest_SD
} // namespace update_request
} // namespace sm
} // namespace ara

#endif // ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_SERIALIZER_HPP_INCLUDED
