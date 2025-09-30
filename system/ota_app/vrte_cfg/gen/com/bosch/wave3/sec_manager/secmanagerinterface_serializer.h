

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
 * \\file  secmanagerinterface_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

#ifndef COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_SERIALIZER_HPP_INCLUDED
#define COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_SERIALIZER_HPP_INCLUDED

#include "com/bosch/wave3/sec_manager/secmanagerinterface_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/SerializeBasicTypes.hpp"
#include "serializer/DeserializeBasicTypes.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>

namespace com {
namespace bosch {
namespace wave3 {
namespace sec_manager {
namespace secmanagerinterface_SD {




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



class Serializer_InjectKey_key_id : public ::com::serializer::ISerializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_InjectKey_key_id(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<uint8_t>(), settings_(settings)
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

class Deserializer_InjectKey_key_id : public ::com::serializer::IDeserializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_InjectKey_key_id(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<uint8_t>(), settings_(settings)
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

class Serializer_InjectKey_key_payload : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_InjectKey_key_payload(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_InjectKey_key_payload : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_InjectKey_key_payload(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_InjectKey_inject_result : public ::com::serializer::ISerializer<KeyInjectionResult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_InjectKey_inject_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<KeyInjectionResult>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const KeyInjectionResult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_id, settings_); // VALUE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->inject_status, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const KeyInjectionResult* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const KeyInjectionResult* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyInjectionResult* objectp, const bool hasTlvTag)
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

        // serialize VALUE of type uint8_t
        length = ::com::serializer::computeSerializedSize(objectp->key_id, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_id, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type KeyInjectionReturnCode
        length = ::com::serializer::computeSerializedSize(objectp->inject_status, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->inject_status, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyInjectionResult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const KeyInjectionResult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_InjectKey_inject_result : public ::com::serializer::IDeserializer<KeyInjectionResult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_InjectKey_inject_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<KeyInjectionResult>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyInjectionResult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->key_id, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->inject_status, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyInjectionResult* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, KeyInjectionResult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_InjectKey : public ::com::serializer::ISerializer<OutputInjectKey> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_InjectKey_inject_result arg0s;

public:
    Serializer_Output_InjectKey(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputInjectKey>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputInjectKey* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->inject_result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputInjectKey* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->inject_result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->inject_result)))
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

class Deserializer_Output_InjectKey : public ::com::serializer::IDeserializer<OutputInjectKey>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_InjectKey_inject_result arg0d;

public:
    Deserializer_Output_InjectKey(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputInjectKey>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputInjectKey* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->inject_result), subReadBytes))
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
class Serializer_GetKeyInjectResult_key_id : public ::com::serializer::ISerializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetKeyInjectResult_key_id(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<uint8_t>(), settings_(settings)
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

class Deserializer_GetKeyInjectResult_key_id : public ::com::serializer::IDeserializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetKeyInjectResult_key_id(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<uint8_t>(), settings_(settings)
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

class Serializer_GetKeyInjectResult_storage_location : public ::com::serializer::ISerializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetKeyInjectResult_storage_location(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<uint8_t>(), settings_(settings)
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

class Deserializer_GetKeyInjectResult_storage_location : public ::com::serializer::IDeserializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetKeyInjectResult_storage_location(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<uint8_t>(), settings_(settings)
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

class Serializer_GetKeyInjectResult_inject_result : public ::com::serializer::ISerializer<KeyInjectionResult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetKeyInjectResult_inject_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<KeyInjectionResult>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const KeyInjectionResult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_id, settings_); // VALUE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->inject_status, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const KeyInjectionResult* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const KeyInjectionResult* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyInjectionResult* objectp, const bool hasTlvTag)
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

        // serialize VALUE of type uint8_t
        length = ::com::serializer::computeSerializedSize(objectp->key_id, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_id, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type KeyInjectionReturnCode
        length = ::com::serializer::computeSerializedSize(objectp->inject_status, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->inject_status, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyInjectionResult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const KeyInjectionResult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetKeyInjectResult_inject_result : public ::com::serializer::IDeserializer<KeyInjectionResult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetKeyInjectResult_inject_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<KeyInjectionResult>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyInjectionResult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->key_id, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->inject_status, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyInjectionResult* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, KeyInjectionResult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetKeyInjectResult : public ::com::serializer::ISerializer<OutputGetKeyInjectResult> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetKeyInjectResult_inject_result arg0s;

public:
    Serializer_Output_GetKeyInjectResult(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetKeyInjectResult>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetKeyInjectResult* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->inject_result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetKeyInjectResult* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->inject_result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->inject_result)))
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

class Deserializer_Output_GetKeyInjectResult : public ::com::serializer::IDeserializer<OutputGetKeyInjectResult>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetKeyInjectResult_inject_result arg0d;

public:
    Deserializer_Output_GetKeyInjectResult(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetKeyInjectResult>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetKeyInjectResult* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->inject_result), subReadBytes))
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
class Serializer_GetALLKeyInjectResult_keylist : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetALLKeyInjectResult_keylist(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetALLKeyInjectResult_keylist : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetALLKeyInjectResult_keylist(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_GetALLKeyInjectResult_keystatus : public ::com::serializer::ISerializer<vector_KeyInjectionReturnCode_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetALLKeyInjectResult_keystatus(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_KeyInjectionReturnCode_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<KeyInjectionReturnCode>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<KeyInjectionReturnCode>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<KeyInjectionReturnCode>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<KeyInjectionReturnCode>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<KeyInjectionReturnCode>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<KeyInjectionReturnCode>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetALLKeyInjectResult_keystatus : public ::com::serializer::IDeserializer<vector_KeyInjectionReturnCode_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetALLKeyInjectResult_keystatus(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_KeyInjectionReturnCode_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<KeyInjectionReturnCode>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<KeyInjectionReturnCode>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<KeyInjectionReturnCode>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetALLKeyInjectResult : public ::com::serializer::ISerializer<OutputGetALLKeyInjectResult> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetALLKeyInjectResult_keystatus arg0s;

public:
    Serializer_Output_GetALLKeyInjectResult(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetALLKeyInjectResult>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetALLKeyInjectResult* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->keystatus));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetALLKeyInjectResult* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->keystatus));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->keystatus)))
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

class Deserializer_Output_GetALLKeyInjectResult : public ::com::serializer::IDeserializer<OutputGetALLKeyInjectResult>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetALLKeyInjectResult_keystatus arg0d;

public:
    Deserializer_Output_GetALLKeyInjectResult(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetALLKeyInjectResult>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetALLKeyInjectResult* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->keystatus), subReadBytes))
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
class Serializer_GetSeed_seed_len : public ::com::serializer::ISerializer<uint32_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetSeed_seed_len(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<uint32_t>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint32_t* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const uint32_t* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const uint32_t* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint32_t* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint32_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const uint32_t* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetSeed_seed_len : public ::com::serializer::IDeserializer<uint32_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetSeed_seed_len(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<uint32_t>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint32_t* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, uint32_t* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_GetSeed_seed_result : public ::com::serializer::ISerializer<getseedresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetSeed_seed_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<getseedresult>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const getseedresult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->seed_str, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->result, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const getseedresult* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const getseedresult* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const getseedresult* objectp, const bool hasTlvTag)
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

        // serialize VECTOR of type getseedresult_seed_str_vector
        length = ::com::serializer::computeSerializedSize(objectp->seed_str, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->seed_str, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type crypresult
        length = ::com::serializer::computeSerializedSize(objectp->result, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->result, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const getseedresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const getseedresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetSeed_seed_result : public ::com::serializer::IDeserializer<getseedresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetSeed_seed_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<getseedresult>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, getseedresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->seed_str, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->result, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, getseedresult* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, getseedresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetSeed : public ::com::serializer::ISerializer<OutputGetSeed> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetSeed_seed_result arg0s;

public:
    Serializer_Output_GetSeed(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetSeed>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetSeed* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->seed_result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetSeed* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->seed_result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->seed_result)))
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

class Deserializer_Output_GetSeed : public ::com::serializer::IDeserializer<OutputGetSeed>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetSeed_seed_result arg0d;

public:
    Deserializer_Output_GetSeed(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetSeed>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetSeed* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->seed_result), subReadBytes))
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
class Serializer_SecAccVerify_sec_acc_req : public ::com::serializer::ISerializer<secaccverifyrequest>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_SecAccVerify_sec_acc_req(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<secaccverifyrequest>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const secaccverifyrequest* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->sec_level, settings_); // VALUE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->cmac_str, settings_); // VECTOR
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const secaccverifyrequest* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const secaccverifyrequest* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const secaccverifyrequest* objectp, const bool hasTlvTag)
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

        // serialize VALUE of type uint32_t
        length = ::com::serializer::computeSerializedSize(objectp->sec_level, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->sec_level, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type secaccverifyrequest_cmac_str_vector
        length = ::com::serializer::computeSerializedSize(objectp->cmac_str, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->cmac_str, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const secaccverifyrequest* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const secaccverifyrequest* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_SecAccVerify_sec_acc_req : public ::com::serializer::IDeserializer<secaccverifyrequest>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_SecAccVerify_sec_acc_req(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<secaccverifyrequest>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, secaccverifyrequest* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->sec_level, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->cmac_str, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, secaccverifyrequest* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, secaccverifyrequest* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_SecAccVerify_sec_acc_ver_result : public ::com::serializer::ISerializer<crypresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_SecAccVerify_sec_acc_ver_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<crypresult>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const crypresult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const crypresult* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const crypresult* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_SecAccVerify_sec_acc_ver_result : public ::com::serializer::IDeserializer<crypresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_SecAccVerify_sec_acc_ver_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<crypresult>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_SecAccVerify : public ::com::serializer::ISerializer<OutputSecAccVerify> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_SecAccVerify_sec_acc_ver_result arg0s;

public:
    Serializer_Output_SecAccVerify(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputSecAccVerify>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputSecAccVerify* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->sec_acc_ver_result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSecAccVerify* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->sec_acc_ver_result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->sec_acc_ver_result)))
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

class Deserializer_Output_SecAccVerify : public ::com::serializer::IDeserializer<OutputSecAccVerify>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_SecAccVerify_sec_acc_ver_result arg0d;

public:
    Deserializer_Output_SecAccVerify(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputSecAccVerify>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSecAccVerify* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->sec_acc_ver_result), subReadBytes))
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
class Serializer_GetHash_hash_req : public ::com::serializer::ISerializer<gethashrequest>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetHash_hash_req(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<gethashrequest>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const gethashrequest* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->hash_alg, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->file_path, settings_); // STRING
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const gethashrequest* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const gethashrequest* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const gethashrequest* objectp, const bool hasTlvTag)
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

        // serialize TYPE_REFERENCE of type hashalgorithm
        length = ::com::serializer::computeSerializedSize(objectp->hash_alg, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->hash_alg, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize STRING of type string
        length = ::com::serializer::computeSerializedSize(objectp->file_path, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->file_path, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const gethashrequest* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const gethashrequest* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetHash_hash_req : public ::com::serializer::IDeserializer<gethashrequest>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetHash_hash_req(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<gethashrequest>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, gethashrequest* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->hash_alg, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->file_path, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, gethashrequest* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, gethashrequest* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_GetHash_hash_result : public ::com::serializer::ISerializer<gethashresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetHash_hash_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<gethashresult>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const gethashresult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->hash_str, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->result, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const gethashresult* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const gethashresult* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const gethashresult* objectp, const bool hasTlvTag)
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

        // serialize VECTOR of type gethashresult_hash_str_vector
        length = ::com::serializer::computeSerializedSize(objectp->hash_str, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->hash_str, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type crypresult
        length = ::com::serializer::computeSerializedSize(objectp->result, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->result, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const gethashresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const gethashresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetHash_hash_result : public ::com::serializer::IDeserializer<gethashresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetHash_hash_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<gethashresult>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, gethashresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->hash_str, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->result, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, gethashresult* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, gethashresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetHash : public ::com::serializer::ISerializer<OutputGetHash> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetHash_hash_result arg0s;

public:
    Serializer_Output_GetHash(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetHash>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetHash* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->hash_result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetHash* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->hash_result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->hash_result)))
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

class Deserializer_Output_GetHash : public ::com::serializer::IDeserializer<OutputGetHash>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetHash_hash_result arg0d;

public:
    Deserializer_Output_GetHash(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetHash>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetHash* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->hash_result), subReadBytes))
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
class Serializer_RsaVerify_rsa_ver_req : public ::com::serializer::ISerializer<rsaverifyrequest>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_RsaVerify_rsa_ver_req(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<rsaverifyrequest>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const rsaverifyrequest* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_id, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->sig_alg, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->hash_str, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->sig_str, settings_); // VECTOR
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const rsaverifyrequest* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const rsaverifyrequest* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const rsaverifyrequest* objectp, const bool hasTlvTag)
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

        // serialize TYPE_REFERENCE of type rsa_public_key_list
        length = ::com::serializer::computeSerializedSize(objectp->key_id, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_id, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type rsaalrorithm
        length = ::com::serializer::computeSerializedSize(objectp->sig_alg, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->sig_alg, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type rsaverifyrequest_hash_str_vector
        length = ::com::serializer::computeSerializedSize(objectp->hash_str, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->hash_str, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type rsaverifyrequest_sig_str_vector
        length = ::com::serializer::computeSerializedSize(objectp->sig_str, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->sig_str, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const rsaverifyrequest* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const rsaverifyrequest* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_RsaVerify_rsa_ver_req : public ::com::serializer::IDeserializer<rsaverifyrequest>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_RsaVerify_rsa_ver_req(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<rsaverifyrequest>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, rsaverifyrequest* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->key_id, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->sig_alg, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->hash_str, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->sig_str, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, rsaverifyrequest* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, rsaverifyrequest* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_RsaVerify_rsa_ver_result : public ::com::serializer::ISerializer<crypresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_RsaVerify_rsa_ver_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<crypresult>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const crypresult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const crypresult* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const crypresult* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_RsaVerify_rsa_ver_result : public ::com::serializer::IDeserializer<crypresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_RsaVerify_rsa_ver_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<crypresult>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_RsaVerify : public ::com::serializer::ISerializer<OutputRsaVerify> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_RsaVerify_rsa_ver_result arg0s;

public:
    Serializer_Output_RsaVerify(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputRsaVerify>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputRsaVerify* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->rsa_ver_result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputRsaVerify* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->rsa_ver_result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->rsa_ver_result)))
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

class Deserializer_Output_RsaVerify : public ::com::serializer::IDeserializer<OutputRsaVerify>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_RsaVerify_rsa_ver_result arg0d;

public:
    Deserializer_Output_RsaVerify(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputRsaVerify>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputRsaVerify* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->rsa_ver_result), subReadBytes))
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
class Serializer_GetLifecycle_current_lifecycle_state : public ::com::serializer::ISerializer<LifecycleState>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetLifecycle_current_lifecycle_state(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<LifecycleState>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const LifecycleState* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const LifecycleState* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const LifecycleState* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const LifecycleState* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const LifecycleState* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const LifecycleState* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetLifecycle_current_lifecycle_state : public ::com::serializer::IDeserializer<LifecycleState>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetLifecycle_current_lifecycle_state(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<LifecycleState>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, LifecycleState* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, LifecycleState* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetLifecycle : public ::com::serializer::ISerializer<OutputGetLifecycle> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetLifecycle_current_lifecycle_state arg0s;

public:
    Serializer_Output_GetLifecycle(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetLifecycle>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetLifecycle* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->current_lifecycle_state));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetLifecycle* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->current_lifecycle_state));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->current_lifecycle_state)))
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

class Deserializer_Output_GetLifecycle : public ::com::serializer::IDeserializer<OutputGetLifecycle>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetLifecycle_current_lifecycle_state arg0d;

public:
    Deserializer_Output_GetLifecycle(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetLifecycle>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetLifecycle* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->current_lifecycle_state), subReadBytes))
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
class Serializer_GetSignatureKeyType_current_signature_key_type : public ::com::serializer::ISerializer<SignatureKeyType>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetSignatureKeyType_current_signature_key_type(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<SignatureKeyType>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const SignatureKeyType* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const SignatureKeyType* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const SignatureKeyType* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SignatureKeyType* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SignatureKeyType* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const SignatureKeyType* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetSignatureKeyType_current_signature_key_type : public ::com::serializer::IDeserializer<SignatureKeyType>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetSignatureKeyType_current_signature_key_type(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<SignatureKeyType>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SignatureKeyType* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, SignatureKeyType* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetSignatureKeyType : public ::com::serializer::ISerializer<OutputGetSignatureKeyType> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetSignatureKeyType_current_signature_key_type arg0s;

public:
    Serializer_Output_GetSignatureKeyType(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetSignatureKeyType>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetSignatureKeyType* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->current_signature_key_type));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetSignatureKeyType* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->current_signature_key_type));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->current_signature_key_type)))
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

class Deserializer_Output_GetSignatureKeyType : public ::com::serializer::IDeserializer<OutputGetSignatureKeyType>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetSignatureKeyType_current_signature_key_type arg0d;

public:
    Deserializer_Output_GetSignatureKeyType(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetSignatureKeyType>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetSignatureKeyType* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->current_signature_key_type), subReadBytes))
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
class Serializer_SetLifecycle_set_lifecycle_req : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_SetLifecycle_set_lifecycle_req(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_SetLifecycle_set_lifecycle_req : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_SetLifecycle_set_lifecycle_req(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_SetLifecycle_set_lifecycle_result : public ::com::serializer::ISerializer<crypresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_SetLifecycle_set_lifecycle_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<crypresult>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const crypresult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const crypresult* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const crypresult* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_SetLifecycle_set_lifecycle_result : public ::com::serializer::IDeserializer<crypresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_SetLifecycle_set_lifecycle_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<crypresult>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_SetLifecycle : public ::com::serializer::ISerializer<OutputSetLifecycle> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_SetLifecycle_set_lifecycle_result arg0s;

public:
    Serializer_Output_SetLifecycle(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputSetLifecycle>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputSetLifecycle* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->set_lifecycle_result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetLifecycle* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->set_lifecycle_result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->set_lifecycle_result)))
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

class Deserializer_Output_SetLifecycle : public ::com::serializer::IDeserializer<OutputSetLifecycle>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_SetLifecycle_set_lifecycle_result arg0d;

public:
    Deserializer_Output_SetLifecycle(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputSetLifecycle>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetLifecycle* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->set_lifecycle_result), subReadBytes))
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
class Serializer_GetRBChallenge_challenge_result : public ::com::serializer::ISerializer<getseedresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetRBChallenge_challenge_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<getseedresult>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const getseedresult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->seed_str, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->result, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const getseedresult* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const getseedresult* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const getseedresult* objectp, const bool hasTlvTag)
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

        // serialize VECTOR of type getseedresult_seed_str_vector
        length = ::com::serializer::computeSerializedSize(objectp->seed_str, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->seed_str, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type crypresult
        length = ::com::serializer::computeSerializedSize(objectp->result, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->result, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const getseedresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const getseedresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetRBChallenge_challenge_result : public ::com::serializer::IDeserializer<getseedresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetRBChallenge_challenge_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<getseedresult>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, getseedresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->seed_str, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->result, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, getseedresult* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, getseedresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetRBChallenge : public ::com::serializer::ISerializer<OutputGetRBChallenge> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetRBChallenge_challenge_result arg0s;

public:
    Serializer_Output_GetRBChallenge(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetRBChallenge>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetRBChallenge* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->challenge_result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetRBChallenge* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->challenge_result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->challenge_result)))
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

class Deserializer_Output_GetRBChallenge : public ::com::serializer::IDeserializer<OutputGetRBChallenge>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetRBChallenge_challenge_result arg0d;

public:
    Deserializer_Output_GetRBChallenge(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetRBChallenge>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetRBChallenge* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->challenge_result), subReadBytes))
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
class Serializer_VerifyRBResponse_rb_response : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_VerifyRBResponse_rb_response(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_VerifyRBResponse_rb_response : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_VerifyRBResponse_rb_response(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_VerifyRBResponse_result : public ::com::serializer::ISerializer<crypresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_VerifyRBResponse_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<crypresult>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const crypresult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const crypresult* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const crypresult* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_VerifyRBResponse_result : public ::com::serializer::IDeserializer<crypresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_VerifyRBResponse_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<crypresult>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_VerifyRBResponse : public ::com::serializer::ISerializer<OutputVerifyRBResponse> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_VerifyRBResponse_result arg0s;

public:
    Serializer_Output_VerifyRBResponse(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputVerifyRBResponse>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputVerifyRBResponse* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputVerifyRBResponse* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_VerifyRBResponse : public ::com::serializer::IDeserializer<OutputVerifyRBResponse>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_VerifyRBResponse_result arg0d;

public:
    Deserializer_Output_VerifyRBResponse(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputVerifyRBResponse>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputVerifyRBResponse* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_SetSecureFlag_flag : public ::com::serializer::ISerializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_SetSecureFlag_flag(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<uint8_t>(), settings_(settings)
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

class Deserializer_SetSecureFlag_flag : public ::com::serializer::IDeserializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_SetSecureFlag_flag(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<uint8_t>(), settings_(settings)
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

class Serializer_SetSecureFlag_result : public ::com::serializer::ISerializer<crypresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_SetSecureFlag_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<crypresult>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const crypresult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const crypresult* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const crypresult* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_SetSecureFlag_result : public ::com::serializer::IDeserializer<crypresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_SetSecureFlag_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<crypresult>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_SetSecureFlag : public ::com::serializer::ISerializer<OutputSetSecureFlag> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_SetSecureFlag_result arg0s;

public:
    Serializer_Output_SetSecureFlag(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputSetSecureFlag>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputSetSecureFlag* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetSecureFlag* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_SetSecureFlag : public ::com::serializer::IDeserializer<OutputSetSecureFlag>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_SetSecureFlag_result arg0d;

public:
    Deserializer_Output_SetSecureFlag(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputSetSecureFlag>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetSecureFlag* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_GetSecureFlag_result : public ::com::serializer::ISerializer<SecureFlagResult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetSecureFlag_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<SecureFlagResult>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const SecureFlagResult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->flag, settings_); // VALUE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->result, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const SecureFlagResult* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const SecureFlagResult* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SecureFlagResult* objectp, const bool hasTlvTag)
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

        // serialize VALUE of type uint8_t
        length = ::com::serializer::computeSerializedSize(objectp->flag, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->flag, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type crypresult
        length = ::com::serializer::computeSerializedSize(objectp->result, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->result, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SecureFlagResult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const SecureFlagResult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetSecureFlag_result : public ::com::serializer::IDeserializer<SecureFlagResult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetSecureFlag_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<SecureFlagResult>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SecureFlagResult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->flag, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->result, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SecureFlagResult* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, SecureFlagResult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetSecureFlag : public ::com::serializer::ISerializer<OutputGetSecureFlag> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetSecureFlag_result arg0s;

public:
    Serializer_Output_GetSecureFlag(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetSecureFlag>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetSecureFlag* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetSecureFlag* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_GetSecureFlag : public ::com::serializer::IDeserializer<OutputGetSecureFlag>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetSecureFlag_result arg0d;

public:
    Deserializer_Output_GetSecureFlag(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetSecureFlag>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetSecureFlag* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_InjectOEMKey_key_id : public ::com::serializer::ISerializer<KeyID>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_InjectOEMKey_key_id(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<KeyID>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const KeyID* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const KeyID* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const KeyID* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyID* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyID* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const KeyID* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_InjectOEMKey_key_id : public ::com::serializer::IDeserializer<KeyID>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_InjectOEMKey_key_id(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<KeyID>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyID* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, KeyID* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_InjectOEMKey_key_data : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_InjectOEMKey_key_data(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_InjectOEMKey_key_data : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_InjectOEMKey_key_data(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_InjectOEMKey_result : public ::com::serializer::ISerializer<op_status>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_InjectOEMKey_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<op_status>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const op_status* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const op_status* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const op_status* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_InjectOEMKey_result : public ::com::serializer::IDeserializer<op_status>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_InjectOEMKey_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<op_status>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, op_status* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, op_status* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_InjectOEMKey : public ::com::serializer::ISerializer<OutputInjectOEMKey> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_InjectOEMKey_result arg0s;

public:
    Serializer_Output_InjectOEMKey(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputInjectOEMKey>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputInjectOEMKey* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputInjectOEMKey* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_InjectOEMKey : public ::com::serializer::IDeserializer<OutputInjectOEMKey>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_InjectOEMKey_result arg0d;

public:
    Deserializer_Output_InjectOEMKey(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputInjectOEMKey>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputInjectOEMKey* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_InjectSWK1K2_swk1 : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_InjectSWK1K2_swk1(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_InjectSWK1K2_swk1 : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_InjectSWK1K2_swk1(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_InjectSWK1K2_swk2 : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_InjectSWK1K2_swk2(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_InjectSWK1K2_swk2 : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_InjectSWK1K2_swk2(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_InjectSWK1K2_result : public ::com::serializer::ISerializer<op_status>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_InjectSWK1K2_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<op_status>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const op_status* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const op_status* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const op_status* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_InjectSWK1K2_result : public ::com::serializer::IDeserializer<op_status>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_InjectSWK1K2_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<op_status>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, op_status* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, op_status* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_InjectSWK1K2 : public ::com::serializer::ISerializer<OutputInjectSWK1K2> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_InjectSWK1K2_result arg0s;

public:
    Serializer_Output_InjectSWK1K2(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputInjectSWK1K2>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputInjectSWK1K2* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputInjectSWK1K2* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_InjectSWK1K2 : public ::com::serializer::IDeserializer<OutputInjectSWK1K2>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_InjectSWK1K2_result arg0d;

public:
    Deserializer_Output_InjectSWK1K2(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputInjectSWK1K2>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputInjectSWK1K2* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_VerifyBFSignature_signature : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_VerifyBFSignature_signature(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_VerifyBFSignature_signature : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_VerifyBFSignature_signature(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_VerifyBFSignature_hash : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_VerifyBFSignature_hash(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_VerifyBFSignature_hash : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_VerifyBFSignature_hash(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_VerifyBFSignature_algo : public ::com::serializer::ISerializer<rsaalrorithm>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_VerifyBFSignature_algo(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<rsaalrorithm>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const rsaalrorithm* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const rsaalrorithm* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const rsaalrorithm* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const rsaalrorithm* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const rsaalrorithm* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const rsaalrorithm* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_VerifyBFSignature_algo : public ::com::serializer::IDeserializer<rsaalrorithm>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_VerifyBFSignature_algo(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<rsaalrorithm>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, rsaalrorithm* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, rsaalrorithm* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_VerifyBFSignature_result : public ::com::serializer::ISerializer<op_status>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_VerifyBFSignature_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<op_status>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const op_status* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const op_status* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const op_status* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_VerifyBFSignature_result : public ::com::serializer::IDeserializer<op_status>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_VerifyBFSignature_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<op_status>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, op_status* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, op_status* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_VerifyBFSignature : public ::com::serializer::ISerializer<OutputVerifyBFSignature> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_VerifyBFSignature_result arg0s;

public:
    Serializer_Output_VerifyBFSignature(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputVerifyBFSignature>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputVerifyBFSignature* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputVerifyBFSignature* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_VerifyBFSignature : public ::com::serializer::IDeserializer<OutputVerifyBFSignature>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_VerifyBFSignature_result arg0d;

public:
    Deserializer_Output_VerifyBFSignature(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputVerifyBFSignature>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputVerifyBFSignature* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_GenerateHash_data : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GenerateHash_data(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GenerateHash_data : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GenerateHash_data(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_GenerateHash_algo : public ::com::serializer::ISerializer<hashalgorithm>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GenerateHash_algo(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<hashalgorithm>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const hashalgorithm* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const hashalgorithm* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const hashalgorithm* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const hashalgorithm* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const hashalgorithm* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const hashalgorithm* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GenerateHash_algo : public ::com::serializer::IDeserializer<hashalgorithm>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GenerateHash_algo(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<hashalgorithm>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, hashalgorithm* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, hashalgorithm* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_GenerateHash_result : public ::com::serializer::ISerializer<gethashresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GenerateHash_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<gethashresult>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const gethashresult* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->hash_str, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->result, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const gethashresult* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const gethashresult* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const gethashresult* objectp, const bool hasTlvTag)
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

        // serialize VECTOR of type gethashresult_hash_str_vector
        length = ::com::serializer::computeSerializedSize(objectp->hash_str, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->hash_str, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type crypresult
        length = ::com::serializer::computeSerializedSize(objectp->result, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->result, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const gethashresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const gethashresult* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GenerateHash_result : public ::com::serializer::IDeserializer<gethashresult>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GenerateHash_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<gethashresult>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, gethashresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->hash_str, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->result, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, gethashresult* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, gethashresult* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GenerateHash : public ::com::serializer::ISerializer<OutputGenerateHash> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GenerateHash_result arg0s;

public:
    Serializer_Output_GenerateHash(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGenerateHash>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGenerateHash* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGenerateHash* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_GenerateHash : public ::com::serializer::IDeserializer<OutputGenerateHash>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GenerateHash_result arg0d;

public:
    Deserializer_Output_GenerateHash(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGenerateHash>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGenerateHash* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_GetPublicKeyCheckSum_result : public ::com::serializer::ISerializer<pubkey_sum>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetPublicKeyCheckSum_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<pubkey_sum>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const pubkey_sum* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->result, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->pubkey_sum, settings_); // VECTOR
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const pubkey_sum* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const pubkey_sum* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const pubkey_sum* objectp, const bool hasTlvTag)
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

        // serialize TYPE_REFERENCE of type op_status
        length = ::com::serializer::computeSerializedSize(objectp->result, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->result, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type pubkey_sum_pubkey_sum_vector
        length = ::com::serializer::computeSerializedSize(objectp->pubkey_sum, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->pubkey_sum, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const pubkey_sum* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const pubkey_sum* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetPublicKeyCheckSum_result : public ::com::serializer::IDeserializer<pubkey_sum>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetPublicKeyCheckSum_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<pubkey_sum>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, pubkey_sum* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->result, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->pubkey_sum, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, pubkey_sum* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, pubkey_sum* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetPublicKeyCheckSum : public ::com::serializer::ISerializer<OutputGetPublicKeyCheckSum> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetPublicKeyCheckSum_result arg0s;

public:
    Serializer_Output_GetPublicKeyCheckSum(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetPublicKeyCheckSum>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetPublicKeyCheckSum* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetPublicKeyCheckSum* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_GetPublicKeyCheckSum : public ::com::serializer::IDeserializer<OutputGetPublicKeyCheckSum>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetPublicKeyCheckSum_result arg0d;

public:
    Deserializer_Output_GetPublicKeyCheckSum(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetPublicKeyCheckSum>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetPublicKeyCheckSum* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_GetKeyStatus_key_id : public ::com::serializer::ISerializer<KeyID>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetKeyStatus_key_id(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<KeyID>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const KeyID* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const KeyID* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const KeyID* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyID* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyID* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const KeyID* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetKeyStatus_key_id : public ::com::serializer::IDeserializer<KeyID>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetKeyStatus_key_id(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<KeyID>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyID* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, KeyID* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_GetKeyStatus_result : public ::com::serializer::ISerializer<getkeystate>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetKeyStatus_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<getkeystate>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const getkeystate* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->result, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->status, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const getkeystate* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const getkeystate* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const getkeystate* objectp, const bool hasTlvTag)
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

        // serialize TYPE_REFERENCE of type op_status
        length = ::com::serializer::computeSerializedSize(objectp->result, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->result, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type key_status
        length = ::com::serializer::computeSerializedSize(objectp->status, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->status, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const getkeystate* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const getkeystate* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetKeyStatus_result : public ::com::serializer::IDeserializer<getkeystate>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetKeyStatus_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<getkeystate>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, getkeystate* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->result, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->status, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, getkeystate* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, getkeystate* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetKeyStatus : public ::com::serializer::ISerializer<OutputGetKeyStatus> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetKeyStatus_result arg0s;

public:
    Serializer_Output_GetKeyStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetKeyStatus>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetKeyStatus* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetKeyStatus* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_GetKeyStatus : public ::com::serializer::IDeserializer<OutputGetKeyStatus>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetKeyStatus_result arg0d;

public:
    Deserializer_Output_GetKeyStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetKeyStatus>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetKeyStatus* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_ResetRPAKey_rpa_key : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_ResetRPAKey_rpa_key(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_ResetRPAKey_rpa_key : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_ResetRPAKey_rpa_key(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_ResetRPAKey_result : public ::com::serializer::ISerializer<op_status>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_ResetRPAKey_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<op_status>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const op_status* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const op_status* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const op_status* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_ResetRPAKey_result : public ::com::serializer::IDeserializer<op_status>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_ResetRPAKey_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<op_status>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, op_status* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, op_status* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_ResetRPAKey : public ::com::serializer::ISerializer<OutputResetRPAKey> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_ResetRPAKey_result arg0s;

public:
    Serializer_Output_ResetRPAKey(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputResetRPAKey>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputResetRPAKey* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputResetRPAKey* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_ResetRPAKey : public ::com::serializer::IDeserializer<OutputResetRPAKey>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_ResetRPAKey_result arg0d;

public:
    Deserializer_Output_ResetRPAKey(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputResetRPAKey>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputResetRPAKey* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_VerifyOEMResponse_oem_response : public ::com::serializer::ISerializer<OemSAResponse>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_VerifyOEMResponse_oem_response(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OemSAResponse>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const OemSAResponse* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->oem_id, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->sec_level, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->response_data, settings_); // VECTOR
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const OemSAResponse* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const OemSAResponse* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OemSAResponse* objectp, const bool hasTlvTag)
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

        // serialize TYPE_REFERENCE of type OemID
        length = ::com::serializer::computeSerializedSize(objectp->oem_id, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->oem_id, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type SecurityLevel
        length = ::com::serializer::computeSerializedSize(objectp->sec_level, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->sec_level, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type OemSAResponse_response_data_vector
        length = ::com::serializer::computeSerializedSize(objectp->response_data, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->response_data, &targetbuffer[total_written], length, settings_))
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OemSAResponse* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const OemSAResponse* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_VerifyOEMResponse_oem_response : public ::com::serializer::IDeserializer<OemSAResponse>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_VerifyOEMResponse_oem_response(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OemSAResponse>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OemSAResponse* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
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
        if (!::com::serializer::deserialize(objectp->oem_id, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->sec_level, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->response_data, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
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
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OemSAResponse* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, OemSAResponse* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_VerifyOEMResponse_result : public ::com::serializer::ISerializer<op_status>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_VerifyOEMResponse_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<op_status>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const op_status* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const op_status* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const op_status* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const op_status* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_VerifyOEMResponse_result : public ::com::serializer::IDeserializer<op_status>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_VerifyOEMResponse_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<op_status>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, op_status* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, op_status* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_VerifyOEMResponse : public ::com::serializer::ISerializer<OutputVerifyOEMResponse> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_VerifyOEMResponse_result arg0s;

public:
    Serializer_Output_VerifyOEMResponse(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputVerifyOEMResponse>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputVerifyOEMResponse* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputVerifyOEMResponse* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_VerifyOEMResponse : public ::com::serializer::IDeserializer<OutputVerifyOEMResponse>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_VerifyOEMResponse_result arg0d;

public:
    Deserializer_Output_VerifyOEMResponse(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputVerifyOEMResponse>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputVerifyOEMResponse* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_GetTC377Lifecycle_current_lifecycle_state : public ::com::serializer::ISerializer<LifecycleState>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetTC377Lifecycle_current_lifecycle_state(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<LifecycleState>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const LifecycleState* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const LifecycleState* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const LifecycleState* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const LifecycleState* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const LifecycleState* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const LifecycleState* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetTC377Lifecycle_current_lifecycle_state : public ::com::serializer::IDeserializer<LifecycleState>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetTC377Lifecycle_current_lifecycle_state(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<LifecycleState>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, LifecycleState* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, LifecycleState* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetTC377Lifecycle : public ::com::serializer::ISerializer<OutputGetTC377Lifecycle> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetTC377Lifecycle_current_lifecycle_state arg0s;

public:
    Serializer_Output_GetTC377Lifecycle(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetTC377Lifecycle>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetTC377Lifecycle* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->current_lifecycle_state));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetTC377Lifecycle* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->current_lifecycle_state));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->current_lifecycle_state)))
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

class Deserializer_Output_GetTC377Lifecycle : public ::com::serializer::IDeserializer<OutputGetTC377Lifecycle>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetTC377Lifecycle_current_lifecycle_state arg0d;

public:
    Deserializer_Output_GetTC377Lifecycle(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetTC377Lifecycle>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetTC377Lifecycle* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->current_lifecycle_state), subReadBytes))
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
class Serializer_SetJtagPflashPassword_jtag_pwd : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_SetJtagPflashPassword_jtag_pwd(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_SetJtagPflashPassword_jtag_pwd : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_SetJtagPflashPassword_jtag_pwd(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_SetJtagPflashPassword_pflash_pwd : public ::com::serializer::ISerializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_SetJtagPflashPassword_pflash_pwd(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_SetJtagPflashPassword_pflash_pwd : public ::com::serializer::IDeserializer<vector_uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_SetJtagPflashPassword_pflash_pwd(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<vector_uint8_t>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_SetJtagPflashPassword_op_code : public ::com::serializer::ISerializer<KeyOpCode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_SetJtagPflashPassword_op_code(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<KeyOpCode>(), settings_(settings)
    {
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const KeyOpCode* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const KeyOpCode* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const KeyOpCode* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyOpCode* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyOpCode* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const KeyOpCode* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_SetJtagPflashPassword_op_code : public ::com::serializer::IDeserializer<KeyOpCode>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_SetJtagPflashPassword_op_code(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<KeyOpCode>(), settings_(settings)
    {
    }

public:
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyOpCode* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, KeyOpCode* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
};

class Serializer_SetJtagPflashPassword_result : public ::com::serializer::ISerializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_SetJtagPflashPassword_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<uint8_t>(), settings_(settings)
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

class Deserializer_SetJtagPflashPassword_result : public ::com::serializer::IDeserializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_SetJtagPflashPassword_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<uint8_t>(), settings_(settings)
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

class Serializer_Output_SetJtagPflashPassword : public ::com::serializer::ISerializer<OutputSetJtagPflashPassword> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_SetJtagPflashPassword_result arg0s;

public:
    Serializer_Output_SetJtagPflashPassword(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputSetJtagPflashPassword>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputSetJtagPflashPassword* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetJtagPflashPassword* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_SetJtagPflashPassword : public ::com::serializer::IDeserializer<OutputSetJtagPflashPassword>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_SetJtagPflashPassword_result arg0d;

public:
    Deserializer_Output_SetJtagPflashPassword(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputSetJtagPflashPassword>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetJtagPflashPassword* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_GetJtagPflashProtectionStatus_result : public ::com::serializer::ISerializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetJtagPflashProtectionStatus_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<uint8_t>(), settings_(settings)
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

class Deserializer_GetJtagPflashProtectionStatus_result : public ::com::serializer::IDeserializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetJtagPflashProtectionStatus_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<uint8_t>(), settings_(settings)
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

class Serializer_Output_GetJtagPflashProtectionStatus : public ::com::serializer::ISerializer<OutputGetJtagPflashProtectionStatus> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetJtagPflashProtectionStatus_result arg0s;

public:
    Serializer_Output_GetJtagPflashProtectionStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetJtagPflashProtectionStatus>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetJtagPflashProtectionStatus* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetJtagPflashProtectionStatus* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_GetJtagPflashProtectionStatus : public ::com::serializer::IDeserializer<OutputGetJtagPflashProtectionStatus>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetJtagPflashProtectionStatus_result arg0d;

public:
    Deserializer_Output_GetJtagPflashProtectionStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetJtagPflashProtectionStatus>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetJtagPflashProtectionStatus* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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
class Serializer_GetHSMStatus_result : public ::com::serializer::ISerializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetHSMStatus_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<uint8_t>(), settings_(settings)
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

class Deserializer_GetHSMStatus_result : public ::com::serializer::IDeserializer<uint8_t>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetHSMStatus_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<uint8_t>(), settings_(settings)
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

class Serializer_Output_GetHSMStatus : public ::com::serializer::ISerializer<OutputGetHSMStatus> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetHSMStatus_result arg0s;

public:
    Serializer_Output_GetHSMStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetHSMStatus>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetHSMStatus* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetHSMStatus* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_GetHSMStatus : public ::com::serializer::IDeserializer<OutputGetHSMStatus>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetHSMStatus_result arg0d;

public:
    Deserializer_Output_GetHSMStatus(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetHSMStatus>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetHSMStatus* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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


} // namespace secmanagerinterface_SD
} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com

#endif // COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_SERIALIZER_HPP_INCLUDED

