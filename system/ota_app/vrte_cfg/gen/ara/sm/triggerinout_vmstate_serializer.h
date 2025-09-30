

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
 * \\file  triggerinout_vmstate_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

#ifndef ARA_SM_TRIGGERINOUT_VMSTATE_SERIALIZER_HPP_INCLUDED
#define ARA_SM_TRIGGERINOUT_VMSTATE_SERIALIZER_HPP_INCLUDED

#include "ara/sm/triggerinout_vmstate_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/SerializeBasicTypes.hpp"
#include "serializer/DeserializeBasicTypes.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>

namespace ara {
namespace sm {
namespace triggerinout_vmstate_SD {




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


class Serializer_Ev_NotifyVMStates : public ::com::serializer::ISerializer<ara::sm::VMServerNotifyData>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_Ev_NotifyVMStates(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<ara::sm::VMServerNotifyData>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const ara::sm::VMServerNotifyData* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->notify_vm_state, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const ara::sm::VMServerNotifyData* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const ara::sm::VMServerNotifyData* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::sm::VMServerNotifyData* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint32_t total_written{0U};
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};

        // Ensure that the buffer has enough space for the struct size that we want to prepend at the end
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeStructLengthField;

        // serialize TYPE_REFERENCE of type VMStateType
        length = ::com::serializer::computeSerializedSize(objectp->notify_vm_state, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->notify_vm_state, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is managed by std::memmove in this case. No workaround when using C-style pointers.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeStructLengthField)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

public:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::sm::VMServerNotifyData* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::sm::VMServerNotifyData* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_Ev_NotifyVMStates : public ::com::serializer::IDeserializer<ara::sm::VMServerNotifyData>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_Ev_NotifyVMStates(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<ara::sm::VMServerNotifyData>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::sm::VMServerNotifyData* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t structLength{0U};

        if (0U == lengthFieldSize)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
        }

        if (lengthFieldSize > length)
        {
            return false;
        }
        // coverity[autosar_cpp14_m0_1_9_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        // coverity[autosar_cpp14_m0_1_2_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        if (0U != lengthFieldSize)
        {
            ::com::serializer::readLengthField(lengthFieldSize, structLength, &receivebuffer, settings_.byteOrder);
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] The variable is used.
            length -= lengthFieldSize;
        }
        
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->notify_vm_state, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        if (0U != lengthFieldSize)
        {
            /* If there is any additional data at the end of the struct that the receiver does not recognize,
             * the data will be discarded and the deserialize function will return true (SWS_CM_10219).
             * If there is not enough data to deserialize, the deserialize function will return false. */
            if (readLength > structLength)
            {
                return false;
            }
            readbytes = structLength + lengthFieldSize;
        }
        else
        {
            // coverity[autosar_cpp14_m0_1_9_violation] If the length of the field or struct field is 0, this code block will be reached.
            // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
            readbytes = readLength;
        }

        return true;
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::sm::VMServerNotifyData* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::sm::VMServerNotifyData* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};


class Serializer_registVMClient_regist_client_name : public ::com::serializer::ISerializer<string>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_registVMClient_regist_client_name(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<string>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const string* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const string* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const string* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const string* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const string* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const string* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_registVMClient_regist_client_name : public ::com::serializer::IDeserializer<string>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_registVMClient_regist_client_name(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<string>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, string* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, string* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_registVMClient_reserved : public ::com::serializer::ISerializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_registVMClient_reserved(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<uint8_t>(), settings_(settings)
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

class Deserializer_registVMClient_reserved : public ::com::serializer::IDeserializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_registVMClient_reserved(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<uint8_t>(), settings_(settings)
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

class Serializer_reportVMClientState_report_client_name : public ::com::serializer::ISerializer<string>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_reportVMClientState_report_client_name(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<string>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const string* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const string* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const string* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const string* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const string* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const string* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_reportVMClientState_report_client_name : public ::com::serializer::IDeserializer<string>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_reportVMClientState_report_client_name(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<string>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, string* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, string* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_reportVMClientState_report_type : public ::com::serializer::ISerializer<ara::sm::VMClientReportType>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_reportVMClientState_report_type(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<ara::sm::VMClientReportType>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::sm::VMClientReportType* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::sm::VMClientReportType* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const ara::sm::VMClientReportType* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::sm::VMClientReportType* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::sm::VMClientReportType* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::sm::VMClientReportType* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_reportVMClientState_report_type : public ::com::serializer::IDeserializer<ara::sm::VMClientReportType>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_reportVMClientState_report_type(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<ara::sm::VMClientReportType>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::sm::VMClientReportType* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::sm::VMClientReportType* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_getVMState_cur_vm_state : public ::com::serializer::ISerializer<ara::sm::VMStateType>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_getVMState_cur_vm_state(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<ara::sm::VMStateType>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::sm::VMStateType* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::sm::VMStateType* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const ara::sm::VMStateType* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::sm::VMStateType* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::sm::VMStateType* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::sm::VMStateType* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_getVMState_cur_vm_state : public ::com::serializer::IDeserializer<ara::sm::VMStateType>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_getVMState_cur_vm_state(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<ara::sm::VMStateType>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::sm::VMStateType* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::sm::VMStateType* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_getVMState : public ::com::serializer::ISerializer<OutputgetVMState> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_getVMState_cur_vm_state arg0s;

public:
    Serializer_Output_getVMState(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputgetVMState>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputgetVMState* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->cur_vm_state));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputgetVMState* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->cur_vm_state));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->cur_vm_state)))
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

class Deserializer_Output_getVMState : public ::com::serializer::IDeserializer<OutputgetVMState>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_getVMState_cur_vm_state arg0d;

public:
    Deserializer_Output_getVMState(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputgetVMState>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputgetVMState* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->cur_vm_state), subReadBytes))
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


} // namespace triggerinout_vmstate_SD
} // namespace sm
} // namespace ara

#endif // ARA_SM_TRIGGERINOUT_VMSTATE_SERIALIZER_HPP_INCLUDED

